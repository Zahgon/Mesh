// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2017 University of Massachusetts, Amherst

#include <sched.h>
#include <stdint.h>
#include <stdlib.h>

#include <atomic>
#include <mutex>
#include <thread>

#include "gtest/gtest.h"

#include "internal.h"
#include "meshing.h"
#include "runtime.h"
#include "shuffle_vector.h"

using namespace std;
using namespace mesh;

static constexpr uint32_t StrLen = 128;

static char *s1;
static char *s2;

static atomic<int> ShouldExit;
static atomic<int> ShouldContinueTest;

// we need to wrap pthread_create so that we can safely implement a
// stop-the-world quiescent period for the copy/mremap phase of
// meshing -- copied from libmesh.cc

#if defined(__APPLE__) || defined(__FreeBSD__)
#define PTHREAD_CREATE_THROW
#else
#define PTHREAD_CREATE_THROW throw()
#endif

extern "C" int __attribute__((weak)) pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                                                    mesh::PthreadFn startRoutine, void *arg) PTHREAD_CREATE_THROW { __builtin_trap() /* STUB: not implemented */; }

static void writerThread() { __builtin_trap() /* STUB: not implemented */; }

// shows up in strace logs, but otherwise does nothing
static inline void note(const char *note) {
  int _ __attribute__((unused)) = write(-1, note, strlen(note));
}

template <size_t PageSize>
static void meshTestConcurrentWriteImpl(bool invert) { __builtin_trap() /* STUB: not implemented */; }

static void meshTestConcurrentWrite(bool invert) { __builtin_trap() /* STUB: not implemented */; }

TEST(ConcurrentMeshTest, TryMesh) {
  meshTestConcurrentWrite(false);
}

TEST(ConcurrentMeshTest, TryMeshInverse) {
  meshTestConcurrentWrite(true);
}
