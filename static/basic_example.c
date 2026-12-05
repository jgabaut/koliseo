// jgabaut @ github.com/jgabaut
// SPDX-License-Identifier: GPL-3.0-only

typedef struct Example {
    int val;
} Example;

#include "../src/koliseo.h"

static char my_buf[KLS_DEFAULT_SIZE]; // Used for a non-owning, non-growable Koliseo.

int main(void)
{
    //Init the arena using KLS_DEFAULT_ALLOC_STRAT, making this Koliseo owning,
    //and provide an optional file path for internal kls logging.
    //If KLS_DEBUG_CORE is not defined for the library, a warning will be displayed and no logging is done.
    Koliseo *kls = kls_new_traced(KLS_DEFAULT_SIZE, "./static/debug_log.txt");
    if (!kls) {
        fprintf(stderr, "Failed Koliseo allocation\n");
        return 1;
    }

    //Use the arena (see demo for Koliseo_Temp usage)
    Example *e = KLS_PUSH(kls, Example);
    if (!e) {
        fprintf(stderr, "Failed Example allocation\n");
#if KLS_USE_DEFAULT_ERRBUF
        fprintf(stderr, "Error was: %s\n",
            kls_last_error_to_string());
#endif // KLS_USE_DEFAULT_ERRBUF
        kls_free(kls);
        return 1;
    }
    e->val = 42;
    
    //Optional error buffer
    KLS_Push_Error err = 0;
    Example* e_diag = KLS_PUSH_WITH_ERR(kls, Example, &err);
    if (!e_diag) {
        fprintf(stderr, "Failed Example allocation: %s\n",
            kls_push_error_to_string(err));
        kls_free(kls);
        return 1;
    }
    e_diag->val = 1337;

    //Show contents to stdout
    print_dbg_kls(kls);

    //Free the arena
    if (!kls_free(kls)) return 1;

    //Init the non-owning arena.
    Koliseo *non_owning_kls = kls_new_alloc(KLS_DEFAULT_SIZE, (KLS_Alloc_Strat) {
        .mode = KLS_ALLOC_MODE_MEM,
        .mem = my_buf,
    });
    if (!non_owning_kls) {
        fprintf(stderr, "Failed Koliseo allocation\n");
        return 1;
    }

    int* foo = KLS_PUSH(non_owning_kls, int);

    //Free the arena (underlying memory is not owned and not freed)
    if (!kls_free(non_owning_kls)) return 1;

    return 0;
}
