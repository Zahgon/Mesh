// -*- mode: c++; c-basic-offset: 2; indent-tabs-mode: nil -*-
// Copyright 2019 The Mesh Authors. All rights reserved.
// Use of this source code is governed by the Apache License,
// Version 2.0, that can be found in the LICENSE file.

#include <cstdio>
#include <cstring>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#if defined(__APPLE__)
#include <libgen.h>
#endif

#include "internal.h"

#include "bitmap.h"
#include "meshing.h"

using Bitmap = mesh::internal::Bitmap<4096>;
using std::make_unique;
using std::stoi;
using std::string;
using std::unique_ptr;
using std::vector;

// https://stackoverflow.com/questions/236129/split-a-string-in-c
template <typename Out>
void split(const std::string &s, char delim, Out result) { __builtin_trap() /* STUB: not implemented */; }

// https://stackoverflow.com/questions/236129/split-a-string-in-c
std::vector<std::string> split(const std::string &s, char delim) { __builtin_trap() /* STUB: not implemented */; }

class MeshTestcase {
public:
  explicit MeshTestcase(int length, int occupancy, int nStrings, string method)
      : length(static_cast<size_t>(length)),
        occupancy(static_cast<size_t>(occupancy)),
        nStrings(static_cast<size_t>(nStrings)),
        method(method) { __builtin_trap() /* STUB: not implemented */; }
  vector<Bitmap> bitmaps{};
  vector<mesh::internal::string> strings{};

  size_t length;  // string length
  size_t occupancy;
  size_t nStrings;
  string method;

  ssize_t expectedResult{-1};
};

unique_ptr<MeshTestcase> openTestcase(const char *path) { __builtin_trap() /* STUB: not implemented */; }

bool validate(const unique_ptr<MeshTestcase> &testcase) { __builtin_trap() /* STUB: not implemented */; }

int main(int argc, char *argv[]) { __builtin_trap() /* STUB: not implemented */; }
