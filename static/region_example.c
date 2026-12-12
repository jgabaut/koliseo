// jgabaut @ github.com/jgabaut
// SPDX-License-Identifier: GPL-3.0-only
#include "kls_region.h"

int main(void) {
    printf("KLS API: v%s\n", string_koliseo_version());
    kls_dbg_features();

    Koliseo* kls = kls_new(KLS_DEFAULT_SIZE);

    printf("kls->extension_handlers.on_push_handler == {%p}\n", kls->hooks.on_push_handler);
    printf("KLS_DEFAULT_EXTENSION_HANDLERS.on_push_handler == {%p}\n", KLS_DEFAULT_HOOKS.on_push_handler);
    int* foo = KLS_PUSH(kls, int);

    *foo = 42;

    int* bar = KLS_PUSH(kls, int);
    printf("foo: {%i}\n", *foo);

    KLS_Autoregion_Extension_Data* data_pt = (KLS_Autoregion_Extension_Data*) kls->extension_data;

    printf("Region list length: {%i}\n", kls_rl_length(data_pt->regs));
    kls_rl_showList(data_pt->regs);

    bar = KLS_REPUSH(kls, bar, int, 1, 4);

    printf("After repush:\n");
    printf("Region list length: {%i}\n", kls_rl_length(data_pt->regs));
    kls_rl_showList(data_pt->regs);

    bar[0] = 1;
    bar[1] = 3;
    bar[2] = 3;
    bar[3] = 7;

#ifdef KOLISEO_HAS_EXPER
    KLS_Region_List l = data_pt->regs;
    KLS_Region* r = kls_rl_head(l);

    int* bar_alias = NULL;
    if (!KLS_CONJURE(r, bar_alias)) {
        fprintf(stderr, "failed kls_conjure\n");
    } else {
        printf("conjured bar_alias: ");
        for (int i = 0; i < 4; i++) {
            printf("%i", bar_alias[i]);
        }
        printf("\n");
    }
#endif // KOLISEO_HAS_EXPER

    kls_free(kls);
    return 0;
}
