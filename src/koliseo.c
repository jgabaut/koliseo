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
#include "koliseo.h"

#ifndef __cplusplus
KLS_Conf KLS_DEFAULT_CONF = {
    .collect_stats = false,
    .verbose_lvl = 0,
    .log_fp = NULL,
    .log_filepath = "",
    .block_while_has_temp = true,
    .allow_zerocount_push = false,
    .growable = false,
    .ignore_hook_failures = false,
    .ignore_base_align = false,
    .push_err_handler =
#ifndef KOLISEO_HAS_LOCATE
        &KLS_Push_Err_default_handler__,
#else
        &KLS_Push_Err_default_handler_dbg__,
#endif // KOLISEO_HAS_LOCATE
}; /**< Config used by any new Koliseo by default.*/
#else
KLS_Conf KLS_DEFAULT_CONF = {
    false,
    0,
    NULL,
    "",
    true,
    false,
    false,
    false,
    false,
#ifndef KOLISEO_HAS_LOCATE
    &KLS_Push_Err_default_handler__,
#else
    &KLS_Push_Err_default_handler_dbg__,
#endif // KOLISEO_HAS_LOCATE
}; /**< Config used by any new Koliseo by default.*/
#endif

#ifndef __cplusplus
KLS_Stats KLS_STATS_DEFAULT = {
    .tot_pushes = 0,
    .tot_temp_pushes = 0,
    .tot_pops = 0,
    .tot_temp_pops = 0,
    .tot_logcalls = 0,
};
#else
KLS_Stats KLS_STATS_DEFAULT = { 0, 0, 0, 0, 0, };
#endif

#if KLS_USE_DEFAULT_PUSH_ERRBUF
KLS_THREAD_LOCAL KLS_Push_Error kls__default_errbuf;

KLS_Push_Error kls_last_error(void)
{
    return kls__default_errbuf;
}

const char* kls_last_error_to_string(void)
{
    return kls_push_error_to_string(kls_last_error());
}
#endif // KLS_USE_DEFAULT_PUSH_ERRBUF

/**
 * Returns the constant string representing a KLS_Push_Error.
 * @param e The KLS_Push_Error to match.
 * @return Corresponding string from kls_push_error_strings.
 */
const char* kls_push_error_to_string(KLS_Push_Error e)
{
    assert(e >= 0 && e < KLS_PUSH_ERROR_TOTAL_ERRORS);
    switch (e) {
    case KLS_PUSH_OK:
        return "Success";
    case KLS_PUSH_NULL:
        return "Koliseo was NULL";
    case KLS_PUSH_SIZE_LT1:
        return "Size <1";
    case KLS_PUSH_ALIGN_LT1:
        return "Align <1";
    case KLS_PUSH_ALIGN_NOT_POW2:
        return "Align not power of 2";
    case KLS_PUSH_OVERALIGNED:
        return "Requested align > buffer alignment";
    case KLS_PUSH_NEGATIVE_COUNT:
        return "Negative count";
    case KLS_PUSH_ZEROCOUNT:
        return "Zero count";
    case KLS_PUSH_WITH_TEMP_ACTIVE:
        return "Push with active temp session";
    case KLS_PUSH_PTRDIFF_MAX:
        return "PTRDIFF_MAX violation";
    case KLS_PUSH_OOM:
        return "Out of memory";
    case KLS_REPUSH_FOREIGN_POINTER:
        return "Foreign pointer";
    case KLS_REPUSH_NEGATIVE_OLD_COUNT:
        return "Negative old_count";
    case KLS_REPUSH_NEGATIVE_NEW_COUNT:
        return "Negative new_count";
    case KLS_REPUSH_SHRINK:
        return "Old count <= new_count";
    default:
        return "Unknown error";
    }
}

static bool kls_set_conf(Koliseo * kls, KLS_Conf conf);	//Declare function used internally by kls_new() and kls_new_conf()

/**
 * Returns the constant string representing current version for Koliseo.
 * @return A constant string in MAJOR-MINOR-PATCH format for current Koliseo version.
 */
const char *string_koliseo_version(void)
{
    return KOLISEO_API_VERSION_STRING;
}

/**
 * Returns the constant int representing current version for Koliseo.
 * @return A constant int in numeric format for current Koliseo version.
 */
int int_koliseo_version(void)
{
    return KOLISEO_API_VERSION_INT;
}

#if defined(__SANITIZE_ADDRESS__)
#include <sanitizer/asan_interface.h>
#define KLS_ASAN_POISON(addr, size)   __asan_poison_memory_region((addr), (size))
#define KLS_ASAN_UNPOISON(addr, size) __asan_unpoison_memory_region((addr), (size))
#else
#define KLS_ASAN_POISON(addr, size)   ((void)0)
#define KLS_ASAN_UNPOISON(addr, size) ((void)0)
#endif // __SANITIZE_ADDRESS__

#ifndef KOLISEO_HAS_LOCATE
void KLS_Push_Err_default_handler__(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name)
#else
void KLS_Push_Err_default_handler_dbg__(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name, Koliseo_Loc loc)
#endif
{
    assert(kls);
    assert(caller_name);
    switch (error) {
    case KLS_PUSH_OK: {
        assert(false);
        return;
    }
    break;
    case KLS_PUSH_NULL: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): NULL input.\n",
                caller_name);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): NULL input.\n",
                KLS_Loc_Arg(loc),
                caller_name);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_SIZE_LT1: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): size [%td] was < 1.\n",
                caller_name,
                size);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): size [%td] was < 1.\n",
                KLS_Loc_Arg(loc),
                caller_name,
                size);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_ALIGN_LT1: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): align [%td] was < 1.\n",
                caller_name,
                align);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): align [%td] was < 1.\n",
                KLS_Loc_Arg(loc),
                caller_name,
                align);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_ALIGN_NOT_POW2: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): align [%td] was not a power of 2.\n",
                caller_name,
                align);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): align [%td] was not a power of 2.\n",
                KLS_Loc_Arg(loc),
                caller_name,
                align);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_OVERALIGNED: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): align [%td] is greater than buffer alignment [%td].\n",
                caller_name,
                align,
                kls->base_align);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): align [%td] is greater than buffer alignment [%td].\n",
                KLS_Loc_Arg(loc),
                caller_name,
                align,
                kls->base_align);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_NEGATIVE_COUNT: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): count [%td] was < 0.\n",
                caller_name,
                count);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): count [%td] was < 0.\n",
                KLS_Loc_Arg(loc),
                caller_name,
                count);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_ZEROCOUNT: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): Doing a zero-count push. size [%td] padding [%td] available [%td].\n",
                caller_name,
                size, padding, available);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): Doing a zero-count push. size [%td] padding [%td] available [%td].\n",
                KLS_Loc_Arg(loc),
                caller_name,
                size, padding, available);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_WITH_TEMP_ACTIVE: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo has an open Koliseo_Temp session.\n", caller_name);
#else
        fprintf(stderr, "[ERROR] " KLS_Loc_Fmt "[%s()]: Passed Koliseo has an open Koliseo_Temp session.\n", KLS_Loc_Arg(loc), caller_name);
        kls_log(kls, "ERROR", KLS_Loc_Fmt "[%s()]: Passed Koliseo has an open Koliseo_Temp session.", KLS_Loc_Arg(loc), caller_name);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_PUSH_PTRDIFF_MAX: {
#ifndef _WIN32
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): count [%td] was bigger than PTRDIFF_MAX/size [%li].\n",
                caller_name,
                count, PTRDIFF_MAX / size);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): count [%td] was bigger than PTRDIFF_MAX/size [%li].\n",
                KLS_Loc_Arg(loc),
                caller_name,
                count, PTRDIFF_MAX / size);
#endif // KOLISEO_HAS_LOCATE
#else
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): count [%td] was bigger than PTRDIFF_MAX/size [%lli].\n",
                caller_name,
                count, PTRDIFF_MAX / size);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): count [%td] was bigger than PTRDIFF_MAX/size [%lli].\n",
                KLS_Loc_Arg(loc),
                caller_name,
                count, PTRDIFF_MAX / size);
#endif // KOLISEO_HAS_LOCATE
#endif // _WIN32
    }
    break;
    case KLS_PUSH_OOM: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): Out of memory. size*count [%td] was bigger than available-padding [%td].\n",
                caller_name,
                size * count, available - padding);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): Out of memory. size*count [%td] was bigger than available-padding [%td].\n",
                KLS_Loc_Arg(loc),
                caller_name,
                size * count, available - padding);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_REPUSH_FOREIGN_POINTER: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): Passed pointer does not belong to this Koliseo.\n",
                caller_name);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): Passed pointer does not belong to this Koliseo.\n",
                KLS_Loc_Arg(loc),
                caller_name);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_REPUSH_NEGATIVE_OLD_COUNT: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): old_count [%td] was < 0.\n",
                caller_name,
                count);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): old_count [%td] was < 0.\n",
                KLS_Loc_Arg(loc),
                caller_name,
                count);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_REPUSH_NEGATIVE_NEW_COUNT: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): new_count [%td] was < 0.\n",
                caller_name,
                count);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): new_count [%td] was < 0.\n",
                KLS_Loc_Arg(loc),
                caller_name,
                count);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    case KLS_REPUSH_SHRINK: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): old_count <= new_count.\n",
                caller_name);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): old_count <= new_count.\n",
                KLS_Loc_Arg(loc),
                caller_name);
#endif // KOLISEO_HAS_LOCATE
    }
    break;
    default: {
        assert(false);
        fprintf(stderr, "[KLS] %s(): unexpected error code [%i]\n", __func__, error);
        return;
    }
    break;
    }
}

/**
 * Used to prepare a KLS_Conf.
 * Passes custom error handlers for errors in push calls.
 * @see KLS_Conf
 */
KLS_Conf kls_conf_init_handled(bool collect_stats, int verbose_lvl, bool block_while_has_temp, bool allow_zerocount_push, bool growable, bool ignore_hook_failures, bool ignore_base_align, FILE* log_fp, const char* log_filepath, KLS_Push_Err_Handler push_err_handler)
{
    KLS_Conf res = KLS_DEFAULT_CONF;
    res.collect_stats = collect_stats;
    res.verbose_lvl = verbose_lvl;
    res.block_while_has_temp = block_while_has_temp;
    res.allow_zerocount_push = allow_zerocount_push;
    res.growable = growable;
    res.ignore_hook_failures = ignore_hook_failures;
    res.ignore_base_align = ignore_base_align;
    res.log_fp = log_fp;
    res.log_filepath = log_filepath;

    if (push_err_handler != NULL) {
        res.push_err_handler = push_err_handler;
    } else {
#ifndef KOLISEO_HAS_LOCATE
        res.push_err_handler = &KLS_Push_Err_default_handler__;
#else
        res.push_err_handler = &KLS_Push_Err_default_handler_dbg__;
#endif // KOLISEO_HAS_LOCATE
    }

    return res;
}

/**
 * Used to prepare a KLS_Conf.
 * @see KLS_Conf
 */
KLS_Conf kls_conf_init(bool collect_stats, int verbose_lvl, bool block_while_has_temp, bool allow_zerocount_push, bool growable, bool ignore_hook_failures, bool ignore_base_align, FILE* log_fp, const char* log_filepath)
{
    return kls_conf_init_handled(collect_stats, verbose_lvl, block_while_has_temp, allow_zerocount_push, growable, ignore_hook_failures, ignore_base_align, log_fp, log_filepath, KLS_DEFAULT_ERR_HANDLER);
}

/**
 * Used to prepare a KLS_Alloc_Strat from a buffer.
 * Sets align to 0, meaning that kls__deduce_align() will be used.
 * Should not be used on wonky platforms.
 * @see KLS_Alloc_Strat
 * @see kls__deduce_align
 */
KLS_Alloc_Strat kls_alloc_strat_buf(char* buf)
{
    return kls_alloc_strat_buf_ex(buf, 0);
}

/**
 * Used to prepare a KLS_Alloc_Strat from a buffer.
 * @see KLS_Alloc_Strat
 */
KLS_Alloc_Strat kls_alloc_strat_buf_ex(char* buf, ptrdiff_t align)
{
#ifndef __cplusplus
    return KLS_CLIT(KLS_Alloc_Strat) {
        .mode = KLS_ALLOC_MODE_MEM,
        .func = KLS_CLIT(KLS_Alloc_Func_Meta) {
            .alloc_func = NULL,
            .free_func = NULL,
            .owning = false,
        },
        .mem = buf,
        .align = align,
    };
#else
    return KLS_CLIT(KLS_Alloc_Strat) {
        KLS_ALLOC_MODE_MEM,
        KLS_CLIT(KLS_Alloc_Func_Meta) {
            NULL,
            NULL,
            false,
        },
        buf,
        align,
    };
#endif
}

/**
 * Used to prepare a KLS_Alloc_Strat from a KLS_Alloc_Func_Meta.
 * Sets align to 0, meaning that kls__deduce_align() will be used.
 * Should not be used on wonky platforms.
 * @see KLS_Alloc_Strat
 * @see KLS_Alloc_Func_Meta
 * @see kls__deduce_align
 */
KLS_Alloc_Strat kls_alloc_strat_func(KLS_Alloc_Func_Meta meta)
{
    return kls_alloc_strat_func_ex(meta, 0);
}

/**
 * Used to prepare a KLS_Alloc_Strat from a KLS_Alloc_Func_Meta.
 * @see KLS_Alloc_Strat
 * @see KLS_Alloc_Func_Meta
 */
