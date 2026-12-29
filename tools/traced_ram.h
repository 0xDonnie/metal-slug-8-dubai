// Work RAM that remembers which of its bytes were used, for tools/branch_search.cpp. CMakeLists.txt puts it in place of the array
// in a copy of cartridge.h, for that program only.
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace mslug2::recomp::traced {

extern bool used[0x10000];
extern std::uint16_t order[0x10000];
extern std::size_t count;
// not inline: this file is compiled into the instrumented core. An index that is no work RAM address ends the attempt.
std::uint8_t* touch(std::uint8_t* bytes, std::size_t at);

struct Bytes : std::array<std::uint8_t, 0x10000> {
    std::uint8_t& operator[](std::size_t at) {
        return *touch(data(), at);
    }
    const std::uint8_t& operator[](std::size_t at) const {
        return *touch(const_cast<std::uint8_t*>(data()), at);
    }
};

}  // namespace mslug2::recomp::traced
