#pragma once

// Two machines that play the same game, each from its own controls at once and from the other's as soon as they arrive.
//
// Every period runs without waiting: with the other player's controls if they are known, otherwise with the last known ones.
// When it turns out that they were different, the game goes back to that period and runs again with the right ones, unseen.
// Because the same controls always give the same game, both machines agree about every period whose controls both know.

#include "mslug2/hal/input.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <utility>

namespace mslug2::runtime {

// One player's controls in a period.
struct PlayerInput {
    static constexpr std::uint8_t kStart = 1U, kSelect = 2U, kCoin = 4U;
    std::uint8_t pad = 0U, buttons = 0U;
    friend bool operator==(const PlayerInput&, const PlayerInput&) = default;
};
// Whatever is pressed on this machine belongs to its player.
PlayerInput one_player(const hal::PadState& pads);
hal::PadState two_players(const std::array<PlayerInput, 2>& players);

// What goes back and forth.
class RollbackMachine {
public:
    virtual ~RollbackMachine() = default;
    virtual void save(std::size_t slot) = 0;
    virtual void load(std::size_t slot) = 0;
    // One display period. It is seen and heard only if `shown`.
    virtual void run(const hal::PadState& input, bool shown) = 0;
    [[nodiscard]] virtual std::uint32_t checksum(std::size_t slot) const = 0;
};

class Rollback {
public:
    static constexpr std::uint32_t kGuesses = 10U;          // periods that may run ahead of the other's controls
    static constexpr std::size_t kSlots = kGuesses + 2U;
    static constexpr std::uint32_t kRemembered = 256U;      // periods whose controls are kept
    static constexpr std::uint32_t kCheckEvery = 60U;

    explicit Rollback(RollbackMachine& machine) : machine_(machine) {}
    // Period 0 is the next one. `player`: 0 or 1, the one on this machine, whose controls count `delay` periods later.
    void begin(unsigned player, std::uint32_t delay);

    // The controls of this machine's player now. For each period the first call counts.
    void press(const PlayerInput& input);
    // The other player's, in order. What is known already is ignored; false if something is missing in between.
    bool other_pressed(std::uint32_t period, const PlayerInput& input);
    // The other player is gone, and nobody else will ever compare anything: the game goes on without anything pressed.
    void other_left() { alone_ = true; }

    [[nodiscard]] bool can_run() const { return alone_ || now_ < other_end_ + kGuesses; }
    // Corrects what was guessed wrong and runs one period.
    void run();

    [[nodiscard]] std::uint32_t now() const { return now_; }            // the next period to run
    [[nodiscard]] std::uint32_t own_end() const { return own_end_; }    // the first one whose controls are not known yet
    [[nodiscard]] std::uint32_t other_end() const { return other_end_; }
    [[nodiscard]] const PlayerInput& own(std::uint32_t period) const { return inputs_[player_][period % kRemembered]; }

    // The last checksum that both must agree about: of the state before a period, 0 if there is none yet.
    struct Check { std::uint32_t period = 0U, sum = 0U; };
    [[nodiscard]] const Check& check() const { return checks_[check_]; }
    // The last few, in no order; those of period 0 are none.
    [[nodiscard]] const std::array<Check, 8>& checks() const { return checks_; }
    // False if this machine had another one for that period. True if it does not know.
    [[nodiscard]] bool agrees(const Check& other) const;

    // Every period with its final controls, in order.
    std::function<void(std::uint32_t period, const hal::PadState& input)> decided{};

    struct Statistics { std::uint64_t corrections = 0U, repeated = 0U; std::uint32_t farthest = 0U; };
    [[nodiscard]] const Statistics& statistics() const { return statistics_; }

private:
    [[nodiscard]] PlayerInput others(std::uint32_t period) const;
    void run_one(bool shown);

    RollbackMachine& machine_;
    unsigned player_ = 0U;
    std::uint32_t delay_ = 0U, now_ = 0U, own_end_ = 0U, other_end_ = 0U, decided_end_ = 0U, wrong_ = 0U;
    bool has_wrong_ = false, alone_ = false;
    std::array<std::array<PlayerInput, kRemembered>, 2> inputs_{};
    std::array<PlayerInput, kRemembered> guessed_{};
    std::array<Check, 8> checks_{};
    std::size_t check_ = 0U;
    Statistics statistics_{};
};

}  // namespace mslug2::runtime
