
#ifndef ASM_UTILS
#define ASM_UTILS

#include <stdint.h>
#include "window.h"
#include "nsa.h"

void asm_runprgm_runasm(char *name);
void asm_relocate_program(void **reloc_table, void *prog_start);

// DE:HL is returned
// DE is size of jumptable in bytes, ((value>>24)&0xffffff)
// HL is the address itself, (value&0xffffff)
uint48_t asm_return_jumptable_address(void);
//void asm_enter_ns_asm_prgm(void *entrypoint);
void asm_enter_ns_asm_prgm(void *entrypoint, struct window_t *window, uint24_t flags);

#endif
