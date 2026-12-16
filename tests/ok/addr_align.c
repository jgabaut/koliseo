// jgabaut @ github.com/jgabaut
// SPDX-License-Identifier: GPL-3.0-only

typedef struct Example {
    _Alignas(32) int val;
} Example;

#include "../../src/koliseo.h"

static _Alignas(16) char my_buf[1024];

int main(void)
{
    //Init the arena
    Koliseo* kls = kls_new_alloc(1024, kls_alloc_strat_buf(my_buf));
    if (!kls) return 1;

    KLS_Push_Error error = 0;
    //Use the arena (see demo for Koliseo_Temp usage)
    Example* e = KLS_PUSH_WITH_ERR(kls,Example, &error);
    if (!e) {
#if !defined(KLS_USE_ADDR_ALIGN)
        assert(error == KLS_PUSH_OVERALIGNED);
#endif
        kls_free(kls);
        return 1;
    }
    e->val = 42;

    //Free the arena
    kls_free(kls);
    printf("Done test {\"%s\"}.\n",__FILE__);
    return 0;
}
