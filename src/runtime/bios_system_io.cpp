#include "mslug2/runtime/bios_system_io.h"

#include "mslug2/recomp/cartridge.h"

#include <array>

namespace mslug2::runtime {

namespace {

constexpr std::size_t kFrameCounter = 0xFE88U;                             // 0x10FE88: 32-bit count of calls
constexpr std::array<std::size_t, 4> kInputBlocks{0xFD94U, 0xFD9AU, 0xFDA0U, 0xFDA6U};   // players 1..4, 6 bytes each
constexpr std::array<std::size_t, 2> kInputCopies{0xFEE8U, 0xFEEEU};       // players 1 and 2
constexpr std::size_t kStatus = 0xFDACU;                                   // start / select: current, change
constexpr std::size_t kStartRequest = 0xFDB4U, kPlayerStates = 0xFDB6U;    // PLAYER_START argument, BIOS player modes
constexpr std::size_t kUserRequest = 0xFDAEU, kUserMode = 0xFDAFU;         // USER argument; 1 = title or attract, 2 = game
constexpr std::size_t kTitleSeconds = 0xFDDAU, kTitlePeriods = 0xFDDBU;    // BCD seconds, display periods
constexpr std::uint8_t kStartSelectBits = 0x0FU;
constexpr std::uint8_t kFirstRepeat = 0x10U, kNextRepeat = 0x08U;

// Block: +0 status (not written here), +1 previous, +2 current, +3 newly pressed, +4 repeat, +5 repeat timer.
void update_player(std::uint8_t* block, std::uint8_t current) noexcept {
    const auto previous = block[2];
    std::uint8_t repeat = 0U, timer = block[5];
    if (current != previous) {
        repeat = current;
        timer = kFirstRepeat;
    } else if (timer == 0U) {
        repeat = current;
        timer = kNextRepeat;
    } else {
        --timer;
    }
    block[1] = previous;
    block[2] = current;
    block[3] = static_cast<std::uint8_t>(current & ~previous);
    block[4] = repeat;
    block[5] = timer;
}

// The part both interrupt routines share: the call counter, the controls and the coin slot. Returns true for a coin.
bool poll_controls(recomp::CartridgeRam& ram, BiosCoins& coins, const hal::PadState& input) noexcept {
    auto* const bytes = ram.bytes.data();
    for (std::size_t at = kFrameCounter + 4U; at-- > kFrameCounter;) {
        if (++bytes[at] != 0U) break;
    }
    for (std::size_t player = 0; player < input.pads.size(); ++player) {
        auto* const block = bytes + kInputBlocks[player];
        update_player(block, input.pads[player]);
        auto* const copy = bytes + kInputCopies[player];
        copy[0] = 0U;
        for (std::size_t i = 1; i < 6U; ++i) copy[i] = block[i];
    }
    // No four-player adapter.
    for (std::size_t player = 2; player < kInputBlocks.size(); ++player) {
        for (std::size_t i = 1; i < 6U; ++i) bytes[kInputBlocks[player] + i] = 0U;
    }
    const auto held = static_cast<std::uint8_t>(input.start_select & kStartSelectBits);
    bytes[kStatus + 1U] = static_cast<std::uint8_t>(held & ~bytes[kStatus]);
    bytes[kStatus] = held;
    // Constant in every traced interrupt.
    bytes[0xFEDCU] = bytes[0xFEDDU] = 0U;
    bytes[0xFEDEU] = 0x7FU;
    bytes[0xFEDFU] = 0U;
    // Copies of the player states and of the mode the cartridge runs in.
    for (std::size_t player = 0; player < 4U; ++player) bytes[0xFDBAU + player] = bytes[kPlayerStates + player];
    bytes[0xFD81U] = static_cast<std::uint8_t>(bytes[kUserMode] + 1U);

    const bool coin_now = (input.start_select & hal::kCoin1) != 0U, coin = coin_now && !coins.coin_held;
    coins.coin_held = coin_now;
    if (!coin) return false;
    auto& credit = coins.credits[0];
    // Counting past 99 credits has not been recorded; the model stops there.
    if (credit != 0x99U) credit = static_cast<std::uint8_t>((credit & 0x0FU) == 9U ? (credit & 0xF0U) + 0x10U : credit + 1U);
    start_title_clock_in_work_ram(ram);
    return true;
}

// Counts the title clock down: packed BCD seconds and display periods. True when it reaches zero.
bool tick_title_clock(std::uint8_t& seconds, std::uint8_t& periods) noexcept {
    if (seconds == 0U) return false;
    if (periods != 0U) {
        --periods;
        return false;
    }
    seconds = static_cast<std::uint8_t>(seconds - ((seconds & 0x0FU) != 0U ? 1U : 7U));
    if (seconds == 0U) return true;
    periods = 59U;
    return false;
}

}  // namespace

void start_title_clock_in_work_ram(recomp::CartridgeRam& ram) noexcept {
    ram.bytes[kTitleSeconds] = 0x30U;
    ram.bytes[kTitlePeriods] = 0x3BU;
}

bool run_bios_vblank_in_work_ram(recomp::CartridgeRam& ram, BiosCoins& coins, const hal::PadState& input) noexcept {
    return poll_controls(ram, coins, input);
}

BiosSystemIoResult run_bios_system_io_in_work_ram(recomp::CartridgeRam& ram, BiosCoins& coins, const hal::PadState& input) noexcept {
    auto* const bytes = ram.bytes.data();
    BiosSystemIoResult result{};
    if (poll_controls(ram, coins, input)) recomp::coin_sound_entry(ram);
    const bool title_or_attract = bytes[kUserMode] == 1U;
    auto start = static_cast<std::uint8_t>(bytes[kStatus + 1U] & (hal::kStart1 | hal::kStart2));
    if (title_or_attract) {
        // A press of Start, refused or not, takes the clock's turn. The clock itself presses 1P Start in the end.
        if (start == 0U) {
            result.title_expired = tick_title_clock(bytes[kTitleSeconds], bytes[kTitlePeriods]);
            if (result.title_expired) start = hal::kStart1;
        }
        if (bytes[kUserRequest] == 2U && coins.credits[0] != 0U) {
            // The attract sequence with a credit: DEMO_END, then back to USER for the title.
            recomp::demo_end_entry(ram);
            bytes[0xFEC5U] = 1U;
            result.leaves_cartridge = true;
            return result;
        }
    }
    if (start == 0U) return result;
    // One credit per player. On the title, 2P Start asks for both players. A press that the credits do not cover is
    // refused as a whole, and the game is not called.
    auto& players = bytes[kStartRequest];
    players = static_cast<std::uint8_t>(((start & hal::kStart1) != 0U ? 1U : 0U) | ((start & hal::kStart2) != 0U ? 2U : 0U));
    if (bytes[0xFD82U] == 0U) {
        // The home system has no credits outside work RAM.
        recomp::player_start_entry(ram);
        return result;
    }
    if (title_or_attract && (start & hal::kStart2) != 0U) players = 3U;
    const auto price = [&] { return static_cast<std::uint8_t>((players & 1U) + (players >> 1U)); };
    auto& credit = coins.credits[0];
    if (credit < price()) {
        players = 0U;
        return result;
    }
    recomp::player_start_entry(ram);   // leaves the players that really start
    if (players == 0U) return result;
    for (auto left = price(); left != 0U; --left)
        credit = static_cast<std::uint8_t>((credit & 0x0FU) == 0U ? credit - 7U : credit - 1U);
    bytes[kTitleSeconds] = bytes[kTitlePeriods] = 0U;
    return result;
}

recomp::HardwareInputPorts input_ports(const hal::PadState& input) noexcept {
    return {static_cast<std::uint8_t>(~input.pads[0]), static_cast<std::uint8_t>(~input.pads[1]),
            static_cast<std::uint8_t>(~(input.start_select & kStartSelectBits))};
}

}  // namespace mslug2::runtime
