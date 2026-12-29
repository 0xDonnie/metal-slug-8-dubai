#pragma once

// hal::BackupMemory for tools: what MSlug2 found at power-on, from the entries "0:save=<hex>" (the high scores) and
// "0:card=<hex>" (the memory card in the slot; without any digits a card that was never formatted) of an input script.

#include "mslug2/hal/backup.h"

#include <algorithm>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace mslug2::tools {

struct MemoryBackup final : hal::BackupMemory {
    std::vector<std::uint8_t> block;
    bool found = false;

    // True if `entry` was one.
    bool parse(std::string_view entry, std::string_view prefix = "0:save=") {
        if (!entry.starts_with(prefix)) return false;
        found = true;
        block.clear();
        for (std::size_t i = prefix.size(); i + 1U < entry.size(); i += 2U)
            block.push_back(static_cast<std::uint8_t>(std::stoul(std::string(entry.substr(i, 2U)), nullptr, 16)));
        return true;
    }
    bool read(std::span<std::uint8_t> out) override {
        if (block.size() != out.size()) return false;
        std::copy(block.begin(), block.end(), out.begin());
        return true;
    }
    void write(std::span<const std::uint8_t> in) override { block.assign(in.begin(), in.end()); }
};

}  // namespace mslug2::tools
