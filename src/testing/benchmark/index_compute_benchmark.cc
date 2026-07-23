// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

// Benchmark comparing different approaches for computing object index from byte offset
// This is a hot-path operation in free() and other MiniHeap operations.
//
// Approaches:
// 1. Float reciprocal: index = (size_t)(offset * (1.0f / object_size))
// 2. Integer magic division (32-bit): index = (offset * magic32) >> shift
// 3. Integer magic division (64-bit): index = (offset * magic64) >> 48
// 4. Direct integer division (baseline): index = offset / object_size

#include <cstdint>
#include <cstddef>
#include <random>
#include <vector>

#include <benchmark/benchmark.h>

#include "size_class_reciprocals.h"

#ifndef ATTRIBUTE_ALWAYS_INLINE
#define ATTRIBUTE_ALWAYS_INLINE __attribute__((always_inline))
#endif

#ifndef ATTRIBUTE_NEVER_INLINE
#define ATTRIBUTE_NEVER_INLINE __attribute__((noinline))
#endif

using namespace mesh;

// Magic division implementations for benchmarking only
// These are not used in production code - only float reciprocal is used.
namespace magic_div {

struct DivMagic {
  uint32_t magic;   // multiplier
  uint8_t shift;    // right shift amount after multiply
  uint8_t add_one;  // 1 if we need to add 1 after shift (for "round-up" cases)
  uint8_t pad[2];   // padding to 8 bytes
};

constexpr DivMagic computeMagic(uint32_t divisor) { return {}; }

inline constexpr DivMagic kMagicTable[kClassSizesMax] = {
    computeMagic(16),   computeMagic(16),   computeMagic(32),   computeMagic(48),   computeMagic(64),
    computeMagic(80),   computeMagic(96),   computeMagic(112),  computeMagic(128),  computeMagic(160),
    computeMagic(192),  computeMagic(224),  computeMagic(256),  computeMagic(320),  computeMagic(384),
    computeMagic(448),  computeMagic(512),  computeMagic(640),  computeMagic(768),  computeMagic(896),
    computeMagic(1024), computeMagic(2048), computeMagic(4096), computeMagic(8192), computeMagic(16384),
};

inline size_t ATTRIBUTE_ALWAYS_INLINE computeIndex(size_t byteOffset, uint32_t sizeClass) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace magic_div

namespace magic_div64 {

constexpr uint64_t computeMagic64(uint32_t divisor) { return {}; }

inline constexpr uint64_t kMagicTable64[kClassSizesMax] = {
    computeMagic64(16),   computeMagic64(16),   computeMagic64(32),   computeMagic64(48),   computeMagic64(64),
    computeMagic64(80),   computeMagic64(96),   computeMagic64(112),  computeMagic64(128),  computeMagic64(160),
    computeMagic64(192),  computeMagic64(224),  computeMagic64(256),  computeMagic64(320),  computeMagic64(384),
    computeMagic64(448),  computeMagic64(512),  computeMagic64(640),  computeMagic64(768),  computeMagic64(896),
    computeMagic64(1024), computeMagic64(2048), computeMagic64(4096), computeMagic64(8192), computeMagic64(16384),
};

inline size_t ATTRIBUTE_ALWAYS_INLINE computeIndex(size_t byteOffset, uint32_t sizeClass) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace magic_div64

// Test configuration - use explicit values to avoid conflicts with mesh namespace
static constexpr size_t kBenchPageSize4K = 4096;
static constexpr size_t kBenchPageSize16K = 16384;

// Size classes to test (indices into SizeMap::class_to_size_)
// We test a representative sample: small, medium, and large sizes
// Also include both power-of-2 and non-power-of-2 sizes
static constexpr uint32_t kTestSizeClasses[] = {
    0,   // 16 bytes (power of 2, smallest)
    3,   // 48 bytes (non-power-of-2, common small size)
    6,   // 96 bytes (non-power-of-2)
    8,   // 128 bytes (power of 2)
    12,  // 256 bytes (power of 2)
    16,  // 512 bytes (power of 2)
    20,  // 1024 bytes (power of 2, largest "small" size)
};
static constexpr size_t kNumTestClasses = sizeof(kTestSizeClasses) / sizeof(kTestSizeClasses[0]);

// Get object size for a size class - mirror of SizeMap::class_to_size_
static constexpr int32_t kClassToSize[kClassSizesMax] = {
    16,  16,  32,  48,  64,  80,  96,  112,  128,  160,  192,  224,   256,
    320, 384, 448, 512, 640, 768, 896, 1024, 2048, 4096, 8192, 16384,
};

// Pre-generate test offsets for each size class
// These are valid byte offsets (multiples of object size) within a page
struct TestData {
  uint32_t sizeClass;
  uint32_t objectSize;
  uint32_t maxObjects;
  uint32_t offsets[1024];  // enough for 16K page / 16 byte objects
  size_t numOffsets;
};

static TestData generateTestData(uint32_t sizeClass, size_t pageSize) { __builtin_trap() /* STUB: not implemented */; }

// Baseline: Direct integer division
static size_t ATTRIBUTE_NEVER_INLINE computeIndexDirect(size_t byteOffset, uint32_t objectSize) { __builtin_trap() /* STUB: not implemented */; }

// Verify correctness of all approaches
static void verifyCorrectness() { __builtin_trap() /* STUB: not implemented */; }

// Benchmark: Direct integer division (baseline)
static void BM_IndexCompute_DirectDivision(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

// Benchmark: Float reciprocal (current Mesh approach, moved to table)
static void BM_IndexCompute_FloatReciprocal(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

// Benchmark: Integer magic division (32-bit magic, variable shift)
static void BM_IndexCompute_MagicDiv32(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

// Benchmark: Integer magic division (64-bit magic, fixed 48-bit shift)
static void BM_IndexCompute_MagicDiv64(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

// Benchmark with mixed size classes (more realistic workload)
static void BM_IndexCompute_Mixed_DirectDivision(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

static void BM_IndexCompute_Mixed_FloatReciprocal(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

static void BM_IndexCompute_Mixed_MagicDiv32(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

static void BM_IndexCompute_Mixed_MagicDiv64(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

// Register benchmarks with different size classes and page sizes
// Args: (size_class_index, page_size)
BENCHMARK(BM_IndexCompute_DirectDivision)
    ->Args({0, kBenchPageSize4K})
    ->Args({0, kBenchPageSize16K})  // 16 bytes
    ->Args({1, kBenchPageSize4K})
    ->Args({1, kBenchPageSize16K})  // 48 bytes
    ->Args({2, kBenchPageSize4K})
    ->Args({2, kBenchPageSize16K})  // 96 bytes
    ->Args({3, kBenchPageSize4K})
    ->Args({3, kBenchPageSize16K})  // 128 bytes
    ->Args({4, kBenchPageSize4K})
    ->Args({4, kBenchPageSize16K})  // 256 bytes
    ->Args({5, kBenchPageSize4K})
    ->Args({5, kBenchPageSize16K})  // 512 bytes
    ->Args({6, kBenchPageSize4K})
    ->Args({6, kBenchPageSize16K});  // 1024 bytes

BENCHMARK(BM_IndexCompute_FloatReciprocal)
    ->Args({0, kBenchPageSize4K})
    ->Args({0, kBenchPageSize16K})
    ->Args({1, kBenchPageSize4K})
    ->Args({1, kBenchPageSize16K})
    ->Args({2, kBenchPageSize4K})
    ->Args({2, kBenchPageSize16K})
    ->Args({3, kBenchPageSize4K})
    ->Args({3, kBenchPageSize16K})
    ->Args({4, kBenchPageSize4K})
    ->Args({4, kBenchPageSize16K})
    ->Args({5, kBenchPageSize4K})
    ->Args({5, kBenchPageSize16K})
    ->Args({6, kBenchPageSize4K})
    ->Args({6, kBenchPageSize16K});

BENCHMARK(BM_IndexCompute_MagicDiv32)
    ->Args({0, kBenchPageSize4K})
    ->Args({0, kBenchPageSize16K})
    ->Args({1, kBenchPageSize4K})
    ->Args({1, kBenchPageSize16K})
    ->Args({2, kBenchPageSize4K})
    ->Args({2, kBenchPageSize16K})
    ->Args({3, kBenchPageSize4K})
    ->Args({3, kBenchPageSize16K})
    ->Args({4, kBenchPageSize4K})
    ->Args({4, kBenchPageSize16K})
    ->Args({5, kBenchPageSize4K})
    ->Args({5, kBenchPageSize16K})
    ->Args({6, kBenchPageSize4K})
    ->Args({6, kBenchPageSize16K});

BENCHMARK(BM_IndexCompute_MagicDiv64)
    ->Args({0, kBenchPageSize4K})
    ->Args({0, kBenchPageSize16K})
    ->Args({1, kBenchPageSize4K})
    ->Args({1, kBenchPageSize16K})
    ->Args({2, kBenchPageSize4K})
    ->Args({2, kBenchPageSize16K})
    ->Args({3, kBenchPageSize4K})
    ->Args({3, kBenchPageSize16K})
    ->Args({4, kBenchPageSize4K})
    ->Args({4, kBenchPageSize16K})
    ->Args({5, kBenchPageSize4K})
    ->Args({5, kBenchPageSize16K})
    ->Args({6, kBenchPageSize4K})
    ->Args({6, kBenchPageSize16K});

// Mixed workload benchmarks
BENCHMARK(BM_IndexCompute_Mixed_DirectDivision)->Arg(kBenchPageSize4K)->Arg(kBenchPageSize16K);
BENCHMARK(BM_IndexCompute_Mixed_FloatReciprocal)->Arg(kBenchPageSize4K)->Arg(kBenchPageSize16K);
BENCHMARK(BM_IndexCompute_Mixed_MagicDiv32)->Arg(kBenchPageSize4K)->Arg(kBenchPageSize16K);
BENCHMARK(BM_IndexCompute_Mixed_MagicDiv64)->Arg(kBenchPageSize4K)->Arg(kBenchPageSize16K);

// Run verification before benchmarks
static void runVerification() { __builtin_trap() /* STUB: not implemented */; }

int main(int argc, char **argv) { __builtin_trap() /* STUB: not implemented */; }
