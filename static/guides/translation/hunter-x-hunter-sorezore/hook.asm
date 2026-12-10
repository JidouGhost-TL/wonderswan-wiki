; ============================================================================
; Hunter x Hunter: Sorezore no Ketsui (WonderSwan Color, 4 MiB)
; 8x16 Half-Width (4bpp) Font-Renderer ASM Code-Mod Hook
;
; Assemble with:
;   /usr/bin/nasm -f bin hook.asm -o hook.bin
;
; Memory & Bank Map:
;   - Installed in Bank 0x3F free-space cave at ROM 0x3F8F20 (F000:8F20).
;   - 8x16 4bpp half-width ASCII font (96 glyphs, 0x20..0x7F, 64 B each = 6144 B)
;     lives immediately after at ROM 0x3F9200 (F000:9200).
;   - Hook trampoline at ROM 0x34AE12 (4000:AE12, 9 bytes):
;       Original:  E8 92 00   call 0xAEA7   ; upload 16x16 glyph (4 tiles)
;                  E8 BD 01   call 0xAFD5   ; build 4 tilemap words
;                  E8 FD 00   call 0xAF18   ; blit 2x2 tilemap rect
;       Patched:   9A 20 8F 00 F0  call 0xF000:0x8F20
;                  90 90 90 90     nop x 4
;
; Character Encoding ([0x06CD], 16-bit LE word):
;   - 0x0000..0x01FF : Original 16x16 full-width Japanese/symbol glyphs (Bank 0x32/0x33).
;                      Horizontal mode blits 2x2 tiles and advances [0x06D3] by +2 (16px).
;   - 0x0220..0x027F : Half-width 8x16 ASCII (' '..0x7F) from Bank 0x3F (F000:9100).
;                      Horizontal mode blits 1x2 tiles and advances [0x06D3] by +1 (8px).
;                      Achieves 24 chars/line (2x density) in the 3-line dialogue box
;                      within the exact same 144-tile VRAM budget (tiles 8..151), with
;                      full per-character {col N} palette support and 100% compatibility
;                      with untranslated Japanese text & vertical mode ([0x06C6] != 0).
; ============================================================================

bits 16
cpu 186
org 0x8F20

HWF_FONT_OFF  equ 0x9200     ; F000:9200 -> ROM 0x3F9200 (even-aligned for WSC GDMA)
HWF_CODE_MIN  equ 0x0220     ; ' ' (0x20 | 0x0200)
HWF_CODE_MAX  equ 0x027F     ; 0x7F | 0x0200

; ============================================================================
; Entry: F000:8F20 — called from 4000:AE12 with DS = 0x0000 (WRAM)
; ============================================================================
hwf_render_glyph:
    push ax
    push bx
    push cx
    push dx
    push si

    cmp byte [0x06C6], 0     ; 0 = horizontal mode, non-zero = vertical mode
    jnz .vertical_mode

; ----------------------------------------------------------------------------
; Horizontal Mode ([0x06C6] == 0):
;   [0x06D3] is the 8px tile column (0..23 in standard 12-full-col dialogue box).
;   VRAM tile_idx = 8 + ([0x06D4] * [0x06C7] * 4) + ([0x06D3] * 2)
;   (Row 0: tiles 8..55, Row 1: 56..103, Row 2: 104..151 — exact 144-tile budget!)
; ----------------------------------------------------------------------------
    mov al, [0x06D4]         ; current row (0..2)
    xor ah, ah
    mov bl, [0x06C7]         ; max full-width cols (12 -> 48 tiles/row)
    xor bh, bh
    mul bx                   ; ax = row * max_full_cols
    shl ax, 2                ; ax = row * max_full_cols * 4
    mov bl, [0x06D3]         ; current 8px tile col (0..23)
    xor bh, bh
    shl bx, 1                ; bx = col * 2
    add ax, bx
    add ax, 8                ; base VRAM tile = 8
    mov [0x046D], ax         ; dest VRAM tile index
    push ax                  ; save tile_idx for tilemap word builder

    ; Dispatch: half-width ASCII (0x0220..0x027F) vs full-width original (< 0x0220)
    mov ax, [0x06CD]
    cmp ax, HWF_CODE_MIN
    jb .horiz_fullwidth
    cmp ax, HWF_CODE_MAX
    ja .horiz_fullwidth

; --- Horizontal Half-Width (8x16 = 1x2 tiles, 64 B in 4bpp) -----------------
.horiz_halfwidth:
    mov byte [0x046F], 0x3F  ; Bank 0x3F (>= 0x34 -> 4000:09C4 skips bank switch)
    mov word [0x0470], 0xF000
    sub ax, HWF_CODE_MIN     ; glyph index 0..95
    shl ax, 6                ; * 64 bytes (2 tiles * 32 B/tile)
    add ax, HWF_FONT_OFF     ; offset in F000 segment
    mov [0x0472], ax

    mov byte [0x0469], 0     ; VRAM tile upload
    mov byte [0x046A], 0
    mov word [0x046B], 2     ; 2 tiles (top 8x8, bottom 8x8)
    xor al, al
    call 0x4000:0x09C4

    pop ax                   ; restore tile_idx
    mov cx, 2                ; build 2 tilemap words
    call build_tilemap_words

    ; Blit 1x2 tilemap rect at (x = [0x06D3] + [0x06C9], y = [0x06D4]*2 + [0x06CA])
    mov al, [0x06D3]
    add al, [0x06C9]
    mov [0x046D], al
    mov al, [0x06D4]
    shl al, 1
    add al, [0x06CA]
    mov [0x046E], al
    mov byte [0x046B], 1     ; width = 1 tile (8px)
    mov byte [0x046C], 2     ; height = 2 tiles (16px)
    call blit_tilemap_rect
    ; Caller at 4000:AE7B increments [0x06D3] by +1 (total +1 = 8px).
    jmp .done

