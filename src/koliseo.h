// jgabaut @ github.com/jgabaut
// SPDX-License-Identifier: GPL-3.0-only
/*
    Copyright (C) 2023-2026  jgabaut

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

#ifndef KOLISEO_H_

#if defined(__cplusplus) && (__cplusplus >= 201103) // We need C++11
#define KLS_ALIGNOF alignof
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L) //We need C11
#define KLS_ALIGNOF _Alignof
#elif defined(__GNUC__) || defined(__clang__)
#define KLS_ALIGNOF __alignof__
#elif defined(_MSC_VER)
#define KLS_ALIGNOF __alignof
#else
#define KLS_ALIGNOF(type) offsetof(struct { char c; type t; }, t)
#endif // __STDC_VERSION__ && __STDC_VERSION__ >= 201112L //We need C11

#define KOLISEO_H_

#if defined(__cplusplus)
#define KLS_CLIT(type) type
extern "C" {
#else
#define KLS_CLIT(type) (type)
#endif // __cplusplus

#if defined(_WIN32)
#if defined(KOLISEO_BUILD_SHARED)
#if defined(__TINYC__)
#define __declspec(x) __attribute__((x))
#endif // __TINYC__
#define KLS_API __declspec(dllexport)     // Building as dll
#elif defined(KOLISEO_USE_BUILD_SHARED)
#define KLS_API __declspec(dllimport)     // Using as dll
#endif // KOLISEO_BUILD_SHARED
#endif // _WIN32

#ifndef KLS_API
#define KLS_API
#endif

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <assert.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#ifdef KLS_DEBUG_CORE
#include <time.h>

/*
#ifndef KOLISEO_HAS_LOCATE
#define KOLISEO_HAS_LOCATE // Used for enabling caller location arguments for some APIs.
#endif // KOLISEO_HAS_LOCATE
*/
#endif //KLS_DEBUG_CORE

#ifdef KOLISEO_HAS_LOCATE
typedef struct Koliseo_Loc {
    const char* file;
    int line;
    const char* func;
} Koliseo_Loc;

#define KLS_HERE (Koliseo_Loc){ \
    .file = __FILE__, \
    .line = __LINE__, \
    .func = __func__, \
}

/**
 * Defines a format string for Koliseo_Loc.
 * @see KLS_Loc_Arg()
 */
#define KLS_Loc_Fmt "[%s:%i at %s():]    "

/**
 * Defines a format macro for Koliseo_Loc args.
 * @see KLS_Loc_Fmt
 */
#define KLS_Loc_Arg(loc) (loc.file), (loc.line), (loc.func)
#endif // KOLISEO_HAS_LOCATE

#define KLS_MAJOR 0 /**< Represents current major release.*/
#define KLS_MINOR 8 /**< Represents current minor release.*/
#define KLS_PATCH 1 /**< Represents current patch release.*/

typedef void*(kls_alloc_func)(size_t); /**< Used to select an allocation function for the arena's backing memory.*/
typedef void(kls_free_func)(void*); /**< Used to select a free function for the arena's backing memory.*/

/**
 * Used to define allocation mode for KLS_Alloc_Strat.
 * @see kls_alloc_strat_buf_ex()
 * @see kls_alloc_strat_func_ex()
 */
typedef enum KLS_Alloc_Strat_Mode {
    KLS_ALLOC_MODE_FUNC, /**< Used with KLS_Alloc_Func_Meta for malloc-like allocation.*/
    KLS_ALLOC_MODE_MEM, /**< Used with a memory buffer. Implies non-owning usage, so kls_free will not try to free the buffer.*/
} KLS_Alloc_Strat_Mode;

/**
 * Used to define a KLS_Alloc_Strat with mode KLS_ALLOC_MODE_FUNC.
 * @see kls_alloc_strat_func_ex()
 * @see kls_alloc_strat_func()
 */
typedef struct KLS_Alloc_Func_Meta {
    kls_alloc_func* alloc_func; /**< Malloc-like function pointer to use.*/
    kls_free_func* free_func; /**< free-like function pointer to use.*/
    bool owning; /**< Defines if the Koliseo owns the memory buffer. If false, kls_free will not try to free the buffer.*/
} KLS_Alloc_Func_Meta;

/**
 * Used to define an allocation strategy for a Koliseo.
 * @see kls_alloc_strat_buf_ex()
 * @see kls_alloc_strat_buf()
 * @see kls_alloc_strat_func_ex()
 * @see kls_alloc_strat_func()
 */
typedef struct KLS_Alloc_Strat {
    KLS_Alloc_Strat_Mode mode; /**< Defines the allocation mode.*/
    KLS_Alloc_Func_Meta func; /**< Metadata for malloc-like allocation, used with KLS_ALLOC_MODE_FUNC.*/
    void* mem; /**< Pointer to memory buffer, used with mode KLS_ALLOC_MODE_MEM.*/
    ptrdiff_t align; /**< Alignment of the backing buffer. If set to 0, kls__deduce_align() will be used.*/
} KLS_Alloc_Strat;

#define KLS_STRINGIFY_2(x) #x

#define KLS_STRINGIFY(x) KLS_STRINGIFY_2(x)

#define KLS_MAX(a, b) ((a) > (b) ? (a) : (b))

/**
 * Defines current API version number from KLS_MAJOR, KLS_MINOR and KLS_PATCH.
 */
static const int KOLISEO_API_VERSION_INT =
    (KLS_MAJOR * 1000000 + KLS_MINOR * 10000 + KLS_PATCH * 100);
/**< Represents current version with numeric format.*/

/**
 * Defines current API version string.
 */
static const char KOLISEO_API_VERSION_STRING[] = "0.8.1"; /**< Represents current version with MAJOR.MINOR.PATCH format.*/

/**
 * Returns current koliseo version as a string.
 */
KLS_API const char *string_koliseo_version(void);

/**
 * Returns current koliseo version as an integer.
 */
KLS_API int int_koliseo_version(void);

#define KLS_DEFAULT_SIZE (16*1024) /**< Represents a simple default size for demo purposes.*/

#ifndef KLS_DEFAULT_ALIGNMENT
#define KLS_DEFAULT_ALIGNMENT (2*sizeof(void *)) /**< Represents a default alignment value. Not used.*/
#endif

struct Koliseo_Temp;		//Forward declaration for Koliseo itself
struct Koliseo;             //Forward declaration for KLS_OOM_Handler

/**
 * Defines the result for kls__check_available() and kls__check_repush().
 * @see KLS_Push_Err_Handler
 */
