// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2024 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

// Test for fork() handling with the mesh allocator.
//
// The mesh allocator uses pthread_atfork handlers to prepare for fork:
// 1. prepareForFork: Acquires locks and marks the arena as read-only
// 2. afterForkParent: Waits for child to signal, restores permissions, unlocks
// 3. afterForkChild: Creates new backing file, remaps arena, unlocks
//
// This test verifies that fork() works correctly when:
// - Multiple threads are actively allocating/freeing memory
// - The meshing feature is enabled (arena is file-backed)

#include <atomic>
#include <thread>
#include <vector>
#include <cstring>
#include <sys/wait.h>
#include <unistd.h>
#include <spawn.h>
#include <sched.h>

#include "gtest/gtest.h"

#include "internal.h"
#include "runtime.h"

using namespace std;
using namespace mesh;

// We need to wrap pthread_create so that mesh can track threads
#if defined(__APPLE__) || defined(__FreeBSD__)
#define PTHREAD_CREATE_THROW
#else
#define PTHREAD_CREATE_THROW throw()
#endif

extern "C" int __attribute__((weak)) pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                                                    mesh::PthreadFn startRoutine, void *arg) PTHREAD_CREATE_THROW { __builtin_trap() /* STUB: not implemented */; }

// Test that runtime PID is properly initialized
// This is critical for the segfault handler to correctly distinguish
// between parent and child processes during fork
TEST(ForkTest, RuntimePidInitialized) {
  pid_t currentPid = getpid();
  pid_t runtimePid = getPageSize() == 4096 ? runtime<4096>().pid() : runtime<16384>().pid();
  EXPECT_EQ(runtimePid, currentPid) << "Runtime PID should be initialized to current process PID";
}

// Test basic fork functionality with mesh allocator
TEST(ForkTest, BasicFork) {
  // Allocate some memory before fork
  void *ptr = malloc(64);
  ASSERT_NE(ptr, nullptr);
  memset(ptr, 0x42, 64);

  pid_t pid = fork();
  if (pid == 0) {
    // Child process
    // Verify we can still access the memory
    EXPECT_EQ(reinterpret_cast<unsigned char *>(ptr)[0], 0x42);

    // Allocate new memory in child
    void *child_ptr = malloc(128);
    EXPECT_NE(child_ptr, nullptr);
    if (child_ptr) {
      memset(child_ptr, 0x55, 128);
      free(child_ptr);
    }

    free(ptr);
    _exit(0);  // Exit child successfully
  } else {
    ASSERT_GT(pid, 0) << "fork() failed";

    // Parent process
    int status;
    pid_t result = waitpid(pid, &status, 0);
    ASSERT_EQ(result, pid);
    ASSERT_TRUE(WIFEXITED(status));
    ASSERT_EQ(WEXITSTATUS(status), 0);

    // Parent can still use its memory
    EXPECT_EQ(reinterpret_cast<unsigned char *>(ptr)[0], 0x42);
    free(ptr);
  }
}