KLS_Alloc_Strat kls_alloc_strat_func_ex(KLS_Alloc_Func_Meta meta, ptrdiff_t align)
{
#ifndef __cplusplus
    return KLS_CLIT(KLS_Alloc_Strat) {
        .mode = KLS_ALLOC_MODE_FUNC,
        .func = meta,
        .mem = NULL,
        .align = align,
    };
#else
    return KLS_CLIT(KLS_Alloc_Strat) {
        KLS_ALLOC_MODE_FUNC,
        meta,
        NULL,
        align,
    };
#endif
}

/**
 * Prints enabled Koliseo features to stderr.
 */
void kls_dbg_features(void)
{
#ifdef KOLISEO_HAS_LOCATE
    bool kls_locate = true;
#else
    bool kls_locate = false;
#endif
#if KLS_USE_DEFAULT_PUSH_ERRBUF
    bool kls_default_push_errbuf = true;
#else
    bool kls_default_push_errbuf = false;
#endif
#ifdef KLS_DEBUG_CORE
    bool kls_debug = true;
#else
    bool kls_debug = false;
#endif
#ifdef KLS_PARANOID
    bool kls_paranoid = true;
#else
    bool kls_paranoid = false;
#endif
#ifdef KOLISEO_HAS_EXPER
    bool kls_exper = true;
#else
    bool kls_exper = false;
#endif
    bool features[5] = {
        kls_debug,
        kls_locate,
        kls_default_push_errbuf,
        kls_paranoid,
        kls_exper,
    };
    int total_enabled = 0;
    for (int i=0; i<5; i++) {
        if (features[i]) {
            total_enabled += 1;
        }
    }
    fprintf(stderr, "[KLS]    Enabled features: {");
    if (total_enabled == 0) {
        fprintf(stderr, "none}\n");
        return;
    } else {
        if (kls_debug) {
            fprintf(stderr, "debug%s", (total_enabled > 1 ? ", " : ""));
            total_enabled -= 1;
        }
        if (kls_locate) {
            fprintf(stderr, "locate%s", (total_enabled > 1 ? ", " : ""));
            total_enabled -= 1;
        }
        if (kls_default_push_errbuf) {
            fprintf(stderr, "default_push_errbuf%s", (total_enabled > 1 ? ", " : ""));
            total_enabled -= 1;
        }
        if (kls_paranoid) {
            fprintf(stderr, "paranoid%s", (total_enabled > 1 ? ", " : ""));
            total_enabled -= 1;
        }
        if (kls_exper) {
            fprintf(stderr, "exper");
        }
        fprintf(stderr, "}\n");
    }
}

/**
 * Returns the current offset (position of pointer bumper) for the passed Koliseo.
 * @param kls The Koliseo at hand.
 * @return A ptrdiff_t value for current position.
 */
ptrdiff_t kls_get_pos(const Koliseo *kls)
{
    assert(kls);
    return kls->offset;
}

/**
 * Returns the size of buffer for the passed Koliseo.
 * @param kls The Koliseo at hand.
 * @return A ptrdiff_t value for buffer size.
 */
ptrdiff_t kls_get_size(const Koliseo * kls)
{
    assert(kls);
    return kls->size;
}

/**
 * Returns the available size of buffer for the passed Koliseo.
 * @param kls The Koliseo at hand.
 * @return A ptrdiff_t value for available buffer size.
 */
ptrdiff_t kls_get_available(const Koliseo * kls)
{
    assert(kls);
    assert(kls->size >= kls->offset);
    return kls->size - kls->offset;
}

/**
 * Returns the alignment of the backing buffer.
 * @param kls The Koliseo at hand.
 * @return A ptrdiff_t value for alignment of backing buffer.
 */
ptrdiff_t kls_get_base_align(const Koliseo * kls)
{
    assert(kls);
    return kls->base_align;
}

/**
 * Returns wether the passed Koliseo has an active Koliseo_Temp session.
 * @param kls The Koliseo at hand.
 * @return A bool value for Koliseo_Temp session open status
 */
bool kls_has_temp(const Koliseo * kls)
{
    assert(kls);
    return kls->has_temp;
}

/**
 * Handles a KLS_Push_Result.
 * Internal, not intended for ordinary usage. Exposed for extension implementations.
 * @param kls The Koliseo on which the push was performed.
 * @param r The KLS_Push_Result to handle.
 * @param size The size arg of the push call.
 * @param align The align arg of the push call.
 * @param count The count arg of the push call.
 * @param padding The padding calculated by the push call.
 * @param caller_name The caller name of the push call.
 * @return The pointer field of the KLS_Push_Result (may be NULL), or calls error handlers / goes to exit() on errors.
 */
#ifndef KOLISEO_HAS_LOCATE
void* kls__handle_push_result(Koliseo* kls, KLS_Push_Result r, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t padding, const char* caller_name)
#else
void* kls__handle_push_result_dbg(Koliseo* kls, KLS_Push_Result r, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t padding, const char* caller_name, Koliseo_Loc loc)
#endif
{
    if (!kls) {
        KLS_PANIC();
        return NULL;
    }
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
    if (r.error) {
        const ptrdiff_t available = current->size - current->offset;
        assert(!r.p);
        if (current->conf.push_err_handler) {
#ifndef KOLISEO_HAS_LOCATE
            current->conf.push_err_handler(current, available, padding, size, align, count, r.error, caller_name);

#else
            current->conf.push_err_handler(current, available, padding, size, align, count, r.error, caller_name, loc);
#endif
            KLS_PANIC();
            // Returning NULL after this
        } else {
            // We default to our internal returning handler
#ifndef KOLISEO_HAS_LOCATE
            KLS_Push_Err_default_handler__(current, available, padding, size, align, count, r.error, caller_name);
#else
            KLS_Push_Err_default_handler_dbg__(current, available, padding, size, align, count, r.error, caller_name, loc);
#endif
            KLS_PANIC();
            // Returning NULL after this
        }
    }
    return r.p;
}

/**
 * Logs a message to the log_fp FILE field of the passed Koliseo pointer, if its conf.verbose_lvl is >0.
 * @param kls The Koliseo pointer hosting the log_fp FILE pointer.
 * @param tag Tag for a message.
 * @param format The message format string.
 */
void kls_log(Koliseo *kls, const char *tag, const char *format, ...)
{
    if (kls == NULL) {
        fprintf(stderr, "[KLS]    %s(): Passed kls was NULL.\n", __func__);
        return;
    }
    if (kls->conf.verbose_lvl > 0) {
        va_list args;
        FILE *fp = kls->conf.log_fp;
        va_start(args, format);
        if (fp == NULL) {
            fprintf(stderr,
                    "[KLS]    %s(): Failed opening file to print logs.\n",
                    __func__);
        } else {
            time_t now = time(0);
            const struct tm *mytime = localtime(&now);
            char timeheader[500];
            if (strftime(timeheader, sizeof timeheader, "%X", mytime)) {
                fprintf(fp, "[%-10.10s] [%s] [", tag, timeheader);
                vfprintf(fp, format, args);
                fprintf(fp, "]\n");
            }
        }
        va_end(args);
    }
}

/**
 * Determines the largest power-of-two alignment satisfied by the
 * given pointer address, using its integer representation.
 *
 * This relies on the platform representing pointers in a way that
 * makes their least significant integer bits correspond to address
 * alignment. This is common on conventional flat-address platforms,
 * but is not guaranteed by the C standard.
 *
 * @param buf Pointer to the memory address to inspect. Must not be NULL.
 * @return Largest power-of-two alignment satisfied by the address,
 *         or 1 if UINTPTR_MAX is not defined.
 * @note The result describes the actual address alignment, not
 *       necessarily the alignment originally requested during allocation.
 * @note The caller use the KLS_Alloc_Strat.align to provide an explicit
 *       alignment on platforms where pointer-to-integer conversion does not
 *       preserve address alignment information.
 */
ptrdiff_t kls__deduce_align(const char* buf)
{
    assert(buf);
#ifdef UINTPTR_MAX
    uintptr_t p = (uintptr_t)buf;
    if (p == 0) return 1;
    uintptr_t a = p & (uintptr_t)(0 - p);
    if (a > PTRDIFF_MAX) {
        return 1;
    }
    return (ptrdiff_t)a;
#else
    return 1;
#endif
}

/**
 * Takes a ptrdiff_t size and an allocation strategy.
 * Additional arguments are for extensions.
 * Sets the KLS_Conf field to KLS_DEFAULT_CONF.
 * Sets the fields with appropriate values if memory allocation was successful, goes to exit() otherwise.
 * @param size The size for Koliseo buffer.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @return A pointer to the initialised Koliseo struct.
 * @see Koliseo
 * @see Koliseo_Temp
 * @see KLS_DEFAULT_CONF
 * @see KLS_Hooks
 * @see kls_new()
 * @see kls_temp_start()
 * @see kls_temp_end()
 */
#ifndef KOLISEO_HAS_LOCATE
Koliseo *kls_new_alloc_ext(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Hooks ext_handlers, void* user)
#else
Koliseo *kls_new_alloc_ext_dbg(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Hooks ext_handlers, void* user, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    if (size < (ptrdiff_t)sizeof(Koliseo)) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[ERROR]    at %s():  invalid requested kls size (%td). Min accepted is: (%td).\n",
                __func__, size, (ptrdiff_t)sizeof(Koliseo));
#else
        fprintf(stderr,
                "[ERROR] " KLS_Loc_Fmt "%s():  invalid requested kls size (%td). Min accepted is: (%td).\n",
                KLS_Loc_Arg(loc), __func__, size, (ptrdiff_t)sizeof(Koliseo));
#endif // KOLISEO_HAS_LOCATE
        //TODO Is it better to abort the program?
        return NULL;
    }
    void *p = NULL;
    switch (alloc_strat.mode) {
    case KLS_ALLOC_MODE_FUNC: {
        if (alloc_strat.align < 0) {
#ifndef KOLISEO_HAS_LOCATE
            fprintf(stderr,
                    "[ERROR]    at %s():  invalid buffer alignment (%td): < 0.\n",
                    __func__, alloc_strat.align);
#else
            fprintf(stderr,
                    "[ERROR] " KLS_Loc_Fmt "%s():  invalid buffer alignment (%td): < 0.\n",
                    KLS_Loc_Arg(loc), __func__, alloc_strat.align);
#endif // KOLISEO_HAS_LOCATE
            return NULL;
        }
        if (!alloc_strat.func.alloc_func) {
#ifndef KOLISEO_HAS_LOCATE
            fprintf(stderr,
                    "[ERROR]    at %s():  NULL allocation func.\n", __func__);
#else
            fprintf(stderr,
                    "[ERROR] " KLS_Loc_Fmt "%s():  NULL allocation func.\n", KLS_Loc_Arg(loc), __func__);
#endif // KOLISEO_HAS_LOCATE
            return NULL;
        }
        if (alloc_strat.func.owning && !alloc_strat.func.free_func) {
#ifndef KOLISEO_HAS_LOCATE
            fprintf(stderr,
                    "[ERROR]    at %s():  NULL free func for owning alloc.\n", __func__);
#else
            fprintf(stderr,
                    "[ERROR] " KLS_Loc_Fmt "%s():  NULL free func for owning alloc.\n", KLS_Loc_Arg(loc), __func__);
#endif // KOLISEO_HAS_LOCATE
            return NULL;
        }
        p = alloc_strat.func.alloc_func(size);
    }
    break;
    case KLS_ALLOC_MODE_MEM: {
        if (alloc_strat.align < 0) {
#ifndef KOLISEO_HAS_LOCATE
            fprintf(stderr,
                    "[ERROR]    at %s():  invalid buffer alignment (%td): < 0.\n",
                    __func__, alloc_strat.align);
#else
            fprintf(stderr,
                    "[ERROR] " KLS_Loc_Fmt "%s():  invalid buffer alignment (%td): < 0.\n",
                    KLS_Loc_Arg(loc), __func__, alloc_strat.align);
#endif // KOLISEO_HAS_LOCATE
            return NULL;
        }
        if (!alloc_strat.mem) {
#ifndef KOLISEO_HAS_LOCATE
            fprintf(stderr,
                    "[ERROR]    at %s():  NULL buffer for non-owning alloc.\n", __func__);
#else
            fprintf(stderr,
                    "[ERROR] " KLS_Loc_Fmt "%s():  NULL buffer for non-owning alloc.\n", KLS_Loc_Arg(loc), __func__);
#endif // KOLISEO_HAS_LOCATE
            return NULL;
        }
        p = alloc_strat.mem;
    }
    break;
    default: {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[ERROR]    at %s():  invalid allocation strat mode (%i).\n",
                __func__, alloc_strat.mode);
#else
        fprintf(stderr,
                "[ERROR] " KLS_Loc_Fmt "%s():  invalid allocation strat mode (%i).\n",
                KLS_Loc_Arg(loc),
                __func__, alloc_strat.mode);
#endif // KOLISEO_HAS_LOCATE
        //TODO Is it better to abort the program?
        return NULL;
    }
    break;
    }
    if (p) {
        //sprintf(msg,"Allocated (%li) for new KLS.",size);
        //kls_log("KLS",msg);
        char h_size[200];
        kls_formatSize(size, h_size, sizeof(h_size));
        Koliseo *kls = (Koliseo*)p;
        if (alloc_strat.align == 0) {
            kls->base_align = kls__deduce_align((const char*)kls);
        } else {
            const ptrdiff_t align = alloc_strat.align;
            if (! ((align & (align - 1)) == 0)) {
#ifndef KOLISEO_HAS_LOCATE
                fprintf(stderr,
                        "[ERROR]    at %s():  invalid buffer alignment (%td): not power of 2.\n",
                        __func__, align);
#else
                fprintf(stderr,
                        "[ERROR] " KLS_Loc_Fmt "%s():  invalid buffer alignment (%td): not power of 2.\n",
                        KLS_Loc_Arg(loc), __func__, align);
#endif // KOLISEO_HAS_LOCATE
                if (alloc_strat.mode == KLS_ALLOC_MODE_FUNC && alloc_strat.func.owning) {
                    assert(alloc_strat.func.free_func);
                    alloc_strat.func.free_func(p);
                }
                return NULL;
            }
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
            const ptrdiff_t deduced = kls__deduce_align((const char*)kls);
            if (deduced < align) {
#ifndef KOLISEO_HAS_LOCATE
                fprintf(stderr,
                        "[ERROR]    at %s():  invalid buffer alignment (%td): less than promised (%td).\n",
                        __func__, deduced, align);
#else
                fprintf(stderr,
                        "[ERROR] " KLS_Loc_Fmt "%s():  invalid buffer alignment (%td): less than promised (%td).\n",
                        KLS_Loc_Arg(loc), __func__, deduced, align);
#endif // KOLISEO_HAS_LOCATE
                if (alloc_strat.mode == KLS_ALLOC_MODE_FUNC && alloc_strat.func.owning) {
                    assert(alloc_strat.func.free_func);
                    alloc_strat.func.free_func(p);
                }
                return NULL;
            }
#endif
            kls->base_align = align;
        }
        kls->size = size;
        kls->offset = sizeof(*kls);
        kls->prev_offset = kls->offset;
        kls->has_temp = false;
        kls->t_kls = NULL;
        if (!kls_set_conf(kls, KLS_DEFAULT_CONF)) {
#ifndef KOLISEO_HAS_LOCATE
            fprintf(stderr,
                    "[ERROR] [%s()]: Failed to set config for new Koliseo.\n",
                    __func__);
#else
            fprintf(stderr, "[KLS] " KLS_Loc_Fmt "[%s()]: Failed to set config for new Kolisoe.\n", KLS_Loc_Arg(loc), __func__);
#endif // KOLISEO_HAS_LOCATE
            return NULL;
        }
        kls->stats = KLS_STATS_DEFAULT;
        kls->conf.log_fp = stderr;

        KLS_ASAN_POISON((char*)kls + kls->offset, kls->size - kls->offset);

        kls->hooks = ext_handlers;
        if (user) {
            kls->extension_data = user;
        } else {
            kls->extension_data = NULL;
        }
        kls->alloc_strat = alloc_strat;
        kls->next = NULL;
#ifdef KLS_DEBUG_CORE
        kls_log(kls, "KLS", "API Level { %i } ->  Allocated (%s) for new KLS.",
                int_koliseo_version(), h_size);
        kls_log(kls, "KLS", "KLS offset: { %p }.", kls);
        kls_log(kls, "KLS", "Allocation begin offset: { %p }.",
                kls + kls->offset);
#endif

        if (kls->hooks.on_new != NULL) {
            // Call on_new extension
            if (!kls->hooks.on_new(kls)) {
                fprintf(stderr, "[ERROR]    [%s()]:  on_new handler failed.\n", __func__);
                if (!kls->conf.ignore_hook_failures) return NULL;
            }
        }
    } else {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr, "[KLS] Failed %s() call.\n", __func__);
