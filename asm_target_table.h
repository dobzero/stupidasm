#pragma once

//#include <nlist.h>
#include <stddef.h>
#include <stdint.h>

#include "list_type.h"
typedef struct ASM_Mnemonic_ {
    list_item_t list;
    const char * name;

    size_t hits;
} ASM_Mnemonic_t;

typedef struct ASM_target_table_ {
    ASM_Mnemonic_t * mn__CPU_arch_list;

    uint64_t _parser_count;
} ASM_target_table_t;


ASM_Mnemonic_t * M_mnemonic_match(ASM_Mnemonic_t *list, const char * mnemonic, bool reorder);

void parser_mnemonic(ASM_target_table_t *table, const char * in_line, ASM_Mnemonic_t *o_m_type);