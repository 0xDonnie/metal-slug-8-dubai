#pragma once

// The files a mod brings along: PNG pictures and WAV sounds. Only for loading; nothing here runs while the game does.

#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace mslug2::runtime {

struct Picture {
    unsigned width = 0U, height = 0U;
    std::vector<std::uint32_t> pixels{};    // 0xAARRGGBB, row by row
    std::vector<std::uint8_t> index{};      // the same as numbers into `colours`; empty for a picture without a palette
    std::vector<std::uint32_t> colours{};
};
// Every colour type and bit depth of PNG, without interlacing. False, with the reason, for anything else.
bool read_png(std::span<const std::uint8_t> file, Picture& out, std::string& error);

struct Recording {
    std::uint32_t rate = 0U;                // sample pairs per second
    std::vector<std::int16_t> samples{};    // left, right, left, ...; one channel is heard on both sides
};
// PCM with 8, 16, 24 or 32 bits or 32-bit float, one or two channels.
bool read_wav(std::span<const std::uint8_t> file, Recording& out, std::string& error);

}  // namespace mslug2::runtime
