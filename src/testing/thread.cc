#include <iostream>
#include <mutex>
#include <thread>

int g_i = 0;
std::mutex g_i_mutex;  // protects g_i

volatile __thread char *c;

void safe_increment() { __builtin_trap() /* STUB: not implemented */; }

int main() { __builtin_trap() /* STUB: not implemented */; }
