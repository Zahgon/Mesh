#include <fcntl.h>
#include <linux/userfaultfd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <unistd.h>

#include <cstdarg>
#include <cstring>
#include <thread>

// Use runtime page size detection for compatibility with different page sizes
inline size_t getPageSize() { __builtin_trap() /* STUB: not implemented */; }

constexpr size_t kDataLen = 128;

void __attribute__((noreturn)) die(const char *fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

void kernelCopy(int tmpFd, char *addr, char const *knownGood) { __builtin_trap() /* STUB: not implemented */; }

void setupPageTrap(int faultFd, char *arenaBegin, size_t pageOff, size_t len) { __builtin_trap() /* STUB: not implemented */; }

int main() { __builtin_trap() /* STUB: not implemented */; }
