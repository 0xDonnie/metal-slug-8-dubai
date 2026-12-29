#pragma once

// The Neo Geo video chip (LSPC) as the game sees it: 34,816 words of VRAM behind an address / data / modulo register
// triple, plus the mode, timer and shadow registers. Portable: no OS headers, no heap, fixed buffers.
//
// VRAM map (word addresses):
//   0x0000..0x6FFF  SCB1: per sprite 32 (tile, attribute) pairs
//   0x7000..0x74FF  fix layer, 40 columns of 32 cells, column-major
//   0x8000..0x81FF  SCB2: shrink (bits 8..11 horizontal, 0..7 vertical)
//   0x8200..0x83FF  SCB3: Y (bits 7..15), sticky (bit 6), height in tiles (bits 0..5)
//   0x8400..0x85FF  SCB4: X (bits 7..15)
// Addresses 0x8800..0xFFFF mirror the upper 2K words.

#include <array>
#include <cstddef>
#include <cstdint>

namespace mslug2::video {

inline constexpr std::size_t kVramWords = 0x8800U;
inline constexpr std::size_t kPaletteWords = 0x1000U;   // one bank: 256 palettes of 16 colors
inline constexpr int kScreenWidth = 320;
inline constexpr int kScreenHeight = 224;
// What a wide picture can show beside the original's: the game keeps its scroll planes filled this far to the left and right.
inline constexpr int kWideLeft = 64, kWideRight = 112;
inline constexpr int kFirstVisibleLine = 16;            // beam line of the first visible row
inline constexpr int kVblankLine = 240;                 // the VBlank interrupt is raised at its first pixel
inline constexpr int kLinesPerFrame = 264;
inline constexpr int kPixelsPerLine = 384;
inline constexpr double kPixelClockHz = 24000000.0 / 4.0;
inline constexpr double kFrameRateHz = kPixelClockHz / (kPixelsPerLine * kLinesPerFrame);   // 59.1856 Hz

// 0x3C0006 bits.
inline constexpr std::uint16_t kModeAutoAnimationOff = 0x0008U;
inline constexpr std::uint16_t kModeTimerEnable = 0x0010U;
inline constexpr std::uint16_t kModeTimerLoadOnWrite = 0x0020U;
inline constexpr std::uint16_t kModeTimerLoadOnVblank = 0x0040U;
inline constexpr std::uint16_t kModeTimerRepeat = 0x0080U;

struct LspcState {
    std::array<std::uint16_t, kVramWords> vram{};
    std::uint16_t address = 0U;             // 0x3C0000
    std::uint16_t modulo = 0U;              // 0x3C0004
    std::uint16_t mode = 0U;                // 0x3C0006; bits 8..15 = auto-animation speed
    std::uint32_t timer_reload = 0U;        // 0x3C0008 (high word), 0x3C000A (low word), in pixels minus 1
    std::uint8_t animation_counter = 0U;    // auto-animation frame, low 3 bits used
    std::uint8_t animation_delay = 0U;      // display frames until the counter advances
    bool shadow = false;                    // 0x3A0011 sets, 0x3A0001 clears: darkens the whole screen
};

// Index into LspcState::vram of a 16-bit VRAM address.
constexpr std::size_t vram_index(std::uint16_t address) noexcept {
    return address < 0x8000U ? address : 0x8000U | (address & 0x07FFU);
}

// Applies one bus write of `width` bytes (1, 2 or 4; 4 is two word writes, high word first). Handles the LSPC registers
// 0x3C0000..0x3C000F and the shadow latches 0x3A0001 / 0x3A0011. Returns false for any other address, which leaves the
// state unchanged; 0x3C000C (interrupt acknowledge) and 0x3C000E are accepted and have no display effect.
bool write_register(LspcState& state, std::uint32_t address, std::uint32_t value, std::uint8_t width) noexcept;

// Once per display frame, at line 0: steps the auto-animation counter. The counter runs even while mode bit 3 stops
// tiles from using it.
void step_auto_animation(LspcState& state) noexcept;

}  // namespace mslug2::video
