// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-

#include <benchmark/benchmark.h>
#include <stdlib.h>
#include <vector>

extern "C" {
void *mesh_malloc(size_t sz);
void mesh_free(void *ptr);
}

static void BM_MallocFree(benchmark::State &state) { __builtin_trap() /* STUB: not implemented */; }

// Register the benchmark with different sizes
BENCHMARK(BM_MallocFree)->Range(16, 4096);
