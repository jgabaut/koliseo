// jgabaut @ github.com/jgabaut
// SPDX-License-Identifier: GPL-3.0-only

typedef struct Example {
    int val;
} Example;

#include "../../src/koliseo.h"

int main(void)
{
    //Init the arena
    Koliseo* kls = kls_new(KLS_DEFAULT_SIZE);
    if (!kls) return 1;
    Koliseo_Temp* t_kls = kls_temp_start(kls);
    if (!t_kls) {
        kls_free(kls);
        return 1;
    }
    char* buf = KLS_PUSH_ARR_T(t_kls, char, KLS_DEFAULT_SIZE/2);
    if (!buf) {
        kls_free(kls);
        return 1;
    }
    Koliseo* inner = kls_new_alloc(KLS_DEFAULT_SIZE/2, kls_alloc_strat_buf(buf));
    if (!inner) {
        kls_free(kls);
        return 1;
    }

    //Use the arena (see demo for Koliseo_Temp usage)
    Example* e = KLS_PUSH(inner,Example);
    e->val = 42;

    kls_temp_end(t_kls);
    //Free the arena
    kls_free(kls);
    printf("Done test {\"%s\"}.\n",__FILE__);
    return 0;
}
