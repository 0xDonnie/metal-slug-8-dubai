#pragma once
#include <cstdint>
#include <span>

namespace mslug2::recomp::detail {
inline std::uint16_t be16(std::span<const std::uint8_t> data, std::size_t at) noexcept {
    return static_cast<std::uint16_t>((static_cast<std::uint16_t>(data[at]) << 8) | data[at + 1]);
}
inline std::uint32_t be32(std::span<const std::uint8_t> data, std::size_t at) noexcept {
    return (static_cast<std::uint32_t>(be16(data, at)) << 16) | be16(data, at + 2);
}
}

namespace mslug2::recomp::detail {
inline std::uint32_t arithmetic_shift(std::uint32_t value, unsigned shift) noexcept {
    return (value >> shift) | ((value & 0x80000000U) ? (~0U << (32U - shift)) : 0U);
}
}