typedef enum KLS_Push_Error {
    KLS_PUSH_OK,
    KLS_PUSH_NULL,
    KLS_PUSH_SIZE_LT1,
    KLS_PUSH_ALIGN_LT1,
    KLS_PUSH_ALIGN_NOT_POW2,
    KLS_PUSH_OVERALIGNED,
    KLS_PUSH_NEGATIVE_COUNT,
    KLS_PUSH_ZEROCOUNT,
    KLS_PUSH_WITH_TEMP_ACTIVE,
    KLS_PUSH_PTRDIFF_MAX,
    KLS_PUSH_OOM,
    KLS_REPUSH_FOREIGN_POINTER,
    KLS_REPUSH_NEGATIVE_OLD_COUNT,
    KLS_REPUSH_NEGATIVE_NEW_COUNT,
    KLS_REPUSH_SHRINK,
    KLS_PUSH_ERROR_TOTAL_ERRORS
} KLS_Push_Error;

#ifdef KLS_PARANOID
#define KLS_PANIC() abort()
#else
#ifndef KLS_PANIC
// Brave user wants to handle all NULL returns
#define KLS_PANIC() ((void)0)
#else
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L)
#warning "KLS_PANIC is user-defined: make sure it is [[noreturn]] or just use abort()."
#elif defined(_MSC_VER)
#pragma message("KLS_PANIC is user-defined: make sure it is [[noreturn]] or just use abort().")
#else
#endif // #warning
// We don't have #warning and can't notify at compile time
#endif // KLS_PANIC
#endif // KLS_PARANOID

#ifndef KOLISEO_HAS_LOCATE
typedef void(KLS_Push_Err_Handler)(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name); /**< Used to pass an error handler for push call error.*/
#else
typedef void(KLS_Push_Err_Handler)(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name, Koliseo_Loc loc); /**< Used to pass an error handler for push call error.*/
#endif

#ifndef KOLISEO_HAS_LOCATE
KLS_API void KLS_Push_Err_default_handler__(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name); /**< Used by default when no handler is passed.*/
#else
KLS_API void KLS_Push_Err_default_handler_dbg__(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name, Koliseo_Loc loc); /**< Used by default when no handler is passed.*/
#endif

#ifndef KOLISEO_HAS_LOCATE
#define KLS_DEFAULT_ERR_HANDLER &KLS_Push_Err_default_handler__
#else
#define KLS_DEFAULT_ERR_HANDLER &KLS_Push_Err_default_handler_dbg__
#endif // KOLISEO_HAS_LOCATE

typedef bool(KLS_hook_on_new)(struct Koliseo* kls); /**< Used to pass an extension handler for kls_new_alloc().*/

typedef void(KLS_hook_on_free)(struct Koliseo* kls); /**< Used to pass an extension handler for kls_free().*/

#ifndef KOLISEO_HAS_LOCATE
typedef bool(KLS_hook_on_push)(struct Koliseo* kls, ptrdiff_t padding, const char* caller, void* user); /**< Used to pass an extension handler for kls_push().*/
typedef bool(KLS_hook_on_repush_last)(struct Koliseo* kls, ptrdiff_t padding, const char* caller, void* user); /**< Used to pass an extension handler for kls_repush() when extending the last allocation (otherwise, the on_push handler fires).*/
#else
typedef bool(KLS_hook_on_push)(struct Koliseo* kls, ptrdiff_t padding, const char* caller, void* user, Koliseo_Loc loc); /**< Used to pass an extension handler for kls_push().*/
typedef bool(KLS_hook_on_repush_last)(struct Koliseo* kls, ptrdiff_t padding, const char* caller, void* user, Koliseo_Loc loc); /**< Used to pass an extension handler for kls_repush() when extending the last allocation (otherwise, the on_push handler fires).*/
#endif // KOLISEO_HAS_LOCATE

typedef bool(KLS_hook_on_temp_start)(struct Koliseo_Temp* t_kls); /**< Used to pass an extension handler for kls_temp_start().*/

typedef bool(KLS_hook_on_temp_free)(struct Koliseo_Temp* t_kls); /**< Used to pass an extension handler for kls_temp_end().*/

#ifndef KOLISEO_HAS_LOCATE
typedef bool(KLS_hook_on_temp_push)(struct Koliseo_Temp* t_kls, ptrdiff_t padding, const char* caller, void* user); /**< Used to pass an extension handler for kls_temp_push().*/
typedef bool(KLS_hook_on_temp_repush_last)(struct Koliseo_Temp* t_kls, ptrdiff_t padding, const char* caller, void* user); /**< Used to pass an extension handler for kls_temp_repush() when extending the last allocation (otherwise, the on_temp_push handler fires).*/
#else
typedef bool(KLS_hook_on_temp_push)(struct Koliseo_Temp* t_kls, ptrdiff_t padding, const char* caller, void* user, Koliseo_Loc loc); /**< Used to pass an extension handler for kls_temp_push().*/
typedef bool(KLS_hook_on_temp_repush_last)(struct Koliseo_Temp* t_kls, ptrdiff_t padding, const char* caller, void* user, Koliseo_Loc loc); /**< Used to pass an extension handler for kls_temp_repush() when extending the last allocation (otherwise, the on_temp_push handler fires).*/
#endif // KOLISEO_HAS_LOCATE

/**
 * Defines custom hooks for a Koliseo.
 */
typedef struct KLS_Hooks {
    KLS_hook_on_new* on_new; /**< Used to pass custom new handler for kls_new_alloc calls.*/
    KLS_hook_on_free* on_free; /**< Used to pass custom free handler for kls_free calls.*/
    KLS_hook_on_push* on_push; /**< Used to pass custom push handler for kls_push calls.*/
    KLS_hook_on_repush_last* on_repush_last; /**< Used to pass custom push handler for kls_repush calls that extend the last allocation (otherwise, the on_push handler fires).*/
    KLS_hook_on_temp_start* on_temp_start; /**< Used to pass custom start handler for kls_temp_start calls.*/
    KLS_hook_on_temp_free* on_temp_free; /**< Used to pass custom free handler for kls_temp_end calls.*/
    KLS_hook_on_temp_push* on_temp_push; /**< Used to pass custom push handler for kls_temp_push calls.*/
    KLS_hook_on_temp_repush_last* on_temp_repush_last; /**< Used to pass custom push handler for kls_temp_repush calls that extend the last allocation (otherwise, the on_temp_push handler fires).*/
} KLS_Hooks;

/**
 * Defines default hooks that are loaded on kls_new() variants lacking explicit set of KLS_Hooks.
 * Useful to be redefined by an extension file, together with KLS_DEFAULT_EXTENSION_DATA.
 * @see KLS_DEFAULT_EXTENSION_DATA
 * @see KLS_Hooks
 */
