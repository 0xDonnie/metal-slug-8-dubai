#include "mslug2/runtime/mod_files.h"

#include "mslug2/runtime/zip_file.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <string_view>

namespace mslug2::runtime {

namespace {

constexpr unsigned kLargestSide = 4096U;

std::uint32_t big32(std::span<const std::uint8_t> data, std::size_t at) {
    return std::uint32_t{data[at]} << 24U | std::uint32_t{data[at + 1U]} << 16U | std::uint32_t{data[at + 2U]} << 8U | data[at + 3U];
}

// Undoes the filter of one row (PNG 1.2, chapter 6). `above` is empty for the first row.
bool unfilter(unsigned filter, std::span<std::uint8_t> row, std::span<const std::uint8_t> above, std::size_t step) {
    for (std::size_t i = 0U; i < row.size(); ++i) {
        const int left = i >= step ? row[i - step] : 0, up = above.empty() ? 0 : above[i];
        const int corner = i >= step && !above.empty() ? above[i - step] : 0;
        int guess = 0;
        switch (filter) {
        case 0U: return true;
        case 1U: guess = left; break;
        case 2U: guess = up; break;
        case 3U: guess = (left + up) / 2; break;
        case 4U: {
            const int sum = left + up - corner, a = std::abs(sum - left), b = std::abs(sum - up), c = std::abs(sum - corner);
            guess = a <= b && a <= c ? left : b <= c ? up : corner;
            break;
        }
        default: return false;
        }
        row[i] = static_cast<std::uint8_t>(row[i] + guess);
    }
    return true;
}

}  // namespace

bool read_png(std::span<const std::uint8_t> file, Picture& out, std::string& error) {
    constexpr std::array<std::uint8_t, 8> signature{0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    const auto fail = [&error](const char* why) { error = why; return false; };
    out = {};
    if (file.size() < 33U || !std::equal(signature.begin(), signature.end(), file.begin())) return fail("is not a PNG picture");
    std::vector<std::uint8_t> packed;
    std::span<const std::uint8_t> palette, alpha;
    unsigned depth = 0U, type = 0U;
    for (std::size_t at = 8U; at + 12U <= file.size();) {
        const std::size_t length = big32(file, at);
        if (length > file.size() - at - 12U) return fail("ends too early");
        const auto body = file.subspan(at + 8U, length);
        const std::string_view name(reinterpret_cast<const char*>(file.data() + at + 4U), 4U);
        if (name == "IHDR" && length >= 13U) {
            out.width = big32(body, 0U);
            out.height = big32(body, 4U);
            depth = body[8];
            type = body[9];
            if (body[12] != 0U) return fail("is interlaced; save it without interlacing");
        } else if (name == "PLTE") palette = body;
        else if (name == "tRNS") alpha = body;
        else if (name == "IDAT") packed.insert(packed.end(), body.begin(), body.end());
        else if (name == "IEND") break;
        at += length + 12U;
    }
    if (out.width == 0U || out.height == 0U || out.width > kLargestSide || out.height > kLargestSide) return fail("has no usable size");
    const unsigned channels = type == 0U || type == 3U ? 1U : type == 2U ? 3U : type == 4U ? 2U : type == 6U ? 4U : 0U;
    const bool small = depth == 1U || depth == 2U || depth == 4U;
    if (channels == 0U || !(depth == 8U || (depth == 16U && type != 3U) || (small && channels == 1U))) return fail("has an unknown colour type");
    if (type == 3U && palette.size() < 3U) return fail("has no palette");

    const std::size_t row_bytes = (std::size_t{out.width} * channels * depth + 7U) / 8U, step = std::max(1U, channels * depth / 8U);
    if (packed.size() < 6U) return fail("has no pixels");
    auto data = inflate(std::span<const std::uint8_t>(packed).subspan(2U), (row_bytes + 1U) * out.height);
    if (data.empty()) return fail("is damaged");

    if (type == 3U)
        for (std::size_t i = 0U; i < palette.size() / 3U; ++i)
            out.colours.push_back((i < alpha.size() ? std::uint32_t{alpha[i]} : 0xFFU) << 24U | std::uint32_t{palette[i * 3U]} << 16U |
                                  std::uint32_t{palette[i * 3U + 1U]} << 8U | palette[i * 3U + 2U]);
    out.pixels.reserve(std::size_t{out.width} * out.height);
    std::span<const std::uint8_t> above;
    for (std::size_t y = 0U; y < out.height; ++y) {
        const auto line = std::span(data).subspan(y * (row_bytes + 1U), row_bytes + 1U);
        const auto row = line.subspan(1U);
        if (!unfilter(line[0], row, above, step)) return fail("is damaged");
        above = row;
        // The high byte is enough of a 16-bit value.
        const auto value = [&](std::size_t x, std::size_t channel) -> std::uint32_t {
            if (depth == 16U) return row[(x * channels + channel) * 2U];
            if (depth == 8U) return row[x * channels + channel];
            const auto bit = x * depth;
            return static_cast<std::uint32_t>(row[bit / 8U] >> (8U - depth - bit % 8U)) & ((1U << depth) - 1U);
        };
        for (std::size_t x = 0U; x < out.width; ++x) {
            if (type == 3U) {
                const auto number = value(x, 0U);
                if (number >= out.colours.size()) return fail("uses a colour that its palette does not have");
                out.index.push_back(static_cast<std::uint8_t>(number));
                out.pixels.push_back(out.colours[number]);
                continue;
            }
            const bool grey = channels < 3U;
            const std::uint32_t scale = grey && small ? 0xFFU / ((1U << depth) - 1U) : 1U;
            const std::uint32_t red = value(x, 0U) * scale, green = grey ? red : value(x, 1U), blue = grey ? red : value(x, 2U);
            std::uint32_t opaque = channels == 2U ? value(x, 1U) : channels == 4U ? value(x, 3U) : 0xFFU;
            // Without an alpha channel one colour may be marked as transparent.
            if (type == 0U && alpha.size() >= 2U && depth <= 8U && value(x, 0U) == alpha[1]) opaque = 0U;
            if (type == 2U && alpha.size() >= 6U && depth == 8U && red == alpha[1] && green == alpha[3] && blue == alpha[5]) opaque = 0U;
            out.pixels.push_back(opaque << 24U | red << 16U | green << 8U | blue);
        }
    }
    return true;
}

bool read_wav(std::span<const std::uint8_t> file, Recording& out, std::string& error) {
    const auto fail = [&error](const char* why) { error = why; return false; };
    const auto word = [&file](std::size_t at) { return static_cast<unsigned>(file[at] | file[at + 1U] << 8U); };
    const auto dword = [&word](std::size_t at) { return std::uint32_t{word(at)} | std::uint32_t{word(at + 2U)} << 16U; };
    const auto tag = [&file](std::size_t at) { return std::string_view(reinterpret_cast<const char*>(file.data() + at), 4U); };
    out = {};
    if (file.size() < 12U || tag(0U) != "RIFF" || tag(8U) != "WAVE") return fail("is not a WAV sound");
    unsigned format = 0U, channels = 0U, depth = 0U;
    std::span<const std::uint8_t> data;
    for (std::size_t at = 12U; at + 8U <= file.size();) {
        const auto size = std::min<std::size_t>(dword(at + 4U), file.size() - at - 8U);
        if (tag(at) == "fmt " && size >= 16U) {
            format = word(at + 8U);
            channels = word(at + 10U);
            out.rate = dword(at + 12U);
            depth = word(at + 22U);
            if (format == 0xFFFEU && size >= 26U) format = word(at + 32U);  // extensible: the real format follows
        } else if (tag(at) == "data") data = file.subspan(at + 8U, size);
        at += 8U + size + (size & 1U);
    }
    const bool whole = format == 1U && (depth == 8U || depth == 16U || depth == 24U || depth == 32U), real = format == 3U && depth == 32U;
    if (!whole && !real) return fail("is compressed; save it as PCM");
    if (channels < 1U || channels > 2U) return fail("has more than two channels");
    if (out.rate < 1000U || out.rate > 384000U) return fail("has no usable sample rate");
    const std::size_t bytes = depth / 8U, count = data.size() / (bytes * channels);
    if (count == 0U) return fail("is empty");
    const auto sample = [&](std::size_t number) -> std::int16_t {
        const auto* const at = data.data() + number * bytes;
        if (depth == 8U) return static_cast<std::int16_t>((at[0] - 0x80) * 0x100);
        if (real) {
            const auto raw = std::uint32_t{at[0]} | std::uint32_t{at[1]} << 8U | std::uint32_t{at[2]} << 16U | std::uint32_t{at[3]} << 24U;
            const float value = std::bit_cast<float>(raw);
            return std::isfinite(value) ? static_cast<std::int16_t>(std::clamp(value, -1.0F, 1.0F) * 32767.0F) : std::int16_t{0};
        }
        return static_cast<std::int16_t>(at[bytes - 2U] | at[bytes - 1U] << 8U);    // the two highest bytes
    };
    out.samples.resize(count * 2U);
    for (std::size_t i = 0U; i < count; ++i) {
        out.samples[i * 2U] = sample(i * channels);
        out.samples[i * 2U + 1U] = sample(i * channels + channels - 1U);
    }
    return true;
}

}  // namespace mslug2::runtime
