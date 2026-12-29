#ifdef DARRAY_T //This ensures the library never causes any trouble if this macro was not defined.
// jgabaut @ github.com/jgabaut
// SPDX-License-Identifier: GPL-3.0-only
/*
    Copyright (C) 2025-2026  jgabaut

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, version 3 of the License.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/
/*********************************************************************************\
| darray.h                                                                        |
| This code is based on an idea from https://www.davidpriver.com/ctemplates.html. |
| Include this header multiple times to implement a                               |
| simplistic dynamic array.  Before inclusion define at                           |
| least DARRAY_T to the type the dynamic array can hold.                          |
| See DARRAY_NAME, DARRAY_PREFIX and DARRAY_LINKAGE for                           |
| other customization points.                                                     |
|                                                                                 |
| If you define DARRAY_DECLS_ONLY, only the declarations                          |
| of the type and its function will be declared.                                  |
\*********************************************************************************/

#ifndef DARRAY_HEADER_H
#define DARRAY_HEADER_H
// Inline functions, #defines and includes that will be
// needed for all instantiations can go up here.
#include <stdlib.h> // realloc, size_t, qsort
#include <stdio.h> // fprintf, stderr

#define DARRAY_IMPL(word) DARRAY_COMB1(DARRAY_PREFIX,word)
#define DARRAY_COMB1(pre, word) DARRAY_COMB2(pre, word)
#define DARRAY_COMB2(pre, word) pre##word

#endif // DARRAY_HEADER_H

// NOTE: this section is *not* guarded as it is intended
// to be included multiple times.

#ifndef DARRAY_T
#error "DARRAY_T must be defined"
#endif

// The name of the data type to be generated.
// If not given, will expand to something like
// `darray_int` for an `int`.
#ifndef DARRAY_NAME
#define DARRAY_NAME DARRAY_COMB1(DARRAY_COMB1(darray,_), DARRAY_T)
#endif

// Prefix for generated functions.
#ifndef DARRAY_PREFIX
#define DARRAY_PREFIX DARRAY_COMB1(DARRAY_NAME, _)
#endif

// Customize the linkage of the function.
#ifndef DARRAY_LINKAGE
#define DARRAY_LINKAGE static inline
#endif

#ifndef DARRAY_STARTING_CAPACITY
#define DARRAY_STARTING_CAPACITY 4
#endif // DARRAY_STARTING_CAPACITY

typedef struct DARRAY_NAME DARRAY_NAME;
struct DARRAY_NAME {
    bool use_temp;
    union {
        Koliseo* kls;
        Koliseo_Temp* t_kls;
    } allocator;
    DARRAY_T* items;
    size_t count;
    size_t capacity;
};


#define DARRAY_reserve DARRAY_IMPL(reserve)
#define DARRAY_push DARRAY_IMPL(push)
#define DARRAY_init DARRAY_IMPL(init)
#define DARRAY_push_t DARRAY_IMPL(push_t)
#define DARRAY_init_t DARRAY_IMPL(init_t)

#ifdef DARRAY_HAS_SORT
typedef int (*DARRAY_IMPL(cmp_fn))(const DARRAY_T*, const DARRAY_T*);
#define DARRAY_sort DARRAY_IMPL(sort)
#endif // DARRAY_HAS_SORT

#ifdef DARRAY_DECLS_ONLY

DARRAY_LINKAGE
bool
DARRAY_reserve(DARRAY_NAME* array, ptrdiff_t new_cap);

DARRAY_LINKAGE
bool
DARRAY_push(DARRAY_NAME* array, DARRAY_T item);

DARRAY_LINKAGE
DARRAY_NAME
DARRAY_init(Koliseo* kls);

DARRAY_LINKAGE
bool
DARRAY_push_t(DARRAY_NAME* array, DARRAY_T item);

DARRAY_LINKAGE
DARRAY_NAME
DARRAY_init_t(Koliseo_Temp* t_kls);

#ifdef DARRAY_HAS_SORT
DARRAY_LINKAGE
void
DARRAY_sort(DARRAY_NAME* array, DARRAY_IMPL(cmp_fn) cmp);
#endif // DARRAY_HAS_SORT

#else

DARRAY_LINKAGE
bool
DARRAY_reserve(DARRAY_NAME* array, ptrdiff_t new_cap)
{
    if (!array) return false;
    if (new_cap > array->capacity) {
        if (array->capacity == 0) {
            array->capacity = DARRAY_STARTING_CAPACITY;
        }
        while (new_cap > array->capacity) {
            size_t old_cap = array->capacity;
            size_t new_cap = old_cap?old_cap*2:DARRAY_STARTING_CAPACITY;
            if (array->use_temp) {
                array->items = KLS_REPUSH_T(array->allocator.t_kls, array->items, DARRAY_T, old_cap, new_cap);
            } else {
                array->items = KLS_REPUSH(array->allocator.kls, array->items, DARRAY_T, old_cap, new_cap);
            }
            if (!array->items) {
                fprintf(stderr, "In %s, at %i: %s(): failed KLS_REPUSH%s()\n", __FILE__, __LINE__, __func__, array->use_temp ? "_T" : "");
                return false;
            }
            array->capacity = new_cap;
        }
    }
    return true;
}

