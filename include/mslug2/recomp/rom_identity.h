#pragma once

#include <cstdint>
#include <span>

namespace mslug2::recomp {

// CRC-32/ISO-HDLC, for identifying user-supplied ROMs without copying them.
std::uint32_t crc32(std::span<const std::uint8_t> data) noexcept;

} // namespace mslug2::recomp