#ifndef KLS_DEFAULT_HOOKS
#ifndef __cplusplus
#define KLS_DEFAULT_HOOKS KLS_CLIT(KLS_Hooks) { \
    .on_new = NULL, \
    .on_free = NULL, \
    .on_push = NULL, \
    .on_repush_last = NULL, \
    .on_temp_start = NULL, \
    .on_temp_free = NULL, \
    .on_temp_push = NULL, \
    .on_temp_repush_last = NULL, \
}
#else
#define KLS_DEFAULT_HOOKS KLS_CLIT(KLS_Hooks) { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, }
#endif
#endif // KLS_DEFAULT_HOOKS

/**
 * Defines default hooks that are loaded on kls_new() variants lacking explicit set of KLS_Hooks.
 * Useful to be redefined by an extension file, together with KLS_DEFAULT_HOOKS.
 * @see KLS_DEFAULT_HOOKS
 */
#ifndef KLS_DEFAULT_EXTENSION_DATA
#define KLS_DEFAULT_EXTENSION_DATA NULL
#endif // KLS_DEFAULT_EXTENSION_DATA

/**
 * Defines flags for Koliseo.
 * @see Koliseo
 */
typedef struct KLS_Conf {
    bool collect_stats; /**< If set, make the Koliseo collect performance stats.*/
    int verbose_lvl; /**< If > 0, makes the Koliseo try to acquire kls_log_fp from kls_log_filepath.*/
    FILE *log_fp; /**< FILE pointer used by the Koliseo to print its kls_log() output.*/
    const char *log_filepath; /**< String representing the path to the Koliseo logfile.*/
    bool block_while_has_temp; /**< If set, make the Koliseo reject push calls while it has an open Koliseo_Temp.*/
    bool allow_zerocount_push; /**< If set, make the Koliseo accept push calls with a count of 0.*/
    bool growable; /**< If set, make the Koliseo grow when a out of memory for a push call. Not compatible with a non-owning Koliseo.*/
    bool ignore_hook_failures; /**< If set, make the Koliseo ignore hook failures.*/
    bool ignore_base_align; /**< If set, make the Koliseo ignore base align for push calls.*/
    KLS_Push_Err_Handler* push_err_handler; /**< Used to pass custom error handler for push calls.*/
} KLS_Conf;

KLS_API KLS_Conf kls_conf_init_handled(bool collect_stats, int verbose_lvl, bool block_while_has_temp, bool allow_zerocount_push, bool growable, bool ignore_hook_failures, bool ignore_base_align, FILE* log_fp, const char* log_filepath, KLS_Push_Err_Handler push_err_handler);

KLS_API KLS_Conf kls_conf_init(bool collect_stats, int verbose_lvl, bool block_while_has_temp, bool allow_zerocount_push, bool growable, bool ignore_hook_failures, bool ignore_base_align, FILE* log_fp, const char* log_filepath);

KLS_API KLS_Alloc_Strat kls_alloc_strat_buf(char* buf);
KLS_API KLS_Alloc_Strat kls_alloc_strat_buf_ex(char* buf, ptrdiff_t align);
KLS_API KLS_Alloc_Strat kls_alloc_strat_func(KLS_Alloc_Func_Meta meta);
KLS_API KLS_Alloc_Strat kls_alloc_strat_func_ex(KLS_Alloc_Func_Meta meta, ptrdiff_t align);

KLS_API void kls_dbg_features(void);

/**
 * Defines a stat struct for Koliseo.
 * @see Koliseo
 */
typedef struct KLS_Stats {
    int tot_pushes; /**< Total PUSH calls done.*/
    int tot_temp_pushes; /**< Total PUSH_T calls done.*/
    int tot_pops; /**< Total POP calls done.*/
    int tot_temp_pops; /**< Total POP_T calls done.*/
    int tot_logcalls; /**< Total kls_log() calls done.*/
} KLS_Stats;

/**
 * Default KLS_Conf used by kls_new().
 * @see kls_new()
 * @see KLS_Conf
 */
extern KLS_Conf KLS_DEFAULT_CONF;

/**
 * Default KLS_Stats values, used by kls_new().
 * @see kls_new()
 * @see KLS_Stats
 */
extern KLS_Stats KLS_STATS_DEFAULT;

/**
 * Defines a format string for KLS_Conf.
 * @see KLS_Conf_Arg()
 */
#define KLS_Conf_Fmt "KLS_Conf { collect_stats: %i, verbose_lvl: %i, log_filepath: \"%s\", log_fp: %p, block_while_has_temp: %i, allow_zerocount_push: %i, growable: %i, ignore_hook_failures: %i, ignore_base_align: %i }"

/**
 * Defines a format macro for KLS_Conf args.
 * @see KLS_Conf_Fmt
 */
#define KLS_Conf_Arg(conf) (conf.collect_stats),(conf.verbose_lvl),(conf.log_filepath),(void*)(conf.log_fp),(conf.block_while_has_temp),(conf.allow_zerocount_push),(conf.growable),(conf.ignore_hook_failures),(conf.ignore_base_align)

/**
 * Defines a format string for KLS_Stats.
 * @see KLS_Stats_Arg()
 */
#define KLS_Stats_Fmt "KLS_Stats { tot_pushes: %i, tot_pops: %i, tot_temp_pushes: %i, tot_temp_pops: %i }"

/**
 * Defines a format macro for KLS_Stats args.
 * @see KLS_Stats_Fmt
 */
#define KLS_Stats_Arg(stats) (stats.tot_pushes),(stats.tot_pops),(stats.tot_temp_pushes),(stats.tot_temp_pops)

/**
 * Represents the initialised arena allocator struct.
 * @see kls_new()
 * @see kls_clear()
 * @see kls_free()
 * @see KLS_PUSH()
 * @see KLS_POP()
 */
typedef struct Koliseo {
    ptrdiff_t base_align;   /**< Alignment of backing buffer. Determines max supported alignment.*/
    ptrdiff_t size;	/**< Size of buffer.*/
    ptrdiff_t offset;	  /**< Current position of memory pointer.*/
    ptrdiff_t prev_offset;     /**< Previous position of memory pointer.*/
    bool has_temp;     /**< When set, a Koliseo_Temp is currently active on this Koliseo.*/
    KLS_Conf conf; /**< Contains flags to change the Koliseo behaviour.*/
    KLS_Stats stats; /**< Contains stats for Koliseo performance analysis.*/
    struct Koliseo_Temp *t_kls;	    /**< Points to related active Kolieo_Temp, when has_temp == 1.*/
    KLS_Hooks hooks;  /**< Contains handlers for extensions.*/
    void* extension_data; /**< Points to data for extensions.*/
    KLS_Alloc_Strat alloc_strat; /**< Contains metadata about the allocation strategy for the arena's backing memory.*/
    struct Koliseo* next; /**< Points to the next Koliseo when conf.growable == 1.*/
} Koliseo;

