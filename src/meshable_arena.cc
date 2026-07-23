// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include "meshable_arena.h"
#include "runtime.h"

namespace mesh {

template <size_t PageSize>
void MeshableArena<PageSize>::prepareForFork() { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
void MeshableArena<PageSize>::afterForkParent() { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
void MeshableArena<PageSize>::doAfterForkChild() { __builtin_trap() /* STUB: not implemented */; }

template <size_t PageSize>
void MeshableArena<PageSize>::afterForkChild() { __builtin_trap() /* STUB: not implemented */; }

template class MeshableArena<kPageSize4K>;
template class MeshableArena<kPageSize16K>;
}  // namespace mesh
