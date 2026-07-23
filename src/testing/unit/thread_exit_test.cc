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

// Test for race conditions in DeleteHeap when multiple threads exit simultaneously.
//
// The DeleteHeap function manipulates a linked list of ThreadLocalHeap objects
// (_threadLocalHeaps, _next, _prev). If multiple threads exit at the same time,
// their pthread_key destructors (DestroyThreadLocalHeap) may race with each other.
//
// This test creates many short-lived threads that:
// 1. Do one allocation (to trigger ThreadLocalHeap creation)
// 2. Synchronize at a barrier
// 3. Exit simultaneously (triggering concurrent DeleteHeap calls)

class ThreadExitRaceTest {
public:
  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

// More aggressive test with rapid thread creation/destruction cycles
class RapidThreadChurnTest {
public:
  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

// Test with varying thread counts to hit different linked list states
class VariableThreadCountTest {
public:
  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

// Stress test with long duration
class ThreadExitStressTest {
public:
  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

TEST(ThreadExitTest, ConcurrentExit) {
  ThreadExitRaceTest::runTest();
}

TEST(ThreadExitTest, RapidChurn) {
  RapidThreadChurnTest::runTest();
}

TEST(ThreadExitTest, VariableThreadCount) {
  VariableThreadCountTest::runTest();
}

TEST(ThreadExitTest, StressTest) {
  ThreadExitStressTest::runTest();
}
