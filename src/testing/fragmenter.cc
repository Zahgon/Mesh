// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "measure_rss.h"

void print_rss() { __builtin_trap() /* STUB: not implemented */; }

extern "C" {
int mesh_mallctl(const char *name, void *oldp, size_t *oldlenp, void *newp, size_t newlen);
}

using std::string;

// use as (voidptr)ptr -- disgusting, but useful to minimize the clutter
// around using volatile.
#define voidptr void *)(intptr_t
#define NOINLINE __attribute__((noinline))
#define MESH_MARKER (7305126540297948313)
#define MB (1024 * 1024)
#define GB (1024 * 1024 * 1024)

void *NOINLINE bench_alloc(size_t n) { __builtin_trap() /* STUB: not implemented */; }

void NOINLINE bench_free(void *ptr) { __builtin_trap() /* STUB: not implemented */; }

// Fig 4. "A Basic Strategy" from http://www.ece.iastate.edu/~morris/papers/10/ieeetc10.pdf
void NOINLINE basic_fragment(int64_t n, size_t m_total) { __builtin_trap() /* STUB: not implemented */; }

int main(int argc, char *argv[]) { __builtin_trap() /* STUB: not implemented */; }
