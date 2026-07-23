// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2017 University of Massachusetts, Amherst

#include <stdint.h>
#include <stdlib.h>

#include "gtest/gtest.h"

#include "internal.h"
#include "meshing.h"
#include "runtime.h"

using namespace mesh;

static constexpr uint32_t StrLen = 128;

// shows up in strace logs, but otherwise does nothing
static inline void note(const char *note) {
  int _ __attribute__((unused)) = write(-1, note, strlen(note));
}

template <size_t PageSize>
static void meshTestImpl(bool invert) { __builtin_trap() /* STUB: not implemented */; }

static void meshTest(bool invert) { __builtin_trap() /* STUB: not implemented */; }

TEST(MeshTest, TryMesh) {
  meshTest(false);
}

TEST(MeshTest, TryMeshInverse) {
  meshTest(true);
}
