; =============================================================================
; Chou Aniki: Otoko no Tamafuda (WonderSwan, Mono H, 1 MiB, Rev 4)
; Half-Width (8x16 1-Byte ASCII) Font Renderer Code-Mod
; =============================================================================
;
; Engine Architecture (verified via ndisasm -b 16 on Bank 0x04 = segment 4000):
;   4000:20B8  Char Fetcher      - calls 4000:2120 (0x81 <= AL < 0xFC) and
;                                  already splits 1-byte (AH=0, AL=byte) from
;                                  2-byte Shift-JIS (AH=lead, AL=trail).
;   4000:212E  Line Width Calc   - counts 1-byte chars as 1 tile, 2-byte as 2.
;   4000:1B6B  Glyph Dispatcher  - cmp ax, 0x100 -> si=0 calls 4000:1B80 (1-byte),
;                                  si=2 calls 4000:1BD7 (2-byte 16x16 Shift-JIS).
;   4000:24AB  VRAM Allocator    - allocates [0x0978] consecutive tiles.
;   4000:1B2C  VRAM Uploader     - copies [0x0978]*16 bytes from 1000:097D to
;                                  VRAM 0000:(0x2000 + (dx & 0x1FF)*16),
;                                  honoring [0x07A1] color mask.
;   4000:247D  Tilemap Plotter   - loops dh < [0x097A] (height) and
;                                  dl < [0x0979] (width), writes consecutive
;                                  tile IDs, and advances X by `add [0x079F], dl`.
;
; Hook Strategy:
;   1. Patch 10 bytes at 4000:1B80..1B89 (ROM 0x041B80) inside the 1-byte
;      glyph handler to far-call F000:F150 (Bank 0x0F free-space cave at
;      ROM 0x0FF150, 3,744 bytes of 0xFF).
;   2. When 0x20 <= AL <= 0x7E (printable 1-byte ASCII):
;        - Set [0x079D] = 1 (16px-tall mode), [0x0977] = 1,
;          [0x0978] = 2 (2 tiles = 32B), [0x0979] = 1 (width 8px),
;          [0x097A] = 2 (height 16px).
;        - Expand 16-byte 1bpp ASCII glyph into 32-byte 2bpp planar tiles
;          at 1000:097D (both bitplanes = 1bpp byte -> color 3, compatible
;          with stock [0x07A1] color control codes).
;        - Return CF=1 so 4000:1B87 returns directly to the stock allocator,
;          uploader, and plotter — jumping from 13 -> 26 chars/line (4x total
;          English capacity in the same byte & VRAM tile budget!).
;   3. For all non-ASCII 1-byte codes (< 0x20 or >= 0x7F), restore [0x079D]=0
;      and return CF=0 so execution falls through cleanly to 4000:1B8A.
;
; Build Commands:
;   nasm -f bin -DBUILD_SITE hook.asm -o hook_site.bin   ; 10B -> ROM 0x041B80
;   nasm -f bin -DBUILD_CAVE hook.asm -o hook_cave.bin   ; ~1.6KB -> ROM 0x0FF150
; =============================================================================

bits 16
cpu  186

%ifdef BUILD_SITE
; -----------------------------------------------------------------------------
; HUNK 1: 10-byte hook trampoline at ROM 0x041B80 (4000:1B80..1B89)
; Replaces:
;   83 FE 03        cmp  si, 0x3
;   74 05           jz   0x1B8A
;   C6 06 9D 07 00  mov  byte [0x079D], 0x0
; -----------------------------------------------------------------------------
org 0x1B80

hook_trampoline:
    call 0xF000:0xF150          ; 5 bytes: far call into Bank 0x0F cave
    jnc  .stock_1byte           ; 2 bytes: CF=0 -> run original 8x8 handler
    ret                         ; 1 byte : CF=1 -> 8x16 ASCII glyph ready!
    nop                         ; 1 byte : pad to exact 10-byte footprint
    nop                         ; 1 byte
.stock_1byte:                   ; 4000:1B8A (stock 1-byte handler continues)

%elifdef BUILD_CAVE
; -----------------------------------------------------------------------------
; HUNK 2: Bank 0x0F free-space cave at ROM 0x0FF150 (F000:F150)
;   Bank 0x0F (segment F000) is permanently mapped on WonderSwan (1 MiB ROM).
;   Free cave: 0x0FF150..0x0FFFF0 = 3,744 bytes of 0xFF.
; -----------------------------------------------------------------------------
org 0xF150

hwf_render_ascii:
    ; Entry: AX = 1-byte char (AH=0 guaranteed by 4000:1B6B), SI = 0, DS = 0x1000
    cmp  al, 0x20               ; < ' ' (control / low icon)?
    jb   .fallback
    cmp  al, 0x7E               ; > '~'?
    ja   .fallback

    ; --- Printable 1-byte ASCII (0x20..0x7E): render 8x16 (1x2 tiles) ---
    mov  byte [0x079D], 1       ; 16px-tall mode (matches Shift-JIS handler)
    mov  byte [0x0977], 1       ; 1-tile-wide char flag
    mov  byte [0x0978], 2       ; 2 VRAM tiles (32 bytes) to allocate & upload
    mov  byte [0x0979], 1       ; width  = 1 tile (8 px)  -> X advances by +1
    mov  byte [0x097A], 2       ; height = 2 tiles (16 px) -> plots 1x2 column

    push ds
    push es
    push si
    push di
    push cx

    sub  al, 0x20               ; index = char - 0x20 (0..94)
    xor  ah, ah
    shl  ax, 4                  ; * 16 bytes per 8x16 1bpp glyph
    mov  si, ascii_font_8x16
    add  si, ax                 ; CS:SI -> 16-byte 1bpp bitmap

    mov  ax, ds                 ; DS = 0x1000 (work RAM)
    mov  es, ax                 ; ES = 0x1000 (staging buffer segment)
    mov  ax, cs
    mov  ds, ax                 ; DS = 0xF000 (Bank 0x0F font table)
    mov  di, 0x097D             ; ES:DI -> 1000:097D (VRAM staging buffer)
    mov  cx, 16                 ; 16 rows: rows 0..7 = tile 0, 8..15 = tile 1
    cld
.expand_row:
    lodsb                       ; AL = 1bpp pixel row (MSB = leftmost pixel)
    mov  ah, al                 ; AH = AL (plane 0 = plane 1 -> color index 3)
    stosw                       ; write 2bpp planar row (2 bytes)
    loop .expand_row

    pop  cx
    pop  di
    pop  si
    pop  es
    pop  ds
    stc                         ; CF = 1 -> handled by half-width renderer
    retf

.fallback:
    ; Non-ASCII 1-byte code: preserve AX & SI, restore [0x079D]=0, fall through
    mov  byte [0x079D], 0
    clc                         ; CF = 0 -> resume stock 1-byte handler at 1B8A
    retf

align 16, db 0xFF
ascii_font_8x16:
    ; 96 glyphs (0x20..0x7F) x 16 bytes = 1,536 bytes (Lat15-Terminus16 1bpp)
    incbin "ascii_8x16.bin"

%else
    %error "Define -DBUILD_SITE or -DBUILD_CAVE when assembling hook.asm"
%endif