#else
        fprintf(stderr, "[KLS] " KLS_Loc_Fmt "Failed %s() call.\n", KLS_Loc_Arg(loc), __func__);
#endif // KOLISEO_HAS_LOCATE
        return NULL;
    }
#ifdef KLS_DEBUG_CORE
    Koliseo *kls_ref = (Koliseo*)p;
    if (kls_ref->conf.verbose_lvl > 0) {
        print_kls_2file(kls_ref->conf.log_fp, (const Koliseo*)p);
    }
#endif
    return (Koliseo*)p;
}

/**
 * Takes a ptrdiff_t size and an allocation strategy.
 * Sets the KLS_Conf field to KLS_DEFAULT_CONF.
 * Sets the fields with appropriate values if memory allocation was successful, goes to exit() otherwise.
 * @param size The size for Koliseo buffer.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @return A pointer to the initialised Koliseo struct.
 * @see Koliseo
 * @see Koliseo_Temp
 * @see KLS_DEFAULT_CONF
 * @see kls_new()
 * @see kls_temp_start()
 * @see kls_temp_end()
 */
#ifndef KOLISEO_HAS_LOCATE
Koliseo *kls_new_alloc(ptrdiff_t size, KLS_Alloc_Strat alloc_strat)
#else
Koliseo *kls_new_alloc_dbg(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
#ifndef KOLISEO_HAS_LOCATE
    return kls_new_alloc_ext(size, alloc_strat, KLS_DEFAULT_HOOKS, KLS_DEFAULT_EXTENSION_DATA);
#else
    return kls_new_alloc_ext_dbg(size, alloc_strat, KLS_DEFAULT_HOOKS, KLS_DEFAULT_EXTENSION_DATA, loc);
#endif // KOLISEO_HAS_LOCATE
}

/**
 * Takes a ptrdiff_t size.
 * Allocates the backing memory for a Koliseo.
 * Sets the KLS_Conf field to KLS_DEFAULT_CONF.
 * Sets the fields with appropriate values if memory allocation was successful, goes to exit() otherwise.
 * @param size The size for Koliseo buffer.
 * @return A pointer to the initialised Koliseo struct.
 * @see Koliseo
 * @see Koliseo_Temp
 * @see KLS_DEFAULT_CONF
 * @see kls_new_alloc()
 */
Koliseo *kls_new(ptrdiff_t size)
{
    return kls_new_alloc(size, KLS_DEFAULT_ALLOC_STRAT);
}

/**
 * Takes a ptrdiff_t size, a KLS_Conf to configure the new Koliseo, an allocation strategy.
 * Additional arguments are for extensions.
 * Calls kls_new_alloc() to initialise the Koliseo, then calls kls_set_conf() to update the config.
 * Returns the new Koliseo.
 * @param size The size for Koliseo buffer.
 * @param conf The KLS_Conf for the new Koliseo.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see KLS_DEFAULT_CONF
 * @see kls_new_alloc_ext()
 * @see kls_set_conf()
 */
Koliseo *kls_new_conf_alloc_ext(ptrdiff_t size, KLS_Conf conf, KLS_Alloc_Strat alloc_strat, KLS_Hooks ext_handlers, void* user)
{
    Koliseo *k = kls_new_alloc_ext(size, alloc_strat, ext_handlers, user);
    bool conf_res = kls_set_conf(k, conf);
    if (!conf_res) {
        fprintf(stderr,
                "[ERROR] [%s()]: Failed to set config for new Koliseo.\n",
                __func__);
        return NULL;
    }
    return k;
}

/**
 * Takes a ptrdiff_t size, a KLS_Conf to configure the new Koliseo, an allocation strategy.
 * Additional arguments are for extensions.
 * Calls kls_new_alloc() to initialise the Koliseo, then calls kls_set_conf() to update the config.
 * Returns the new Koliseo.
 * @param size The size for Koliseo buffer.
 * @param conf The KLS_Conf for the new Koliseo.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see KLS_DEFAULT_CONF
 * @see kls_new_alloc()
 * @see kls_set_conf()
 */
Koliseo *kls_new_conf_alloc(ptrdiff_t size, KLS_Conf conf, KLS_Alloc_Strat alloc_strat)
{
    return kls_new_conf_alloc_ext(size, conf, alloc_strat, KLS_DEFAULT_HOOKS, KLS_DEFAULT_EXTENSION_DATA);
}

/**
 * Takes a ptrdiff_t size and a KLS_Conf to configure the new Koliseo.
 * Additional arguments are for extensions.
 * Returns the new Koliseo.
 * @param size The size for Koliseo buffer.
 * @param conf The KLS_Conf for the new Koliseo.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see KLS_DEFAULT_CONF
 * @see kls_new_alloc_ext()
 */
Koliseo *kls_new_conf_ext(ptrdiff_t size, KLS_Conf conf, KLS_Hooks ext_handlers, void* user)
{
    return kls_new_conf_alloc_ext(size, conf, KLS_DEFAULT_ALLOC_STRAT, ext_handlers, user);
}

/**
 * Takes a ptrdiff_t size and a KLS_Conf to configure the new Koliseo.
 * Returns the new Koliseo.
 * @param size The size for Koliseo buffer.
 * @param conf The KLS_Conf for the new Koliseo.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see KLS_DEFAULT_CONF
 * @see kls_new_alloc_ext()
 */
Koliseo *kls_new_conf(ptrdiff_t size, KLS_Conf conf)
{
    return kls_new_conf_alloc(size, conf, KLS_DEFAULT_ALLOC_STRAT);
}

/**
 * Takes a ptrdiff_t size, a filepath for the trace output file, an allocation strategy.
 * Additional arguments are for extensions.
 * Returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a traced Koliseo, logging to the passed filepath.
 * @param size The size for Koliseo buffer.
 * @param output_path The filepath for log output.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @param push_err_handler The error handler for errors in push calls.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf_alloc_ext()
 */
Koliseo *kls_new_traced_alloc_handled_ext(ptrdiff_t size, const char *output_path, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handler, KLS_Hooks ext_handlers, void* user)
{

#ifndef KLS_DEBUG_CORE
    fprintf(stderr,
            "[WARN]    %s(): KLS_DEBUG_CORE is not defined. No tracing allowed.\n",
            __func__);
#endif
    KLS_Conf k = KLS_DEFAULT_CONF;
    k.collect_stats = true;
    k.verbose_lvl = 1;
    k.log_filepath = output_path;
    k
#ifndef KOLISEO_HAS_LOCATE
    .push_err_handler = (push_err_handler != NULL ? push_err_handler : &KLS_Push_Err_default_handler__);
#else
    .push_err_handler = (push_err_handler != NULL ? push_err_handler : &KLS_Push_Err_default_handler_dbg__);
#endif // KOLISEO_HAS_LOCATE
    return kls_new_conf_alloc_ext(size, k, alloc_strat, ext_handlers, user);
}

/**
 * Takes a ptrdiff_t size, a filepath for the trace output file, an allocation strategy.
 * Returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a traced Koliseo, logging to the passed filepath.
 * @param size The size for Koliseo buffer.
 * @param output_path The filepath for log output.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @param push_err_handler The error handler for errors in push calls.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf_alloc()
 */
Koliseo *kls_new_traced_alloc_handled(ptrdiff_t size, const char *output_path, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handler)
{
    return kls_new_traced_alloc_handled_ext(size, output_path, alloc_strat, push_err_handler, KLS_DEFAULT_HOOKS, KLS_DEFAULT_EXTENSION_DATA);
}

/**
 * Takes a ptrdiff_t size and a filepath for the trace output file.
 * Additional arguments are for extensions.
 * Returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a traced Koliseo, logging to the passed filepath.
 * @param size The size for Koliseo buffer.
 * @param output_path The filepath for log output.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf_alloc()
 */
Koliseo *kls_new_traced_ext(ptrdiff_t size, const char *output_path, KLS_Hooks ext_handlers, void* user)
{
    return kls_new_traced_alloc_handled_ext(size, output_path, KLS_DEFAULT_ALLOC_STRAT, KLS_DEFAULT_ERR_HANDLER, ext_handlers, user);
}

/**
 * Takes a ptrdiff_t size, a filepath for the trace output file, an allocation strategy.
 * Returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a traced Koliseo, logging to the passed filepath.
 * @param size The size for Koliseo buffer.
 * @param output_path The filepath for log output.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf_alloc()
 */
Koliseo *kls_new_traced_alloc(ptrdiff_t size, const char *output_path, KLS_Alloc_Strat alloc_strat)
{
    return kls_new_traced_alloc_handled(size, output_path, alloc_strat, KLS_DEFAULT_ERR_HANDLER);
}

/**
 * Takes a ptrdiff_t size and a filepath for the trace output file.
 * Returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a traced Koliseo, logging to the passed filepath.
 * @param size The size for Koliseo buffer.
 * @param output_path The filepath for log output.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf_alloc()
 */
Koliseo *kls_new_traced(ptrdiff_t size, const char *output_path)
{
    return kls_new_traced_alloc(size, output_path, KLS_DEFAULT_ALLOC_STRAT);
}

/**
 * Takes a ptrdiff_t size and a filepath for the trace output file.
 * Returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a traced Koliseo, logging to the passed filepath.
 * @param size The size for Koliseo buffer.
 * @param output_path The filepath for log output.
 * @param push_err_handler The error handler for errors in push calls.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf_alloc()
 */
Koliseo *kls_new_traced_handled(ptrdiff_t size, const char *output_path, KLS_Push_Err_Handler push_err_handler)
{
    return kls_new_traced_alloc_handled(size, output_path, KLS_DEFAULT_ALLOC_STRAT, push_err_handler);
}

/**
 * Takes a ptrdiff_t size, an allocation strategy, and returns a pointer to the prepared Koliseo.
 * Additional arguments are for extensions.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a debug Koliseo (printing to stderr).
 * @param size The size for Koliseo buffer.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @param push_err_handler The error handler for errors in push calls.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf_alloc_ext()
 */
Koliseo *kls_new_dbg_alloc_handled_ext(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handler, KLS_Hooks ext_handlers, void* user)
{
#ifndef KLS_DEBUG_CORE
    fprintf(stderr,
            "[WARN]    %s(): KLS_DEBUG_CORE is not defined. No debugging support.\n",
            __func__);
#endif
    KLS_Conf k = KLS_DEFAULT_CONF;
    k.collect_stats = true;
    k.verbose_lvl = 0;
    k
#ifndef KOLISEO_HAS_LOCATE
    .push_err_handler = (push_err_handler != NULL ? push_err_handler : &KLS_Push_Err_default_handler__);
#else
    .push_err_handler = (push_err_handler != NULL ? push_err_handler : &KLS_Push_Err_default_handler_dbg__);
#endif // KOLISEO_HAS_LOCATE
    Koliseo * kls = kls_new_conf_alloc_ext(size, k, alloc_strat, ext_handlers, user);
    kls->conf.verbose_lvl = 1;
    return kls;
}