/**
 * Defines a format string for Koliseo.
 * @see KLSArg()
 */
#define KLS_Fmt "KLS {begin: %p, curr: %p, size: %td, offset: %td, has_temp: %i, base_align: %td}"

/**
 * Defines a format macro for Koliseo args.
 * @see KLS_Fmt
 */
#define KLS_Arg(kls) (void*)(kls),(void*)((kls)+(kls->offset)),(kls->size),(kls->offset),(kls->has_temp),(kls->base_align)

/**
 * Represents a savestate for a Koliseo.
 * @see kls_temp_start()
 * @see kls_temp_end()
 * @see KLS_PUSH()
 * @see KLS_POP()
 */
typedef struct Koliseo_Temp {
    Koliseo *kls;     /**< Reference to the actual Koliseo we're saving.*/
    ptrdiff_t offset;	  /**< Current position of memory pointer.*/
    ptrdiff_t prev_offset;     /**< Previous position of memory pointer.*/
} Koliseo_Temp;

const char* kls_push_error_to_string(KLS_Push_Error e);

#ifdef KOLISEO_HAS_PUSH_ERRBUF
#if defined(__cplusplus)
#define KLS_THREAD_LOCAL thread_local
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L) //We need C11
#define KLS_THREAD_LOCAL _Thread_local
#elif defined(__GNUC__) || defined(__clang__)
#define KLS_THREAD_LOCAL __thread
#elif defined(_MSC_VER)
#define KLS_THREAD_LOCAL __declspec(thread)
#else
#ifndef KLS_DEFAULT_PUSH_ERRBUF
#define KLS_DEFAULT_PUSH_ERRBUF NULL
#endif // KLS_DEFAULT_PUSH_ERRBUF
#endif // __STDC_VERSION__ && __STDC_VERSION__ >= 201112L //We need C11

#ifndef KLS_DEFAULT_PUSH_ERRBUF
#define KLS_USE_DEFAULT_PUSH_ERRBUF 1
extern KLS_THREAD_LOCAL KLS_Push_Error kls__default_errbuf;
KLS_API KLS_Push_Error kls_last_error(void);
KLS_API const char* kls_last_error_to_string(void);
#define KLS_DEFAULT_PUSH_ERRBUF &kls__default_errbuf
#else
#define KLS_USE_DEFAULT_PUSH_ERRBUF 0
#endif // KLS_DEFAULT_PUSH_ERRBUF
#else
#define KLS_USE_DEFAULT_PUSH_ERRBUF 0
#ifndef KLS_DEFAULT_PUSH_ERRBUF
#define KLS_DEFAULT_PUSH_ERRBUF NULL
#endif // KLS_DEFAULT_PUSH_ERRBUF
#endif // KOLISEO_HAS_PUSH_ERRBUF

/**
 * Defines the result for kls__advance() and kls__temp_advance().
 * @see kls__advance
 * @see kls__temp_advance
 */
typedef struct KLS_Push_Result {
    void* p;
    KLS_Push_Error error;
} KLS_Push_Result;

KLS_API void kls_log(Koliseo * kls, const char *tag, const char *format, ...);
KLS_API ptrdiff_t kls_get_pos(const Koliseo * kls);
KLS_API ptrdiff_t kls_get_size(const Koliseo * kls);
KLS_API ptrdiff_t kls_get_available(const Koliseo * kls);
KLS_API ptrdiff_t kls_get_base_align(const Koliseo * kls);
KLS_API bool kls_has_temp(const Koliseo * kls);
KLS_API ptrdiff_t kls__deduce_align(const char* buf);

#ifndef KOLISEO_HAS_LOCATE
KLS_API Koliseo *kls_new_alloc_ext(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Hooks ext_handlers, void* user);
#else
KLS_API Koliseo *kls_new_alloc_ext_dbg(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Hooks ext_handlers, void* user, Koliseo_Loc loc);
#define kls_new_alloc_ext(size, alloc_strat, ext_handlers, user) kls_new_alloc_ext_dbg((size), (alloc_strat), (ext_handlers), (user), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API Koliseo *kls_new_alloc(ptrdiff_t size, KLS_Alloc_Strat alloc_strat);
#else
KLS_API Koliseo *kls_new_alloc_dbg(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, Koliseo_Loc loc);
#define kls_new_alloc(size, alloc_strat) kls_new_alloc_dbg((size), (alloc_strat), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE

#if defined(KLS_DEFAULT_ALLOCF) != defined(KLS_DEFAULT_FREEF)
#error "KLS_DEFAULT_ALLOCF and KLS_DEFAULT_FREEF must either both be defined or both be left undefined."
#endif

#ifndef KLS_DEFAULT_ALLOCF
#define KLS_DEFAULT_ALLOCF malloc /**< Defines the default allocation function.*/
#endif

#ifndef KLS_DEFAULT_FREEF
#define KLS_DEFAULT_FREEF free /**< Defines the default free function.*/
#endif

#ifndef KLS_DEFAULT_ALLOC_OWNING
#define KLS_DEFAULT_ALLOC_OWNING true /**< Defines the owning flag for KLS_DEFAULT_ALLOCF.*/
#endif

#ifndef KLS_DEFAULT_ALLOC_ALIGNMENT
#if defined(__cplusplus) && (__cplusplus >= 201103) // We need C++11
#define KLS_DEFAULT_ALLOC_ALIGNMENT KLS_ALIGNOF(max_align_t)
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L) //We need C11
#define KLS_DEFAULT_ALLOC_ALIGNMENT KLS_ALIGNOF(max_align_t)
#else
typedef union {
    char c;
    short s;
    int i;
    long l;
    long long ll;
    float f;
    double d;
    long double ld;
    void *p;
    void (*fp)(void);
} KLS__max_fund_alignment;
#define KLS_DEFAULT_ALLOC_ALIGNMENT KLS_ALIGNOF(KLS__max_fund_alignment)
#endif // __STDC_VERSION__ && __STDC_VERSION__ >= 201112L //We need C11
#endif

#ifndef KLS_DEFAULT_ALLOC_STRAT
#ifndef __cplusplus
#define KLS_DEFAULT_ALLOC_STRAT KLS_CLIT(KLS_Alloc_Strat) { \
        .mode = KLS_ALLOC_MODE_FUNC, \
        .func = KLS_CLIT(KLS_Alloc_Func_Meta) { \
            .alloc_func = KLS_DEFAULT_ALLOCF, \
            .free_func = KLS_DEFAULT_FREEF, \
            .owning = KLS_DEFAULT_ALLOC_OWNING, \
        }, \
        .mem = NULL, \
        .align = KLS_DEFAULT_ALLOC_ALIGNMENT, \
    }
