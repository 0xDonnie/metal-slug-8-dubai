#pragma once

// HAL: picture output. The renderer fills one 320x224 frame per display refresh; a backend shows it.

#include "mslug2/video/lspc.h"

#include <array>
#include <cstdint>
#include <span>
#include <string_view>

namespace mslug2::hal {

struct FrameBuffer {
    std::array<std::uint32_t, static_cast<std::size_t>(video::kScreenWidth * video::kScreenHeight)> pixels{};  // 0x00RRGGBB
};

class VideoOutput {
public:
    virtual ~VideoOutput() = default;
    // Shows `frame`. A non-empty `message` is shown with it (the front end's own text, not part of the game's picture).
    // Returns false when the output is gone.
    virtual bool present(const FrameBuffer& frame, std::string_view message) = 0;

    // Whether every picture from now on fills the whole window, whatever its shape. If not, which is how it begins, the game's
    // pixels stay square and all of the same size, with black around the picture.
    virtual void fill_window(bool /*fill*/) {}
    // The window's width divided by its height; 0: unknown.
    [[nodiscard]] virtual double shape() const { return 0.0; }

    // For the smooth and the wide display (runtime/smooth_screen.h), which draw the game's pixels enlarged, more often than the
    // game, and more of them on a line. How many times a picture of `width` such pixels is enlarged on the screen now, and how
    // many pictures the screen shows per second; 0: unknown.
    [[nodiscard]] virtual int scale(int /*width*/) const { return 1; }
    [[nodiscard]] virtual double refresh_rate() const { return 0.0; }
    // From now on present_enlarged returns when the screen takes the picture. False when it cannot.
    virtual bool wait_for_screen(bool /*wait*/) { return false; }
    // `pixels`: the picture, `width` of them on a line, with the game's pixels enlarged `scale` times, 0xFFRRGGBB. False when the
    // output is gone.
    virtual bool present_enlarged(std::span<const std::uint32_t> /*pixels*/, int /*width*/, int /*scale*/, std::string_view /*message*/) { return false; }
};

}  // namespace mslug2::hal
