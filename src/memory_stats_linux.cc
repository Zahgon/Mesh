// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2025 Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#ifdef __linux__

#include "memory_stats.h"

#include <fcntl.h>
#include <unistd.h>
#include <cstdlib>
#include <cstddef>
#include <cstring>
#include <cerrno>
#include <cstdio>
#include <sys/types.h>

namespace mesh {

bool MemoryStats::get(MemoryStats &stats) { __builtin_trap() /* STUB: not implemented */; }

bool MemoryStats::regionResidentBytes(const void *region_begin, size_t region_size, uint64_t &bytes_out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mesh

#endif  // __linux__
