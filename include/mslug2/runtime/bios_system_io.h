#pragma once

// What the MVS system ROM's interrupt routines leave in work RAM: the input block the game reads its controls from, the
// status bytes, the credits and the title clock. The system ROM itself is not translated; this is a model of its
// outputs, checked against every VBlank interrupt of the MAME lockstep traces by tools/check_native_display.py and,
// for coins, Start and the clock, by the recordings of tools/capture_system_return.py. Its stack scratch and private
// counters are not reproduced.

#include "mslug2/hal/input.h"
#include "mslug2/recomp/cartridge.h"
#include "mslug2/recomp/stage_data.h"

#include <array>
#include <cstdint>

namespace mslug2::runtime {

// System ROM state outside work RAM.
struct BiosCoins {
    std::array<std::uint8_t, 2> credits{};   // 0xD00034, 0xD00035: packed BCD. Coin slot 1 pays into the first.
    bool coin_held = false;
};

struct BiosSystemIoResult {
    bool leaves_cartridge = false;   // a credit ended the attract sequence: the system ROM does not return to the game
    bool title_expired = false;      // the title clock ran out and pressed Start for player 1
};

// SYSTEM_IO (0xC0044A), called by the game once per VBlank interrupt.
BiosSystemIoResult run_bios_system_io_in_work_ram(recomp::CartridgeRam& ram, BiosCoins& coins, const hal::PadState& input) noexcept;

// The system ROM's own VBlank interrupt (0xC00438), which runs while 0x10FD80 bit 7 is clear. Returns true for a coin.
bool run_bios_vblank_in_work_ram(recomp::CartridgeRam& ram, BiosCoins& coins, const hal::PadState& input) noexcept;

// The title clock 0x10FDDA..B as a coin or a paid-for return to the title starts it: 30 seconds.
void start_title_clock_in_work_ram(recomp::CartridgeRam& ram) noexcept;

// The same controls as the game sees them on the input ports 0x300000, 0x340000 and 0x380000 (active-low).
recomp::HardwareInputPorts input_ports(const hal::PadState& input) noexcept;

}  // namespace mslug2::runtime
