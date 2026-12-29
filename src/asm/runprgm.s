; runprgm.s

; thank FUCK the nightly toolchain makes os_RunPrgm actually work now (ToT)
; I don't have to use this bullshit anymore
; At least for now...

; God fucking damn it callbacks don't work yet for apps

; FUCK

; I still won't use this file though

	.assume adl=1

	.include "src/asm/include/equates.inc"

	.section .text

	.global _asm_runprgm_runasm
	.type   _asm_runprgm_runasm, @function

_asm_runprgm_runasm:
	pop hl
	push hl
	push ix
	ld iy, ti.flags
	call ti.Mov9ToOP1
	call ti.ExecutePrgm
	pop ix

	ret
