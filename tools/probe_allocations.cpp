// Debug display_probe only. Count ordinary C++ allocations between the first and last display periods.
#include <cstdlib>
#include <new>
#include <iostream>
#include "mslug2/recomp/cartridge.h"

namespace {
thread_local std::size_t calls, bytes, ram_sized;
thread_local bool measuring;
}
void* operator new(std::size_t n) {
    if (measuring) {
        ++calls;
        bytes += n;
        if (n == sizeof(mslug2::recomp::CartridgeRam)) ++ram_sized;
    }
    if (void* p = std::malloc(n ? n : 1)) return p;
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
namespace probe {
void reset_allocations() noexcept { calls = bytes = ram_sized = 0; measuring = true; }
void print_allocations() {
    measuring = false;
    std::cerr << "ALLOCATIONS " << calls << " BYTES " << bytes << " RAM_SIZED " << ram_sized << '\n';
}
}
