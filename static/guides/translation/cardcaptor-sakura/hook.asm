; =============================================================================
; Cardcaptor Sakura: Sakura to Fushigi na Clow Card (WonderSwan Mono H, 2 MiB)
; Proportional Half-Width Variable-Width Font (VWF) Renderer Code-Mod
;
; Target assembler: NASM (/usr/bin/nasm -f bin)
; Architecture:     NEC V30MZ (16-bit 80186 compatible)
;
; How the stock renderer works (segment D60D, ROM base 0x1D60D0):
;   - Blitter        D60D:0890 (0x1D6960): blits 16x16 1bpp glyphs into 2bpp
;     VRAM at sub-tile bit offset [es:bx+0x15] (0..7). Early-exits after the
;     left 8x16 half only for single-byte chars >= 0xD2.
;   - Width Measurer D60D:0A6D (0x1D6B3D): counts trailing blank columns (0..7)
;     in the right 8x16 half (+8) for 0xFB/0x01/wide, or left half (+0) for
;     bl == 0xD2.
;   - Cursor Advance D60D:07E8 (0x1D68B8): advances by (8 - trailing_blanks)
;     for prefix==0 && char>=0xD2, or (16 - trailing_blanks) for 0xFB wide.
;   - Space (0xF9)   D60D:06B6 (0x1D6786): advances by 1 full tile (8px).
;
; What this code-mod changes:
;   1. Treats 0xFB 0xBD..0xD6 (A-Z in font.wide @ F456:0000) and
;      0xFB 0xD8..0xF8 (new a-z + punctuation in cave @ FD40:0000) as
;      proportional 2..8px narrow glyphs while leaving ALL Kanji (0xFB 0x00..0xBC
;      and 0xFB 0xD7) 100% untouched!
;   2. Measures trailing blanks on the LEFT 8x16 half (+0) and advances cursor
;      by (8 - trailing_blanks) pixels.
;   3. Early-exits the blitter after the left 8x16 half and passes narrow=1 to
;      the tilemap writer (D60D:098B) so text reaching the right margin never
;      clobbers the dialogue box border.
;   4. Shrinks 0xF9 space from 8px to a crisp 4px proportional word space.
;
; Assemble individual hunks with:
;   nasm -f bin -DHUNK_CAVE         hook.asm -o cave.bin
;   nasm -f bin -DHUNK_MEASURE      hook.asm -o h_measure.bin
;   nasm -f bin -DHUNK_BLIT_PTR     hook.asm -o h_blit_ptr.bin
;   nasm -f bin -DHUNK_BLIT_NARROW  hook.asm -o h_blit_narrow.bin
;   nasm -f bin -DHUNK_CURSOR       hook.asm -o h_cursor.bin
;   nasm -f bin -DHUNK_TILEMAP      hook.asm -o h_tilemap.bin
;   nasm -f bin -DHUNK_SPACE        hook.asm -o h_space.bin
; =============================================================================

bits 16
cpu 186

; Fixed bank 0x1F (0xF0000..0xFFFFF = ROM 0x1F0000..0x1FFFFF)
CAVE_SEG        equ 0xF000
CAVE_OFF        equ 0xD1E8      ; ROM 0x1FD1E8 (11,784 B free tail)
EXT_FONT_SEG    equ 0xFD40      ; ROM 0x1FD400 (0xFB 0xD8..0xF8, 33 glyphs * 32B)
WIDE_FONT_SEG   equ 0xF456      ; ROM 0x1F4560 (stock font.wide)

; Fixed 3-byte jump-table entrypoints at CAVE_SEG:CAVE_OFF
EP_MEASURE      equ CAVE_OFF + 0x00
EP_BLIT_PTR     equ CAVE_OFF + 0x03
EP_BLIT_NARROW  equ CAVE_OFF + 0x06
EP_CURSOR       equ CAVE_OFF + 0x09
EP_TILEMAP      equ CAVE_OFF + 0x0C
EP_SPACE        equ CAVE_OFF + 0x0F

; =============================================================================
; HUNK 0: Bank 0x1F Code Cave @ ROM 0x1FD1E8 (F000:D1E8)
; =============================================================================
%ifdef HUNK_CAVE
org CAVE_OFF

    ; Jump table (stable far-call entrypoints)
    jmp near measure_fb_hook    ; +0x00 (3B)
    jmp near blit_fb_ptr        ; +0x03 (3B)
    jmp near blit_check_narrow  ; +0x06 (3B)
    jmp near cursor_advance_fb  ; +0x09 (3B)
    jmp near tilemap_narrow_fb  ; +0x0C (3B)
    jmp near space_4px_hook     ; +0x0F (3B)

