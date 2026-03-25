/**
 * @file xyzZX_api.h
 * @brief Portable API macros for the XyZZX library, built on top of hedley.h
 */

#ifndef XYZZZX_API_H
#define XYZZZX_API_H

#include "hedley.h"

/* =========================================================================
 * VERSION
 * ========================================================================= */

#define XYZZZX_VERSION_MAJOR 1
#define XYZZZX_VERSION_MINOR 0
#define XYZZZX_VERSION_PATCH 0

/**
 * Numeric version: encoded as (major * 10000) + (minor * 100) + patch
 * e.g. 1.2.3  ->  10203
 *      2.14.7 ->  21407
 */
#define XYZZZX_VERSION_NUM \
    ((XYZZZX_VERSION_MAJOR * 10000) + \
     (XYZZZX_VERSION_MINOR *   100) + \
     (XYZZZX_VERSION_PATCH))

/** String version, e.g. "1.0.0" */
#define XYZZZX_STRINGIFY_(x) #x
#define XYZZZX_STRINGIFY(x)  XYZZZX_STRINGIFY_(x)

#define XYZZZX_VERSION_STR \
    XYZZZX_STRINGIFY(XYZZZX_VERSION_MAJOR) "." \
    XYZZZX_STRINGIFY(XYZZZX_VERSION_MINOR) "." \
    XYZZZX_STRINGIFY(XYZZZX_VERSION_PATCH)

/** Human-readable "about" string */
#define XYZZZX_ABOUT \
    "XyZZX Library v" XYZZZX_VERSION_STR \
    " -- Copyright (C) 2026 XyZZX Authors. All rights reserved."

/* =========================================================================
 * SYMBOL VISIBILITY  (hedley.h lines 1641-1676)
 *
 *  Define XYZZZX_BUILD when compiling the library itself.
 *  Consumers only include this header; they must NOT define XYZZZX_BUILD.
 * ========================================================================= */

/** Public API symbol – exported when building, imported when consuming. */
#if defined(XYZZZX_BUILD)
#   define XYZZZX_API  HEDLEY_PUBLIC   /* __declspec(dllexport) / visibility("default") */
#else
#   define XYZZZX_API  HEDLEY_IMPORT   /* __declspec(dllimport) / extern               */
#endif

/**
 * Private symbol – hidden from the shared-library ABI.
 * Use on internal helper functions that must never be called by consumers.
 * (hedley.h: HEDLEY_PRIVATE -> visibility("hidden") on ELF, empty on MSVC)
 */
#define XYZZZX_PRIVATE  HEDLEY_PRIVATE

/**
 * For functions that are provided only in a shared library and MUST be
 * loaded at runtime via dlopen/LoadLibrary + dlsym/GetProcAddress.
 * Marks the declaration as an import so that no static-link stub is emitted.
 */
#define XYZZZX_DYNLIB   HEDLEY_IMPORT

/* =========================================================================
 * INLINING  (hedley.h lines 1555-1638)
 * ========================================================================= */

/** Force inlining: __attribute__((always_inline)) / __forceinline */
#define XYZZZX_ALWAYS_INLINE  HEDLEY_ALWAYS_INLINE

/** Prevent inlining: __attribute__((noinline)) / __declspec(noinline) */
#define XYZZZX_NEVER_INLINE   HEDLEY_NEVER_INLINE

/* =========================================================================
 * FUNCTION ATTRIBUTES  (hedley.h lines 1399-1497)
 * ========================================================================= */

/**
 * Pure function: return value depends only on arguments + global state;
 * no observable side effects.  Enables CSE and other optimisations.
 * (hedley.h: __attribute__((pure)))
 */
#define XYZZZX_PURE    HEDLEY_PURE

/**
 * Const function: return value depends ONLY on arguments (no globals read);
 * strictly stronger than PURE.
 * (hedley.h: __attribute__((const)) or alias to HEDLEY_PURE)
 */
#define XYZZZX_CONST   HEDLEY_CONST

/**
 * Malloc-like: returned pointer does not alias any existing object.
 * (hedley.h: __attribute__((malloc)) / __declspec(restrict))
 *
 * Usage:
 *   XYZZZX_API XYZZZX_MALLOC(size)
 *   void *xyzZX_alloc(size_t size);
 *
 * The parameter name 'n' is kept as a documentation convention; it is
 * not evaluated – only the annotation matters to the compiler.
 */
#define XYZZZX_MALLOC(n)   HEDLEY_MALLOC   /* n = size (documentation only) */

