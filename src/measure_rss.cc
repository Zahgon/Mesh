// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <cstdlib>
#include <cstring>

#if defined(__linux__)
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#elif defined(__APPLE__)
#include <mach/task.h>
#include <mach/mach_init.h>
#elif defined(__FreeBSD__)
#include <sys/types.h>
#include <sys/user.h>
#include <sys/sysctl.h>
#endif
#include <unistd.h>

#include "measure_rss.h"

extern "C" int get_rss_kb() { __builtin_trap() /* STUB: not implemented */; }