#else
#define KLS_DEFAULT_ALLOC_STRAT KLS_CLIT(KLS_Alloc_Strat) { \
        KLS_ALLOC_MODE_FUNC, \
        KLS_CLIT(KLS_Alloc_Func_Meta) { \
            KLS_DEFAULT_ALLOCF, \
            KLS_DEFAULT_FREEF, \
            KLS_DEFAULT_ALLOC_OWNING, \
        }, \
        NULL, \
        KLS_DEFAULT_ALLOC_ALIGNMENT, \
    }
#endif
#endif // KLS_DEFAULT_ALLOC_STRAT

KLS_API Koliseo* kls_new(ptrdiff_t size);
//bool kls_set_conf(Koliseo* kls, KLS_Conf conf);
KLS_API Koliseo *kls_new_conf_alloc_ext(ptrdiff_t size, KLS_Conf conf, KLS_Alloc_Strat alloc_strat, KLS_Hooks ext_handlers, void* user);
KLS_API Koliseo *kls_new_conf_alloc(ptrdiff_t size, KLS_Conf conf, KLS_Alloc_Strat alloc_strat);
KLS_API Koliseo *kls_new_conf_ext(ptrdiff_t size, KLS_Conf conf, KLS_Hooks ext_handlers, void* user);
KLS_API Koliseo *kls_new_conf(ptrdiff_t size, KLS_Conf conf);

KLS_API Koliseo *kls_new_traced_alloc_handled_ext(ptrdiff_t size, const char *output_path, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handler, KLS_Hooks ext_handlers, void* user);
KLS_API Koliseo *kls_new_traced_alloc_handled(ptrdiff_t size, const char *output_path, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handlers);
KLS_API Koliseo *kls_new_traced_ext(ptrdiff_t size, const char *output_path, KLS_Hooks ext_handlers, void* user);
KLS_API Koliseo *kls_new_traced_alloc(ptrdiff_t size, const char *output_path, KLS_Alloc_Strat alloc_strat);
KLS_API Koliseo *kls_new_traced(ptrdiff_t size, const char* output_path);
KLS_API Koliseo *kls_new_traced_handled(ptrdiff_t size, const char* output_path, KLS_Push_Err_Handler push_err_handler);

KLS_API Koliseo *kls_new_dbg_alloc_handled_ext(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handler, KLS_Hooks ext_handlers, void* user);
KLS_API Koliseo *kls_new_dbg_alloc_handled(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handler);
KLS_API Koliseo *kls_new_dbg_ext(ptrdiff_t size, KLS_Hooks ext_handlers, void* user);
KLS_API Koliseo *kls_new_dbg_alloc(ptrdiff_t size, KLS_Alloc_Strat alloc_strat);
KLS_API Koliseo *kls_new_dbg(ptrdiff_t size);
KLS_API Koliseo *kls_new_dbg_handled(ptrdiff_t size, KLS_Push_Err_Handler push_err_handler);

#ifndef KOLISEO_HAS_LOCATE
KLS_API void* kls__handle_push_result(Koliseo* kls, KLS_Push_Result r, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t padding, const char* caller_name);
#else
KLS_API void* kls__handle_push_result_dbg(Koliseo* kls, KLS_Push_Result r, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t padding, const char* caller_name, Koliseo_Loc loc);
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API KLS_Push_Result kls__advance(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name);
#else
KLS_API KLS_Push_Result kls__advance_dbg(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name, Koliseo_Loc loc);
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API KLS_Push_Result kls__temp_advance(Koliseo_Temp* t_kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name);
#else
KLS_API KLS_Push_Result kls__temp_advance_dbg(Koliseo_Temp* t_kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name, Koliseo_Loc loc);
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API KLS_Push_Error kls__check_available_nogrow(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name);
#else
KLS_API KLS_Push_Error kls__check_available_nogrow_dbg(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name, Koliseo_Loc loc);
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API KLS_Push_Error kls__check_available(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name);
#else
KLS_API KLS_Push_Error kls__check_available_dbg(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name, Koliseo_Loc loc);
#endif // KOLISEO_HAS_LOCATE

//void* kls_push(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count);

#ifndef KOLISEO_HAS_LOCATE
KLS_API void *kls_push_zero(Koliseo * kls, ptrdiff_t size, ptrdiff_t align,
                            ptrdiff_t count, KLS_Push_Error *error);
#else
KLS_API void *kls_push_zero_dbg(Koliseo * kls, ptrdiff_t size, ptrdiff_t align,
                                ptrdiff_t count, KLS_Push_Error *error, Koliseo_Loc loc);

#define kls_push_zero(kls, size, align, count, errbuf) kls_push_zero_dbg((kls), (size), (align), (count), (errbuf), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API void *kls_push_zero_ext(Koliseo * kls, ptrdiff_t size, ptrdiff_t align,
                                ptrdiff_t count, KLS_Push_Error *error);
#else
KLS_API void *kls_push_zero_ext_dbg(Koliseo * kls, ptrdiff_t size, ptrdiff_t align,
                                    ptrdiff_t count, KLS_Push_Error *error, Koliseo_Loc loc);
#define kls_push_zero_ext(kls, size, align, count, errbuf) kls_push_zero_ext_dbg((kls), (size), (align), (count), (errbuf), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API char* kls_vsprintf(Koliseo* kls, const char* fmt, va_list args);
#else
KLS_API char* kls_vsprintf_dbg(Koliseo* kls, Koliseo_Loc loc, const char* fmt, va_list args);
#define kls_vsprintf(kls, fmt, args) kls_vsprintf_dbg((kls), KLS_HERE, (fmt), (args))
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API char* kls_sprintf(Koliseo* kls, const char* fmt, ...);
#else
KLS_API char* kls_sprintf_dbg(Koliseo* kls, Koliseo_Loc loc, const char* fmt, ...);
#define kls_sprintf(kls, fmt, ...) kls_sprintf_dbg((kls), KLS_HERE, (fmt), __VA_ARGS__)
#endif // KOLISEO_HAS_LOCATE

KLS_API bool kls_contains_pointer(const Koliseo *kls, const char *ptr);

#ifndef KOLISEO_HAS_LOCATE
KLS_API void *kls_repush(Koliseo *kls, void* old, ptrdiff_t size, ptrdiff_t align,
                         ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error);
#else
KLS_API void *kls_repush_dbg(Koliseo *kls, void* old, ptrdiff_t size, ptrdiff_t align,
                             ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error, Koliseo_Loc loc);
#define kls_repush(kls, old, size, align, old_count, new_count, errbuf) kls_repush_dbg((kls), (old), (size), (align), (old_count), (new_count), (errbuf), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API void *kls_temp_repush(Koliseo_Temp *t_kls, void* old, ptrdiff_t size, ptrdiff_t align,
                              ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error);