/**
 * Takes a ptrdiff_t size, an allocation strategy, and returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a debug Koliseo (printing to stderr).
 * @param size The size for Koliseo buffer.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @param push_err_handler The error handler for errors in push calls.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf()
 */
Koliseo *kls_new_dbg_alloc_handled(ptrdiff_t size, KLS_Alloc_Strat alloc_strat, KLS_Push_Err_Handler push_err_handler)
{
    return kls_new_dbg_alloc_handled_ext(size, alloc_strat, push_err_handler, KLS_DEFAULT_HOOKS, KLS_DEFAULT_EXTENSION_DATA);
}

/**
 * Takes a ptrdiff_t size.
 * Additional arguments are for extensions.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a debug Koliseo (printing to stderr).
 * @param size The size for Koliseo buffer.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf()
 */
Koliseo *kls_new_dbg_ext(ptrdiff_t size, KLS_Hooks ext_handlers, void* user)
{
    return kls_new_dbg_alloc_handled_ext(size, KLS_DEFAULT_ALLOC_STRAT, KLS_DEFAULT_ERR_HANDLER, ext_handlers, user);
}

/**
 * Takes a ptrdiff_t size, an allocation strategy, and returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a debug Koliseo (printing to stderr).
 * @param size The size for Koliseo buffer.
 * @param alloc_strat The allocation strategy to use to init the Koliseo.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf()
 */
Koliseo *kls_new_dbg_alloc(ptrdiff_t size, KLS_Alloc_Strat alloc_strat)
{
    return kls_new_dbg_alloc_handled(size, alloc_strat, KLS_DEFAULT_ERR_HANDLER);
}

/**
 * Takes a ptrdiff_t size and returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a debug Koliseo (printing to stderr).
 * @param size The size for Koliseo buffer.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf()
 */
Koliseo *kls_new_dbg(ptrdiff_t size)
{
    return kls_new_dbg_alloc(size, KLS_DEFAULT_ALLOC_STRAT);
}

/**
 * Takes a ptrdiff_t size and returns a pointer to the prepared Koliseo.
 * Calls kls_new_conf_alloc() to initialise the Koliseo with the proper config for a debug Koliseo (printing to stderr).
 * @param size The size for Koliseo buffer.
 * @param push_err_handler The error handler for errors in push calls.
 * @return A pointer to the initialised Koliseo struct, with wanted config.
 * @see Koliseo
 * @see KLS_Conf
 * @see kls_new_conf()
 */
Koliseo *kls_new_dbg_handled(ptrdiff_t size, KLS_Push_Err_Handler push_err_handler)
{
    return kls_new_dbg_alloc_handled(size, KLS_DEFAULT_ALLOC_STRAT, push_err_handler);
}

static bool kls__allows_growing(const Koliseo* kls)
{
    assert(kls);
    assert(kls->conf.growable);
    switch (kls->alloc_strat.mode) {
    case KLS_ALLOC_MODE_MEM: {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo is non-owning, does not support growable feature.\n", __func__);
        return false;
    }
    break;
    case KLS_ALLOC_MODE_FUNC: {
        if (!kls->alloc_strat.func.owning) {
            fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo is non-owning, does not support growable feature.\n", __func__);
            return false;
        }
    }
    break;
    default: {
        fprintf(stderr,
                "[ERROR]    at %s():  invalid allocation strat mode (%i).\n",
                __func__, kls->alloc_strat.mode);
        //TODO Is it better to abort the program?
        return false;
    }
    break;
    }
    return true;
}

/**
 * Updates the KLS_Conf for the passed Koliseo pointer. Internal usage.
 * @param kls The Koliseo pointer to update.
 * @param conf The KLS_Conf to set.
 * @return A bool representing success.
 */
bool kls_set_conf(Koliseo *kls, KLS_Conf conf)
{
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo was NULL.\n", __func__);
        //TODO: is it better to exit() here?
        return false;
    }

    if (conf.growable) {
        kls->conf.growable = true;
        if (!kls__allows_growing(kls)) {
            fprintf(stderr, "[ERROR] [%s()]: cannot allow growing.\n", __func__);
            return false;
        }
    }

    kls->conf = conf;
    if (kls->conf.log_fp == NULL) {
        kls->conf.log_fp = stderr;
#ifdef KLS_DEBUG_CORE
#ifdef KLS_SETCONF_DEBUG
        kls_log(kls, "KLS",
                "[%s()]:  Preliminary set of conf.log_fp to stderr.",
                __func__);
#endif
#endif // KLS_DEBUG_CORE
    }

    if (conf.push_err_handler == NULL) {
        fprintf(stderr,
                "[ERROR]    at %s():  passed push_err_handler is NULL. Using default.\n",
                __func__);
#ifdef KLS_DEBUG_CORE
#ifdef KLS_SETCONF_DEBUG
        kls_log(kls, "KLS",
                "[%s()]:  Passed push_err_handler was NULL, using default.",
                __func__);
#endif
#endif // KLS_DEBUG_CORE
#ifndef KOLISEO_HAS_LOCATE
        kls->conf.push_err_handler = &KLS_Push_Err_default_handler__;
#else
        kls->conf.push_err_handler = &KLS_Push_Err_default_handler_dbg__;
#endif
    }

#ifndef KLS_DEBUG_CORE
    if (kls->conf.collect_stats) {
        fprintf(stderr,
                "[WARN]    [%s()]: KLS_DEBUG_CORE is not defined. Stats may not be collected in full.\n",
                __func__);
    }
#endif

    if (kls->conf.verbose_lvl > 0) {
        if (kls->conf.log_fp != NULL) {
#ifdef KLS_DEBUG_CORE
#ifdef KLS_SETCONF_DEBUG
            kls_log(kls, "WARN",
                    "[%s()]: kls->conf.log_fp was not NULL. Overriding it.",
                    __func__);
#endif
#endif
        }

        FILE *log_fp = NULL;
        log_fp = fopen(kls->conf.log_filepath, "w");
        if (!log_fp) {
            fprintf(stderr,
                    "[ERROR] [%s()]: Failed opening logfile at {\"%s\"} [write].\n",
                    __func__, kls->conf.log_filepath);
            return false;
        } else {
            fprintf(log_fp, "%s", "");	//Reset log_fp
            fclose(log_fp);
        }
        log_fp = fopen(kls->conf.log_filepath, "a");
        if (!log_fp) {
            fprintf(stderr,
                    "[ERROR] [%s()]: Failed opening logfile at {\"%s\"} [append].\n",
                    __func__, kls->conf.log_filepath);
            return false;
        } else {
            kls->conf.log_fp = log_fp;
        }
    }
    return true;
}

static bool kls__try_grow(Koliseo* kls, ptrdiff_t needed);

/**
 * Takes a Koliseo pointer, and ptrdiff_t values for size, align and count. Tries pushing the specified amount of memory to the Koliseo buffer, or goes to exit() if the operation fails.
 * It sets the passed padding pointer to the amount of padding used in the advancement.
 * Notably, it does NOT zero the memory region.
 * @param kls The Koliseo at hand.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param count The multiplicative quantity to scale data size to push for.
 * @param padding The pointer used to store amount of padding used in the advancement.
 * @return A KLS_Push_Result value.
 */
#ifndef KOLISEO_HAS_LOCATE
KLS_Push_Result kls__advance(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name)
#else
KLS_Push_Result kls__advance_dbg(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    KLS_Push_Result res = {
#ifndef __cplusplus
        .p = NULL,
        .error = KLS_PUSH_NULL,
#else
        NULL,
        KLS_PUSH_NULL,
#endif
    };
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo was NULL.\n", caller_name);
        res.p = NULL;
        res.error = KLS_PUSH_NULL;
        return res;
    }
    if ((kls->has_temp) && (kls->conf.block_while_has_temp)) {
        res.p = NULL;
        res.error = KLS_PUSH_WITH_TEMP_ACTIVE;
        return res;
    }

#ifndef KOLISEO_HAS_LOCATE
    KLS_Push_Error err = kls__check_available(kls, size, align, count, __func__);
#else
    KLS_Push_Error err = kls__check_available_dbg(kls, size, align, count, __func__, loc);
#endif
    if (err != 0) {
        res.p = NULL;
        res.error = err;
        return res;
    }
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
    assert(current->offset >= 0);
    assert((uintptr_t)current < UINTPTR_MAX - current->offset);
    uintptr_t addr = (uintptr_t)current
                     + (uintptr_t)current->offset;

    const ptrdiff_t pad =
        (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
    /* Require the backing buffer to satisfy the alignment invariant. */
    const ptrdiff_t pad = -current->offset & (align - 1);
#endif
    *padding = pad;
    char *p = (char*) current + current->offset + pad;
    current->prev_offset = current->offset;
    current->offset += pad + size * count;

    KLS_ASAN_UNPOISON(p, size * count);

    char h_size[200];
    kls_formatSize(size * count, h_size, sizeof(h_size));
    //sprintf(msg,"Pushed zeroes, size (%li) for KLS.",size);
    //kls_log("KLS",msg);
#ifdef KLS_DEBUG_CORE
    kls_log(current, "KLS", "Pushed zeroes on KLS, size (%s). Curr offset: { %p }.", h_size, (char*)current + current->offset);
#endif
    if (current->conf.collect_stats) {
        current->stats.tot_pushes += 1;
    }
    res.p = p;
    res.error = KLS_PUSH_OK;
    return res;
}

/**
 * Takes a Koliseo, a ptrdiff_t size, align and count, and a caller name.
 * Checks if the passed Koliseo can fit the requested allocation without growing.
 * In case of errors, tries calling the appropriate handler.
 * @param kls The Koliseo to check space for.
 * @param size The size of the type to allocate.
 * @param align The alignment of the type to allocate.
 * @param count The count of allocations.
 * @param caller_name Name for caller. Used for error reporting.
 * @return A KLS_Push_Error value.
 * @see Koliseo
 */
