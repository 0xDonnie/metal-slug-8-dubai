#pragma once

// What the MVS system ROM shows when the cartridge does not run: its hardware test at power-on, a cleared screen, and the
// turning NEO-GEO logo at power-on and after the attract sequence. The system ROM itself is not translated; this reproduces the VRAM and palette contents it
// leaves at the end of every display period, recorded in MAME by tools/capture_system_return.py and compared by
// tools/check_system_return.py and tools/check_power_on.py. The logo's tiles come from the cartridge's own C and S ROMs.

#include "mslug2/runtime/start_state.h"

namespace mslug2::runtime {

// Display periods from the attract sequence's return to the next USER entry.
inline constexpr unsigned kLogoPeriods = 469U;

// In this period the system ROM turns to palette bank 1. The screen shows the game's colors there until beam line
// kLogoPlacedLine, when the bank is cleared and the logo is in VRAM.
inline constexpr unsigned kLogoStartPeriod = 3U;
inline constexpr int kLogoPlacedLine = 43;

// Display periods from power-on to the period before the logo's period 1. The system ROM first tests its work RAM on a
// black screen, then fills the palettes and the VRAM with test patterns, which are visible, and ends on a black screen.
inline constexpr unsigned kHardwareTestPeriods = 240U;
inline constexpr unsigned kHardwareTestSoundPeriod = 237U;      // sound command 1

// Applies the test's display writes in the pixels [from, to) since power-on. `display` starts out zeroed.
void run_hardware_test(DisplayState& display, std::uint32_t from, std::uint32_t to) noexcept;
// True while the fix layer takes its tiles from the cartridge and not from the system ROM's own fix ROM.
bool hardware_test_shows_cartridge_fix(std::uint32_t pixel) noexcept;

// A memory card in the slot makes the test take longer in one place, by this many pixels; an unformatted one also by whole
// periods. hardware_test_time is the pixel of the test without a card that `pixel` shows then.
inline constexpr int kFormattedCardTestPixels = 3066, kUnformattedCardTestPixels = 274552;
inline constexpr unsigned kUnformattedCardTestPeriods = 3U;
std::uint32_t hardware_test_time(int pixel, int card_pixels) noexcept;

// Solid fix layer, hidden sprites, black active palette bank.
void clear_system_display(DisplayState& display) noexcept;

// Applies the changes of the logo's display period `period` (1 = the first after the return). A coin seen in the period
// holds the logo's colors. kLogoStartPeriod is completed by place_system_logo at kLogoPlacedLine.
void step_system_logo(DisplayState& display, unsigned period, bool hold_colors = false) noexcept;
void place_system_logo(DisplayState& display) noexcept;

// "YOUR CARD IS STILL INSERTED.", in the system ROM's own font, blinking from the third display period after a game's return on.
void step_card_reminder(DisplayState& display, unsigned period) noexcept;

}  // namespace mslug2::runtime