#else
KLS_API void *kls_temp_repush_dbg(Koliseo_Temp *t_kls, void* old, ptrdiff_t size, ptrdiff_t align,
                                  ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error, Koliseo_Loc loc);
#define kls_temp_repush(t_kls, old, size, align, old_count, new_count, errbuf) kls_temp_repush_dbg((t_kls), (old), (size), (align), (old_count), (new_count), (errbuf), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE

#define KLS_PUSH_ARR_WITH_ERR(kls, type, count, errbuf) (type*)kls_push_zero_ext((kls), sizeof(type), KLS_ALIGNOF(type), (count), (errbuf))

/**
 * Macro used to request memory for an array of type values from a Koliseo.
 */
#define KLS_PUSH_ARR(kls, type, count) KLS_PUSH_ARR_WITH_ERR((kls), type, (count), KLS_DEFAULT_PUSH_ERRBUF)

/**
 * Macro used to format a cstring into a Koliseo.
 */
#define KLS_SPRINTF(kls, fmt, ...) kls_sprintf((kls), (fmt), __VA_ARGS__)

#define KLS_PUSH_STR_WITH_ERR(kls, cstr, errbuf) KLS_PUSH_ARR_WITH_ERR((kls), char, strlen((cstr))+1, (errbuf))

/**
 * Macro to request memory for a C string from a Koliseo.
 * Notably, you still need to memcpy() the wanted data to the returned pointer.
 * @see KLS_STRDUP()
 */
#define KLS_PUSH_STR(kls, cstr) KLS_PUSH_STR_WITH_ERR((kls), (cstr), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_REPUSH_WITH_ERR(kls, old, type, old_count, new_count, errbuf) (type*)kls_repush((kls), (old), sizeof(type), KLS_ALIGNOF(type), (old_count), (new_count), (errbuf))

/**
 * Macro used to repush memory for dinamic arrays from a Koliseo.
 */
#define KLS_REPUSH(kls, old, type, old_count, new_count) KLS_REPUSH_WITH_ERR((kls), (old), type, (old_count), (new_count), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_REPUSH_T_WITH_ERR(t_kls, old, type, old_count, new_count, errbuf) (type*)kls_temp_repush((t_kls), (old), sizeof(type), KLS_ALIGNOF(type), (old_count), (new_count), (errbuf))

/**
 * Macro used to repush memory for dinamic arrays from a Koliseo_Temp.
 */
#define KLS_REPUSH_T(t_kls, old, type, old_count, new_count) KLS_REPUSH_T_WITH_ERR((t_kls), (old), type, (old_count), (new_count), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_ARR_NAMED_WITH_ERR(kls, type, count, name, desc, errbuf) KLS_PUSH_ARR_WITH_ERR((kls),type,(count), (errbuf))

/**
 * Macro used to request memory for an array of type values from a Koliseo, and assign a name and a description to the region item.
 */
#define KLS_PUSH_ARR_NAMED(kls, type, count, name, desc) KLS_PUSH_ARR_NAMED_WITH_ERR((kls),type,(count), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_STR_NAMED_WITH_ERR(kls, cstr, name, desc, errbuf) KLS_PUSH_ARR_NAMED_WITH_ERR((kls), char, strlen((cstr))+1, (name), (desc), (errbuf))

/**
 * Macro to request memory for a C string from a Koliseo, and assign a name and a description to the region item.
 * Notably, you still need to memcpy() the wanted data to the returned pointer.
 */
#define KLS_PUSH_STR_NAMED(kls, cstr, name, desc) KLS_PUSH_STR_NAMED_WITH_ERR((kls), (cstr), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_ARR_TYPED_WITH_ERR(kls, type, count, region_type, name, desc, errbuf) KLS_PUSH_ARR_WITH_ERR((kls),type,(count),(errbuf))

/**
 * Macro used to request memory for an array of type values from a Koliseo, and assign a type, a name and a description to the region item.
 */
#define KLS_PUSH_ARR_TYPED(kls, type, count, region_type, name, desc) KLS_PUSH_ARR_TYPED_WITH_ERR((kls),type,(count), (region_type), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_STR_TYPED_WITH_ERR(kls, cstr, region_type, name, desc, errbuf) KLS_PUSH_ARR_TYPED_WITH_ERR((kls), char, strlen((cstr))+1, (region_type), (name), (desc), (errbuf))

/**
 * Macro to request memory for a C string from a Koliseo, and assign a type, a name and a description to the region item.
 * Notably, you still need to memcpy() the wanted data to the returned pointer.
 */
#define KLS_PUSH_STR_TYPED(kls, cstr, region_type, name, desc) KLS_PUSH_STR_TYPED_WITH_ERR((kls), (cstr), (region_type), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_WITH_ERR(kls, type, errbuf) KLS_PUSH_ARR_WITH_ERR((kls), type, 1, (errbuf))

/**
 * Macro used to request memory from a Koliseo.
 */
#define KLS_PUSH(kls, type) KLS_PUSH_WITH_ERR((kls), type, KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_NAMED_WITH_ERR(kls, type, name, desc, errbuf) KLS_PUSH_ARR_NAMED_WITH_ERR((kls), type, 1, (name), (desc), (errbuf))

/**
 * Macro used to request memory from a Koliseo, and assign a name and a description to the region item.
 */
#define KLS_PUSH_NAMED(kls, type, name, desc) KLS_PUSH_NAMED_WITH_ERR((kls), type, (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_EX_WITH_ERR(kls, type, name, errbuf) KLS_PUSH_NAMED_WITH_ERR((kls), type, (name), KLS_STRINGIFY(type), (errbuf))

/**
 * Macro used to request memory from a Koliseo, and assign a name to the region item.
 * The description field is automatically filled with the stringized passed type.
 */
#define KLS_PUSH_EX(kls, type, name) KLS_PUSH_EX_WITH_ERR((kls), type, (name), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_TYPED_WITH_ERR(kls, type, region_type, name, desc, errbuf) KLS_PUSH_ARR_TYPED_WITH_ERR((kls), type, 1, (region_type), (name), (desc), (errbuf))

/**
 * Macro used to request memory from a Koliseo, and assign a a type, a name and a description to the region item.
 */
#define KLS_PUSH_TYPED(kls, type, region_type, name, desc) KLS_PUSH_TYPED_WITH_ERR((kls), type, (region_type), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_TYPED_EX_WITH_ERR(kls, type, region_type, name, errbuf) KLS_PUSH_TYPED_WITH_ERR((kls), type, (region_type), (name), KLS_STRINGIFY(type), (errbuf))

/**
 * Macro used to request memory from a Koliseo, and assign a type and a name to the region item.
 * The description field is automatically filled with the stringized passed type.
 */
