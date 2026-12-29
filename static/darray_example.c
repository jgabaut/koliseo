#include <assert.h>
#include "koliseo.h"
#define DARRAY_T int
#include "darray.h"
#define DARRAY_T char*
#define DARRAY_HAS_SORT
#define DARRAY_NAME darray_str
#include "darray.h"

int longest_string(const char** a, const char** b) {
    int l_a = strlen(*a);
    int l_b = strlen(*b);
    return l_b - l_a;
}

int main(int argc, char** argv)
{
    Koliseo* kls = kls_new_dbg(KLS_DEFAULT_SIZE);
    if (!kls) return 1;
    darray_int* darray = darray_int_init(kls);
    if (!darray) {
        kls_free(kls);
        return 1;
    }

    if (!darray_int_push(darray, 1)) {
        kls_free(kls);
        return 1;
    }
    assert(darray->capacity == 4);

    for (int i = 0; i < 10; i++) {
        if (!darray_int_push(darray, 42)) {
            kls_free(kls);
            return 1;
        }
    }
    assert(darray->capacity == 16);
    assert(darray->count == 11);

    if (!darray_int_reserve(darray, 32)) {
        kls_free(kls);
        return 1;
    }
    assert(darray->capacity == 32);

    for (int i = 0; i < darray->count; i++) {
        printf("{#%i: %i}\n", i, darray->items[i]);
    }

    darray_str* ds = darray_str_init(kls);
    if (!ds) {
        kls_free(kls);
        return 1;
    }
    char* foo = KLS_PUSH_STR(kls, "FOO");
    if (!foo) {
        kls_free(kls);
        return 1;
    }
    memcpy(foo, "FOO", strlen("FOO"));
    if (!darray_str_push(ds, foo)) {
        kls_free(kls);
        return 1;
    }

    char* bar = "bar";
    if (!darray_str_push(ds, bar)) {
        kls_free(kls);
        return 1;
    }

    char* foobar = "foobar";
    if (!darray_str_push(ds, foobar)) {
        kls_free(kls);
        return 1;
    }

    for (int i = 0; i < ds->count; i++) {
        printf("{#%i: %s}\n", i, ds->items[i]);
    }

    printf("Sorting based on length (longest first):\n");

    darray_str_sort(ds, longest_string);

    for (int i = 0; i < ds->count; i++) {
        printf("{#%i: %s}\n", i, ds->items[i]);
    }

    Koliseo_Temp* t_kls = kls_temp_start(kls);

    if (!t_kls) {
        kls_free(kls);
        return 1;
    }
    darray_int* darray_t = darray_int_init_t(t_kls);
    if (!darray_t) {
        kls_free(kls);
        return 1;
    }

    if (!darray_int_push_t(darray_t, 1)) {
        kls_free(kls);
        return 1;
    }
    assert(darray_t->capacity == 4);

    for (int i = 0; i < 10; i++) {
        if (!darray_int_push_t(darray_t, 42)) {
            kls_free(kls);
            return 1;
        }
    }
    assert(darray_t->capacity == 16);
    assert(darray_t->count == 11);

    if (!darray_int_reserve(darray_t, 32)) {
        kls_free(kls);
        return 1;
    }
    assert(darray_t->capacity == 32);

    for (int i = 0; i < darray_t->count; i++) {
        printf("{#%i: %i}\n", i, darray_t->items[i]);
    }

    darray_str* ds_t = darray_str_init_t(t_kls);
    if (!ds_t) {
        kls_free(kls);
        return 1;
    }
    char* foo_t = KLS_PUSH_STR_T(t_kls, "FOO");
    if (!foo_t) {
        kls_free(kls);
        return 1;
    }
    memcpy(foo, "FOO", strlen("FOO"));
    if (!darray_str_push_t(ds_t, foo)) {
        kls_free(kls);
        return 1;
    }

    char* bar_t = "bar";
    if (!darray_str_push_t(ds_t, bar)) {
        kls_free(kls);
        return 1;
    }

    char* foobar_t = "foobar";
    if (!darray_str_push_t(ds_t, foobar)) {
        kls_free(kls);
        return 1;
    }

    for (int i = 0; i < ds_t->count; i++) {
        printf("{#%i: %s}\n", i, ds_t->items[i]);
    }

    printf("Sorting based on length (longest first):\n");

    darray_str_sort(ds_t, longest_string);

    for (int i = 0; i < ds_t->count; i++) {
        printf("{#%i: %s}\n", i, ds_t->items[i]);
    }

    kls_temp_end(t_kls);

    kls_free(kls);
    return 0;
}
