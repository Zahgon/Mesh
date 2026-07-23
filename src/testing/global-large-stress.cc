#include <cstdio>
#include <cstdlib>
#include <vector>

static constexpr size_t kMinAllocSz = 800000;
static constexpr size_t kMaxAllocSz = 900000;
static constexpr unsigned kMaxLiveAlloc = 128;  // keep no more than 128 * kMaxAllocSz memory allocated.

int main(void) { __builtin_trap() /* STUB: not implemented */; }
