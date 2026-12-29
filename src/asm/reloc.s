; reloc.s

	.assume adl=1

	.section    .text._asm_relocate_program
	.global     _asm_relocate_program
	.type       _asm_relocate_program, @function

; This routine was written by clevor. Thanks clevor! I just wrote some extra comments for my own sake lol.

; void relocate_program(void **reloc_table, void *prog_start);
; Given a copy of an AppVar program in RAM, relocate address offsets.
; Appvar format: list of usize indices into the prog_start byte array terminated by -1, followed by the program start.
; The value at each reloc entry is its address minus prog_start.
; Equivalent Zig function:
; extern fn relocateProgran(reloc_table: [*:std.math.maxInt(usize)]const usize, prog_start: [*]u8) void {
;     for (std.mem.span(reloc_table)) |index| {
;         const ptr: *u24 = @ptrCast(&prog_start[reloc_table[index]]);
;         ptr.* += @intFromPtr(reloc_table);
;     }
; }
_asm_relocate_program:
	pop hl ; Return address
	pop iy ; void **reloc_table
	pop bc ; void *prog_start
	push hl
	push hl
	push hl
.loop:
	ld hl, (iy) ; HL now contains a pointer from the table
	add hl, bc ; Make it point to a pointer in the program
	ret c ; If carry then hl definitely overflowed (HL = -1), so return

	; Makes the pointer
	; Basically just `ADD (HL), BC`
	ld de, (hl)
	ex de, hl
	add hl, bc
	ex de, hl
	ld (hl), de

	lea iy, iy + 3
	jr .loop