// Test fork with concurrent allocations
// This tests the scenario where other threads are allocating while fork happens
class ForkWithAllocationsTest {
public:
  static constexpr size_t kNumWorkerThreads = 4;
  static constexpr size_t kNumForks = 10;
  static constexpr size_t kAllocationsPerThread = 100;

  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

TEST(ForkTest, ForkWithConcurrentAllocations) {
  ForkWithAllocationsTest::runTest();
}

// Test vfork + exec pattern (similar to how cargo/rust spawn processes)
TEST(ForkTest, VforkExec) {
  // Allocate some memory that will be shared with vfork child
  void *ptr = malloc(64);
  ASSERT_NE(ptr, nullptr);
  memset(ptr, 0x42, 64);

  pid_t pid = vfork();
  if (pid == 0) {
    // Child: immediately exec to avoid undefined behavior in vfork
    // Use /bin/true as a simple command that exists on most systems
    execl("/bin/true", "true", nullptr);
    _exit(127);  // exec failed
  } else {
    ASSERT_GT(pid, 0) << "vfork() failed";

    int status;
    pid_t result = waitpid(pid, &status, 0);
    ASSERT_EQ(result, pid);
    ASSERT_TRUE(WIFEXITED(status));
    // Either exec succeeded (exit 0) or failed (exit 127)
    int exitCode = WEXITSTATUS(status);
    EXPECT_TRUE(exitCode == 0 || exitCode == 127);

    // Parent can still use its memory
    EXPECT_EQ(reinterpret_cast<unsigned char *>(ptr)[0], 0x42);
    free(ptr);
  }
}

// Test multiple rapid vfork+exec calls with concurrent allocations
// This mimics cargo's behavior of spawning many rustc processes
class VforkExecStressTest {
public:
  static constexpr size_t kNumWorkerThreads = 4;
  static constexpr size_t kNumVforks = 50;

  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

TEST(ForkTest, VforkExecWithConcurrentAllocations) {
  VforkExecStressTest::runTest();
}

// Test that fork works correctly even with meshing enabled
// This requires that prepareForFork/afterFork handlers work correctly
TEST(ForkTest, ForkPreservesMemoryContents) {
  // Allocate multiple blocks with different patterns
  constexpr size_t kNumBlocks = 10;
  vector<pair<void *, size_t>> blocks;

  for (size_t i = 0; i < kNumBlocks; i++) {
    size_t sz = 64 + i * 32;
    void *p = malloc(sz);
    ASSERT_NE(p, nullptr);
    memset(p, static_cast<int>(i), sz);
    blocks.push_back({p, sz});
  }

  pid_t pid = fork();
  if (pid == 0) {
    // Child: verify all blocks have correct contents
    for (size_t i = 0; i < blocks.size(); i++) {
      auto [ptr, sz] = blocks[i];
      unsigned char *bytes = reinterpret_cast<unsigned char *>(ptr);
      for (size_t j = 0; j < sz; j++) {
        if (bytes[j] != static_cast<unsigned char>(i)) {
          _exit(1);  // Memory corruption detected
        }
      }
      free(ptr);
    }
    _exit(0);
  } else {
    ASSERT_GT(pid, 0);
    int status;
    waitpid(pid, &status, 0);
    ASSERT_TRUE(WIFEXITED(status));
    ASSERT_EQ(WEXITSTATUS(status), 0) << "Child detected memory corruption";

    // Parent also verifies and frees
    for (size_t i = 0; i < blocks.size(); i++) {
      auto [ptr, sz] = blocks[i];
      unsigned char *bytes = reinterpret_cast<unsigned char *>(ptr);
      for (size_t j = 0; j < sz; j++) {
        EXPECT_EQ(bytes[j], static_cast<unsigned char>(i));
      }
      free(ptr);
    }
  }
}

// Test: Race between fork's mprotect and concurrent thread heap access
//
// This test reproduces the scenario where:
// 1. Multiple threads are actively WRITING to heap memory (not just allocating)
// 2. One thread calls fork()
// 3. Mesh's prepareForFork() does mprotect(arena, PROT_READ)
// 4. Other threads crash with SIGSEGV when they try to write
//
// This is different from ForkWithConcurrentAllocations which tests allocation
// during fork - this test specifically triggers the mprotect race by having
// threads continuously write to already-allocated memory.
class ForkRaceWithWritersTest {
public:
  static constexpr size_t kNumWriterThreads = 4;
  static constexpr size_t kAllocSize = 4096;
  static constexpr size_t kNumAllocs = 100;

  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

TEST(ForkTest, ForkRaceWithWriters) {
  // Run multiple times to increase chance of hitting the race
  for (int iteration = 0; iteration < 5; iteration++) {
    ForkRaceWithWritersTest::runTest();
  }
}

// Test posix_spawn behavior (no atfork handlers called)
// posix_spawn uses clone3(CLONE_VM|CLONE_VFORK) - child shares parent's address space
// This means no atfork handlers are called, which should work fine with mesh
TEST(ForkTest, PosixSpawn) {
  // Allocate some memory first
  void *ptr = malloc(64);
  ASSERT_NE(ptr, nullptr);
  memset(ptr, 0x42, 64);

  pid_t pid;
  char *const argv[] = {const_cast<char *>("true"), nullptr};
  extern char **environ;

  int ret = posix_spawnp(&pid, "true", nullptr, nullptr, argv, environ);
  ASSERT_EQ(ret, 0) << "posix_spawn failed: " << strerror(ret);

  int status;
  pid_t result = waitpid(pid, &status, 0);
  ASSERT_EQ(result, pid);
  ASSERT_TRUE(WIFEXITED(status));
  EXPECT_EQ(WEXITSTATUS(status), 0);

  // Verify parent memory is still intact
  EXPECT_EQ(reinterpret_cast<unsigned char *>(ptr)[0], 0x42);
  free(ptr);
}

// Test mixed posix_spawn and fork+exec calls
// This tests that alternating between the two works correctly
TEST(ForkTest, MixedSpawns) {
  for (int i = 0; i < 5; i++) {
    if (i % 2 == 0) {
      // posix_spawn
      pid_t pid;
      char *const argv[] = {const_cast<char *>("true"), nullptr};
      extern char **environ;

      int ret = posix_spawnp(&pid, "true", nullptr, nullptr, argv, environ);
      ASSERT_EQ(ret, 0) << "posix_spawn " << i << " failed: " << strerror(ret);

      int status;
      waitpid(pid, &status, 0);
      EXPECT_TRUE(WIFEXITED(status) && WEXITSTATUS(status) == 0);
    } else {
      // fork+exec
      pid_t pid = fork();
      if (pid == 0) {
        execl("/bin/true", "true", nullptr);
        _exit(127);
      } else {
        ASSERT_GT(pid, 0) << "fork " << i << " failed";
        int status;
        waitpid(pid, &status, 0);
        EXPECT_TRUE(WIFEXITED(status));
      }
    }
  }
}

// Test posix_spawn with concurrent allocations
// Similar to ForkWithConcurrentAllocations but using posix_spawn
class PosixSpawnStressTest {
public:
  static constexpr size_t kNumWorkerThreads = 4;
  static constexpr size_t kNumSpawns = 20;

  static void runTest() { __builtin_trap() /* STUB: not implemented */; }
};

TEST(ForkTest, PosixSpawnWithConcurrentAllocations) {
  PosixSpawnStressTest::runTest();
}
