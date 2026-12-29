#include "mslug2/runtime/memory_card.h"

#include <algorithm>
#include <numeric>
#include <span>
#include <string_view>
#include <utility>

namespace mslug2::runtime {
namespace {
constexpr std::size_t kSize = 0x0AU, kSum = 0x0DU, kCopySum = 0x0EU, kLabel = 0x10U, kSignature = 0x20U, kCountry = 0x30U;
constexpr std::size_t kFiles = 0x40U, kFileCount = 32U, kFileBytes = 4U;
constexpr std::size_t kTable = 0xC0U, kCopy = 0x100U, kTableBytes = 64U, kBlockBytes = 64U, kBlocks = 32U, kOwnBlocks = 5U;
constexpr std::string_view kSignatureText = "NEO-GEO\x80";
constexpr std::uint8_t kFree = 0xFFU, kLast = 1U, kOwn = 2U, kEurope = 2U;

// The system ROM's work RAM for a call.
constexpr std::size_t kCommand = 0xFDC4U, kPlainCommand = 0xFDC5U, kAnswer = 0xFDC6U, kPlainAnswer = 0xFDC7U, kPointer = 0xFDC8U,
                      kLength = 0xFDCCU, kGame = 0xFDCEU, kNumber = 0xFDD0U, kArcade = 0xFD82U;

// How long the calls take, in 68000 cycles, measured in MAME.
constexpr std::uint32_t kSearchCycles = 3300U, kLoadCycles = 6500U, kSaveCycles = 12600U, kRemoveCycles = 7700U,
                        kUnformattedCycles = 600U, kFormatCycles = 594300U;

std::uint32_t pointer(const recomp::CartridgeRam& ram) {
    const auto* const at = ram.bytes.data() + kPointer;
    return std::uint32_t{at[0]} << 24U | std::uint32_t{at[1]} << 16U | std::uint32_t{at[2]} << 8U | at[3];
}
void set_pointer(recomp::CartridgeRam& ram, std::uint32_t value) {
    for (std::size_t i = 0U; i < 4U; ++i) ram.bytes[kPointer + i] = static_cast<std::uint8_t>(value >> (24U - 8U * i));
}
std::size_t length(const recomp::CartridgeRam& ram) { return std::size_t{ram.bytes[kLength]} << 8U | ram.bytes[kLength + 1U]; }
std::uint8_t sum_of(std::span<const std::uint8_t> table) {
    return static_cast<std::uint8_t>(std::accumulate(table.begin(), table.end(), 0U));
}
}  // namespace

bool MemoryCard::formatted() const {
    for (std::size_t i = 0U; i < kSignatureText.size(); ++i) {
        if (bytes_[kSignature + 2U * i] != static_cast<std::uint8_t>(kSignatureText[i])) return false;
    }
    return true;
}

// The last of the three patterns that test a card: every byte its own address on the bus.
void MemoryCard::fill_with_addresses() {
    for (std::size_t i = 0U; i < kBytes; i += 2U) {
        bytes_[i] = static_cast<std::uint8_t>(2U * i >> 8U);
        bytes_[i + 1U] = static_cast<std::uint8_t>(2U * i);
    }
}

bool MemoryCard::test_at_power_on() {
    if (formatted()) return true;
    fill_with_addresses();
    image_.write(bytes_);
    return false;
}

MemoryCard::Answer MemoryCard::format() {
    fill_with_addresses();
    std::fill_n(bytes_.begin(), kLabel, std::uint8_t{0U});
    bytes_[kSize] = 2U * kBytes >> 8U;
    std::fill_n(bytes_.begin() + kLabel, 16U, std::uint8_t{' '});
    for (std::size_t i = 0U; i < kSignatureText.size(); ++i) bytes_[kSignature + 2U * i] = static_cast<std::uint8_t>(kSignatureText[i]);
    bytes_[kCountry] = kEurope;
    for (std::size_t file = 0U; file < kFileCount; ++file) bytes_[kFiles + file * kFileBytes] = kFree;
    std::fill_n(bytes_.begin() + kTable, kTableBytes, std::uint8_t{0U});
    std::fill_n(bytes_.begin() + kTable, kOwnBlocks, kOwn);
    seal_table();
    return Answer::ok;
}

void MemoryCard::seal_table() {
    std::copy_n(bytes_.begin() + kTable, kTableBytes, bytes_.begin() + kCopy);
    bytes_[kSum] = bytes_[kCopySum] = sum_of(std::span(bytes_).subspan(kTable, kTableBytes));
}

// Of the table and its copy, the one that still agrees with its sum repairs the other.
MemoryCard::Answer MemoryCard::check_table() {
    const auto agrees = [&](std::size_t table, std::size_t sum) {
        return sum_of(std::span(bytes_).subspan(table, kTableBytes)) == bytes_[sum];
    };
    const bool table = agrees(kTable, kSum), copy = agrees(kCopy, kCopySum);
    if (table && copy) return Answer::ok;
    if (!table && !copy) return Answer::damaged;
    if (!table) std::copy_n(bytes_.begin() + kCopy, kTableBytes, bytes_.begin() + kTable);
    seal_table();
    return Answer::ok;
}

void MemoryCard::release(std::uint8_t block) {
    for (std::size_t guard = 0U; guard < kTableBytes; ++guard) {
        block = std::exchange(bytes_[kTable + block % kTableBytes], std::uint8_t{0U});
        if (block <= kOwn) return;
    }
}

int MemoryCard::find(const recomp::CartridgeRam& ram) const {
    for (std::size_t file = 0U; file < kFileCount; ++file) {
        const auto* const entry = bytes_.data() + kFiles + file * kFileBytes;
        if (entry[0] != kFree && entry[0] == ram.bytes[kNumber] && entry[1] == ram.bytes[kGame] && entry[2] == ram.bytes[kGame + 1U])
            return static_cast<int>(file);
    }
    return -1;
}

// Which of the sixteen possible files of this game are there, one bit each.
MemoryCard::Answer MemoryCard::search(recomp::CartridgeRam& ram) const {
    unsigned found = 0U;
    for (std::size_t file = 0U; file < kFileCount; ++file) {
        const auto* const entry = bytes_.data() + kFiles + file * kFileBytes;
        if (entry[0] != kFree && entry[1] == ram.bytes[kGame] && entry[2] == ram.bytes[kGame + 1U]) found |= 1U << (entry[0] & 0x0FU);
    }
    ram.bytes[kNumber] = static_cast<std::uint8_t>(found >> 8U);
    ram.bytes[kNumber + 1U] = static_cast<std::uint8_t>(found);
    return Answer::ok;
}

MemoryCard::Answer MemoryCard::load(recomp::CartridgeRam& ram) {
    if (const auto table = check_table(); table != Answer::ok) return table;
    ram.bytes[kNumber] &= 0x0FU;
    const int file = find(ram);
    if (file < 0) return Answer::no_file;
    std::size_t block = bytes_[kFiles + static_cast<std::size_t>(file) * kFileBytes + 3U];
    auto at = pointer(ram);
    for (std::size_t left = length(ram), guard = 0U; left != 0U && guard < kBlocks; ++guard) {
        const auto part = std::min(left, kBlockBytes);
        for (std::size_t i = 0U; i < part; ++i) ram.bytes[at++ & 0xFFFFU] = bytes_[(block * kBlockBytes + i) % kBytes];
        left -= part;
        block = bytes_[kTable + block % kTableBytes];
        if (block <= kOwn) break;
    }
    set_pointer(ram, at);
    return Answer::ok;
}

MemoryCard::Answer MemoryCard::save(recomp::CartridgeRam& ram) {
    if (const auto table = check_table(); table != Answer::ok) return table;
    ram.bytes[kNumber] &= 0x0FU;
    std::size_t fresh = 0U;
    while (fresh < kFileCount && bytes_[kFiles + fresh * kFileBytes] != kFree) ++fresh;
    if (fresh == kFileCount) return Answer::full;
    const auto entry = kFiles + fresh * kFileBytes;
    const auto free_block = [&] {
        std::size_t block = 0U;
        while (block < kBlocks && bytes_[kTable + block] != 0U) ++block;
        return block;
    };
    auto block = free_block();
    if (block == kBlocks) return Answer::full;
    bytes_[kTable + block] = kLast;
    bytes_[entry + 3U] = static_cast<std::uint8_t>(block);
    auto at = pointer(ram);
    for (auto left = length(ram); left != 0U;) {
        const auto part = std::min(left, kBlockBytes);
        for (std::size_t i = 0U; i < part; ++i) bytes_[block * kBlockBytes + i] = ram.bytes[at++ & 0xFFFFU];
        left -= part;
        if (left == 0U) break;
        const auto next = free_block();
        if (next == kBlocks) {
            std::copy_n(bytes_.begin() + kCopy, kTableBytes, bytes_.begin() + kTable);
            return Answer::full;
        }
        bytes_[kTable + next] = kLast;
        bytes_[kTable + block] = static_cast<std::uint8_t>(next);
        block = next;
    }
    if (const int old = find(ram); old >= 0) {   // a file of that number: its entry takes the new blocks
        auto& first = bytes_[kFiles + static_cast<std::size_t>(old) * kFileBytes + 3U];
        release(first);
        first = bytes_[entry + 3U];
    } else {
        bytes_[entry] = ram.bytes[kNumber];
        bytes_[entry + 1U] = ram.bytes[kGame];
        bytes_[entry + 2U] = ram.bytes[kGame + 1U];
    }
    seal_table();
    return Answer::ok;
}

MemoryCard::Answer MemoryCard::remove(recomp::CartridgeRam& ram) {
    if (const auto table = check_table(); table != Answer::ok) return table;
    const int file = find(ram);
    if (file < 0) return Answer::no_file;
    auto* const entry = bytes_.data() + kFiles + static_cast<std::size_t>(file) * kFileBytes;
    entry[0] = kFree;
    release(entry[3]);
    seal_table();
    return Answer::ok;
}

void MemoryCard::call(recomp::CartridgeRam& ram) {
    const auto command = ram.bytes[kCommand];
    auto answer = Answer::unformatted;
    if (command == 0U) {
        answer = format();
        ram.cycles += kFormatCycles;
    } else if (!formatted()) {
        ram.cycles += kUnformattedCycles;
    } else if (command == 1U) {
        answer = search(ram);
        ram.cycles += kSearchCycles;
    } else if (command == 2U) {
        answer = load(ram);
        ram.cycles += kLoadCycles;
    } else if (command == 3U) {
        answer = save(ram);
        ram.cycles += kSaveCycles;
    } else if (command == 4U) {
        answer = remove(ram);
        ram.cycles += kRemoveCycles;
    }
    ram.bytes[kAnswer] = static_cast<std::uint8_t>(answer);
    if (command == 0U || command == 3U || command == 4U) image_.write(bytes_);
}

// An arcade machine formats a card that a save found unusable and saves again. The messages of the other errors (a full
// card, a damaged one while loading) are not modelled: the game's own answer to them follows at once.
void MemoryCard::handle_error(recomp::CartridgeRam& ram) {
    const auto answer = static_cast<Answer>(ram.bytes[kAnswer]);
    ram.bytes[kPlainAnswer] = ram.bytes[kAnswer];
    if (ram.bytes[kCommand] != 3U || ram.bytes[kArcade] == 0U || (answer != Answer::unformatted && answer != Answer::damaged)) return;
    ram.bytes[kPlainCommand] = std::exchange(ram.bytes[kCommand], std::uint8_t{0U});
    call(ram);
    ram.bytes[kCommand] = ram.bytes[kPlainCommand];
    call(ram);
}

}  // namespace mslug2::runtime