; --- Horizontal Full-Width (16x16 = 2x2 tiles, original Bank 0x32 font) -----
.horiz_fullwidth:
    mov byte [0x046F], 0x32  ; original horizontal font bank
    mov word [0x0470], 0x3000
    mov cl, 7                ; 128 B/glyph in WSC 4bpp ([0x0401] == 2)
    cmp byte [0x0401], 2
    je .hfw_shift
    mov cl, 6                ; 64 B/glyph in mono 2bpp
.hfw_shift:
    shl ax, cl
    mov [0x0472], ax

    mov byte [0x0469], 0
    mov byte [0x046A], 0
    mov word [0x046B], 4     ; 4 tiles (2x2)
    xor al, al
    call 0x4000:0x09C4

    pop ax                   ; restore tile_idx
    mov cx, 4                ; build 4 tilemap words
    call build_tilemap_words

    ; Blit 2x2 tilemap rect at (x = [0x06D3] + [0x06C9], y = [0x06D4]*2 + [0x06CA])
    mov al, [0x06D3]
    add al, [0x06C9]
    mov [0x046D], al
    mov al, [0x06D4]
    shl al, 1
    add al, [0x06CA]
    mov [0x046E], al
    mov byte [0x046B], 2     ; width = 2 tiles (16px)
    mov byte [0x046C], 2     ; height = 2 tiles (16px)
    call blit_tilemap_rect

    ; Extra +1 so total advance with 4000:AE7B is +2 (16px).
    inc byte [0x06D3]
    jmp .done

; ----------------------------------------------------------------------------
; Vertical Mode ([0x06C6] != 0): 100% original behavior (Bank 0x33, 2x2 tiles)
; ----------------------------------------------------------------------------
.vertical_mode:
    mov byte [0x046F], 0x33
    mov word [0x0470], 0x3000
    mov ax, [0x06CD]
    mov cl, 7
    cmp byte [0x0401], 2
    je .v_shift
    mov cl, 6
.v_shift:
    shl ax, cl
    mov [0x0472], ax

    mov byte [0x0469], 0
    mov byte [0x046A], 0
    mov al, [0x06D4]
    xor ah, ah
    mov bl, [0x06C7]
    xor bh, bh
    mul bx
    add al, [0x06D3]
    adc ah, 0
    shl ax, 2
    add ax, 8
    mov [0x046D], ax
    push ax

    mov word [0x046B], 4
    xor al, al
    call 0x4000:0x09C4

    pop ax
    mov cx, 4
    call build_tilemap_words

    ; Vertical tilemap coordinates (identical to original 4000:AF79)
    mov al, [0x06D4]
    shl al, 1
    mov bl, al
    mov al, [0x06C9]
    dec al
    sub al, bl
    mov [0x046D], al
    mov al, [0x06D3]
    shl al, 1
    add al, [0x06CA]
    mov [0x046E], al
    mov byte [0x046B], 2
    mov byte [0x046C], 2
    call blit_tilemap_rect

.done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    retf

; ============================================================================
; Helper: build_tilemap_words
;   In:  AX = base VRAM tile index, CX = word count (2 or 4)
;   Out: Writes CX consecutive WSC tilemap attribute words to [0x06C3]
;        incorporating tile bank bit (bit 13) and palette [0x06CF] (bits 9..12).
; ============================================================================
build_tilemap_words:
    mov bx, ax
    and bx, 0x01FF           ; low 9 bits = tile index
    and ax, 0x0200           ; bit 9 -> bit 13 (tile bank 1)
    shl ax, 4
    or bx, ax
    mov ax, [0x06CF]         ; active {col N} palette (0..3)
    shl ax, 9
    or ax, bx                ; complete WSC tilemap entry

    mov si, [0x06C3]         ; temp tilemap buffer pointer (0xCC00)
.loop:
    mov [si], ax
    inc ax
    add si, 2
    loop .loop
    ret

; ============================================================================
; Helper: blit_tilemap_rect
;   Expects [0x046D] = x, [0x046E] = y, [0x046B] = w, [0x046C] = h.
;   Temporarily binds screen map base to 0xC000, blits from [0x06C3], then
;   restores screen map base (0x1000 or 0x1800) — identical to 4000:AF18.
; ============================================================================
blit_tilemap_rect:
    mov byte [0x046F], 0xFF  ; RAM source
    mov word [0x0470], 0x0000
    mov ax, [0x06C3]
    mov [0x0472], ax

    mov al, [0x06C5]
    inc al
    mov [0x0469], al
    mov ax, 0xC000
    call 0x4000:0x092A

    mov byte [0x046A], 1     ; 2D tilemap rect mode
    xor al, al
    call 0x4000:0x09C4

    mov al, [0x06C5]
    inc al
    mov [0x0469], al
    mov ax, 0x1000
    cmp byte [0x06C5], 0
    je .restore_map
    mov ax, 0x1800
.restore_map:
    call 0x4000:0x092A
    ret
