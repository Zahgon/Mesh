// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <dirent.h>
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdlib.h>
#include <sys/syscall.h>
#include <sys/types.h>

#ifdef __linux__
#include <sys/signalfd.h>
#endif

#include "runtime.h"
#include "runtime_impl.h"
#include "thread_local_heap.h"  // Needed for explicit instantiation if it uses TLH

namespace mesh {

ATTRIBUTE_ALIGNED(CACHELINE_SIZE)
const unsigned char SizeMap::class_array_[kClassArraySize] = {
#include "size_classes.def"
};

ATTRIBUTE_ALIGNED(CACHELINE_SIZE)
const int32_t SizeMap::class_to_size_[kClassSizesMax] = {
    16,  16,  32,  48,  64,  80,  96,  112,  128,  160,  192,  224,   256,
    320, 384, 448, 512, 640, 768, 896, 1024, 2048, 4096, 8192, 16384,
};

STLAllocator<char, internal::Heap> internal::allocator{};

size_t internal::measurePssKiB() { __builtin_trap() /* STUB: not implemented */; }

int internal::copyFile(int dstFd, int srcFd, off_t off, size_t sz) { __builtin_trap() /* STUB: not implemented */; }

// Explicit instantiation of Runtime
template class Runtime<4096>;
template class Runtime<16384>;

}  // namespace mesh
