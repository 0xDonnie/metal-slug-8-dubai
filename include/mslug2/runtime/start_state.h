#pragma once

// Dev-only start state (docs/runtime-plan.md): the machine at a root wait boundary, recorded from the user's own ROM by
// tools/capture_display_reference.py. It stands in for the native boot path (M4) and is never shipped.
//
// Display section, big-endian words: "MSDS", then 16 words (version 1, VRAM address, modulo, mode 0x3C0006, timer reload
// high and low, active palette bank, shadow, cartridge fix tiles, auto-animation counter, delay, speed, off, 3 unused),
// 0x8800 VRAM words and two banks of 0x1000 palette words. The start state file is the 64 KiB work RAM, the BIOS bytes
// 0xD00046, 0xD00034 and 0xD00035, one zero byte, then a display section.

#include "mslug2/recomp/cartridge.h"
#include "mslug2/recomp/stage_data.h"
#include "mslug2/video/lspc.h"

#include <array>
#include <cstdint>
#include <span>

namespace mslug2::runtime {

struct DisplayState {
    video::LspcState lspc{};
    recomp::NeoGeoPaletteBanks palettes{};
};

struct StartState {
    recomp::CartridgeRam ram{};
    std::uint8_t bios_d00046 = 0U;
    std::array<std::uint8_t, 2> bios_credits_d00034{};
    DisplayState display{};
};

// False when the data is not a complete section of version 1.
bool read_display_state(std::span<const std::uint8_t> data, DisplayState& out) noexcept;
bool read_start_state(std::span<const std::uint8_t> data, StartState& out) noexcept;

}  // namespace mslug2::runtime
