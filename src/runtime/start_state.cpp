#include "mslug2/runtime/start_state.h"

#include <algorithm>

namespace mslug2::runtime {

namespace {

constexpr std::size_t kDisplayHeaderBytes = 4U + 16U * 2U;
constexpr std::size_t kDisplayBytes = kDisplayHeaderBytes + (video::kVramWords + 2U * video::kPaletteWords) * 2U;
constexpr std::size_t kRamBytes = 0x10000U;

}  // namespace

bool read_display_state(std::span<const std::uint8_t> data, DisplayState& out) noexcept {
    constexpr std::array<std::uint8_t, 4> magic{'M', 'S', 'D', 'S'};
    if (data.size() != kDisplayBytes || !std::equal(magic.begin(), magic.end(), data.begin())) return false;
    const auto word = [&](std::size_t index) {
        return static_cast<std::uint16_t>(data[4U + index * 2U] << 8U | data[5U + index * 2U]);
    };
    if (word(0U) != 1U) return false;
    auto& lspc = out.lspc;
    lspc.address = word(1U);
    lspc.modulo = word(2U);
    lspc.mode = word(3U);
    lspc.timer_reload = static_cast<std::uint32_t>(word(4U)) << 16U | word(5U);
    out.palettes.active_bank = static_cast<std::uint8_t>(word(6U) & 1U);
    lspc.shadow = word(7U) != 0U;
    lspc.animation_counter = static_cast<std::uint8_t>(word(9U));
    lspc.animation_delay = static_cast<std::uint8_t>(word(10U));
    for (std::size_t i = 0; i < video::kVramWords; ++i) lspc.vram[i] = word(16U + i);
    for (std::size_t i = 0; i < video::kPaletteWords; ++i) {
        out.palettes.bank0[i] = word(16U + video::kVramWords + i);
        out.palettes.bank1[i] = word(16U + video::kVramWords + video::kPaletteWords + i);
    }
    return true;
}

bool read_start_state(std::span<const std::uint8_t> data, StartState& out) noexcept {
    if (data.size() != kRamBytes + 4U + kDisplayBytes) return false;
    std::copy_n(data.begin(), kRamBytes, out.ram.bytes.begin());
    out.bios_d00046 = data[kRamBytes];
    out.bios_credits_d00034 = {data[kRamBytes + 1U], data[kRamBytes + 2U]};
    return read_display_state(data.subspan(kRamBytes + 4U), out.display);
}

}  // namespace mslug2::runtime
