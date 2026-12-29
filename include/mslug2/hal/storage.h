#pragma once

// HAL: access to the game's ROM data. The program and sound ROMs are read directly as spans; the 32 MiB of sprite tiles and the
// fix tiles go through TileSource, so a small device can answer from a cache over flash or SD.

#include <cstddef>
#include <cstdint>
#include <span>

namespace mslug2::hal {

// One 16x16 sprite tile in C-ROM layout: 64 bytes from the odd ROM (C1 / C3, bitplanes 0 and 1) and 64 from the even
// ROM (C2 / C4, bitplanes 2 and 3). Bytes 0..31 hold the right half, 32..63 the left half, two bytes per row.
struct SpriteTile {
    const std::uint8_t* planes01 = nullptr;
    const std::uint8_t* planes23 = nullptr;
};

class TileSource {
public:
    virtual ~TileSource() = default;
    // `code` is the 19-bit tile number from SCB1; a source masks it to the size of its ROM. The pointers stay valid
    // until the next call. Null pointers draw nothing.
    virtual SpriteTile sprite_tile(std::uint32_t code) = 0;
    // One 8x8 fix tile (32 bytes, S-ROM layout), `code` 0..0xFFF.
    virtual const std::uint8_t* fix_tile(std::uint16_t code) = 0;
    // The same from the system ROM's own fix ROM (sfix), which only the hardware test at power-on shows. Optional.
    virtual const std::uint8_t* system_fix_tile(std::uint16_t) { return nullptr; }
};

// A mod's sound, heard in the place of one of the cartridge's.
struct ReplacementSound {
    std::uint16_t request = 0U;                 // as the game asks for it: 0x0020.. a song, 0x1020.. an effect or a voice
    bool loops = false;
    std::uint16_t volume = 0x100U;              // 0x100: as recorded
    std::uint64_t step = 0U;                    // sample pairs per output sample (kAudioRateHz), 32.32
    std::size_t loop_from = 0U;                 // sample pair
    std::span<const std::int16_t> samples{};    // left, right, left, ...
};

// The ROM set of the game. Program ROMs are in 68000 byte order.
class Storage {
public:
    virtual ~Storage() = default;
    virtual std::span<const std::uint8_t> p1_rom() const = 0;   // 1 MiB
    virtual std::span<const std::uint8_t> p2_rom() const = 0;   // 2 MiB
    virtual std::span<const std::uint8_t> sound_rom() const = 0;    // the sound driver and its music, 241-m1, 128 KiB
    virtual std::span<const std::uint8_t> sample_rom() const = 0;   // 241-v1 followed by 241-v2, 8 MiB
    virtual TileSource& tiles() = 0;
    // What a mod plays instead of the song or effect with this request; none in the original game.
    virtual const ReplacementSound* replacement_sound(std::uint16_t /*request*/) const { return nullptr; }
};

}  // namespace mslug2::hal
