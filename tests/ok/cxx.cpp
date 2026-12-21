// jgabaut @ github.com/jgabaut
// SPDX-License-Identifier: GPL-3.0-only
#include "../../src/koliseo.h"

int main(void)
{
#ifdef __cplusplus
    printf("Using koliseo v%s from C++!\n", string_koliseo_version());
#else
    printf("Using koliseo v%s without C++?\n", string_koliseo_version());
#endif
    return 0;
}