/* =========================================================================
 * BRANCH PREDICTION HINTS  (hedley.h lines 1336-1393)
 * ========================================================================= */

/** Hint that the expression is TRUE in the common case. */
#define XYZZZX_LIKELY(expr)    HEDLEY_LIKELY(expr)

/** Hint that the expression is FALSE in the common case. */
#define XYZZZX_UNLIKELY(expr)  HEDLEY_UNLIKELY(expr)

/* =========================================================================
 * HOT / COLD  (not in this hedley.h build; defined here in Hedley style)
 * ========================================================================= */

#if !defined(XYZZZX_HOT)
#   if HEDLEY_HAS_ATTRIBUTE(hot) || HEDLEY_GCC_VERSION_CHECK(4,3,0)
#       define XYZZZX_HOT  __attribute__((__hot__))
#   else
#       define XYZZZX_HOT
#   endif
#endif

#if !defined(XYZZZX_COLD)
#   if HEDLEY_HAS_ATTRIBUTE(cold) || HEDLEY_GCC_VERSION_CHECK(4,3,0)
#       define XYZZZX_COLD  __attribute__((__cold__))
#   else
#       define XYZZZX_COLD
#   endif
#endif

/* =========================================================================
 * PRINTF FORMAT CHECKING  (hedley.h lines 1289-1318)
 *
 * Usage:
 *   XYZZZX_API XYZZZX_PRINTF(1, 2)
 *   void xyzZX_log(const char *fmt, ...);
 *
 *   fmt_idx    – 1-based index of the format-string argument
 *   first_arg  – 1-based index of the first variadic argument
 *                (use 0 for vprintf-style functions)
 * ========================================================================= */
#define XYZZZX_PRINTF(fmt_idx, first_arg) \
    HEDLEY_PRINTF_FORMAT(fmt_idx, first_arg)

/* =========================================================================
 * NO-RETURN  (hedley.h lines 1145-1186)
 *
 * Mark functions that never return (abort, longjmp wrappers, etc.)
 * Compiler uses this to suppress "missing return" warnings on callers.
 * ========================================================================= */
#define XYZZZX_NORETURN   HEDLEY_NO_RETURN

/* =========================================================================
 * PLUGIN METADATA MACROS
 *
 * These are purely declarative metadata tags embedded inside plugin
 * translation units.  They follow the same convention used by projects
 * such as GStreamer, LADSPA, LV2, and Audacity:
 *
 *   • Each macro expands to a static const char[] so the information
 *     survives in the object file and can be queried with `strings` or
 *     a dedicated loader.
 *   • XYZZZX_PLUGIN_AUTHOR / XYZZZX_PLUGIN_MAINTAINER may appear more
 *     than once in the same translation unit.
 *   • XYZZZX_PLUGIN_CALL_ON_INIT / XYZZZX_PLUGIN_CALL_ON_EXIT register
 *     constructor/destructor callbacks using __attribute__((constructor))
 *     on GCC/Clang or #pragma init_seg on MSVC.
 * ========================================================================= */

/** Plugin canonical name, e.g. XYZZZX_PLUGIN_NAME("my-effect") */
#define XYZZZX_PLUGIN_NAME(n) \
    static const char _xyzZX_plugin_name[] \
        HEDLEY_DIAGNOSTIC_DISABLE_CPP98_COMPAT_WRAP_((unused)) \
        = "" n ""

/** Plugin version string, e.g. XYZZZX_PLUGIN_VERSION("1.2.3") */
#define XYZZZX_PLUGIN_VERSION(v) \
    static const char _xyzZX_plugin_version[] \
        HEDLEY_DIAGNOSTIC_DISABLE_CPP98_COMPAT_WRAP_((unused)) \
        = "" v ""

/** SPDX license identifier, e.g. XYZZZX_PLUGIN_LICENSE("MIT") */
#define XYZZZX_PLUGIN_LICENSE(l) \
    static const char _xyzZX_plugin_license[] \
        HEDLEY_DIAGNOSTIC_DISABLE_CPP98_COMPAT_WRAP_((unused)) \
        = "" l ""

/** Short description, e.g. XYZZZX_PLUGIN_DESC("Adds reverb to audio") */
#define XYZZZX_PLUGIN_DESC(d) \
    static const char _xyzZX_plugin_desc[] \
        HEDLEY_DIAGNOSTIC_DISABLE_CPP98_COMPAT_WRAP_((unused)) \
        = "" d ""

