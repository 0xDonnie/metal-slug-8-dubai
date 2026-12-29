#pragma once

// The memory card in the arcade machine's slot and the system ROM's service for it (CARD 0xC00468, CARD_ERROR 0xC0046E), as
// tools/capture_system_return.py records them. The card is the 2 KB one: 2,048 bytes, kept through the HAL in the layout
// that MAME's card files have, so either can use the other's.
//
//   0x000  size (0x0A), the two sums of the block table (0x0D, 0x0E), "NEO-GEO" in every second byte from 0x20
//   0x040  32 files of 4 bytes: number (0xFF: free), game (2 bytes), first block
//   0x0C0  what follows each of the 64 blocks: 0 free, 1 the last one, 2 the card's own; a copy at 0x100
//   0x140  blocks 5 to 31, 64 bytes each

#include "mslug2/hal/backup.h"
#include "mslug2/recomp/stage_data.h"

#include <array>
#include <cstdint>

namespace mslug2::runtime {

class MemoryCard final : public recomp::NativeMemoryCard {
public:
    static constexpr std::size_t kBytes = 2048U;

    // What `image` holds is on the card; nothing usable there is a card straight from the shop, all zero.
    explicit MemoryCard(hal::BackupMemory& image) : image_(image) { (void)image_.read(bytes_); }

    void call(recomp::CartridgeRam& ram) override;
    void handle_error(recomp::CartridgeRam& ram) override;
    // The machine's test when it is switched on. An unformatted card takes three periods more and stays unformatted.
    bool test_at_power_on();
    bool formatted() const;

private:
    enum class Answer : std::uint8_t { ok = 0U, no_card = 0x80U, unformatted = 0x81U, no_file = 0x82U, damaged = 0x83U, full = 0x84U };

    Answer format();
    Answer search(recomp::CartridgeRam& ram) const;
    Answer load(recomp::CartridgeRam& ram);
    Answer save(recomp::CartridgeRam& ram);
    Answer remove(recomp::CartridgeRam& ram);
    Answer check_table();
    void fill_with_addresses();
    void seal_table();
    void release(std::uint8_t block);
    int find(const recomp::CartridgeRam& ram) const;

    hal::BackupMemory& image_;
    std::array<std::uint8_t, kBytes> bytes_{};
};

}  // namespace mslug2::runtime
