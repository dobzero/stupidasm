#include "asm_target_table.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "assembler.h"


void list_swap(void *i_1, void *i_2) {
    const list_item_t t=*(list_item_t*)i_1;
    memcpy(i_1, i_2, sizeof(list_item_t));
    memcpy(i_2, &t, sizeof(list_item_t));
}

static void M_reorder(ASM_Mnemonic_t *list) {
    for (ASM_Mnemonic_t *m=list; m&&list_next(m); m=list_next(m)) {
        ASM_Mnemonic_t *n=list_next(m);
        if (n->hits>m->hits)
            list_swap(n, m);
    }

}

ASM_Mnemonic_t * M_mnemonic_match(ASM_Mnemonic_t *list, const char *mnemonic, bool reorder) {
    for (ASM_Mnemonic_t *m=list; m; m=list_next(m)) {
        if (strcmp(m->name, mnemonic) != 0)
            continue;
        m->hits++;
        if(reorder)
            M_reorder(list);
    }
    return NULL;
}

void parser_mnemonic(ASM_target_table_t *table, const char * in_line, ASM_Mnemonic_t *o_m_type) {
    bzero(o_m_type, sizeof(ASM_Mnemonic_t));
    if (!table->mn__CPU_arch_list)
        return;
    table->_parser_count++;

    const ASM_Mnemonic_t *__arch_t_result=M_mnemonic_match(table->mn__CPU_arch_list, in_line, table->_parser_count%256==0);
    if (!__arch_t_result)
        return;
    *o_m_type=*__arch_t_result;

    printf("found mnemonic %s\n", o_m_type->name);
}