#ifndef KOLISEO_HAS_LOCATE
KLS_Push_Error kls__check_available_nogrow(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name)
#else
KLS_Push_Error kls__check_available_nogrow_dbg(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    assert(kls != NULL);
    assert(caller_name != NULL);
    if (count < 0) {
        return KLS_PUSH_NEGATIVE_COUNT;
    }
    if (size < 1) {
        return KLS_PUSH_SIZE_LT1;
    }
    if (align < 1) {
        return KLS_PUSH_ALIGN_LT1;
    }
    if (! ((align & (align - 1)) == 0)) {
        return KLS_PUSH_ALIGN_NOT_POW2;
    }
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
#if !defined(UINTPTR_MAX) || !defined(KLS_USE_ADDR_ALIGN)
    assert(current->base_align >= 1);
    assert((current->base_align & (current->base_align - 1)) == 0);
    if (!kls->conf.ignore_base_align && align > current->base_align) {
        return KLS_PUSH_OVERALIGNED;
    }
#endif
    const ptrdiff_t available = current->size - current->offset;
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
    assert(current->offset >= 0);
    assert((uintptr_t)current < UINTPTR_MAX - current->offset);
    uintptr_t addr = (uintptr_t)current
                     + (uintptr_t)current->offset;

    const ptrdiff_t padding =
        (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
    /* Require the backing buffer to satisfy the alignment invariant. */
    const ptrdiff_t padding = -current->offset & (align - 1);
#endif
    if (count == 0) {
        if (!current->conf.allow_zerocount_push) {
            return KLS_PUSH_ZEROCOUNT;
        } else {
#ifdef KLS_DEBUG_CORE
            kls_log(current, "DEBUG", "Accepting zero-count push: conf.allow_zerocount_push was 1");
#endif // KLS_DEBUG_CORE
        }
    }

    if (count > PTRDIFF_MAX / size || available - padding < size * count) {
        if (count > PTRDIFF_MAX / size) {
            return KLS_PUSH_PTRDIFF_MAX;
        } else {
            return KLS_PUSH_OOM;
        }
    }
    return KLS_PUSH_OK;
}

/**
 * Takes a Koliseo, a ptrdiff_t size, align and count, and a caller name.
 * Checks if the passed Koliseo can fit the requested allocation, possibly by growing.
 * In case of errors, tries calling the appropriate handler.
 * @param kls The Koliseo to check space for.
 * @param size The size of the type to allocate.
 * @param align The alignment of the type to allocate.
 * @param count The count of allocations.
 * @param caller_name Name for caller. Used for error reporting.
 * @return A KLS_Push_Error value.
 * @see Koliseo
 */
#ifndef KOLISEO_HAS_LOCATE
KLS_Push_Error kls__check_available(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name)
#else
KLS_Push_Error kls__check_available_dbg(Koliseo* kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, const char* caller_name, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    assert(kls != NULL);
    assert(caller_name != NULL);

    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
    assert(current);

#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
    assert(current->offset >= 0);
    assert((uintptr_t)current < UINTPTR_MAX - current->offset);
    uintptr_t addr = (uintptr_t)current
                     + (uintptr_t)current->offset;

    const ptrdiff_t padding =
        (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
    /* Require the backing buffer to satisfy the alignment invariant. */
    const ptrdiff_t padding = -current->offset & (align - 1);
#endif

    KLS_Push_Error e =
#ifndef KOLISEO_HAS_LOCATE
        kls__check_available_nogrow(
            current,
            size,
            align,
            count,
            caller_name
        );
#else
        kls__check_available_nogrow_dbg(
            current,
            size,
            align,
            count,
            caller_name,
            loc
        );
#endif // KOLISEO_HAS_LOCATE

    // If we got OOM we try to grow
    if (e == KLS_PUSH_OOM && current->conf.growable && kls__try_grow(current, (size * count) + padding)) {
        return KLS_PUSH_OK;
    }
    return e;
}

/**
 * Takes a Koliseo_Temp, and ptrdiff_t values for size, align and count. Tries pushing the specified amount of memory to the referred Koliseo buffer, or goes to exit() if the operation fails.
 * It sets the passed padding pointer to the amount of padding used in the advancement.
 * Notably, it does NOT zero the memory region.
 * @param t_kls The Koliseo_Temp at hand.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param count The multiplicative quantity to scale data size to push for.
 * @param padding The pointer used to store amount of padding used in the advancement.
 * @return A KLS_Push_Result value.
 */
#ifndef KOLISEO_HAS_LOCATE
KLS_Push_Result kls__temp_advance(Koliseo_Temp* kls_t, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name)
#else
KLS_Push_Result kls__temp_advance_dbg(Koliseo_Temp* kls_t, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, ptrdiff_t* padding, const char* caller_name, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    KLS_Push_Result res = {
#ifndef __cplusplus
        .p = NULL,
        .error = KLS_PUSH_NULL,
#else
        NULL,
        KLS_PUSH_NULL,
#endif
    };

    if (kls_t == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo_Temp was NULL.\n", caller_name);
        res.p = NULL;
        res.error = KLS_PUSH_NULL;
        return res;
    }
    Koliseo *kls = kls_t->kls;
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Referred Koliseo was NULL.\n",
                __func__);
        res.p = NULL;
        res.error = KLS_PUSH_NULL;
        return res;
    }
#ifndef KOLISEO_HAS_LOCATE
    KLS_Push_Error err = kls__check_available(kls, size, align, count, __func__);
#else
    KLS_Push_Error err = kls__check_available_dbg(kls, size, align, count, __func__, loc);
#endif
    if (err != 0) {
        res.p = NULL;
        res.error = err;
        return res;
    }
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
    assert(current->offset >= 0);
    assert((uintptr_t)current < UINTPTR_MAX - current->offset);
    uintptr_t addr = (uintptr_t)current
                     + (uintptr_t)current->offset;

    const ptrdiff_t pad =
        (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
    /* Require the backing buffer to satisfy the alignment invariant. */
    const ptrdiff_t pad = -current->offset & (align - 1);
#endif
    char *p = (char*)current + current->offset + pad;
    *padding = pad;
    current->prev_offset = current->offset;
    current->offset += pad + size * count;

    KLS_ASAN_UNPOISON(p, size * count);

    char h_size[200];
    kls_formatSize(size * count, h_size, sizeof(h_size));
    //sprintf(msg,"Pushed zeroes, size (%li) for KLS.",size);
    //kls_log("KLS",msg);
#ifdef KLS_DEBUG_CORE
    kls_log(current, "KLS", "Pushed zeroes on Temp_KLS, size (%s). Curr offset: { %p }.", h_size, (char*)current + current->offset);
#endif
    if (current->conf.collect_stats) {
        current->stats.tot_temp_pushes += 1;
    }
    res.p = p;
    res.error = KLS_PUSH_OK;
    return res;
}

bool kls__try_grow(Koliseo* kls, ptrdiff_t needed)
{
    assert(kls);
    if (!kls__allows_growing(kls)) {
        fprintf(stderr, "[ERROR] [%s()]: cannot allow growing.\n", __func__);
        return false;
    }
    assert(kls->next == NULL);
    ptrdiff_t new_size = KLS_MAX(kls->size * 2, needed);
    KLS_Hooks hooks = kls->hooks;
    hooks.on_new = NULL; // We don't want the extension handler to run again on the tail
    // since the extension_data is shared
    Koliseo* new_kls = kls_new_conf_alloc_ext(new_size, kls->conf, KLS_DEFAULT_ALLOC_STRAT, hooks, kls->extension_data);
    kls_log(kls, "DEBUG", "%s(): growing Koliseo, new size: {%td}", __func__, new_size);
    if (!new_kls) return false;
    kls->next = new_kls;
    return true;
}

/**
 * Takes a Koliseo pointer, and ptrdiff_t values for size, align and count. Tries pushing the specified amount of memory to the Koliseo buffer, or goes to exit() if the operation fails.
 * Notably, it does NOT zero the memory region.
 * @param kls The Koliseo at hand.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param count The multiplicative quantity to scale data size to push for.
 * @return A void pointer to the start of memory just pushed to the Koliseo, or NULL for errors.
 * @see kls__advance
 */
void *kls_push(Koliseo *kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count)
{
    ptrdiff_t padding = 0;
#ifndef KOLISEO_HAS_LOCATE
    KLS_Push_Result res = kls__advance(kls, size, align, count, &padding, __func__);
    return kls__handle_push_result(kls, res, size, align, count, padding, __func__);
#else
    KLS_Push_Result res = kls__advance_dbg(kls, size, align, count, &padding, __func__, KLS_HERE);
    return kls__handle_push_result_dbg(kls, res, size, align, count, padding, __func__, KLS_HERE);
#endif // KOLISEO_HAS_LOCATE
}

/**
 * Takes a Koliseo pointer, and ptrdiff_t values for size, align and count. Tries pushing the specified amount of memory to the Koliseo buffer, or goes to exit() if the operation fails.
 * Notably, it zeroes the memory region.
 * @param kls The Koliseo at hand.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param count The multiplicative quantity to scale data size to push for.
 * @param error Buffer for error reporting.
 * @return A void pointer to the start of memory just pushed to the Koliseo, or NULL for errors.
 * @see kls__advance
 */
#ifndef KOLISEO_HAS_LOCATE
void *kls_push_zero(Koliseo *kls, ptrdiff_t size, ptrdiff_t align,
                    ptrdiff_t count, KLS_Push_Error *error)
#else
void *kls_push_zero_dbg(Koliseo *kls, ptrdiff_t size, ptrdiff_t align,
                        ptrdiff_t count, KLS_Push_Error *error, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    ptrdiff_t padding = 0;
#ifndef KOLISEO_HAS_LOCATE
    KLS_Push_Result res = kls__advance(kls, size, align, count, &padding, __func__);
    if (res.error != KLS_PUSH_OK && error) *error = res.error;
    void* p = kls__handle_push_result(kls, res, size, align, count, padding, __func__);
#else
    KLS_Push_Result res = kls__advance_dbg(kls, size, align, count, &padding, __func__, loc);
    if (res.error != KLS_PUSH_OK && error) *error = res.error;
    void* p = kls__handle_push_result_dbg(kls, res, size, align, count, padding, __func__, loc);
#endif // KOLISEO_HAS_LOCATE
    if (!p) {
        KLS_PANIC();
        return NULL;
    }
    //Zero new area
    memset(p, 0, size * count);
    return p;
}

/**
 * Takes a Koliseo pointer, and ptrdiff_t values for size, align and count. Tries pushing the specified amount of memory to the Koliseo buffer, or goes to exit() if the operation fails.
 * Notably, it zeroes the memory region.
 * @param kls The Koliseo at hand.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param count The multiplicative quantity to scale data size to push for.
 * @param error Buffer for error reporting.
 * @return A void pointer to the start of memory just pushed to the Koliseo, or NULL for errors.
 * @see kls__advance
 * @see KLS_Hooks
 */
#ifndef KOLISEO_HAS_LOCATE
void *kls_push_zero_ext(Koliseo *kls, ptrdiff_t size, ptrdiff_t align,
                        ptrdiff_t count, KLS_Push_Error *error)
#else
void *kls_push_zero_ext_dbg(Koliseo *kls, ptrdiff_t size, ptrdiff_t align,
                            ptrdiff_t count, KLS_Push_Error *error, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{

    ptrdiff_t padding = 0;
#ifndef KOLISEO_HAS_LOCATE
    KLS_Push_Result res = kls__advance(kls, size, align, count, &padding, __func__);
    if (res.error != KLS_PUSH_OK && error) *error = res.error;
    void* p = kls__handle_push_result(kls, res, size, align, count, padding, __func__);
#else
    KLS_Push_Result res = kls__advance_dbg(kls, size, align, count, &padding, __func__, loc);
    if (res.error != KLS_PUSH_OK && error) *error = res.error;
    void* p = kls__handle_push_result_dbg(kls, res, size, align, count, padding, __func__, loc);
#endif // KOLISEO_HAS_LOCATE
    if (!p) {
        KLS_PANIC();
        return NULL;
    }
    //Zero new area
    memset(p, 0, size * count);

    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }

    if (current->hooks.on_push != NULL) {
        /*
        struct KLS_EXTENSION_AR_DEFAULT_ARGS {
            const char* region_name;
            size_t region_name_len;
            const char* region_desc;
            size_t region_desc_len;
            int region_type;
        };
        struct KLS_EXTENSION_AR_DEFAULT_ARGS ar_args = {
            .region_name = KOLISEO_DEFAULT_REGION_NAME,
            .region_name_len = strlen(KOLISEO_DEFAULT_REGION_NAME),
            .region_desc = KOLISEO_DEFAULT_REGION_DESC,
            .region_desc_len = strlen(KOLISEO_DEFAULT_REGION_DESC),
            .region_type = KLS_None
        };
        kls->hooks.on_push(kls, padding, (void*)&ar_args);
        */
#ifndef KOLISEO_HAS_LOCATE
        if (!current->hooks.on_push(current, padding, __func__, NULL)) {
#else
        if (!current->hooks.on_push(current, padding, __func__, NULL, loc)) {
#endif // KOLISEO_HAS_LOCATE
            fprintf(stderr, "[ERROR]    [%s()]:  on_push handler failed.\n", __func__);
            if (!current->conf.ignore_hook_failures) {
                KLS_PANIC();
                return NULL;
            }
        }
    }
    return p;
}

#ifndef KOLISEO_HAS_LOCATE
char* kls_vsprintf(Koliseo* kls, const char* fmt, va_list args)
#else
char* kls_vsprintf_dbg(Koliseo* kls, Koliseo_Loc loc, const char* fmt, va_list args)
#endif // KOLISEO_HAS_LOCATE
{
    assert(kls);
    va_list args_copy;
    va_copy(args_copy, args);
    int len = vsnprintf(NULL, 0, fmt, args);
#ifndef KOLISEO_HAS_LOCATE
    char* str = KLS_PUSH_ARR(kls, char, len+1);
#else
    KLS_Push_Error error = 0;
    char* str = kls_push_zero_ext_dbg(kls, sizeof(char), KLS_ALIGNOF(char), len+1, &error, loc);
#endif // KOLISEO_HAS_LOCATE
    if (!str) {
        va_end(args_copy);
        return NULL;
    }
    vsnprintf(str, len+1, fmt, args_copy);
    va_end(args_copy);
    return str;
}

/**
 * Takes a Koliseo pointer, and a format cstring, plus varargs. Tries using the passed Koliseo to hold the result of standard formatting using the varargs.
 * @param kls The Koliseo at hand.
 * @param fmt The format cstring.
 * @return A char pointer to the start of memory just pushed to the Koliseo, or NULL for errors.
 */
#ifndef KOLISEO_HAS_LOCATE
char* kls_sprintf(Koliseo* kls, const char* fmt, ...)
#else
char* kls_sprintf_dbg(Koliseo* kls, Koliseo_Loc loc, const char* fmt, ...)
#endif // KOLISEO_HAS_LOCATE
{
    va_list args;
    va_start(args, fmt);
#ifndef KOLISEO_HAS_LOCATE
    char* str = kls_vsprintf(kls, fmt, args);
#else
    char* str = kls_vsprintf_dbg(kls, loc, fmt, args);
#endif // KOLISEO_HAS_LOCATE
    va_end(args);
    return str;
}

/**
 * Takes a Koliseo_Temp, and ptrdiff_t values for size, align and count. Tries pushing the specified amount of memory to the referred Koliseo buffer, or goes to exit() if the operation fails.
 * Notably, it zeroes the memory region.
 * Will be removed in 0.6, leaving kls_temp_push_zero_ext() as its replacement.
 * @param t_kls The Koliseo_Temp at hand.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param count The multiplicative quantity to scale data size to push for.
 * @param error Buffer for error reporting.
 * @return A void pointer to the start of memory just pushed to the referred Koliseo.
 * @see kls__temp_advance
 */
#ifndef KOLISEO_HAS_LOCATE
void *kls_temp_push_zero_ext(Koliseo_Temp *t_kls, ptrdiff_t size,
                             ptrdiff_t align, ptrdiff_t count, KLS_Push_Error *error)
#else
void *kls_temp_push_zero_ext_dbg(Koliseo_Temp *t_kls, ptrdiff_t size,
                                 ptrdiff_t align, ptrdiff_t count, KLS_Push_Error *error, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{

    ptrdiff_t padding = 0;
    Koliseo* kls = t_kls->kls;
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }

#ifndef KOLISEO_HAS_LOCATE
    KLS_Push_Result res = kls__temp_advance(t_kls, size, align, count, &padding, __func__);
    if (res.error != KLS_PUSH_OK && error) *error = res.error;
    void* p = kls__handle_push_result(current, res, size, align, count, padding, __func__);
#else
    KLS_Push_Result res = kls__temp_advance_dbg(t_kls, size, align, count, &padding, __func__, loc);
    if (res.error != KLS_PUSH_OK && error) *error = res.error;
    void* p = kls__handle_push_result_dbg(current, res, size, align, count, padding, __func__, loc);
#endif // KOLISEO_HAS_LOCATE
    if (!p) {
        KLS_PANIC();
        return NULL;
    }
    //Zero new area
    memset(p, 0, size * count);

    if (current->hooks.on_temp_push != NULL) {
        // Call on_temp_push extension with empty user arg
#ifndef KOLISEO_HAS_LOCATE
        if (!current->hooks.on_temp_push(t_kls, padding, __func__, NULL)) {
#else
        if (!current->hooks.on_temp_push(t_kls, padding, __func__, NULL, loc)) {
#endif
            fprintf(stderr, "[ERROR]     [%s()]:  on_temp_push handler failed.\n", __func__);
            if (!current->conf.ignore_hook_failures) {
                KLS_PANIC();
                return NULL;
            }
        }
    }
    return p;
}

#ifndef KOLISEO_HAS_LOCATE
char* kls_temp_vsprintf(Koliseo_Temp* kls_t, const char* fmt, va_list args)
#else
char* kls_temp_vsprintf_dbg(Koliseo_Temp* kls_t, Koliseo_Loc loc, const char* fmt, va_list args)
#endif // KOLISEO_HAS_LOCATE
{
    va_list args_copy;
    va_copy(args_copy, args);
    int len = vsnprintf(NULL, 0, fmt, args);
#ifndef KOLISEO_HAS_LOCATE
    char* str = KLS_PUSH_ARR_T(kls_t, char, len+1);
#else
    KLS_Push_Error error = 0;
    char* str = kls_temp_push_zero_ext_dbg(kls_t, sizeof(char), KLS_ALIGNOF(char), len+1, &error, loc);
#endif // KOLISEO_HAS_LOCATE
    if (!str) {
        va_end(args_copy);
        return NULL;
    }
    vsnprintf(str, len+1, fmt, args_copy);
    va_end(args_copy);
    return str;
}


/**
 * Takes a Koliseo_Temp pointer, and a format cstring, plus varargs. Tries using the passed Koliseo_Temp to hold the result of standard formatting using the varargs.
 * @param kls_t The Koliseo_Temp at hand.
 * @param fmt The format cstring.
 * @return A char pointer to the start of memory just pushed to the Koliseo_Temp, or NULL for errors.
 */
#ifndef KOLISEO_HAS_LOCATE
char* kls_temp_sprintf(Koliseo_Temp* kls_t, const char* fmt, ...)
#else
char* kls_temp_sprintf_dbg(Koliseo_Temp* kls_t, Koliseo_Loc loc, const char* fmt, ...)
#endif // KOLISEO_HAS_LOCATE
{
    va_list args;
    va_start(args, fmt);
#ifndef KOLISEO_HAS_LOCATE
    char* str = kls_temp_vsprintf(kls_t, fmt, args);
#else
    char* str = kls_temp_vsprintf_dbg(kls_t, loc, fmt, args);
#endif // KOLISEO_HAS_LOCATE
    va_end(args);
    return str;
}

/**
 * Takes a Koliseo pointer, and a char pointer to a memory region. Checks if the passed Koliseo contains the passed address.
 * @param kls The Koliseo at hand.
 * @param ptr The pointer to check.
 */
bool kls_contains_pointer(const Koliseo *kls, const char *ptr)
{
    const char *p = ptr;

    for (const Koliseo *cur = kls; cur; cur = cur->next) {
        if (p >= (char*)cur &&
            p < (char*)cur + cur->offset) {
            return true;
        }
    }

    return false;
}

#ifndef KOLISEO_HAS_LOCATE
KLS_Push_Error kls__check_repush(Koliseo *kls, void* old, ptrdiff_t size, ptrdiff_t align,
                                 ptrdiff_t old_count, ptrdiff_t new_count)
#else
KLS_Push_Error kls__check_repush_dbg(Koliseo *kls, void* old, ptrdiff_t size, ptrdiff_t align,
                                     ptrdiff_t old_count, ptrdiff_t new_count, Koliseo_Loc loc)
#endif
{
    if (!kls) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): kls was NULL.\n",
                __func__);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): kls was NULL.\n",
                KLS_Loc_Arg(loc),
                __func__);
