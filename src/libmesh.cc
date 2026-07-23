// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <stdlib.h>

#ifdef __linux__
#include <sys/auxv.h>
#include <unistd.h>
#endif

#include "runtime.h"
#include "thread_local_heap.h"
#include "runtime_impl.h"
#include "dispatch_utils.h"
#include "ifunc_resolver.h"

using namespace mesh;

static __attribute__((constructor)) void libmesh_init() { __builtin_trap() /* STUB: not implemented */; }

static __attribute__((destructor)) void libmesh_fini() { __builtin_trap() /* STUB: not implemented */; }

namespace mesh {

template <size_t PageSize>
ATTRIBUTE_NEVER_INLINE void *allocSlowpath(size_t sz) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
ATTRIBUTE_NEVER_INLINE __attribute__((unused)) void *cxxNewSlowpath(size_t sz) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
ATTRIBUTE_NEVER_INLINE void freeSlowpath(void *ptr) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
ATTRIBUTE_NEVER_INLINE void *reallocSlowpath(void *oldPtr, size_t newSize) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
ATTRIBUTE_NEVER_INLINE void *callocSlowpath(size_t count, size_t size) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
ATTRIBUTE_NEVER_INLINE size_t usableSizeSlowpath(void *ptr) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
ATTRIBUTE_NEVER_INLINE void *memalignSlowpath(size_t alignment, size_t size) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace mesh

// Implementation templates for IFUNC or dispatch
template <size_t PageSize>
static void *mesh_malloc_impl(size_t sz) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static void mesh_free_impl(void *ptr) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static void mesh_sized_free_impl(void *ptr, size_t sz) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static void *mesh_realloc_impl(void *oldPtr, size_t newSize) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static size_t mesh_malloc_usable_size_impl(void *ptr) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static void *mesh_memalign_impl(size_t alignment, size_t size) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static void *mesh_calloc_impl(size_t count, size_t size) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__linux__) && defined(__aarch64__)
// ===================================================================
// IFUNC Resolver Functions (ARM64 Linux only)
// ===================================================================
// These resolver functions are called by the dynamic linker to determine
// which implementation to use for each memory allocation function.
// They run ONCE per function at program startup, before main().
//
// The resolver selects between 4KB and 16KB page implementations based
// on the actual system page size detected from the auxiliary vector.
//
// CRITICAL: These functions run in the restricted IFUNC environment:
//   - No access to global variables (not initialized yet)
//   - No library functions available
//   - Must be completely self-contained
//   - Must use no_stack_protector attribute (stack guard not set up)
//
// The dynamic linker replaces calls to mesh_malloc, mesh_free, etc.
// with direct calls to the selected implementation (mesh_malloc_impl<4096>
// or mesh_malloc_impl<16384>), eliminating runtime overhead.
//
// Note: x86_64 Linux always uses 4KB pages, so we use compile-time
// dispatch instead of IFUNC there (the branch is optimized away).
// ===================================================================
extern "C" {
typedef void *(*malloc_func)(size_t);
typedef void (*free_func)(void *);
typedef void (*sized_free_func)(void *, size_t);
typedef void *(*realloc_func)(void *, size_t);
typedef size_t (*usable_size_func)(void *);
typedef void *(*memalign_func)(size_t, size_t);
typedef void *(*calloc_func)(size_t, size_t);

__attribute__((no_stack_protector)) static malloc_func resolve_mesh_malloc() { __builtin_trap() /* STUB: not implemented */; }
__attribute__((no_stack_protector)) static free_func resolve_mesh_free() { __builtin_trap() /* STUB: not implemented */; }
__attribute__((no_stack_protector)) static sized_free_func resolve_mesh_sized_free() { __builtin_trap() /* STUB: not implemented */; }
__attribute__((no_stack_protector)) static realloc_func resolve_mesh_realloc() { __builtin_trap() /* STUB: not implemented */; }
__attribute__((no_stack_protector)) static usable_size_func resolve_mesh_malloc_usable_size() { __builtin_trap() /* STUB: not implemented */; }
__attribute__((no_stack_protector)) static memalign_func resolve_mesh_memalign() { __builtin_trap() /* STUB: not implemented */; }
__attribute__((no_stack_protector)) static calloc_func resolve_mesh_calloc() { __builtin_trap() /* STUB: not implemented */; }
}
#endif

extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN void *mesh_malloc(size_t sz)
#if defined(__linux__) && defined(__aarch64__)
    __attribute__((ifunc("resolve_mesh_malloc")));
#else
{
  if (likely(getPageSize() == kPageSize4K)) {
    return mesh_malloc_impl<kPageSize4K>(sz);
  } else {
    return mesh_malloc_impl<kPageSize16K>(sz);
  }
}
#endif
#define xxmalloc mesh_malloc

extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN void mesh_free(void *ptr)
#if defined(__linux__) && defined(__aarch64__)
    __attribute__((ifunc("resolve_mesh_free")));
#else
{
  if (likely(getPageSize() == kPageSize4K)) {
    mesh_free_impl<kPageSize4K>(ptr);
  } else {
    mesh_free_impl<kPageSize16K>(ptr);
  }
}
#endif
#define xxfree mesh_free

extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN void mesh_sized_free(void *ptr, size_t sz)
#if defined(__linux__) && defined(__aarch64__)
    __attribute__((ifunc("resolve_mesh_sized_free")));
#else
{
  if (likely(getPageSize() == kPageSize4K)) {
    mesh_sized_free_impl<kPageSize4K>(ptr, sz);
  } else {
    mesh_sized_free_impl<kPageSize16K>(ptr, sz);
  }
}
#endif

extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN void *mesh_realloc(void *oldPtr, size_t newSize)
#if defined(__linux__) && defined(__aarch64__)
    __attribute__((ifunc("resolve_mesh_realloc")));
#else
{
  if (likely(getPageSize() == kPageSize4K)) {
    return mesh_realloc_impl<kPageSize4K>(oldPtr, newSize);
  } else {
    return mesh_realloc_impl<kPageSize16K>(oldPtr, newSize);
  }
}
#endif

#if defined(__FreeBSD__)
extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN void *mesh_reallocarray(void *oldPtr, size_t count, size_t size) { __builtin_trap() /* STUB: not implemented */; }
#endif

#ifndef __FreeBSD__
extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN size_t mesh_malloc_usable_size(void *ptr)
#else
extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN size_t mesh_malloc_usable_size(const void *cptr)
#endif
#if defined(__linux__) && defined(__aarch64__)
    __attribute__((ifunc("resolve_mesh_malloc_usable_size")));
#else
{
#ifdef __FreeBSD__
  void *ptr = const_cast<void *>(cptr);
#endif
  if (likely(getPageSize() == kPageSize4K)) {
    return mesh_malloc_usable_size_impl<kPageSize4K>(ptr);
  } else {
    return mesh_malloc_usable_size_impl<kPageSize16K>(ptr);
  }
}
#endif
#define xxmalloc_usable_size mesh_malloc_usable_size

extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN void *mesh_memalign(size_t alignment, size_t size)
#if !defined(__FreeBSD__) && !defined(__SVR4)
    throw()
#endif
#if defined(__linux__) && defined(__aarch64__)
        __attribute__((ifunc("resolve_mesh_memalign")));
#else
{
  if (likely(getPageSize() == kPageSize4K)) {
    return mesh_memalign_impl<kPageSize4K>(alignment, size);
  } else {
    return mesh_memalign_impl<kPageSize16K>(alignment, size);
  }
}
#endif

extern "C" MESH_EXPORT CACHELINE_ALIGNED_FN void *mesh_calloc(size_t count, size_t size)
#if defined(__linux__) && defined(__aarch64__)
    __attribute__((ifunc("resolve_mesh_calloc")));
#else
{
  if (likely(getPageSize() == kPageSize4K)) {
    return mesh_calloc_impl<kPageSize4K>(count, size);
  } else {
    return mesh_calloc_impl<kPageSize16K>(count, size);
  }
}
#endif