; -----------------------------------------------------------------------------
; measure_fb_hook: called from D60D:0A99 (ROM 0x1D6B69)
;   In:  al = char code (0x00..0xFF), bl = 0xFB
;   Out: bx:cx = far ptr to 8x16 column strip (+0 for proportional, +8 for kanji)
; -----------------------------------------------------------------------------
measure_fb_hook:
    cmp al, 0xD8
    jae .ext_font
    cmp al, 0xBD
    jb .wide_kanji
    cmp al, 0xD7
    je .wide_kanji
    ; 0xFB 0xBD..0xD6: proportional A-Z in font.wide, scan left 8x16 half (+0)
    xor ah, ah
    shl ax, 5
    mov cx, ax
    mov bx, WIDE_FONT_SEG
    retf
.wide_kanji:
    ; Stock kanji (0x00..0xBC, 0xD7): scan right 8x16 half (+8)
    xor ah, ah
    shl ax, 5
    mov cx, ax
    add cx, 8
    mov bx, WIDE_FONT_SEG
    retf
.ext_font:
    ; 0xFB 0xD8..0xF8: proportional a-z + punct in cave, scan left 8x16 half (+0)
    sub al, 0xD8
    xor ah, ah
    shl ax, 5
    mov cx, ax
    mov bx, EXT_FONT_SEG
    retf

; -----------------------------------------------------------------------------
; blit_fb_ptr: called from D60D:08C1 (ROM 0x1D6991)
;   In:  bl = char code, dl = 0xFB
;   Out: cx:di = far ptr to 32-byte 16x16 glyph
; -----------------------------------------------------------------------------
blit_fb_ptr:
    mov al, bl
    cmp al, 0xD8
    jae .ext
    xor ah, ah
    shl ax, 5
    mov di, ax
    mov cx, WIDE_FONT_SEG
    retf
.ext:
    sub al, 0xD8
    xor ah, ah
    shl ax, 5
    mov di, ax
    mov cx, EXT_FONT_SEG
    retf

; -----------------------------------------------------------------------------
; blit_check_narrow: called from D60D:096E (ROM 0x1D6A3E)
;   In:  bl = char code, dl = prefix
;   Out: CF=1 if single-half (8x16) narrow glyph -> early-exit blitter
;        CF=0 if full-width (16x16) glyph
; -----------------------------------------------------------------------------
blit_check_narrow:
    test dl, dl
    jnz .check_fb
    cmp bl, 0xD2
    jae .is_narrow
    clc
    retf
.check_fb:
    cmp dl, 0xFB
    jne .is_wide
    cmp bl, 0xBD
    jb .is_wide
    cmp bl, 0xD7
    je .is_wide
.is_narrow:
    stc
    retf
.is_wide:
    clc
    retf

; -----------------------------------------------------------------------------
; cursor_advance_fb: called from D60D:084B (ROM 0x1D691B)
;   In:  es:bx = text state struct, al = trailing_blanks (0..7)
;   Out: dl = tile columns crossed = (bit_offset + width - trailing_blanks) >> 3
;        al preserved for sub-tile bit_offset update at D60D:086B
; -----------------------------------------------------------------------------
cursor_advance_fb:
    mov dl, [es:bx+0x15]        ; bit_offset (0..7)
    cmp byte [es:bx+0x16], 0xFB
    jne .wide
    push es
    push bx
    les bx, [es:bx+0x06]        ; string ptr
    mov ah, [es:bx]             ; char code
    pop bx
    pop es
    cmp ah, 0xBD
    jb .wide
    cmp ah, 0xD7
    je .wide
    add dl, 8                   ; proportional narrow: 8 - trailing_blanks
    jmp short .finish
.wide:
    add dl, 16                  ; stock wide: 16 - trailing_blanks
.finish:
    sub dl, al
    shr dl, 3
    retf