DARRAY_LINKAGE
bool
DARRAY_push(DARRAY_NAME* array, DARRAY_T item)
{
    if (array->use_temp) {
        fprintf(stderr, "In %s, at %i: %s(): array uses Koliseo_Temp\n", __FILE__, __LINE__, __func__);
        return false;
    }
    if (!DARRAY_reserve(array, array->count + 1)) return false;
    array->items[array->count++] = item;
    return true;
}

DARRAY_LINKAGE
DARRAY_NAME*
DARRAY_init(Koliseo* kls)
{
    // This functions sets the passed Koliseo as the backing memory for the array, and returns a pointer to it.
    if(kls == NULL) {
        fprintf(stderr,"In %s, at %i: %s(): kls was NULL.\n", __FILE__, __LINE__, __func__);
        return NULL;
    }
    DARRAY_NAME* res = KLS_PUSH_EX(kls, DARRAY_NAME, "from DARRAY_new()");
    if (res == NULL) {
        fprintf(stderr,"In %s, at %i: %s(): res was NULL.\n", __FILE__, __LINE__, __func__);
        return NULL;
    }
    res->allocator.kls = kls;
    res->capacity = DARRAY_STARTING_CAPACITY;
    res->items = KLS_PUSH_ARR(kls, DARRAY_T, DARRAY_STARTING_CAPACITY);
    return res;
}

DARRAY_LINKAGE
bool
DARRAY_push_t(DARRAY_NAME* array, DARRAY_T item)
{
    if (!array->use_temp) {
        fprintf(stderr, "In %s, at %i: %s(): array uses Koliseo\n", __FILE__, __LINE__, __func__);
        return false;
    }
    if (!DARRAY_reserve(array, array->count + 1)) return false;
    array->items[array->count++] = item;
    return true;
}

DARRAY_LINKAGE
DARRAY_NAME*
DARRAY_init_t(Koliseo_Temp* t_kls)
{
    // This functions sets the passed Koliseo as the backing memory for the array, and returns a pointer to it.
    if(t_kls == NULL) {
        fprintf(stderr,"In %s, at %i: %s(): t_kls was NULL.\n", __FILE__, __LINE__, __func__);
        return NULL;
    }
    DARRAY_NAME* res = KLS_PUSH_T_EX(t_kls, DARRAY_NAME, "from DARRAY_new()");
    if (res == NULL) {
        fprintf(stderr,"In %s, at %i: %s(): res was NULL.\n", __FILE__, __LINE__, __func__);
        return NULL;
    }
    res->use_temp = true;
    res->allocator.t_kls = t_kls;
    res->capacity = DARRAY_STARTING_CAPACITY;
    res->items = KLS_PUSH_ARR_T(t_kls, DARRAY_T, DARRAY_STARTING_CAPACITY);
    return res;
}

#ifdef DARRAY_HAS_SORT
static DARRAY_IMPL(cmp_fn) DARRAY_IMPL(_sort_cmp);

static int
DARRAY_IMPL(_sort_adapter)(const void* a, const void* b)
{
    const DARRAY_T* lhs = (const DARRAY_T*)a;
    const DARRAY_T* rhs = (const DARRAY_T*)b;
    return DARRAY_IMPL(_sort_cmp)(lhs, rhs);
}

DARRAY_LINKAGE
void
DARRAY_sort(
    DARRAY_NAME* array,
    DARRAY_IMPL(cmp_fn) cmp
)
{
    if (!array || !array->items || array->count <= 1 || !cmp)
        return;

    DARRAY_IMPL(_sort_cmp) = cmp;

    qsort(array->items,
          array->count,
          sizeof(DARRAY_T),
          DARRAY_IMPL(_sort_adapter));
}
#endif // DARRAY_HAS_SORT

#endif // DARRAY_DECLS_ONLY

// Cleanup
// These need to be undef'ed so they can be redefined the
// next time you need to instantiate this template.
#undef DARRAY_T
#undef DARRAY_PREFIX
#undef DARRAY_NAME
#undef DARRAY_LINKAGE
#undef DARRAY_STARTING_CAPACITY
#undef DARRAY_push
#undef DARRAY_init
#undef DARRAY_push_t
#undef DARRAY_init_t
#ifdef DARRAY_HAS_SORT
#undef DARRAY_sort
#undef DARRAY_HAS_SORT
#endif // DARRAY_HAS_SORT
#undef DARRAY_reserve
#ifdef DARRAY_DECLS_ONLY
#undef DARRAY_DECLS_ONLY
#endif // DARRAY_DECLS_ONLY
#endif // DARRAY_T
