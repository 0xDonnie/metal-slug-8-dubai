#pragma once

// The host's menu for switching mods on and off. The game stands still while it is open.

#include "mslug2/hal/input.h"
#include "mslug2/hal/video.h"
#include "mslug2/runtime/mods.h"

#include <cstdint>
#include <string>
#include <vector>

namespace mslug2::runtime {

class ModMenu {
public:
    enum class Result : std::uint8_t { open, closed, apply };

    void open(std::vector<ModInfo> mods, const std::vector<std::string>& active);
    [[nodiscard]] bool is_open() const { return open_; }
    // One display period: up and down choose, A or Start switches, B or select closes. `apply` when it closes with a change.
    Result step(const hal::PadState& input);
    void close() { open_ = false; }
    void draw(hal::FrameBuffer& frame, hal::TileSource& tiles) const;
    // The chosen ones, in the order in which they are applied: as they were switched on.
    [[nodiscard]] const std::vector<std::string>& chosen() const { return chosen_; }

private:
    [[nodiscard]] bool is_chosen(const std::string& id) const;
    void draw_mod(hal::FrameBuffer& frame, hal::TileSource& tiles, std::size_t number, int y) const;

    std::vector<ModInfo> mods_{};
    std::vector<std::string> chosen_{}, before_{};
    std::size_t cursor_ = 0U;
    std::uint8_t previous_ = 0xFFU;     // nothing counts as pressed that was down when the menu opened
    bool open_ = false;
};

}  // namespace mslug2::runtime
