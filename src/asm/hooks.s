; hooks.s

; half of this file is straight from CEaShell, so for now this code will be disabled until later, and I write my own thing

	.assume adl=1

	.include "src/asm/include/equates.inc"

	.section .text

	.global _asm_hook_install_getCSC
	.type   _asm_hook_install_getCSC, @function
	.global _asm_hook_remove_getCSC
	.type   _asm_hook_remove_getCSC, @function

_asm_hook_install_getCSC:
	ld hl, _asm_getCSChook
	ld iy, ti.flags
	call ti.SetGetCSCHook
	ret

_asm_hook_remove_getCSC:
	ld iy, ti.flags
	call ti.ClrGetKeyHook
	ret

_asm_getCSChook:
	db $83
	cp a, $1B
	ret nz
	ld (getCSCvalA), a
	ld (getCSCvalBC), bc

	; From CEaShell, this checks if [on] key is pressed
	ld hl, $F0202C
	ld (hl), l
	ld l, h
	bit 0, (hl)
	ret z

	ld a, b
	cp a, ti.skPrgm
	ret nz

    ld hl, appName
    push hl
    ld iy, ti.flags
    ;call _asm_utils_cleanupForceCmd
    call ti.RunIndicOff
    xor a, a
    ld (ti.menuCurrent), a ; make sure we aren't on a menu
    pop hl
    ld de, ti.progCurrent + 1
    push de
    ld bc, 9
    push bc
    ldir
    ld a, ti.AppObj
    ld (ti.progCurrent), a
    pop bc
    dec bc
    pop hl
    ld de, ti.progToEdit ; copy it here just to be safe
    ldir
    ld a, ti.kExtApps
    call ti.NewContext0
    ld a, ti.kClear
    jp ti.JForceCmd

	.section .rodata

appName:
	db "NutShell", 0