/** Homepage / repository URL, e.g. XYZZZX_PLUGIN_HOMEPAGE("https://example.com") */
#define XYZZZX_PLUGIN_HOMEPAGE(u) \
    static const char _xyzZX_plugin_homepage[] \
        HEDLEY_DIAGNOSTIC_DISABLE_CPP98_COMPAT_WRAP_((unused)) \
        = "" u ""

/*
 * For MAINTAINER and AUTHOR we use a __COUNTER__-based unique symbol so the
 * macro can be repeated multiple times in the same translation unit without
 * triggering duplicate-symbol errors.
 *
 * __COUNTER__ is supported by GCC >= 4.3, Clang, MSVC >= 2005, and ICC.
 * On compilers without it we fall back to __LINE__ (still allows multiple
 * authors as long as they are on different lines, which is the normal case).
 */
#if defined(__COUNTER__)
#   define XYZZZX_PLUGIN_UNIQUE_ __COUNTER__
#else
#   define XYZZZX_PLUGIN_UNIQUE_ __LINE__
#endif

/* Internal paste helpers */
#define XYZZZX_PASTE__(a, b)  a##b
#define XYZZZX_PASTE_(a, b)   XYZZZX_PASTE__(a, b)

/**
 * Maintainer record.  May appear once or more.
 *   XYZZZX_PLUGIN_MAINTAINER("Alice Smith", "alice@example.com")
 */
#define XYZZZX_PLUGIN_MAINTAINER(n, e) \
    static const char \
        XYZZZX_PASTE_(_xyzZX_plugin_maintainer_, XYZZZX_PLUGIN_UNIQUE_)[] \
        HEDLEY_DIAGNOSTIC_DISABLE_CPP98_COMPAT_WRAP_((unused)) \
        = "maintainer:" n " <" e ">"

/**
 * Author record.  May appear multiple times.
 *   XYZZZX_PLUGIN_AUTHOR("Bob Jones", "bob@example.com")
 *   XYZZZX_PLUGIN_AUTHOR("Carol Wu",  "carol@example.com")
 */
#define XYZZZX_PLUGIN_AUTHOR(a, e) \
    static const char \
        XYZZZX_PASTE_(_xyzZX_plugin_author_, XYZZZX_PLUGIN_UNIQUE_)[] \
        HEDLEY_DIAGNOSTIC_DISABLE_CPP98_COMPAT_WRAP_((unused)) \
        = "author:" a " <" e ">"

/* -------------------------------------------------------------------------
 * Constructor / destructor callbacks
 * ------------------------------------------------------------------------- */

#if defined(_MSC_VER)
    /*
     * MSVC: use CRT init-seg hooks.
     * The function is placed in the .CRT$XCU (constructor) or .CRT$XPU
     * (pre-termination) segment and called automatically by the CRT.
     */
#   pragma section(".CRT$XCU", read)
#   pragma section(".CRT$XPU", read)

#   define XYZZZX_PLUGIN_CALL_ON_INIT(fn)                                  \
        static void fn(void);                                               \
        __declspec(allocate(".CRT$XCU"))                                    \
        static void (*XYZZZX_PASTE_(_xyzZX_init_ptr_, __COUNTER__))(void)  \
            = (fn);                                                         \
        static void fn(void)

#   define XYZZZX_PLUGIN_CALL_ON_EXIT(fn)                                  \
        static void fn(void);                                               \
        __declspec(allocate(".CRT$XPU"))                                    \
        static void (*XYZZZX_PASTE_(_xyzZX_exit_ptr_, __COUNTER__))(void)  \
            = (fn);                                                         \
        static void fn(void)

#elif defined(__GNUC__) || defined(__clang__)
    /*
     * GCC / Clang: __attribute__((constructor)) / __attribute__((destructor))
     * Priority 101 leaves room below 100 for C++ static objects.
     */
#   define XYZZZX_PLUGIN_CALL_ON_INIT(fn)  \
        __attribute__((__constructor__(101))) static void fn(void)

#   define XYZZZX_PLUGIN_CALL_ON_EXIT(fn)  \
        __attribute__((__destructor__(101))) static void fn(void)

#else
    /* Unknown toolchain: best-effort via _init / _fini weak symbols. */
#   define XYZZZX_PLUGIN_CALL_ON_INIT(fn)  static void fn(void)
#   define XYZZZX_PLUGIN_CALL_ON_EXIT(fn)  static void fn(void)
#   warning "XYZZZX: automatic plugin init/exit not supported on this compiler."
#endif

#endif /* XYZZZX_API_H */
