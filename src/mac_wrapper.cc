// -*- C++ -*-

/**
 * @file   macwrapper.cpp
 * @brief  Replaces malloc family on Macs with custom versions.
 * @author Emery Berger <http://www.emeryberger.com>
 * @note   Copyright (C) 2010-2018 by Emery Berger, University of Massachusetts Amherst.
 */

#ifndef __APPLE__
#error "This file is for use on Mac OS only."
#endif

#include <cstdlib>
using namespace std;

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <malloc/malloc.h>
#include <errno.h>

#include <unistd.h>

/*
  To use this library,
  you only need to define the following allocation functions:

  - xxmalloc
  - xxfree
  - xxmalloc_usable_size
  - xxmalloc_lock
  - xxmalloc_unlock

  See the extern "C" block below for function prototypes and more
  details. YOU SHOULD NOT NEED TO MODIFY ANY OF THE CODE HERE TO
  SUPPORT ANY ALLOCATOR.


  LIMITATIONS:

  - This wrapper assumes that the underlying allocator will do "the
    right thing" when xxfree() is called with a pointer internal to an
    allocated object. Header-based allocators, for example, need not
    apply.

  - This wrapper also assumes that there is some way to lock all the
    heaps used by a given allocator; however, such support is only
    required by programs that also call fork(). In case your program
    does not, the lock and unlock calls given below can be no-ops.

*/

#include <assert.h>

#include "wrappers/macinterpose.h"
#include "meshable_arena.h"
#include "dispatch_utils.h"

//////////
//////////

// All replacement functions get the prefix "replace_".

extern "C" {

MESH_EXPORT void *replace_malloc(size_t sz) { __builtin_trap() /* STUB: not implemented */; }

#if 0  // Disabled pending wider support for sized deallocation.
  void   replace_free_sized (void * ptr, size_t sz) { __builtin_trap() /* STUB: not implemented */; }
#endif

MESH_EXPORT size_t replace_malloc_usable_size(void *ptr) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_free(void *ptr) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT size_t replace_malloc_good_size(size_t sz) { __builtin_trap() /* STUB: not implemented */; }

static void *_extended_realloc(void *ptr, size_t sz, bool isReallocf) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_realloc(void *ptr, size_t sz) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_reallocf(void *ptr, size_t sz) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_calloc(size_t elsize, size_t nelems) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT char *replace_strdup(const char *s) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_memalign(size_t alignment, size_t size) { __builtin_trap() /* STUB: not implemented */; }

#if 0
  void * replace_aligned_alloc (size_t alignment, size_t size) { __builtin_trap() /* STUB: not implemented */; }
#endif

MESH_EXPORT int replace_posix_memalign(void **memptr, size_t alignment, size_t size) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_valloc(size_t sz) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_vfree(void *ptr) { __builtin_trap() /* STUB: not implemented */; }
}

/////////
/////////

extern "C" {
// operator new
MESH_EXPORT void *_Znwm(unsigned long);
MESH_EXPORT void *_Znam(unsigned long);

// operator delete
MESH_EXPORT void _ZdlPv(void *);
MESH_EXPORT void _ZdaPv(void *);

// nothrow variants
// operator new nothrow
MESH_EXPORT void *_ZnwmRKSt9nothrow_t();
MESH_EXPORT void *_ZnamRKSt9nothrow_t();
// operator delete nothrow
MESH_EXPORT void _ZdaPvRKSt9nothrow_t(void *);
MESH_EXPORT void _ZdlPvRKSt9nothrow_t(void *);

MESH_EXPORT void _malloc_fork_prepare();
MESH_EXPORT void _malloc_fork_parent();
MESH_EXPORT void _malloc_fork_child();
}

static malloc_zone_t theDefaultZone;