#define KLS_PUSH_TYPED_EX(kls, type, region_type, name) KLS_PUSH_TYPED_EX_WITH_ERR((kls), type, (region_type), (name), KLS_DEFAULT_PUSH_ERRBUF)

KLS_API bool kls_clear(Koliseo * kls);
KLS_API bool kls_free(Koliseo * kls);
KLS_API void print_kls_2file(FILE * fp, const Koliseo * kls);
KLS_API void print_dbg_kls(const Koliseo * kls);
KLS_API void kls_formatSize(size_t size, char *outputBuffer, size_t bufferSize);

#ifndef KOLISEO_HAS_LOCATE
KLS_API Koliseo_Temp *kls_temp_start(Koliseo * kls);
#else
KLS_API Koliseo_Temp *kls_temp_start_dbg(Koliseo * kls, Koliseo_Loc loc);
#define kls_temp_start(kls) kls_temp_start_dbg((kls), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE
//bool kls_temp_set_conf(Koliseo_Temp* t_kls, KLS_Temp_Conf conf);
KLS_API bool kls_temp_end(Koliseo_Temp * tmp_kls);

#ifndef KOLISEO_HAS_LOCATE
KLS_API void *kls_temp_push_zero_ext(Koliseo_Temp * t_kls, ptrdiff_t size,
                                     ptrdiff_t align, ptrdiff_t count, KLS_Push_Error *error);
#else
KLS_API void *kls_temp_push_zero_ext_dbg(Koliseo_Temp * t_kls, ptrdiff_t size,
        ptrdiff_t align, ptrdiff_t count, KLS_Push_Error *error, Koliseo_Loc loc);
#define kls_temp_push_zero_ext(t_kls, size, align, count, errbuf) kls_temp_push_zero_ext_dbg((t_kls), (size), (align), (count), (errbuf), KLS_HERE)
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API char* kls_temp_vsprintf(Koliseo_Temp* kls_t, const char* fmt, va_list args);
#else
KLS_API char* kls_temp_vsprintf_dbg(Koliseo_Temp* kls_t, Koliseo_Loc loc, const char* fmt, va_list args);
#define kls_temp_vsprintf(t_kls, fmt, args) kls_temp_vsprintf_dbg((t_kls), KLS_HERE, (fmt), (args))
#endif // KOLISEO_HAS_LOCATE

#ifndef KOLISEO_HAS_LOCATE
KLS_API char* kls_temp_sprintf(Koliseo_Temp* kls_t, const char* fmt, ...);
#else
KLS_API char* kls_temp_sprintf_dbg(Koliseo_Temp* kls_t, Koliseo_Loc loc, const char* fmt, ...);
#define kls_temp_sprintf(t_kls, fmt, ...) kls_temp_sprintf_dbg((t_kls), KLS_HERE, (fmt), __VA_ARGS__)
#endif // KOLISEO_HAS_LOCATE

KLS_API void print_temp_kls_2file(FILE * fp, const Koliseo_Temp * t_kls);
KLS_API void print_dbg_temp_kls(const Koliseo_Temp * t_kls);

#define KLS_PUSH_ARR_T_WITH_ERR(kls_temp, type, count, errbuf) (type*)kls_temp_push_zero_ext((kls_temp), sizeof(type), KLS_ALIGNOF(type), (count), (errbuf))

/**
 * Macro used to request memory for an array of type values from a Koliseo_Temp.
 */
#define KLS_PUSH_ARR_T(kls_temp, type, count) KLS_PUSH_ARR_T_WITH_ERR((kls_temp), type, (count), KLS_DEFAULT_PUSH_ERRBUF)

/**
 * Macro used to format a cstring into a Koliseo_Temp.
 */
#define KLS_SPRINTF_T(kls_temp, fmt, ...) kls_temp_sprintf((kls_temp), (fmt), __VA_ARGS__)

#define KLS_PUSH_STR_T_WITH_ERR(kls_temp, cstr, errbuf) KLS_PUSH_ARR_T_WITH_ERR((kls_temp), char, strlen((cstr))+1, (errbuf))

/**
 * Macro to request memory for a C string from a Koliseo_Temp.
 * Notably, you still need to memcpy() the wanted data to the returned pointer.
 * @see KLS_STRDUP_T()
 */
#define KLS_PUSH_STR_T(kls_temp, cstr) KLS_PUSH_STR_T_WITH_ERR((kls_temp), (cstr), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_ARR_T_NAMED_WITH_ERR(kls_temp, type, count, name, desc, errbuf) KLS_PUSH_ARR_T_WITH_ERR((kls_temp),type,(count),(errbuf))

/**
 * Macro used to request memory for an array of type values from a Koliseo_Temp, and assign a name and a description to the region item.
 */
#define KLS_PUSH_ARR_T_NAMED(kls_temp, type, count, name, desc) KLS_PUSH_ARR_T_NAMED((kls_temp),type,(count), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_STR_T_NAMED_WITH_ERR(kls_temp, cstr, name, desc, errbuf) KLS_PUSH_ARR_T_NAMED_WITH_ERR((kls_temp), char, strlen((cstr))+1, (name), (desc), (errbuf))

/**
 * Macro to request memory for a C string from a Koliseo_Temp, and assign a name and a description to the region item.
 * Notably, you still need to memcpy() the wanted data to the returned pointer.
 */
#define KLS_PUSH_STR_T_NAMED(kls_temp, cstr, name, desc) KLS_PUSH_STR_T_NAMED_WITH_ERR((kls_temp), (cstr), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_ARR_T_TYPED_WITH_ERR(kls_temp, type, count, region_type, name, desc, errbuf) KLS_PUSH_ARR_T_WITH_ERR((kls_temp),type,(count),(errbuf))

/**
 * Macro used to request memory for an array of type values from a Koliseo_Temp, and assign a type, a name and a description to the region item.
 */
#define KLS_PUSH_ARR_T_TYPED(kls_temp, type, count, region_type, name, desc) KLS_PUSH_ARR_T_TYPED_WITH_ERR((kls_temp),type,(count), (region_type), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_STR_T_TYPED_WITH_ERR(kls_temp, cstr, region_type, name, desc, errbuf) KLS_PUSH_ARR_T_TYPED_WITH_ERR((kls_temp), char, strlen((cstr))+1, (region_type), (name), (desc), (errbuf))

/**
 * Macro to request memory for a C string from a Koliseo_Temp, and assign a type, a name and a description to the region item.
 * Notably, you still need to memcpy() the wanted data to the returned pointer.
 */
#define KLS_PUSH_STR_T_TYPED(kls_temp, cstr, region_type, name, desc) KLS_PUSH_STR_T_TYPED_WITH_ERR((kls_temp), (cstr), (region_type), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_T_WITH_ERR(kls_temp, type, errbuf) KLS_PUSH_ARR_T_WITH_ERR((kls_temp), type, 1, (errbuf))

