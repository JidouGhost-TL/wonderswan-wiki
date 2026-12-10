; =============================================================================
; Tokyo Majin Gakuen: Fuju Houroku (WonderSwan Mono Vertical, 8 MiB)
; Half-Width (8x16 1-byte ASCII) Font-Renderer ASM Code-Mod Hook
; =============================================================================
;
; Architecture: NEC V30MZ (16-bit x86 / 80186 instruction set)
; Target Cave : Bank 0x7F (CS=0xF000, always mapped), ROM 0x7FAC37 (21,401 B free)
;
; Two 5-byte far-call hooks in Bank 0x74 (CS=0x4000, ROM 0x740000):
;   1. 0x740D65 (4000:0D65): `call 0x4000:0x1E18` -> `call 0xF000:hwf_decode`
;   2. 0x740D8E (4000:0D8E): `call 0x4000:0x1E63` -> `call 0xF000:hwf_blit`
;
; Encoding (100% backwards-compatible with all Shift-JIS & script opcodes):
;   0xFE        : Enter Half-Width ASCII mode (sets bit 14 = 0x4000 in [bp+0x0])
;   0x20..0x7E  : 1-byte ASCII chars, packed 2-per-16x16-slot (8 -> 16 chars/line!)
;   0x0A ('\n') : Newline while staying in Half-Width mode (dispatches vanilla 'r')
;   0xFF        : Exit Half-Width ASCII mode (resumes vanilla SJIS / script opcodes)
;
; Vertical 4-Tile Layout (zero tilemap / wrap / stride changes required!):
;   Each 16x16 dialogue slot is 4 vertical-rotated 8x8 tiles (32 B 1bpp -> 64 B 2bpp):
;     Tiles 0 & 1 (bytes  0..15) = LEFT  8x16 character (bottom 8x8, then top 8x8)
;     Tiles 2 & 3 (bytes 16..31) = RIGHT 8x16 character (bottom 8x8, then top 8x8)
;   Because left and right halves are already separate 16-byte runs, packing two
;   8x16 ASCII glyphs into one 4-tile slot requires ZERO bit-merging and ZERO
;   tilemap changes — doubling line width from 8 fullwidth to 16 half-width chars!
; =============================================================================

bits 16
cpu 186
org 0xAC37

HW_MODE_BIT     equ 0x4000      ; Unused bit 14 of dialogue flags word [bp+0x0]
HW_MODE_MASK    equ 0xBFFF      ; ~HW_MODE_BIT
VANILLA_SJIS    equ 0x1E18      ; 4000:1E18 - SJIS validator (returns DX!=0 if valid)
VANILLA_BLIT    equ 0x1E63      ; 4000:1E63 - 1bpp->2bpp 4-tile VRAM blitter

; -----------------------------------------------------------------------------
; Entry 1: hwf_decode (replaces `call 0x4000:0x1E18` at 4000:0D65)
; Input : AH = byte0, AL = byte1, [bp+0x4] points to byte2
; Output: DX != 0 -> draw glyph AX; DX == 0 -> rewind 1 byte & dispatch AH opcode
; -----------------------------------------------------------------------------
hwf_decode:
    test word [bp+0x0], HW_MODE_BIT
    jnz .in_hw_mode

    cmp ah, 0xFE                ; 0xFE = Enter Half-Width ASCII mode
    je .enter_hw_mode

    ; Normal vanilla path (Japanese Shift-JIS or 1-byte script opcodes)
    jmp 0x4000:VANILLA_SJIS

.enter_hw_mode:
    or word [bp+0x0], HW_MODE_BIT
    mov ah, al                  ; shift byte1 -> AH
    call read_script_byte       ; read byte2  -> AL
    ; fall through to .in_hw_mode

.in_hw_mode:
    cmp ah, 0xFF                ; 0xFF = Exit Half-Width ASCII mode
    je .exit_hw_mode

    cmp ah, 0x0A                ; '\n' = Newline while staying in HW mode
    je .hw_newline

    cmp ah, 0x20                ; Safety guard: unexpected control byte
    jb .unexpected_ctrl
    cmp ah, 0x7F                ; Safety guard: non-ASCII byte
    jae .unexpected_ctrl

    ; First char c1 (AH) is printable ASCII (0x20..0x7E). Check second char c2 (AL):
    cmp al, 0xFF                ; Odd-length HW string ending with 0xFF
    je .odd_exit

    cmp al, 0x0A                ; Odd-length HW line ending with '\n'
    je .odd_rewind

    cmp al, 0x20                ; Safety guard for c2
    jb .odd_rewind
    cmp al, 0x7F
    jae .odd_rewind

    ; Both c1 (AH) and c2 (AL) are printable ASCII -> return pair in AX, DX = 1
    mov dx, 1
    retf