extern "C" {
#ifdef __linux__
size_t MESH_EXPORT mesh_usable_size(void *ptr) __attribute__((weak, alias("mesh_malloc_usable_size")));
#else
// aliases are not supported on darwin
size_t MESH_EXPORT mesh_usable_size(void *ptr) { __builtin_trap() /* STUB: not implemented */; }
#endif  // __linux__

// ensure we don't concurrently allocate/mess with internal heap data
// structures while forking.  This is not normally invoked when
// libmesh is dynamically linked or LD_PRELOADed into a binary.
void MESH_EXPORT xxmalloc_lock(void) { __builtin_trap() /* STUB: not implemented */; }

// ensure we don't concurrently allocate/mess with internal heap data
// structures while forking.  This is not normally invoked when
// libmesh is dynamically linked or LD_PRELOADed into a binary.
void MESH_EXPORT xxmalloc_unlock(void) { __builtin_trap() /* STUB: not implemented */; }

int MESH_EXPORT sigaction(int signum, const struct sigaction *act, struct sigaction *oldact) MESH_THROW { __builtin_trap() /* STUB: not implemented */; }

int MESH_EXPORT sigprocmask(int how, const sigset_t *set, sigset_t *oldset) MESH_THROW { __builtin_trap() /* STUB: not implemented */; }

// we need to wrap pthread_create and pthread_exit so that we can
// install our segfault handler and cleanup thread-local heaps.
int MESH_EXPORT pthread_create(pthread_t *thread, const pthread_attr_t *attr, mesh::PthreadFn startRoutine,
                               void *arg) MESH_THROW { __builtin_trap() /* STUB: not implemented */; }

void MESH_EXPORT ATTRIBUTE_NORETURN pthread_exit(void *retval) { __builtin_trap() /* STUB: not implemented */; }

// Same API as je_mallctl, allows a program to query stats and set
// allocator-related options.
int MESH_EXPORT mesh_mallctl(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen) { __builtin_trap() /* STUB: not implemented */; }

#ifdef __linux__

int MESH_EXPORT epoll_wait(int __epfd, struct epoll_event *__events, int __maxevents, int __timeout) { __builtin_trap() /* STUB: not implemented */; }

int MESH_EXPORT epoll_pwait(int __epfd, struct epoll_event *__events, int __maxevents, int __timeout,
                            const __sigset_t *__ss) { __builtin_trap() /* STUB: not implemented */; }

#endif
#if __linux__

ssize_t MESH_EXPORT recv(int sockfd, void *buf, size_t len, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t MESH_EXPORT recvmsg(int sockfd, struct msghdr *msg, int flags) { __builtin_trap() /* STUB: not implemented */; }
#endif
}  // extern "C"

namespace {
// RAII guard for the three locks needed during spawn operations.
// Acquires locks in the same order as prepareForFork to prevent races.
template <size_t PageSize>
class SpawnLockGuard {
public:
  SpawnLockGuard() { __builtin_trap() /* STUB: not implemented */; }

  ~SpawnLockGuard() { __builtin_trap() /* STUB: not implemented */; }

  SpawnLockGuard(const SpawnLockGuard &) = delete;
  SpawnLockGuard &operator=(const SpawnLockGuard &) = delete;
};
}  // namespace

extern "C" {
int MESH_EXPORT mesh_posix_spawn(pid_t *pid, const char *path, const posix_spawn_file_actions_t *file_actions,
                                 const posix_spawnattr_t *attrp, char *const argv[], char *const envp[]) { __builtin_trap() /* STUB: not implemented */; }

int MESH_EXPORT mesh_posix_spawnp(pid_t *pid, const char *file, const posix_spawn_file_actions_t *file_actions,
                                  const posix_spawnattr_t *attrp, char *const argv[], char *const envp[]) { __builtin_trap() /* STUB: not implemented */; }
}  // extern "C"

#if defined(__linux__)
#include "gnu_wrapper.cc"
#elif defined(__APPLE__)
#include "mac_wrapper.cc"
#elif defined(__FreeBSD__)
#include "fbsd_wrapper.cc"
#else
#error "only linux, macOS and FreeBSD support for now"
#endif