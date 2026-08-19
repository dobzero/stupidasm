#include <search.h>
#include <stdio.h>

#include "assembler.h"

// key should exist during all app runtime
void SASM_setenv(const char *key, const char *value) {
    hsearch((ENTRY){
        .key=(char*)key,
        .data = (void*)value}, ENTER);
}
const char * SASM_getenv(const char *key) {
    const ENTRY e={.key = (char*)key};
    const ENTRY *r=hsearch(e, FIND);
    if (r)
        return r->data;
    return nullptr;
}

void SASM_compile_files(ASM_t *asm_, const char ** files) {
    for (const char **filename=files; *filename; filename++) {
        FILE *fp = fopen(*filename,"r");
        if (!fp)
            break;
        char line[1024];
        while (fgets(line,1024,fp)) {
            ASM_compile(asm_, line);
        }
        fclose(fp);
    }
}

int main(const int argc, char **argv) {
    hcreate(100);
    if (!argc)
        return -1;
    SASM_setenv("SASM_P_NAME", argv[0]);

    ASM_t * MIPS_=ASM_init_for_mips32();
    SASM_compile_files(MIPS_, (const char **)argv+1);

    ASM_free(MIPS_);

    printf("program name: %s\n", SASM_getenv("SASM_P_NAME"));

    hdestroy();

}