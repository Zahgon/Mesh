// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2025 Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <gtest/gtest.h>
#include <unistd.h>
#include <cinttypes>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#include <sys/mman.h>

#include "common.h"
#include "global_heap.h"
#include "mini_heap.h"
#include "runtime.h"
#include "memory_stats.h"
#ifdef __APPLE__
#include <thread>
#include <chrono>
#endif
#include "fixed_array.h"
#include "internal.h"
#include "meshing.h"

namespace mesh {

template <size_t PageSize>
void testPrecisePageDeallocation() { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
void testMemoryReductionAfterFree() { __builtin_trap() /* STUB: not implemented */; }

// Test wrappers that instantiate the correct template based on page size
TEST(MeshMemory, PrecisePageDeallocation) {
  const size_t pageSize = getPageSize();
  if (pageSize == 4096) {
    testPrecisePageDeallocation<4096>();
  } else if (pageSize == 16384) {
    testPrecisePageDeallocation<16384>();
  } else {
    GTEST_SKIP() << "Unsupported page size: " << pageSize;
  }
}

TEST(MeshMemory, VerifyMemoryReductionAfterFree) {
  const size_t pageSize = getPageSize();
  if (pageSize == 4096) {
    testMemoryReductionAfterFree<4096>();
  } else if (pageSize == 16384) {
    testMemoryReductionAfterFree<16384>();
  } else {
    GTEST_SKIP() << "Unsupported page size: " << pageSize;
  }
}

TEST(MeshMemory, BasicMemoryStats) {
  // Basic test to verify memory stats are working
  MemoryStats stats;
  ASSERT_TRUE(MemoryStats::get(stats));

  printf("\n=== Basic Memory Statistics ===\n");
  printf("Resident Size (RSS): %.2f MB\n", stats.resident_size_bytes / (1024.0 * 1024.0));

  // Just verify we got valid values
  EXPECT_GT(stats.resident_size_bytes, 0);

  // RSS should be at least a few MB for any running process
  EXPECT_GT(stats.resident_size_bytes, 1024 * 1024);
}

}  // namespace mesh
