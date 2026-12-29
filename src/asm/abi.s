
	.assume adl=1

	.section    .text._asm_return_jumptable_address
	.global     _asm_return_jumptable_address
	.type       _asm_return_jumptable_address, @function
	.section    .text._asm_enter_ns_asm_prgm
	.global     _asm_enter_ns_asm_prgm
	.type       _asm_enter_ns_asm_prgm, @function

_asm_return_jumptable_address:
	jp .end_of_jumptable ; Not a shell call
.start_of_jumptable:
	jp _nsa_SetTextXY
	jp _nsa_PutS
.end_of_jumptable:
	ld hl, .start_of_jumptable
	ld de, .end_of_jumptable - .start_of_jumptable ; Size of jumptable
	ret

; void asm_enter_ns_asm_prgm(void *entrypoint, struct window_t *window, uint24_t flags);
_asm_enter_ns_asm_prgm:
; what the f*ck
; i definitely can optimize this
; but i dont feel like it
	pop bc
	pop hl ; entrypoint
	pop iy ; window
	pop de ; flags
	push de
	push iy
	push hl
	push bc

	push ix ; Because toolchain
	push iy
	push de
	ld bc, .return_address
	push bc
	jp (hl)
.return_address:
	pop de
	pop iy
	pop ix
	ret

	.extern _nsa_SetTextXY
	.extern _nsa_PutS