; -----------------------------------------------------------------------------
; tilemap_narrow_fb: called from D60D:05CB (ROM 0x1D669B)
;   In:  es:bx = text state struct
;   Out: al = 1 if narrow 0xFB glyph, else 0 (preserves es:bx!)
; -----------------------------------------------------------------------------
tilemap_narrow_fb:
    push es
    push bx
    les bx, [es:bx+0x06]
    mov al, [es:bx]
    pop bx
    pop es
    cmp al, 0xBD
    jb .wide
    cmp al, 0xD7
    je .wide
    mov al, 1
    retf
.wide:
    xor al, al
    retf

; -----------------------------------------------------------------------------
; space_4px_hook: called from D60D:06B9 (ROM 0x1D6789)
;   In:  es:bx = text state struct
;   Out: advances sub-tile cursor by 4px (wrapping at 8px into next tile col)
; -----------------------------------------------------------------------------
space_4px_hook:
    mov al, [es:bx+0x15]
    add al, 4
    cmp al, 8
    jb .same_tile
    sub al, 8
    inc byte [es:bx+0x01]       ; tile_x += 1
    add word [es:bx+0x0D], 2    ; tile_idx += 2 (16px tall column)
.same_tile:
    mov [es:bx+0x15], al
    retf

%endif

; =============================================================================
; HUNK 1: Width Measurer Hook @ D60D:0A99 (ROM 0x1D6B69, 17 bytes)
; Replaces: xor ah,ah .. add cx,8 (0A99..0AA9)
; =============================================================================
%ifdef HUNK_MEASURE
org 0x0A99
    call CAVE_SEG:EP_MEASURE    ; 5B
    times (0x0AAA - ($ - $$) - 0x0A99) nop
%endif

; =============================================================================
; HUNK 2: Blitter Font Ptr Hook @ D60D:08C1 (ROM 0x1D6991, 16 bytes)
; Replaces: mov al,bl .. add di,ax (08C1..08D0)
; =============================================================================
%ifdef HUNK_BLIT_PTR
org 0x08C1
    call CAVE_SEG:EP_BLIT_PTR   ; 5B
    times (0x08D1 - ($ - $$) - 0x08C1) nop
%endif

; =============================================================================
; HUNK 3: Blitter Early-Exit Hook @ D60D:096B (ROM 0x1D6A3B, 14 bytes)
; Replaces: pop bx; cmp bl,0xD2; pop dx; pop ax; jc; test dl,dl; jnz; jmp 0x983
; =============================================================================
%ifdef HUNK_BLIT_NARROW
org 0x096B
    pop bx                      ; 1B (096B)
    pop dx                      ; 1B (096C)
    pop ax                      ; 1B (096D)
    call CAVE_SEG:EP_BLIT_NARROW ; 5B (096E)
    jc short 0x0983             ; 2B (0973)
    jmp short 0x0979            ; 2B (0975)
    nop                         ; 1B (0977)
    nop                         ; 1B (0978)
%endif

; =============================================================================
; HUNK 4: Cursor Advance Hook @ D60D:0848 (ROM 0x1D6918, 18 bytes)
; Replaces: les bx,[bp-4]; mov dl,[es:bx+15]; add dl,16; sub dl,al; shr dl x3
; =============================================================================
%ifdef HUNK_CURSOR
org 0x0848
    les bx, [bp-4]              ; 3B (0848)
    call CAVE_SEG:EP_CURSOR     ; 5B (084B)
    times (0x085A - ($ - $$) - 0x0848) nop
%endif

; =============================================================================
; HUNK 5: Tilemap Narrow Flag Hook @ D60D:05CB (ROM 0x1D669B, 6 bytes)
; Replaces: xor al,al; push ax; les bx,[bp-4] (es:bx already loaded at 05C3!)
; =============================================================================
%ifdef HUNK_TILEMAP
org 0x05CB
    call CAVE_SEG:EP_TILEMAP    ; 5B (05CB)
    push ax                     ; 1B (05D0)
%endif

; =============================================================================
; HUNK 6: 4px Proportional Space Hook @ D60D:06B6 (ROM 0x1D6786, 15 bytes)
; Replaces: les bx,[bp-4]; inc [es:bx+1]; les bx,[bp-4]; add [es:bx+0xD],2
; =============================================================================
%ifdef HUNK_SPACE
org 0x06B6
    les bx, [bp-4]              ; 3B (06B6)
    call CAVE_SEG:EP_SPACE      ; 5B (06B9)
    times (0x06C5 - ($ - $$) - 0x06B6) nop
%endif
