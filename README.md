# koliseo

## A C library for a simple arena allocator.

## Table of Contents

+ [What is this thing?](#witt)
  + [Basic example](#basic_example)
  + [Signed sizes](#signed_sizes)
  + [Alignment](#alignment)
  + [Prerequisites](#prerequisites)
  + [Configuration](#config)
  + [Building](#building)
  + [Extra features](#extra_features)
    + [Debug](#extra_debug)
    + [Thread-local push error buffer](#extra_push_errbuf)
    + [Optional abort](#extra_paranoid)
    + [Optional address alignment](#extra_addr_align)
    + [Locate](#extra_locate)
    + [Gulp](#extra_gulp)
    + [Region](#extra_region)
    + [Templates](#templates)
    + [Experimental](#extra_exper)
    + [How to use extras](#extra_howto)
  + [Error handling](#errors)
  + [Extensions](#extensions)
  + [Documentation](#docs)
  + [Supported platforms](#support)
+ [Credits](#credits)
+ [Todo](#todo)

## What is this thing? <a name = "witt"></a>

  This is a C library for an arena allocator, whose arenas are named `Koliseo`.
  It offers:
  - A basic API to perform initialisation, push (request arena memory), reset and free of a `Koliseo`.
  - A dedicated temporary arena `Koliseo_Temp` API
  - Support for `ASan` checks on arena memory usage
  - Support for optional chaining of arenas on space exhaustion
  - Customizable error handling (see [this section](#errors))
  - Customizable extension slot (see [this section](#extensions))
    - See the [region](#extra_region) section for an example
  - Customizable templates for data structs using the arena (see [this section](#templates))
  - Optional extra features (see [this section](#extra_features))

  If you compile it without defining any special macros, you will get the basic functionality.
  It uses some `C11` features (`_Alignof`, `max_align_t`) with common fallbacks, so it should build on most `C99/C++99` compilers.

## Basic example <a name = "basic_example"></a>

  This is a basic usage example, initialising a Koliseo and then pushing an example pointer.
  You can build it by running:

  `gcc static/basic_example.c src/koliseo.c -o basic_example`

  For a more complete example, including `Koliseo_Temp` usage, check out [demo.c](./static/demo.c) provided in `static` folder.


```c
typedef struct Example {
    int val;
} Example;

#define KOLISEO_HAS_DEFAULT_PUSH_ERRBUF
#include "../src/koliseo.h"

static char my_buf[KLS_DEFAULT_SIZE]; // Used for a non-owning, non-growable Koliseo.

int main(void)
{
    //Init the arena. This uses KLS_DEFAULT_ALLOC_STRAT, making this Koliseo owning.
    Koliseo* kls = kls_new(KLS_DEFAULT_SIZE);
    if (!kls) {
        fprintf(stderr, "Failed Koliseo allocation\n");
        return 1;
    }

    //Use the arena (see demo for Koliseo_Temp usage)
    Example* e = KLS_PUSH(kls, Example);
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
    Koliseo *non_owning_kls = kls_new_alloc(KLS_DEFAULT_SIZE,
        kls_alloc_strat_buf(my_buf));
    if (!non_owning_kls) {
        fprintf(stderr, "Failed Koliseo allocation\n");
        return 1;
    }

    int* foo = KLS_PUSH(non_owning_kls, int);

    //Free the arena (underlying memory is not owned and not freed)
    if (!kls_free(non_owning_kls)) return 1;
    return 0;
}
```

  After including the `koliseo.h` header:

  - To initialise a default arena:
  ```c
  Koliseo* kls_new(size_t)
  ```
  - To request memory for a specific type:
  ```c
  Type* KLS_PUSH(Koliseo* kls, Type)
  ```
  - For C strings, you can use:
  ```c
  char* KLS_PUSH_STR(Koliseo* kls, char* cstring)
  ```
  - Also, a couple unsafe utility macros (not recommended to use, for now):
  ```c
  char* KLS_STRDUP(Koliseo* kls, char* source, char* dest)
  ```
  - To free the arena:
  ```c
  bool kls_free(Koliseo* kls)
  ```

  For more documentation on the available functions, see [this section.](#docs)

## Signed sizes <a name = "signed_sizes"></a>

  This library uses signed sizes (`ptrdiff_t`), meaning it does not support sizes above `PTRDIFF_MAX`. Trying to use one should result in an error.

## Alignment <a name = "alignment"></a>

  This library uses offset-based alignment, whose correctness has an upper limit in the backing memory alignment.

  Address-based alignment needs `uintptr_t` and the conversion only guarantees a round-trip, so it's not used by default.

  If you want to use address-based alignment, padding the pointer instead of the offset, you can build with `-DKLS_USE_ADDR_ALIGN`. This will disable checks on for overalign.

  Users can use `KLS_Alloc_Strat.align` to pass in the alignment themselves.
  When that field is `0`, `Koliseo` initialisation probes base alignment using `uintptr_t`, which means on platforms lacking support for that it only supports alignment of `1`.

  When using `malloc` as a provider, support for fundamental alignment is guaranteed (`align <= KLS_ALIGNOF(max_align_t)`).
  When using a static buffer, you can use `alignas` if you have support for it.

  If you want to turn off the checks for overaligned requests without using address-based alignment, use `KLS_Conf.ignore_base_align`.

## Prerequisites <a name = "prerequisites"></a>

  To build the `demo` binary, you need:
  * `automake` and `autoconf` to generate the needed `Makefile`
  * `make` to build the binary
  * `gcc` or `clang`, for building `demo`


  To bootstrap and use the `./anvil` tool to build all amboso-supported tags for `demo`, you also need either:

  * `bash >4.x, gawk` if you want to use `amboso`
  * `rustc` if you want to use `invil`


## Configuration <a name = "config"></a>

  To prepare the files needed by `autotools`, run:

  ```sh
  aclocal
  autoconf
  automake --add-missing
  ./configure # Optionally, with --enable-debug or --host
  make
  ```

  You will get a `./configure` script, which you can use to enable debug mode or other features.

  - Run `./configure --host x86-64-w64-mingw32` to setup the `Makefile` appropriately for a `x86_64-w64-mingw32` build.
  - Run `./configure --enable-debug` to setup the `Makefile` appropriately and build with `-DKLS_DEBUG_CORE` flag.
    - By default, enabling debug this way also adds `-DKLS_SETCONF_DEBUG` to the demo build. This preproc guard lets you really debug kls initialisation, by printing logs from inside `kls_set_conf()`.
  - Run `./configure --enable-locate` to setup the `Makefile` appropriately and build with `-DKOLISEO_HAS_LOCATE` flag.
  - Run `./configure --enable-push-errbuf` to setup the `Makefile` appropriately and build with `-DKOLISEO_HAS_DEFAULT_PUSH_ERRBUF` flag.
  - Run `./configure --enable-paranoid` to setup the `Makefile` appropriately and build with `-DKLS_PARANOID` flag.
  - Run `./configure --enable-region` to setup the `Makefile` appropriately and build with `-DKOLISEO_HAS_REGION` flag. :construction: (After 0.5, this is no longer relevant) :construction:
  - Run `./configure --enable-gulp` to setup the `Makefile` appropriately and build with `-DKOLISEO_HAS_GULP` flag. :construction: (After 0.5, this is no longer relevant) :construction:
  - Run `./configure --enable-exper` to setup the `Makefile` appropriately and build with `-DKOLISEO_HAS_EXPER` flag.


## Building <a name = "building"></a>

  To build both the `libkoliseo.so` lib and `demo` binary, run:
  * `./configure`, which should generate the `Makefile`. See [Configuration](#config) section.
  * `make`, to build all target

## Extra features <a name = "extra_features"></a>

  By default, extended functionalities are not included in the build, with each feature needing a preprocessor macro to be defined before including the library header.
  You can find hints on configuration [here,](#config) or the list of macros [here.](#extras_howto)

### :construction: Disclaimer: after version 0.5, the Region and Gulp features are no longer bundled in the main koliseo.c file, after being moved to their own files. Read below for more info. :construction:

### Core debug <a name = "extra_debug"></a>

  Extra debug for core calls, may be too verbose for some applications.

### Thread-local push error buffer <a name = "extra_push_errbuf"></a>

  Thread-local buffer for last push error (`errno`-like).
  On builds missing support for `thread_local`, `KLS_HAS_DEFAULT_PUSH_ERRBUF` is defined as `0`.

### Optional abort <a name = "extra_paranoid"></a>

  Optional `abort()` just before returning `NULL` from a `push`/`repush` call.

### Optional address alignment <a name = "extra_addr_align"></a>

  Optional usage of `uintptr_t` conversion for aligning returned pointers independently of backing buffer alignment.

  For more details, see the [alignment](#alignment) section.

### Locate <a name = "extra_locate"></a>

  Improved diagnostics with source location for errors and logs.

### Gulp <a name = "extra_gulp"></a>

  :construction: Disclaimer: after version 0.5, the Gulp feature is no longer present inside the main koliseo.c file. It has been reimplemented in [kls_gulp.h](./src/kls_gulp.h) file. :construction:

  Utility to memory-map a file (always the best idea, right?) to a C string, by providing the filepath.
  - Also includes a minimal string-view API, in case you want to work on the file contents differently.

### Region <a name = "extra_region"></a>


  :construction: Disclaimer: after version 0.5, the Region feature is no longer present inside the main koliseo.c file. It has been reimplemented as an extension, in kls_region.c file. :construction:
  :construction: See the [Extension section](#extensions). :construction:

  A ready-to-go index for every allocation you make.
  - It uses a linked list and has some the memory overhead, due to hosting a couple static string buffers for the tags, so it may not be suited for all usecases.
  - Offers extended API with tagging arguments, to type/name your references
  - For now, two allocations backends can be chosen for the list, it can be stored:
    - In an inner Koliseo (this puts an extra limit to the total number of single allocations)
    - :construction: Since 0.5.2, a new backend is available which leverages growable Koliseo to avoid the extra limit on total number of single allocations. :construction:
    - Using the global allocator (from malloc)
  - Extra utility functions
    - Help you estimate relative memory usage by some particular type of object. May prove useful in some scenarios.

### Templates <a name = "templates"></a>

  The `templates/` directory hosts some template headers for different data structures.
  You can find examples on how to use them in the `static/` directory.

  For example:

  Any time `LIST_T` is defined before including `templates/list.h` or `templates/dllist.h`, respectively a basic linked-list or a doubly-linked list implementation supporting `Koliseo` allocation will be declared for the passed type.
  - It can be done also after building a static object for the library.

  The `LIST_T` macro and the `templates/list.h` or `templates/dllist.h` should be repeatable without issues, allowing definition of more than one list interface.

  This is implemented using some code-generating macros, which could rended build time slower if overused.

  Defining the `LIST_NAME`, `LIST_PREFIX` and `LIST_LINKAGE` can allow customisation for each list implementation:
  - `LIST_NAME`: The name of the data type to be generated.
    - If not given, will expand to something like `list_int` for an `int`.
  - `LIST_PREFIX`: Prefix for generated functions.
    - If not given, will expand to something `LIST_NAME` + `_`. (eg. `list_int_`)
  - `LIST_LINKAGE`: Customize the linkage of the function.
    - If not given, will expand to `static inline`.

  This is inspired by the dynamic array example by [David Priver](#credits).

### Experimental <a name = "extra_exper"></a>

  Include some experimental (NOT WELL TESTED. USE WITH CAUTION) functions.

  In particular, enables the dreaded `pop` operation and its functions.

### How to enable extra features<a name = "extra_howto"></a>

  To aid in building with extra features, see [this section.](#config)

  The preprocessor macros to enable them manually are:

  - Region: `KOLISEO_HAS_REGION` :construction: (After 0.5, this macro is no longer used) :construction:
  - Debug: `KLS_DEBUG_CORE`
  - Locate: `KOLISEO_HAS_LOCATE`
  - Thread-local push error buffer: `KOLISEO_HAS_DEFAULT_PUSH_ERRBUF`
  - Gulp: `KOLISEO_HAS_GULP` :construction: (After 0.5, this macro is no longer used) :construction:
  - Address alignment: `KLS_USE_ADDR_ALIGN`
  - Experimental: `KOLISEO_HAS_EXPER`

## Error handling <a name = "errors"></a>

  You can set a custom error handler to override the default behaviour:

```c
#ifndef KOLISEO_HAS_LOCATE
typedef void(KLS_Push_Err_Handler)(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name); /**< Used to pass an error handler for push call error.*/
#else
typedef void(KLS_Push_Err_Handler)(struct Koliseo* kls, ptrdiff_t available, ptrdiff_t padding, ptrdiff_t size, ptrdiff_t align, ptrdiff_t count, KLS_Push_Error error, const char* caller_name, Koliseo_Loc loc); /**< Used to pass an error handler for push call error.*/
#endif

typedef struct KLS_Conf {
    // [More fields...]
    KLS_Push_Err_Handler* push_err_handler; /**< Used to pass custom error handler for push calls.*/
} KLS_Conf;
```

  Default handler prints a notice to `stderr`.
  If you want the library to also call `abort()` by default when a push/repush call would return `NULL`, build with [`KLS_PARANOID`](#extra_paranoid).

## Extensions <a name = "extensions"></a>

  You can define your own extensions to the allocator, which gives several hook points in its usage:

```c
typedef struct KLS_Hooks {
    KLS_hook_on_new* on_new_handler; /**< Used to pass custom new handler for kls_new_alloc calls.*/
    KLS_hook_on_free* on_free_handler; /**< Used to pass custom free handler for kls_free calls.*/
    KLS_hook_on_push* on_push_handler; /**< Used to pass custom push handler for kls_push calls.*/
    KLS_hook_on_repush_last* on_repush_last_handler; /**< Used to pass custom push handler for kls_repush calls that extend the last allocation (otherwise, the on_push handler fires).*/
    KLS_hook_on_temp_start* on_temp_start_handler; /**< Used to pass custom start handler for kls_temp_start calls.*/
    KLS_hook_on_temp_free* on_temp_free_handler; /**< Used to pass custom free handler for kls_temp_end calls.*/
    KLS_hook_on_temp_push* on_temp_push_handler; /**< Used to pass custom push handler for kls_temp_push calls.*/
    KLS_hook_on_temp_repush_last* on_temp_repush_last_handler; /**< Used to pass custom push handler for kls_temp_repush calls that extend the last allocation (otherwise, the on_temp_push handler fires).*/
} KLS_Hooks;
```
  For example, `src/kls_region.h` shows how to implement support for keeping track of all allocated memory regions. See the [Region section](#extra_region).

## Documentation <a name = "docs"></a>

  HTML docs are available at [this Github Pages link](https://jgabaut.github.io/koliseo-docs/index.html).

  You can also get the ready pdf version of the docs from the latest release.

  If you have `doxygen` you can generate the HTML yourself, or even the pdf if you have `doxygen-latex` or equivalents.

## Supported platforms <a name = "support"></a>

  ATM the code should build for:
  - `x86_64-Linux`
  - `darwin-arm64`
  - `x86_64-w64-mingw32` to target `Windows`.
    - This build, while mostly identical to `Linux`/`macOS`, is less tested.

## Credits <a name = "credits"></a>

  Thanks to [skeeto](https://www.reddit.com/user/skeeto/) for showing me the original base implementation.

  Thanks to [Mako](https://www.instagram.com/mako_x_tattoo/) for the repo banner.

  Thanks to [Tsoding](https://github.com/tsoding) for its creative string view library ([repo](https://github.com/tsoding/sv)), which indeed does things so simply you mostly can't do anything different.

  Thanks to [David Priver](https://www.davidpriver.com/ctemplates.html#template-headers.) for its dynamic array template example.

## Todo <a name = "todo"></a>
  - Add support for `WASM`
