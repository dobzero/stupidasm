#include "assembler.h"


#include <sys/prctl.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <stdio.h>
typedef struct scoped_thread_ {
    char origin_thread_name[16];
    char actual_thread_name[16];
} scoped_thread_t;


typedef int (*pthread_setname_np_t)(pthread_t, const char *);
typedef int (*pthread_getname_np_t)(pthread_t, char *, size_t len);

static pthread_setname_np_t set_name_lib;
static pthread_getname_np_t get_name_lib;

static void set_scoped_th_swap_name(scoped_thread_t * c_t, const char * str) {
    strcpy(c_t->actual_thread_name, str);
    if (!set_name_lib) {
        set_name_lib = (pthread_setname_np_t)dlsym(NULL, "pthread_setname_np");
        get_name_lib= (pthread_getname_np_t)dlsym(NULL, "pthread_getname_np");
        if (!set_name_lib)
            goto PRCTL;
        get_name_lib(pthread_self(), c_t->origin_thread_name, 16);
        set_name_lib(pthread_self(), str);
    } else {
PRCTL:
        prctl(PR_GET_NAME, c_t->origin_thread_name);
        prctl(PR_SET_NAME, c_t->actual_thread_name);
    }
}

static void set_scoped_thread(scoped_thread_t * c_t, const char * str) {
    set_scoped_th_swap_name(c_t, str);
}
static void rm_scoped_thread(scoped_thread_t * c_t) {
    set_scoped_th_swap_name(c_t, c_t->origin_thread_name);
}

void ASM_compile(char *lines) {
    scoped_thread_t c_t_;
    set_scoped_thread(&c_t_,"SASM compiler");

    char *bak;
    for (char * tok=strtok_r(lines, "\n", &bak);
        (tok=strtok_r(NULL, "\n", &bak));) {

        printf("%s\n", tok);
    }

    rm_scoped_thread(&c_t_);
}

void ASM_free(ASM_t *asm_) {
    free(asm_);
}

ASM_t * ASM_init_for_mips32() {
    ASM_t*a=malloc(sizeof(ASM_t));
    a->_sec__state.s_section=SECTION_TEXT;
    return a;
}
