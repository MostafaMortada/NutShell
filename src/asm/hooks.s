; hooks.s

	.assume adl=1

	.include "src/asm/include/equates.inc"

	.section .text

	.global _asm_hooks_installGetCSCHook
	.type   _asm_hooks_installGetCSCHook, @function
	.global _asm_hooks_removeGetCSCHook
	.type   _asm_hooks_removeGetCSCHook, @function

_asm_hooks_installGetCSCHook:
	ld hl, getCSC_hook
	ld iy, ti.flags
	call ti.SetGetCSCHook
	ret

_asm_hooks_removeGetCSCHook:
	ld iy, ti.flags
	call ti.ClrGetKeyHook
	ret

getCSC_hook:
	db $83
	cp a, $1B
	ret nz ; Return with NZ if A == $1A
	ld a, b
	cp a, ti.skPrgm
	ret nz
	ld hl, $F0202C
	ld (hl), l
	ld l, h
	bit 0, (hl)
	jr nz, .onpressed
	inc b
	ret
.onpressed:

hooks_openShellHook:
    ld hl, app_name

hooks_launchAppHook:
    push hl
    ld iy, ti.flags
    call _asm_utils_cleanupForceCmd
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

_asm_utils_cleanupForceCmd:
    di
    ld a, $FF
;    ld (exitLaunchHook), a
    ld a, (ti.menuCurrent)
    cp a, ti.kWindow
    jr nz, cleanupForceCmd.notInWindow
    ld a, ti.kClear
    call ti.PullDownChk ; exit from alpha + function menus

cleanupForceCmd.notInWindow:
    ld a, ti.kQuit
    call ti.PullDownChk ; exit from randInt( and related menus
    ld a, ti.cxCmd
    call ti.NewContext0
    jp ti.CursorOff

	.section .data

	.section .rodata

app_name:
	db "NutShell", 0