extern "C" {

MESH_EXPORT malloc_zone_t *replace_malloc_create_zone(vm_size_t, unsigned) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT malloc_zone_t *replace_malloc_default_zone() { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT malloc_zone_t *replace_malloc_default_purgeable_zone() { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_destroy_zone(malloc_zone_t *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT kern_return_t replace_malloc_get_all_zones(task_t, memory_reader_t, vm_address_t **addresses,
                                                       unsigned *count) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT const char *replace_malloc_get_zone_name(malloc_zone_t *z) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_printf(const char *, ...) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT size_t replace_internal_malloc_zone_size(malloc_zone_t *, const void *ptr) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT int replace_malloc_jumpstart(int) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_set_zone_name(malloc_zone_t *, const char *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT unsigned replace_malloc_zone_batch_malloc(malloc_zone_t *, size_t sz, void **results,
                                                      unsigned num_requested) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_batch_free(malloc_zone_t *, void **to_be_freed, unsigned num) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_malloc_zone_calloc(malloc_zone_t *, size_t n, size_t size) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT bool replace_malloc_zone_check(malloc_zone_t *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_free(malloc_zone_t *, void *ptr) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_free_definite_size(malloc_zone_t *, void *ptr, size_t) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT malloc_zone_t *replace_malloc_zone_from_ptr(const void *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_log(malloc_zone_t *, void *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_malloc_zone_malloc(malloc_zone_t *, size_t size) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_print(malloc_zone_t *, bool) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_print_ptr_info(void *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_malloc_zone_realloc(malloc_zone_t *, void *ptr, size_t size) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_register(malloc_zone_t *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_malloc_zone_memalign(malloc_zone_t *, size_t alignment, size_t size) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace_malloc_zone_unregister(malloc_zone_t *) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void *replace_malloc_zone_valloc(malloc_zone_t *, size_t size) { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace__malloc_fork_child() { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace__malloc_fork_parent() { __builtin_trap() /* STUB: not implemented */; }

MESH_EXPORT void replace__malloc_fork_prepare() { __builtin_trap() /* STUB: not implemented */; }
}

extern "C" MESH_EXPORT void vfree(void *);
extern "C" MESH_EXPORT int malloc_jumpstart(int);

// Now interpose everything.

#ifndef HL_REPLACE_MALLOC_OPS
#define HL_REPLACE_MALLOC_OPS 1
#endif

#define HL_REPLACE_ZONES 0

#if HL_REPLACE_MALLOC_OPS

MAC_INTERPOSE(replace__malloc_fork_child, _malloc_fork_child);
MAC_INTERPOSE(replace__malloc_fork_parent, _malloc_fork_parent);
MAC_INTERPOSE(replace__malloc_fork_prepare, _malloc_fork_prepare);
// MAC_INTERPOSE(replace_aligned_alloc, aligned_alloc);
MAC_INTERPOSE(replace_calloc, calloc);
MAC_INTERPOSE(replace_free, _ZdaPv);
MAC_INTERPOSE(replace_free, _ZdaPvRKSt9nothrow_t);
MAC_INTERPOSE(replace_free, _ZdlPv);
MAC_INTERPOSE(replace_free, _ZdlPvRKSt9nothrow_t);
MAC_INTERPOSE(replace_free, free);
MAC_INTERPOSE(replace_free, vfree);
MAC_INTERPOSE(replace_malloc, _Znam);
MAC_INTERPOSE(replace_malloc, _ZnamRKSt9nothrow_t);
MAC_INTERPOSE(replace_malloc, _Znwm);
MAC_INTERPOSE(replace_malloc, _ZnwmRKSt9nothrow_t);
MAC_INTERPOSE(replace_malloc, malloc);
#if HL_REPLACE_ZONES
MAC_INTERPOSE(replace_malloc_create_zone, malloc_create_zone);
MAC_INTERPOSE(replace_malloc_default_purgeable_zone, malloc_default_purgeable_zone);
MAC_INTERPOSE(replace_malloc_default_zone, malloc_default_zone);
MAC_INTERPOSE(replace_malloc_destroy_zone, malloc_destroy_zone);
MAC_INTERPOSE(replace_malloc_get_all_zones, malloc_get_all_zones);
MAC_INTERPOSE(replace_malloc_get_zone_name, malloc_get_zone_name);
#endif
MAC_INTERPOSE(replace_malloc_good_size, malloc_good_size);
#if HL_REPLACE_ZONES
MAC_INTERPOSE(replace_malloc_jumpstart, malloc_jumpstart);
#endif
MAC_INTERPOSE(replace_malloc_printf, malloc_printf);
MAC_INTERPOSE(replace_malloc_set_zone_name, malloc_set_zone_name);
MAC_INTERPOSE(replace_malloc_usable_size, malloc_size);
#if HL_REPLACE_ZONES
MAC_INTERPOSE(replace_malloc_zone_batch_free, malloc_zone_batch_free);
MAC_INTERPOSE(replace_malloc_zone_batch_malloc, malloc_zone_batch_malloc);
MAC_INTERPOSE(replace_malloc_zone_calloc, malloc_zone_calloc);
MAC_INTERPOSE(replace_malloc_zone_check, malloc_zone_check);
MAC_INTERPOSE(replace_malloc_zone_free, malloc_zone_free);
MAC_INTERPOSE(replace_malloc_zone_from_ptr, malloc_zone_from_ptr);
MAC_INTERPOSE(replace_malloc_zone_log, malloc_zone_log);
MAC_INTERPOSE(replace_malloc_zone_malloc, malloc_zone_malloc);
MAC_INTERPOSE(replace_malloc_zone_memalign, malloc_zone_memalign);
MAC_INTERPOSE(replace_malloc_zone_print, malloc_zone_print);
MAC_INTERPOSE(replace_malloc_zone_print_ptr_info, malloc_zone_print_ptr_info);
MAC_INTERPOSE(replace_malloc_zone_realloc, malloc_zone_realloc);
MAC_INTERPOSE(replace_malloc_zone_register, malloc_zone_register);
MAC_INTERPOSE(replace_malloc_zone_unregister, malloc_zone_unregister);
MAC_INTERPOSE(replace_malloc_zone_valloc, malloc_zone_valloc);
#endif
MAC_INTERPOSE(replace_posix_memalign, posix_memalign);
MAC_INTERPOSE(replace_realloc, realloc);
MAC_INTERPOSE(replace_reallocf, reallocf);
MAC_INTERPOSE(replace_strdup, strdup);
MAC_INTERPOSE(replace_valloc, valloc);

#endif

// A class to initialize exactly one malloc zone with the calls used
// by our replacement.

static const char *theOneTrueZoneName = "DefaultMallocZone";

class initializeDefaultZone {
public:
  initializeDefaultZone() { __builtin_trap() /* STUB: not implemented */; }
};

// Force initialization of the default zone.

#if REPLACE_ZONES
static initializeDefaultZone initMe;
#endif
