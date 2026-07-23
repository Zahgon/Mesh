// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2020 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <atomic>
#include <random>

#include <benchmark/benchmark.h>

#include "internal.h"
#include "global_heap.h"
#include "runtime.h"
#include "shuffle_vector.h"

using namespace mesh;

static constexpr size_t kMiniHeapCount = 2 << 14;
static constexpr uint32_t kObjSize = 16;
static constexpr uint32_t kObjCount = 256;

template <size_t PageSize>
static void ATTRIBUTE_NEVER_INLINE initializeMiniHeaps(FixedArray<MiniHeap<PageSize>, kMiniHeapCount> &miniheaps) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static void ATTRIBUTE_NEVER_INLINE initAndRefill(FixedArray<MiniHeap<PageSize>, kMiniHeapCount> &array, size_t &n,
                                                 ShuffleVector<PageSize> &sv) { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
static void BM_LocalRefill1Impl(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

static void BM_LocalRefill1(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }
BENCHMARK(BM_LocalRefill1);

BENCHMARK_MAIN();
