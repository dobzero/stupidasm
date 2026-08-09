#include "asm_target_section_state.h"

#include <stdlib.h>

void asm_tss_init(asm_target_section_state_t * state) {
    state->sym_table_li=nullptr;
}
void asm_tss_de_init(const asm_target_section_state_t * state) {
    for (symbols_t *s=state->sym_table_li; s; ) {
        list_erase(s);
        void *last=s;
        s=list_next(s);
        free(last);
    }

}