.odd_exit:
    and word [bp+0x0], HW_MODE_MASK
    mov al, 0x20                ; pad right half with ASCII space
    mov dx, 1
    retf

.odd_rewind:
    dec word [bp+0x4]           ; put c2 back for next iteration
    mov al, 0x20                ; pad right half with ASCII space
    mov dx, 1
    retf

.hw_newline:
    mov ah, 'r'                 ; dispatch vanilla 'r' (newline) opcode
    xor dx, dx                  ; DX = 0 -> 4000:0D6E rewinds 1 byte & runs 'r'
    retf

.exit_hw_mode:
    and word [bp+0x0], HW_MODE_MASK
    mov ah, al                  ; shift next script byte -> AH
    call read_script_byte       ; read following byte    -> AL
    jmp 0x4000:VANILLA_SJIS

.unexpected_ctrl:
    and word [bp+0x0], HW_MODE_MASK
    jmp 0x4000:VANILLA_SJIS

; -----------------------------------------------------------------------------
; Helper: read_script_byte
; Reads 1 byte from [bp+0x3]:[bp+0x6]:[bp+0x4] into AL, increments [bp+0x4].
; Preserves AH and all other registers.
; -----------------------------------------------------------------------------
read_script_byte:
    push ds
    push si
    push bx
    mov bh, ah                  ; save caller's AH
    in al, 0xC3
    mov bl, al                  ; save current ROM1 bank
    mov al, [bp+0x3]
    out 0xC3, al                ; switch ROM1 bank to script bank
    mov ds, [bp+0x6]
    mov si, [bp+0x4]
    cld
    lodsb                       ; AL = next script byte, SI++
    mov [bp+0x4], si
    xchg al, bl                 ; AL = saved bank, BL = read byte
    out 0xC3, al                ; restore ROM1 bank
    mov ah, bh                  ; restore caller's AH
    mov al, bl                  ; AL = read byte
    pop bx
    pop si
    pop ds
    ret

; -----------------------------------------------------------------------------
; Entry 2: hwf_blit (replaces `call 0x4000:0x1E63` at 4000:0D8E)
; Input : AX = glyph index (bit 15 = 1 means inverted via `neg ax`), DI = VRAM dst
; Output: Blits 64 B (4 tiles, 2bpp) to 0000:DI; preserves all registers.
; -----------------------------------------------------------------------------
hwf_blit:
    push bx
    mov bx, ax
    test bh, 0x80
    jz .chk_pos
    neg bx
.chk_pos:
    cmp bh, 0x20                ; Vanilla kanji indices are 0x0000..0x1FFF;
    pop bx                      ; ASCII pairs are 0x2020..0x7E7E (100% disjoint!)
    jae .do_hwf
    jmp 0x4000:VANILLA_BLIT

.do_hwf:
    push ds
    push es
    push di
    push si
    push ax
    push bx
    push cx

    cld
    xor bl, bl                  ; BL = XOR mask (0x00 normal, 0xFF inverted)
    test ah, 0x80
    jz .not_inv
    neg ax                      ; AX = (c1 << 8) | c2
    mov bl, 0xFF
.not_inv:
    push cs
    pop ds                      ; DS = 0xF000 (font8x16 lives right here!)
    xor cx, cx
    mov es, cx                  ; ES = 0x0000 (WonderSwan VRAM)

    ; Blit LEFT 8x16 char (c1 = AH) -> 16 B -> 32 B VRAM (Tiles 0 & 1)
    push ax
    mov al, ah
    sub al, 0x20
    xor ah, ah
    shl ax, 4                   ; * 16 bytes per glyph
    mov si, font8x16
    add si, ax
    mov cx, 16
.loop_left:
    lodsb
    xor al, bl
    stosb
    stosb
    loop .loop_left

    ; Blit RIGHT 8x16 char (c2 = AL) -> 16 B -> 32 B VRAM (Tiles 2 & 3)
    pop ax
    sub al, 0x20
    xor ah, ah
    shl ax, 4
    mov si, font8x16
    add si, ax
    mov cx, 16
.loop_right:
    lodsb
    xor al, bl
    stosb
    stosb
    loop .loop_right

    pop cx
    pop bx
    pop ax
    pop si
    pop di
    pop es
    pop ds
    retf

; -----------------------------------------------------------------------------
; 8x16 1bpp Vertical-Rotated ASCII Font (0x20..0x7F, 96 glyphs x 16 B = 1,536 B)
; Generated from Terminus16 (Lat15-Terminus16.psf.gz):
;   Bytes 0..7 : Bottom 8x8 tile (ux=0..7, bit (uy-8) for uy=8..15)
;   Bytes 8..15: Top    8x8 tile (ux=0..7, bit  uy    for uy=0..7)
; -----------------------------------------------------------------------------
font8x16:
    incbin "font8x16.bin"