#endif // KOLISEO_HAS_LOCATE
        return KLS_PUSH_NULL;
    }
    if (!old) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): old was NULL.\n",
                __func__);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): old was NULL.\n",
                KLS_Loc_Arg(loc),
                __func__);
#endif // KOLISEO_HAS_LOCATE
        return KLS_PUSH_NULL;
    }
    if (!kls_contains_pointer(kls, (char*)old)) {
        fprintf(stderr,
                "[KLS] %s(): pointer %p does not belong to this Koliseo.\n",
                __func__,
                old);
        return KLS_REPUSH_FOREIGN_POINTER;
    }
    if (old_count < 0) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): old_count [%td] was < 0.\n",
                __func__,
                old_count);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): old_count [%td] was < 0.\n",
                KLS_Loc_Arg(loc),
                __func__,
                old_count);
#endif // KOLISEO_HAS_LOCATE
        return KLS_REPUSH_NEGATIVE_OLD_COUNT;
    }
    if (new_count < 0) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): new_count [%td] was < 0.\n",
                __func__,
                new_count);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): new_count [%td] was < 0.\n",
                KLS_Loc_Arg(loc),
                __func__,
                new_count);
#endif // KOLISEO_HAS_LOCATE
        return KLS_REPUSH_NEGATIVE_NEW_COUNT;
    }
    if (size < 1) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): size [%td] was < 1.\n",
                __func__,
                size);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): size [%td] was < 1.\n",
                KLS_Loc_Arg(loc),
                __func__,
                size);
#endif // KOLISEO_HAS_LOCATE
        return KLS_PUSH_SIZE_LT1;
    }
    if (align < 1) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): align [%td] was < 1.\n",
                __func__,
                align);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): align [%td] was < 1.\n",
                KLS_Loc_Arg(loc),
                __func__,
                align);
#endif // KOLISEO_HAS_LOCATE
        return KLS_PUSH_ALIGN_LT1;
    }
    if (! ((align & (align - 1)) == 0)) {
#ifndef KOLISEO_HAS_LOCATE
        fprintf(stderr,
                "[KLS] %s(): align [%td] was not a power of 2.\n",
                __func__,
                align);
#else
        fprintf(stderr,
                "[KLS] " KLS_Loc_Fmt "%s(): align [%td] was not a power of 2.\n",
                KLS_Loc_Arg(loc),
                __func__,
                align);
#endif // KOLISEO_HAS_LOCATE
        return KLS_PUSH_ALIGN_NOT_POW2;
    }
    if (old_count >= new_count) return KLS_REPUSH_SHRINK;

    if (old_count > PTRDIFF_MAX / size) {
        return KLS_PUSH_PTRDIFF_MAX;
    }

    if (new_count > PTRDIFF_MAX / size) {
        return KLS_PUSH_PTRDIFF_MAX;
    }
    return KLS_PUSH_OK;
}

/**
 * Takes a Koliseo pointer, and a void pointer to the old allocation, ptrdiff_t values for size, align and old and new count. Tries repushing the specified amount of memory to the Koliseo buffer.
 * Notably, it zeroes the memory region.
 * @param kls The Koliseo at hand.
 * @param old The old allocation.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param old_count The multiplicative quantity to scale data size of old allocation.
 * @param new_count The multiplicative quantity to scale data size of new allocation.
 * @param error Buffer for error reporting.
 * @return A void pointer to the start of memory just pushed to the Koliseo, or NULL for errors.
 */
#ifndef KOLISEO_HAS_LOCATE
void *kls_repush(Koliseo *kls, void* old, ptrdiff_t size, ptrdiff_t align,
                 ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error)
