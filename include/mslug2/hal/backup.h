#pragma once

// HAL: the cabinet's battery-backed memory, as far as the game uses it: one small block (120 bytes: the high scores and the
// state of the random numbers). A file, flash or an EEPROM can hold it.

#include <cstdint>
#include <span>

namespace mslug2::hal {

class BackupMemory {
public:
    virtual ~BackupMemory() = default;
    // Fills `block` with what was last written. False, with `block` unchanged, if there is nothing usable of that size.
    virtual bool read(std::span<std::uint8_t> block) = 0;
    // Called when a game or the attract sequence has ended, never during play.
    virtual void write(std::span<const std::uint8_t> block) = 0;
};

}  // namespace mslug2::hal
