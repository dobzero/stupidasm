#pragma once
#include "list_type.h"
#include <stdint.h>
#include <stddef.h>

typedef enum sections_ {
    SECTION_TEXT,
    SECTION_DATA,
    // some archs doesn't have all sections available
    SECTION_RO_DATA,
    SECTION_BSS,
} sections_e;

typedef struct symbols_ {
    list_item_t list;
    const char name[128];
    size_t size;
    size_t v_length;

    uint8_t value[];
} symbols_t;

typedef struct asm_target_section_state {
    sections_e s_section;

    symbols_t *sym_table_li;

}asm_target_section_state_t;

void asm_tss_init(asm_target_section_state_t * state);
void asm_tss_de_init(const asm_target_section_state_t * state);