#else
void *kls_repush_dbg(Koliseo *kls, void* old, ptrdiff_t size, ptrdiff_t align,
                     ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    if (!kls) {
        KLS_PANIC();
        if (error) *error = KLS_PUSH_NULL;
        return NULL;
    }
    KLS_Push_Error err =
#ifndef KOLISEO_HAS_LOCATE
        kls__check_repush(kls, old, size, align, old_count, new_count);
#else
        kls__check_repush_dbg(kls, old, size, align, old_count, new_count, loc);
#endif
    if (err == KLS_REPUSH_SHRINK) {
        if (error) *error = err;
        return old;
    }
    if (kls->has_temp && kls->conf.block_while_has_temp) {
        fprintf(stderr, "%s(): kls has an active temp\n", __func__);
        err = KLS_PUSH_WITH_TEMP_ACTIVE;
    }
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
    if (err != KLS_PUSH_OK) {
        const ptrdiff_t available = current->size - current->offset;
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
        assert(current->offset >= 0);
        assert((uintptr_t)current < UINTPTR_MAX - current->offset);
        uintptr_t addr = (uintptr_t)current
                         + (uintptr_t)current->offset;

        const ptrdiff_t padding =
            (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
        /* Require the backing buffer to satisfy the alignment invariant. */
        const ptrdiff_t padding = -current->offset & (align - 1);
#endif
        const ptrdiff_t count = (err == KLS_REPUSH_NEGATIVE_OLD_COUNT ? old_count : new_count);
        if (current->conf.push_err_handler) {
#ifndef KOLISEO_HAS_LOCATE
            current->conf.push_err_handler(current, available, padding, size, align, count, err, __func__);
#else
            current->conf.push_err_handler(current, available, padding, size, align, count, err, __func__, loc);
#endif
        } else {
#ifndef KOLISEO_HAS_LOCATE
            KLS_Push_Err_default_handler__(current, available, padding, size, align, count, err, __func__);
#else
            KLS_Push_Err_default_handler_dbg__(current, available, padding, size, align, count, err, __func__, loc);
#endif
        }
        KLS_PANIC();
        if (error) *error = err;
        return NULL;
    }

    ptrdiff_t growth = new_count - old_count;

    size_t old_size = (size_t)old_count * (size_t)size;
    size_t new_size = (size_t)new_count * (size_t)size;

    ptrdiff_t padding = 0;
    bool is_last_alloc = old == ((char*)current + current->prev_offset);

    void* new_ptr = NULL;
    if (is_last_alloc) {
        // Extend last allocation

        // Save prev_offset
        const ptrdiff_t saved_prev_offset = current->prev_offset;

        bool fits =
#ifndef KOLISEO_HAS_LOCATE
            kls__check_available_nogrow(
                current, size, align, growth, __func__
#else
            kls__check_available_nogrow_dbg(
                current, size, align, growth, __func__, loc
#endif // KOLISEO_HAS_LOCATE
            ) == KLS_PUSH_OK;

        if (fits) {

#ifndef KOLISEO_HAS_LOCATE
            KLS_Push_Result res = kls__advance(current, size, align, growth, &padding, __func__);
            if (res.error != KLS_PUSH_OK && error) *error = res.error;
            void* p = kls__handle_push_result(current, res, size, align, growth, padding, __func__);
#else
            KLS_Push_Result res = kls__advance_dbg(current, size, align, growth, &padding, __func__, loc);
            if (res.error != KLS_PUSH_OK && error) *error = res.error;
            void* p = kls__handle_push_result_dbg(current, res, size, align, growth, padding, __func__, loc);
#endif // KOLISEO_HAS_LOCATE
            if (!p) {
                KLS_PANIC();
                return NULL;
            }
            size_t added_size = new_size - old_size;
            //Zero new area
            memset(p, 0, added_size);
            new_ptr = old;

            Koliseo* new_current = current;
            while (new_current->next != NULL) {
                new_current = new_current->next;
            }

#ifdef KLS_DEBUG_CORE
            const ptrdiff_t new_byte_slice_len = new_current->offset - new_current->prev_offset + padding;
            kls_log(new_current, "KLS", "Extended last allocation on KLS, new_byte_slice_len (%td), padding (%td). Curr offset: { %p } Old: { %p }, New: { %p }.", new_byte_slice_len, padding, (char*)new_current + new_current->offset, old, new_ptr);
#endif

            // Restore saved prev_offset
            current->prev_offset = saved_prev_offset;
            if (current->hooks.on_repush_last != NULL) {
#ifndef KOLISEO_HAS_LOCATE
                if (!current->hooks.on_repush_last(current, padding, __func__, NULL)) {
#else
                if (!current->hooks.on_repush_last(current, padding, __func__, NULL, loc)) {
#endif
                    if (!current->conf.ignore_hook_failures) {
                        KLS_PANIC();
                        return NULL;
                    }
                }
            }
        } else {
            // Can't fit without growing.
            if (current->conf.growable) {
                new_ptr = kls_push_zero_ext(kls, size, align, new_count, error);
                if (!new_ptr) {
                    KLS_PANIC();
                    return NULL;
                }
                memcpy(new_ptr, old, old_size);
            } else {
                const ptrdiff_t available = current->size - current->offset;
                KLS_Push_Error err = KLS_PUSH_OOM;
                if (current->conf.push_err_handler) {
#ifndef KOLISEO_HAS_LOCATE
                    current->conf.push_err_handler(current, available, padding, size, align, new_count, err, __func__);
#else
                    current->conf.push_err_handler(current, available, padding, size, align, new_count, err, __func__, loc);
#endif
                } else {
#ifndef KOLISEO_HAS_LOCATE
                    KLS_Push_Err_default_handler__(current, available, padding, size, align, new_count, err, __func__);
#else
                    KLS_Push_Err_default_handler_dbg__(current, available, padding, size, align, new_count, err, __func__, loc);
#endif
                }
                if (error) *error = err;
                KLS_PANIC();
                return NULL;
            }
        }
    } else {
#ifdef KLS_DEBUG_CORE
        kls_log(current, "KLS", "%s(): pushed new memory", __func__);
#endif
        new_ptr = kls_push_zero_ext(kls, size, align, new_count, error);
        if (new_ptr && old_size > 0) {
            memcpy(new_ptr, old, old_size);
        }
        if (!new_ptr) {
            KLS_PANIC();
        }
    }
    return new_ptr;
}

/**
 * Takes a Koliseo_Temp pointer, and a void pointer to the old allocation, ptrdiff_t values for size, align and old and new count. Tries repushing the specified amount of memory to the Koliseo_Temp buffer.
 * Notably, it zeroes the memory region.
 * @param t_kls The Koliseo_Temp at hand.
 * @param old The old allocation.
 * @param size The size for data to push.
 * @param align The alignment for data to push.
 * @param old_count The multiplicative quantity to scale data size of old allocation.
 * @param new_count The multiplicative quantity to scale data size of new allocation.
 * @param error Buffer for error reporting.
 * @return A void pointer to the start of memory just pushed to the Koliseo_Temp, or NULL for errors.
 */
#ifndef KOLISEO_HAS_LOCATE
void *kls_temp_repush(Koliseo_Temp *t_kls, void* old, ptrdiff_t size, ptrdiff_t align,
                      ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error)
#else
void *kls_temp_repush_dbg(Koliseo_Temp *t_kls, void* old, ptrdiff_t size, ptrdiff_t align,
                          ptrdiff_t old_count, ptrdiff_t new_count, KLS_Push_Error *error, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    if (!t_kls || !t_kls->kls) {
        if (error) *error = KLS_PUSH_NULL;
        KLS_PANIC();
        return NULL;
    }
    Koliseo* kls = t_kls->kls;
    KLS_Push_Error err =
#ifndef KOLISEO_HAS_LOCATE
        kls__check_repush(t_kls->kls, old, size, align, old_count, new_count);
#else
        kls__check_repush_dbg(kls, old, size, align, old_count, new_count, loc);
#endif
    if (err == KLS_REPUSH_SHRINK) {
        if (error) *error = err;
        return old;
    }
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
    if (err != KLS_PUSH_OK) {
        const ptrdiff_t available = current->size - current->offset;
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
        assert(current->offset >= 0);
        assert((uintptr_t)current < UINTPTR_MAX - current->offset);
        uintptr_t addr = (uintptr_t)current
                         + (uintptr_t)current->offset;

        const ptrdiff_t padding =
            (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
        /* Require the backing buffer to satisfy the alignment invariant. */
        const ptrdiff_t padding = -current->offset & (align - 1);
#endif
        const ptrdiff_t count = (err == KLS_REPUSH_NEGATIVE_OLD_COUNT ? old_count : new_count);
        if (current->conf.push_err_handler) {
#ifndef KOLISEO_HAS_LOCATE
            current->conf.push_err_handler(current, available, padding, size, align, count, err, __func__);
#else
            current->conf.push_err_handler(current, available, padding, size, align, count, err, __func__, loc);
#endif
        } else {
#ifndef KOLISEO_HAS_LOCATE
            KLS_Push_Err_default_handler__(current, available, padding, size, align, count, err, __func__);
#else
            KLS_Push_Err_default_handler_dbg__(current, available, padding, size, align, count, err, __func__, loc);
#endif
        }
        KLS_PANIC();
        if (error) *error = err;
        return NULL;
    }
    ptrdiff_t growth = new_count - old_count;

    size_t old_size = (size_t)old_count * (size_t)size;
    size_t new_size = (size_t)new_count * (size_t)size;

    ptrdiff_t padding = 0;
    bool is_last_alloc = old == ((char*)current + current->prev_offset);

    void* new_ptr = NULL;
    if (is_last_alloc) {
        // Extend last allocation

        // Save prev_offset
        const ptrdiff_t saved_prev_offset = current->prev_offset;
        bool fits =
#ifndef KOLISEO_HAS_LOCATE
            kls__check_available_nogrow(
                current, size, align, growth, __func__
#else
            kls__check_available_nogrow_dbg(
                current, size, align, growth, __func__, loc
#endif // KOLISEO_HAS_LOCATE
            ) == KLS_PUSH_OK;

        if (fits) {
#ifndef KOLISEO_HAS_LOCATE
            KLS_Push_Result res = kls__temp_advance(t_kls, size, align, growth, &padding, __func__);
            if (res.error != KLS_PUSH_OK && error) *error = res.error;
            void* p = kls__handle_push_result(current, res, size, align, growth, padding, __func__);
#else
            KLS_Push_Result res = kls__temp_advance_dbg(t_kls, size, align, growth, &padding, __func__, loc);
            if (res.error != KLS_PUSH_OK && error) *error = res.error;
            void* p = kls__handle_push_result_dbg(current, res, size, align, growth, padding, __func__, loc);
#endif // KOLISEO_HAS_LOCATE
            if (!p) {
                KLS_PANIC();
                return NULL;
            }
            size_t added_size = new_size - old_size;
            //Zero new area
            memset(p, 0, added_size);
            new_ptr = old;

            Koliseo* new_current = current;
            while (new_current->next != NULL) {
                new_current = new_current->next;
            }

#ifdef KLS_DEBUG_CORE
            const ptrdiff_t new_byte_slice_len = new_current->offset - new_current->prev_offset + padding;
            kls_log(new_current, "KLS", "Extended last allocation on Temp_KLS, new_byte_slice_len (%td), padding (%td). Curr offset: { %p } Old: { %p }, New: { %p }.", new_byte_slice_len, padding, (char*)new_current + new_current->offset, old, new_ptr);
#endif

            // Restore saved prev_offset
            current->prev_offset = saved_prev_offset;
            if (current->hooks.on_temp_repush_last != NULL) {
#ifndef KOLISEO_HAS_LOCATE
                if (!current->hooks.on_temp_repush_last(t_kls, padding, __func__, NULL)) {
#else
                if (!current->hooks.on_temp_repush_last(t_kls, padding, __func__, NULL, loc)) {
#endif // KOLISEO_HAS_LOCATE
                    if (!current->conf.ignore_hook_failures) {
                        KLS_PANIC();
                        return NULL;
                    }
                }
            }
        } else {
            // Can't fit without growing.
            if (current->conf.growable) {
                new_ptr = kls_temp_push_zero_ext(t_kls, size, align, new_count, error);
                if (!new_ptr) {
                    KLS_PANIC();
                    return NULL;
                }
                memcpy(new_ptr, old, old_size);
            } else {
                const ptrdiff_t available = current->size - current->offset;
                KLS_Push_Error err = KLS_PUSH_OOM;
                if (current->conf.push_err_handler) {
#ifndef KOLISEO_HAS_LOCATE
                    current->conf.push_err_handler(current, available, padding, size, align, new_count, err, __func__);
#else
                    current->conf.push_err_handler(current, available, padding, size, align, new_count, err, __func__, loc);
#endif
                } else {
#ifndef KOLISEO_HAS_LOCATE
                    KLS_Push_Err_default_handler__(current, available, padding, size, align, new_count, err, __func__);
#else
                    KLS_Push_Err_default_handler_dbg__(current, available, padding, size, align, new_count, err, __func__, loc);
#endif
                }
                if (error) *error = err;
                KLS_PANIC();
                return NULL;
            }
        }
    } else {
#ifdef KLS_DEBUG_CORE
        kls_log(current, "KLS", "%s(): pushed new memory", __func__);
#endif
        new_ptr = kls_temp_push_zero_ext(t_kls, size, align, new_count, error);
        if (new_ptr && old_size > 0) {
            memcpy(new_ptr, old, old_size);
        }
        if (!new_ptr) {
            KLS_PANIC();
        }
    }
    return new_ptr;
}

/**
 * Prints header fields from the passed Koliseo pointer, to the passed FILE pointer.
 * @param fp The FILE pointer to print to.
 * @param kls The Koliseo at hand.
 */
void print_kls_2file(FILE *fp, const Koliseo *kls)
{
    if (fp == NULL) {
        fprintf(stderr, "print_kls_2file():  fp was NULL.\n");
        return;
    }
    if (kls == NULL) {
        fprintf(fp, "[KLS] kls was NULL.\n");
    } else {
        fprintf(fp, "\n[KLS] API Level: { %i }\n", int_koliseo_version());
        fprintf(fp, "\n[INFO] Conf: { " KLS_Conf_Fmt " }\n",
                KLS_Conf_Arg(kls->conf));
        fprintf(fp, "\n[INFO] Stats: { " KLS_Stats_Fmt " }\n",
                KLS_Stats_Arg(kls->stats));
        fprintf(fp, "\n[KLS] Size: { %td }\n", kls->size);
        fprintf(fp, "\n[KLS] Base align: { %td }\n", kls->base_align);
        char human_size[200];
        char curr_size[200];
        kls_formatSize(kls->size, human_size, sizeof(human_size));
        fprintf(fp, "[KLS] Size (Human): { %s }\n", human_size);
        kls_formatSize(kls->offset, curr_size, sizeof(curr_size));
        fprintf(fp, "[KLS] Used (Human): { %s }\n", curr_size);
        fprintf(fp, "[KLS] Offset: { %td }\n", kls->offset);
        fprintf(fp, "[KLS] Prev_Offset: { %td }\n", kls->prev_offset);
        fprintf(fp, "\n");
    }
}

/**
 * Prints header fields from the passed Koliseo pointer, to stderr.
 * @param kls The Koliseo at hand.
 */
void print_dbg_kls(const Koliseo *kls)
{
    assert(kls != NULL);
    print_kls_2file(stderr, kls);
}

/**
 * Prints header fields from the passed Koliseo_Temp pointer, to the passed FILE pointer.
 * @param fp The FILE pointer to print to.
 * @param t_kls The Koliseo_Temp at hand.
 */
void print_temp_kls_2file(FILE *fp, const Koliseo_Temp *t_kls)
{
    if (fp == NULL) {
        fprintf(stderr, "print_temp_kls_2file():  fp was NULL.\n");
        return;
    }
    if (t_kls == NULL) {
        fprintf(fp, "[KLS_T] t_kls was NULL.");
    } else if (t_kls->kls == NULL) {
        fprintf(fp, "[KLS_T] [%s()]: Referred Koliseo was NULL.\n", __func__);
    } else {
        const Koliseo *kls = t_kls->kls;
        fprintf(fp, "\n[KLS_T] API Level: { %i }\n", int_koliseo_version());
        fprintf(fp, "\n[KLS_T] Temp Size: { %td }\n",
                kls->size - t_kls->offset);
        fprintf(fp, "\n[KLS_T] Refer Size: { %td }\n", kls->size);
        char human_size[200];
        char curr_size[200];
        kls_formatSize(kls->size - t_kls->offset, human_size,
                       sizeof(human_size));
        fprintf(fp, "[KLS_T] Temp Size Human: { %s }\n", human_size);
        kls_formatSize(kls->size, human_size, sizeof(human_size));
        fprintf(fp, "[KLS_T] Refer Size Human: { %s }\n", human_size);
        kls_formatSize(kls->offset, curr_size, sizeof(curr_size));
        fprintf(fp, "[KLS_T] Inner Used (Human): { %s }\n", curr_size);
        kls_formatSize(t_kls->offset, curr_size, sizeof(curr_size));
        fprintf(fp, "[KLS_T] Temp Used (Human): { %s }\n", curr_size);
        fprintf(fp, "[KLS_T] Inner Offset: { %td }\n", kls->offset);
        fprintf(fp, "[KLS_T] Temp Offset: { %td }\n", t_kls->offset);
        fprintf(fp, "[KLS_T] Inner Prev_Offset: { %td }\n", kls->prev_offset);
        fprintf(fp, "[KLS_T] Temp Prev_Offset: { %td }\n\n",
                t_kls->prev_offset);
    }
}

/**
 * Prints header fields from the passed Koliseo_Temp pointer, to stderr.
 * @param t_kls The Koliseo_Temp at hand.
 */
void print_dbg_temp_kls(const Koliseo_Temp *t_kls)
{
    print_temp_kls_2file(stderr, t_kls);
}

/**
 * Converts a ptrdiff_t size to human-readable SI units (modulo 1000).
 * Fills outputBuffer with the converted string.
 * @param size The size at hand.
 * @param outputBuffer The output buffer.
 * @param bufferSize The output buffer size.
 */
void kls_formatSize(size_t size, char *outputBuffer, size_t bufferSize)
{
    static const char *units[] = {
        "bytes", "KB", "MB", "GB", "TB", "PB", "EB", "ZB", "YB"
    };

    const size_t numUnits = sizeof(units) / sizeof(units[0]);

    size_t unitIndex = 0;
    long double sizeValue = (long double)size;

    while (sizeValue >= 1000 && unitIndex < numUnits - 1) {
        sizeValue /= 1000;
        unitIndex++;
    }

    snprintf(outputBuffer, bufferSize, "%.2Lf %s", sizeValue, units[unitIndex]);
}

/**
 * Resets the offset field for the passed Koliseo pointer.
 * Notably, it sets the prev_offset field to the previous offset, thus remembering where last allocation was before the clear.
 * @param kls The Koliseo at hand.
 */
bool kls_clear(Koliseo *kls)
{
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo was NULL.\n", __func__);
        return false;
    }
    //Reset pointer
    kls->prev_offset = kls->offset;
    kls->offset = sizeof(*kls);
    if (kls->next) {
        Koliseo *chain = kls->next;
        kls->next = NULL;
        if (chain) {
            if (!kls_free(chain)) {
                fprintf(stderr, "[ERROR] [%s()]: Failed free of chain link.\n", __func__);
            }
            kls->extension_data = NULL; // The chain shares this pointer and we need to restore the extension data
            if (kls->hooks.on_new) {
                if (!kls->hooks.on_new(kls)) {
                    fprintf(stderr, "[ERROR]    [%s()]:  on_new handler failed.\n", __func__);
                    if (!kls->conf.ignore_hook_failures) return false;
                }
            }
        }
    }
    KLS_ASAN_POISON((char*)kls + kls->offset, kls->size - kls->offset);
#ifdef KLS_DEBUG_CORE
    kls_log(kls, "KLS", "API Level { %i } -> Cleared offsets for KLS.",
            int_koliseo_version());
#endif
    return true;
}

/**
 * Calls kls_clear() on the passed Koliseo pointer and the frees the actual Koliseo.
 * @param kls The Koliseo at hand.
 * @see kls_clear()
 */
bool kls_free(Koliseo *kls)
{
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo was NULL.\n", __func__);
        return false;
    }
    Koliseo* current = kls;
    while (current) {
        if (current->has_temp) {
#ifdef KLS_DEBUG_CORE
            kls_log(current, "KLS",
                    "API Level { %i } -> KLS had an active Koliseo_Temp.",
                    int_koliseo_version());
#endif
            if (!kls_temp_end(current->t_kls)) {
                fprintf(stderr, "[ERROR] [%s()]: Failed kls_temp_end().\n", __func__);
            }
        }
        if (current->hooks.on_free != NULL) {
            // Call on_free() extension
            current->hooks.on_free(current);
            for (Koliseo *k = current; k; k = k->next) {
                // We NULL all subsequent extension_data pointers, since the chain shares it
                // and it's freed in the first hook call
                k->extension_data = NULL;
            }
        }
        Koliseo* next = current->next;
        current->next = NULL;
        //kls_clear(current);
#ifdef KLS_DEBUG_CORE
        kls_log(current, "KLS", "API Level { %i } -> Freeing KLS.",
                int_koliseo_version());
#endif
        if (current->conf.log_fp != NULL && current->conf.log_fp != stdout
            && current->conf.log_fp != stderr) {
#ifdef KLS_DEBUG_CORE
            kls_log(current, "KLS", "Closing kls log file. Path: {\"%s\"}.",
                    kls->conf.log_filepath);
#endif
            int close_res = fclose(current->conf.log_fp);
            if (close_res != 0) {
                fprintf(stderr,
                        "[ERROR]    %s(): Failed fclose() on log_fp. Path: {\"%s\"}.",
                        __func__, current->conf.log_filepath);
            }
        } else if (current->conf.log_fp == stdout || current->conf.log_fp == stderr) {
            if (current->conf.verbose_lvl > 1) {
                fprintf(stderr,
                        "[INFO]    %s(): kls->conf.log_fp is %s. Not closing it.\n",
                        __func__,
                        (current->conf.log_fp == stdout ? "stdout" : "stderr"));
            }
        }
        switch (current->alloc_strat.mode) {
        case KLS_ALLOC_MODE_MEM: {
        }
        break;
        case KLS_ALLOC_MODE_FUNC: {
            if (current->alloc_strat.func.owning) {
                if (current->alloc_strat.func.free_func == NULL) {
                    fprintf(stderr,
                            "[ERROR]    %s(): free function was NULL.\n", __func__);
                    return false;
                }
                current->alloc_strat.func.free_func(current);
            }
        }
        break;
        default: {
            fprintf(stderr,
                    "[ERROR]    at %s():  invalid allocation strat mode (%i).\n",
                    __func__, current->alloc_strat.mode);
            return false;
        }
        break;
        }
        current = next;
    }
    return true;
}

/**
 * Starts a new savestate for the passed Koliseo pointer, by initialising its Koliseo_Temp pointer and returning it.
 * Notably, you should not use the original while using the copy.
 * @param kls The Koliseo at hand.
 * @return A Koliseo_Temp struct.
 * @see Koliseo_Temp
 */
#ifndef KOLISEO_HAS_LOCATE
Koliseo_Temp *kls_temp_start(Koliseo *kls)
#else
Koliseo_Temp *kls_temp_start_dbg(Koliseo *kls, Koliseo_Loc loc)
#endif // KOLISEO_HAS_LOCATE
{
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo was NULL.\n", __func__);
        return NULL;
    }
    Koliseo* current = kls;
    while (current->next != NULL) {
        current = current->next;
    }
    if (current->has_temp != 0) {
        fprintf(stderr,
                "[ERROR] [%s()]: Passed Koliseo->has_temp is not 0. {%i}\n",
                __func__, current->has_temp);
#ifdef KLS_DEBUG_CORE
        kls_log(current, "ERROR", "[%s()]: Passed Koliseo->has_temp != 0 . {%i}",
                __func__, current->has_temp);
#endif
        return NULL;
    }
    ptrdiff_t prev = current->prev_offset;
    ptrdiff_t off = current->offset;

    Koliseo_Temp *tmp = KLS_PUSH(current, Koliseo_Temp);
    tmp->kls = current;
    tmp->prev_offset = prev;
    tmp->offset = off;
#ifdef KLS_DEBUG_CORE
    kls_log(current, "INFO", "Passed kls conf: " KLS_Conf_Fmt "\n",
            KLS_Conf_Arg(current->conf));
#endif

    current->has_temp = true;
    current->t_kls = tmp;
    if (current->hooks.on_temp_start != NULL) {
        // Call on_temp_start extension
        if (!current->hooks.on_temp_start(tmp)) {
            fprintf(stderr, "[ERROR]    [%s()]:  on_temp_start handler failed.\n", __func__);
            if (!current->conf.ignore_hook_failures) return NULL;
        }
    }
#ifdef KLS_DEBUG_CORE
    kls_log(current, "KLS", "Prepared new Temp KLS.");
#endif
    return tmp;
}

/**
 * Ends passed Koliseo_Temp pointer.
 * @param tmp_kls The Koliseo_Temp at hand.
 */
bool kls_temp_end(Koliseo_Temp *tmp_kls)
{
    if (tmp_kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo_Temp was NULL.\n",
                __func__);
        return false;
    }

    Koliseo *kls_ref = tmp_kls->kls;
    if (kls_ref == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Referred Koliseo was NULL.\n",
                __func__);
        return false;
    }

    if (kls_ref->hooks.on_temp_free != NULL) {
        // Call on_temp_free() extension
        kls_ref->hooks.on_temp_free(tmp_kls);
    }

#ifdef KLS_DEBUG_CORE
    kls_log(kls_ref, "KLS", "Ended Temp KLS.");
#endif
    tmp_kls->kls->has_temp = false;
    tmp_kls->kls->t_kls = NULL;
#if defined(__SANITIZE_ADDRESS__)
    ptrdiff_t old_offset = tmp_kls->kls->offset;
    ptrdiff_t new_offset = tmp_kls->offset;
#endif // __SANITIZE_ADDRESS__
    tmp_kls->kls->prev_offset = tmp_kls->prev_offset;
    tmp_kls->kls->offset = tmp_kls->offset;

    // Free any Koliseo chained after the current one
    Koliseo* to_free = tmp_kls->kls->next;
    if (to_free != NULL) {
        tmp_kls->kls->next = NULL;
        if (!kls_free(to_free)) {
            fprintf(stderr, "[ERROR] [%s()]: Failed free of chain link.\n", __func__);
        }
    }

    KLS_ASAN_POISON((char*)kls_ref + new_offset, old_offset - new_offset);
    tmp_kls = NULL; // statement with no effect TODO: Clear tmp_kls from caller
    if (kls_ref->conf.collect_stats) {
        kls_ref->stats.tot_temp_pushes = 0;
        kls_ref->stats.tot_temp_pops = 0;
    }
    return true;
}

#ifdef KOLISEO_HAS_EXPER
/**
 * Takes a Koliseo pointer, and ptrdiff_t values for size, align and count. Tries popping the specified amount of memory from the Koliseo buffer, marking it as free (as far as Koliseo is concerned), or goes to exit() if the operation fails.
 * @param kls The Koliseo at hand.
 * @param size The size for data to pop.
 * @param align The alignment for data to pop.
 * @param count The multiplicative quantity to scale data size to pop for.
 * @return A void pointer to the start of memory just popped from the Koliseo.
 */
void *kls_pop(Koliseo *kls, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count)
{
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo was NULL.\n", __func__);
        return NULL;
    }
    Koliseo* current = kls;
    while (current->next) {
        current = current->next;
    }
    assert(current);
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
    assert(current->offset >= 0);
    assert((uintptr_t)current < UINTPTR_MAX - current->offset);
    uintptr_t addr = (uintptr_t)current
                     + (uintptr_t)current->offset;

    const ptrdiff_t padding =
        (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
    /* Require the backing buffer to satisfy the alignment invariant. */
    const ptrdiff_t padding = -current->offset & (align - 1);
#endif
    if (count > PTRDIFF_MAX / size
        || (current->size + current->offset) < (size * count)) {
        fprintf(stderr, "[KLS] Failed %s() call.\n", __func__);
        return NULL;
    }
    char *p = (char*)current + current->offset - padding - size * count;
    current->prev_offset = current->offset;
    current->offset -= padding + size * count;
#ifdef KLS_DEBUG_CORE
    kls_log(current, "KLS", "Popped (%td) for KLS. Curr offset: { %p }",
            size, (char*)current + current->offset);
#endif
    if (kls->conf.collect_stats) {
        kls->stats.tot_pops += 1;
    }
    return p;
}

/**
 * Takes a Koliseo_Temp, and ptrdiff_t values for size, align and count. Tries popping the specified amount of memory from the Koliseo buffer, marking it as free (as far as Koliseo is concerned), or goes to exit() if the operation fails.
 * @param t_kls The Koliseo_Temp at hand.
 * @param size The size for data to pop.
 * @param align The alignment for data to pop.
 * @param count The multiplicative quantity to scale data size to pop for.
 * @return A void pointer to the start of memory just popped from the referred Koliseo.
 */
void *kls_temp_pop(Koliseo_Temp *t_kls, ptrdiff_t size, ptrdiff_t align,
                   ptrdiff_t count)
{
    if (t_kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Passed Koliseo_Temp was NULL.\n",
                __func__);
        return NULL;
    }
    Koliseo *kls = t_kls->kls;
    if (kls == NULL) {
        fprintf(stderr, "[ERROR] [%s()]: Referred Koliseo was NULL.\n",
                __func__);
        return NULL;
    }
    Koliseo* current = kls;
    while (current->next) {
        current = current->next;
    }
    assert(current);
#if defined(UINTPTR_MAX) && defined(KLS_USE_ADDR_ALIGN)
    assert(current->offset >= 0);
    assert((uintptr_t)current < UINTPTR_MAX - current->offset);
    uintptr_t addr = (uintptr_t)current
                     + (uintptr_t)current->offset;

    const ptrdiff_t padding =
        (ptrdiff_t)(-addr & (uintptr_t)(align - 1));
#else
    /* Require the backing buffer to satisfy the alignment invariant. */
    const ptrdiff_t padding = -current->offset & (align - 1);
#endif
    if (count > PTRDIFF_MAX / size
        || (current->size + current->offset) < (size * count)) {
        fprintf(stderr, "[KLS] Failed %s() call.\n", __func__);
        return NULL;
    }
    char *p = (char*)current + current->offset - padding - size * count;
    current->prev_offset = current->offset;
    current->offset -= padding + size * count;
#ifdef KLS_DEBUG_CORE
    kls_log(current, "KLS", "Popped (%td) for Temp_KLS. Curr offset: { %p }.", size, (char*)kls + kls->offset);
#endif
    if (kls->conf.collect_stats) {
        kls->stats.tot_temp_pops += 1;
    }
    return p;
}

