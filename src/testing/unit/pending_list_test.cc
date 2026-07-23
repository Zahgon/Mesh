// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2024 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <atomic>
#include <thread>
#include <vector>

#include "gtest/gtest.h"

#include "internal.h"
#include "runtime.h"

using namespace std;
using namespace mesh;

// We need to wrap pthread_create so that we can safely implement a
// stop-the-world quiescent period for the copy/mremap phase of meshing
#if defined(__APPLE__) || defined(__FreeBSD__)
#define PTHREAD_CREATE_THROW
#else
#define PTHREAD_CREATE_THROW throw()
#endif

extern "C" int __attribute__((weak)) pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                                                    mesh::PthreadFn startRoutine, void *arg) PTHREAD_CREATE_THROW { __builtin_trap() /* STUB: not implemented */; }

// Test for cycle detection in pending partial list drain.
// This tests for a race condition where:
// 1. Thread A drains the pending list, processing nodes one by one
// 2. Processed nodes are added to freelist, pending flag cleared
// 3. Other threads allocate processed nodes, make them Full, free them
// 4. The freed nodes get pushed to a NEW pending list
// 5. If _freelist._next is shared between old and new pending lists,
//    the old iteration can read corrupted _next values, creating a cycle
//
// Uses the regular malloc/free path which goes through ThreadLocalHeap
// and triggers the pending partial list code when miniheaps transition
// from Full to Partial state.

class PendingListCycleTest {
public:
  static constexpr size_t kObjSize = 64;
  static constexpr size_t kNumThreads = 4;
  static constexpr size_t kIterations = 1000;
  static constexpr size_t kAllocsPerThread = 100;

  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

// A more direct test that verifies drain doesn't visit the same node twice
class PendingListDrainIntegrityTest {
public:
  static constexpr size_t kObjSize = 32;
  static constexpr size_t kNumIterations = 500;
  static constexpr size_t kNumWorkers = 3;

  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

// Stress test with timeout detection
class PendingListStressTest {
public:
  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

TEST(PendingListTest, CycleDetection) {
  PendingListCycleTest::runTest();
}

TEST(PendingListTest, DrainIntegrity) {
  PendingListDrainIntegrityTest::runTest();
}

TEST(PendingListTest, StressTest) {
  PendingListStressTest::runTest();
}
