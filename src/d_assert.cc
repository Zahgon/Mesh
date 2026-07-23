// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <cstdarg>
#include <cstdlib>  // for abort

#include <unistd.h>

#include "common.h"

#include "rpl_printf.c"

// mutex protecting debug and __mesh_assert_fail to avoid concurrent
// use of static buffers by multiple threads
inline static mutex *getAssertMutex(void) { __builtin_trap() /* STUB: not implemented */; }

// threadsafe printf-like debug statements safe for use in an
// allocator (it will never call into malloc or free to allocate
// memory)
void mesh::debug(const char *fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

// out-of-line function called to report an error and exit the program
// when an assertion failed.
void mesh::internal::__mesh_assert_fail(const char *assertion, const char *file, const char *func, int line,
                                        const char *fmt, ...) { __builtin_trap() /* STUB: not implemented */; }
