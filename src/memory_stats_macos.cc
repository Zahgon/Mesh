// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#ifdef __APPLE__

#include "memory_stats_macos.h"
#include "memory_stats.h"
#include <unistd.h>
#include <stdio.h>
#include <mach/mach.h>
#include <mach/mach_vm.h>
#include <mach/vm_region.h>
#include <sys/mman.h>
#include <vector>
#include <unordered_set>
#include <cstdint>

namespace mesh {

bool MacOSMemoryStats::get(MacOSMemoryStats &stats) { __builtin_trap() /* STUB: not implemented */; }

void MacOSMemoryStats::print() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t get_footprint_bytes() { __builtin_trap() /* STUB: not implemented */; }

int get_footprint_kb() { __builtin_trap() /* STUB: not implemented */; }

// Unified interface implementation
bool MemoryStats::get(MemoryStats &stats) { __builtin_trap() /* STUB: not implemented */; }

bool MemoryStats::regionResidentBytes(const void *region_begin, size_t region_size, uint64_t &bytes_out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mesh

#endif  // __APPLE__