/**
 * Macro used to request memory from a Koliseo_Temp.
 */
#define KLS_PUSH_T(kls_temp, type) KLS_PUSH_T_WITH_ERR((kls_temp), type, KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_T_NAMED_WITH_ERR(kls_temp, type, name, desc, errbuf) KLS_PUSH_ARR_T_NAMED_WITH_ERR((kls_temp), type, 1, (name), (desc), (errbuf))

/**
 * Macro used to request memory from a Koliseo_Temp, and assign a name and a description to the region item.
 */
#define KLS_PUSH_T_NAMED(kls_temp, type, name, desc) KLS_PUSH_T_NAMED_WITH_ERR((kls_temp), type, (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_T_EX_WITH_ERR(kls_temp, type, name, errbuf) KLS_PUSH_T_NAMED_WITH_ERR((kls_temp), type, (name), KLS_STRINGIFY(type), (errbuf))

/**
 * Macro used to request memory from a Koliseo_Temp, and assign a name to the region item.
 * The description field is automatically filled with the stringized passed type.
 */
#define KLS_PUSH_T_EX(kls_temp, type, name) KLS_PUSH_T_EX_WITH_ERR((kls_temp), type, (name), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_T_TYPED_WITH_ERR(kls_temp, type, region_type, name, desc, errbuf) KLS_PUSH_ARR_T_TYPED_WITH_ERR((kls_temp), type, 1, (region_type), (name), (desc), (errbuf))

/**
 * Macro used to request memory from a Koliseo_Temp, and assign a type, a name and a description to the region item.
 */
#define KLS_PUSH_T_TYPED(kls_temp, type, region_type, name, desc) KLS_PUSH_T_TYPED_WITH_ERR((kls_temp), type, (region_type), (name), (desc), KLS_DEFAULT_PUSH_ERRBUF)

#define KLS_PUSH_T_TYPED_EX_WITH_ERR(kls_temp, type, region_type, name, errbuf) KLS_PUSH_T_TYPED_WITH_ERR((kls_temp), type, (region_type), (name), KLS_STRINFIGY(type), (errbuf))

/**
 * Macro used to request memory from a Koliseo_Temp, and assign a type and a name to the region item.
 * The description field is automatically filled with the stringized passed type.
 */
#define KLS_PUSH_T_TYPED_EX(kls_temp, type, region_type, name) KLS_PUSH_T_TYPED_EX_WITH_ERR((kls_temp), type, (region_type), (name), KLS_DEFAULT_PUSH_ERRBUF)

#ifdef KOLISEO_HAS_EXPER

void *kls_pop(Koliseo * kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count);

/**
 * Macro used to "remove" memory as an array from a Koliseo. Rewinds the pointer by the requested type and returns a pointer to that memory before updating the Koliseo index.
 * It's up to you to copy your item somewhere else before calling any PUSH operation again, as that memory should be overwritten.
 */
#define KLS_POP_ARR(kls, type, count) (type*)kls_pop((kls), sizeof(type), KLS_ALIGNOF(type), (count))

/**
 * Macro to "remove" the memory for a C string from a Koliseo. Rewinds the pointer by the string's memory and returns a pointer to that memory before updating the Koliseo index.
 * It's up to you to copy your string somewhere else before calling any PUSH operation again, as that memory should be overwritten.
 */
#define KLS_POP_STR(kls, cstr) KLS_POP_ARR((kls), char, strlen((cstr)))

/**
 * Macro used to "remove" memory from a Koliseo. Rewinds the pointer by the requested type and returns a pointer to that memory before updating the Koliseo index.
 * It's up to you to copy your item somewhere else before calling any PUSH operation again, as that memory should be overwritten.
 */
#define KLS_POP(kls, type) KLS_POP_ARR((kls), type, 1)

KLS_API void *kls_temp_pop(Koliseo_Temp * t_kls, ptrdiff_t size, ptrdiff_t align,
                           ptrdiff_t count);

/**
 * Macro used to "remove" memory as an array from a Koliseo_Temp. Rewinds the pointer by the requested type and returns a pointer to that memory before updating the Koliseo_Temp index.
 * It's up to you to copy your item somewhere else before calling any PUSH operation again, as that memory should be overwritten.
 */
#define KLS_POP_ARR_T(kls_temp, type, count) (type*)kls_temp_pop((kls_temp), sizeof(type), KLS_ALIGNOF(type), (count))

/**
 * Macro to "remove" the memory for a C string from a Koliseo_Temp. Rewinds the pointer by the string's memory and returns a pointer to that memory before updating the Koliseo_Temp index.
 * It's up to you to copy your string somewhere else before calling any PUSH operation again, as that memory should be overwritten.
 */
#define KLS_POP_STR_T(kls_temp, cstr) KLS_POP_ARR_T((kls_temp), char, strlen((cstr)))

/**
 * Macro used to "remove" memory from a Koliseo_Temp. Rewinds the pointer by the requested type and returns a pointer to that memory before updating the Koliseo_Temp index.
 * It's up to you to copy your item somewhere else before calling any PUSH operation again, as that memory should be overwritten.
 */
#define KLS_POP_T(kls_temp, type) KLS_POP_ARR_T((kls_temp), type, 1)

KLS_API char* kls_strdup(Koliseo* kls, char* source);
KLS_API char** kls_strdup_arr(Koliseo* kls, size_t count, char** source);

/**
 * Macro to copy a C string from a source buffer to a destination buffer.
 * Unsafe, do not use.
 * Used in KLS_STRDUP() and KLS_STRDUP_T().
 * @see KLS_STRDUP()
 * @see KLS_STRDUP_T()
 */
#define KLS__STRCPY(dest, source) do {\
    strcpy((dest), (source));\
} while (0)

/*
 * Macro to dupe a C string to a passed Koliseo, returns a pointer to the allocated string.
 * Unsafe, do not use.
 * @see kls_strdup()
 */
#define KLS_STRDUP(kls, source) kls_strdup((kls), (source))

KLS_API char* kls_t_strdup(Koliseo_Temp* t_kls, char* source);
KLS_API char** kls_t_strdup_arr(Koliseo_Temp* t_kls, size_t count, char** source);

/*
 * Macro to dupe a C string to a passed Koliseo_Temp, returns a pointer to the allocated string.
 * Unsafe, do not use.
 * @see kls_t_strdup()
 */
#define KLS_STRDUP_T(t_kls, source) kls_t_strdup((t_kls), (source))

#endif // KOLISEO_HAS_EXPER

#if defined(__cplusplus)
}
#endif // __cplusplus
#endif //KOLISEO_H_
