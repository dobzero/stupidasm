#pragma once

#include "asm_target_section_state.h"
#include "asm_target_table.h"

typedef struct ASM_ {
    asm_target_section_state_t _sec__state;
    ASM_target_table_t __target_pc_table;

    uint64_t line_index;
} ASM_t;
ASM_t * ASM_init_for_mips32();

void ASM_compile(ASM_t *asm_, char * lines);

void ASM_free(ASM_t * asm_);