/**
 * Function to dupe a C string to a Koliseo, and return a pointer to the allocated string.
 * Unsafe, do not use.
 * @see KLS_PUSH_STR()
 * @see KLS__STRCPY()
 */
char* kls_strdup(Koliseo* kls, char* source)
{
    char* dest = KLS_PUSH_STR(kls, source);
    KLS__STRCPY(dest, source);
    return dest;
}

/**
 * Function to dupe a C string array to a Koliseo, and return a pointer to the allocated array.
 * Unsafe, do not use.
 * @see KLS_STRDUP()
 * @see KLS__STRCPY()
 */
char** kls_strdup_arr(Koliseo* kls, size_t count, char** source)
{
    char** strings = NULL;
    strings = KLS_PUSH_ARR(kls, char*, count);
    for (int i=0; i < count; i++) {
        strings[i] = KLS_STRDUP(kls, source[i]);
    }
    return strings;
}

/**
 * Function to dupe a C string to a Koliseo_Temp, and return a pointer to the allocated string.
 * Unsafe, do not use.
 * @see KLS_PUSH_STR_T()
 * @see KLS__STRCPY()
 */
char* kls_t_strdup(Koliseo_Temp* t_kls, char* source)
{
    char* dest = KLS_PUSH_STR_T(t_kls, source);
    KLS__STRCPY(dest, source);
    return dest;
}

/**
 * Function to dupe a C string array to a Koliseo_Temp, and return a pointer to the allocated array.
 * Unsafe, do not use.
 * @see KLS_STRDUP_T()
 * @see KLS__STRCPY()
 */
char** kls_t_strdup_arr(Koliseo_Temp* t_kls, size_t count, char** source)
{
    char** strings = NULL;
    strings = KLS_PUSH_ARR_T(t_kls, char*, count);
    for (int i=0; i < count; i++) {
        strings[i] = KLS_STRDUP_T(t_kls, source[i]);
    }
    return strings;
}
#endif // KOLISEO_HAS_EXPER
