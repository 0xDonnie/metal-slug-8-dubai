#include "mslug2/video/lspc.h"

namespace mslug2::video {

namespace {

void write_word(LspcState& state, std::uint32_t reg, std::uint16_t value) noexcept {
    switch (reg) {
    case 0x0U:
        state.address = value;
        break;
    case 0x2U:
        state.vram[vram_index(state.address)] = value;
        // The modulo never carries into bit 15: an upload stays in the lower or the upper VRAM.
        state.address = static_cast<std::uint16_t>((state.address & 0x8000U) |
            (static_cast<std::uint32_t>(state.address + state.modulo) & 0x7FFFU));
        break;
    case 0x4U:
        state.modulo = value;
        break;
    case 0x6U:
        state.mode = value;
        break;
    case 0x8U:
        state.timer_reload = (state.timer_reload & 0x0000FFFFU) | (static_cast<std::uint32_t>(value) << 16U);
        break;
    case 0xAU:
        state.timer_reload = (state.timer_reload & 0xFFFF0000U) | value;
        break;
    default:
        break;  // 0x3C000C interrupt acknowledge, 0x3C000E PAL timer stop
    }
}

}  // namespace

bool write_register(LspcState& state, std::uint32_t address, std::uint32_t value, std::uint8_t width) noexcept {
    if (address == 0x003A0001U) {
        state.shadow = false;
        return true;
    }
    if (address == 0x003A0011U) {
        state.shadow = true;
        return true;
    }
    if (address < 0x003C0000U || address > 0x003C000FU) return false;
    const auto reg = address & 0x0EU;
    if (width == 4U) {
        write_word(state, reg, static_cast<std::uint16_t>(value >> 16U));
        write_word(state, (reg + 2U) & 0x0EU, static_cast<std::uint16_t>(value));
    } else if (width == 1U) {
        // The 68000 drives a byte on both halves of the bus; writes to odd addresses are not decoded.
        if ((address & 1U) == 0U) write_word(state, reg, static_cast<std::uint16_t>((value & 0xFFU) * 0x0101U));
    } else {
        write_word(state, reg, static_cast<std::uint16_t>(value));
    }
    return true;
}

void step_auto_animation(LspcState& state) noexcept {
    if (state.animation_delay == 0U) {
        state.animation_delay = static_cast<std::uint8_t>(state.mode >> 8U);
        ++state.animation_counter;
    } else {
        --state.animation_delay;
    }
}

}  // namespace mslug2::video
