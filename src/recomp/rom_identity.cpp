#include "mslug2/recomp/rom_identity.h"

#include <array>

namespace mslug2::recomp {
namespace {
constexpr auto make_table() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t i = 0; i < table.size(); ++i) {
        auto value = i;
        for (int bit = 0; bit < 8; ++bit)
            value = (value >> 1) ^ ((value & 1U) ? 0xEDB88320U : 0U);
        table[i] = value;
    }
    return table;
}
constexpr auto table = make_table();
}

std::uint32_t crc32(std::span<const std::uint8_t> data) noexcept {
    std::uint32_t crc = 0xFFFFFFFFU;
    for (auto byte : data) crc = (crc >> 8) ^ table[(crc ^ byte) & 0xFFU];
    return crc ^ 0xFFFFFFFFU;
}
} // namespace mslug2::recomp
