#include "mslug2/runtime/rollback.h"

#include <algorithm>

namespace mslug2::runtime {

PlayerInput one_player(const hal::PadState& pads) {
    PlayerInput out;
    out.pad = static_cast<std::uint8_t>(pads.pads[0] | pads.pads[1]);
    if ((pads.start_select & (hal::kStart1 | hal::kStart2)) != 0U) out.buttons |= PlayerInput::kStart;
    if ((pads.start_select & (hal::kSelect1 | hal::kSelect2)) != 0U) out.buttons |= PlayerInput::kSelect;
    if ((pads.start_select & hal::kCoin1) != 0U) out.buttons |= PlayerInput::kCoin;
    return out;
}

hal::PadState two_players(const std::array<PlayerInput, 2>& players) {
    hal::PadState out;
    for (std::size_t i = 0U; i < 2U; ++i) {
        out.pads[i] = hal::without_opposites(players[i].pad);      // whatever the other machine sends
        if ((players[i].buttons & PlayerInput::kStart) != 0U) out.start_select |= i == 0U ? hal::kStart1 : hal::kStart2;
        if ((players[i].buttons & PlayerInput::kSelect) != 0U) out.start_select |= i == 0U ? hal::kSelect1 : hal::kSelect2;
        if ((players[i].buttons & PlayerInput::kCoin) != 0U) out.start_select |= hal::kCoin1;
    }
    return out;
}

void Rollback::begin(unsigned player, std::uint32_t delay) {
    player_ = player & 1U;
    delay_ = std::min(delay, kGuesses);
    now_ = own_end_ = other_end_ = decided_end_ = 0U;
    has_wrong_ = alone_ = false;
    inputs_ = {};
    guessed_ = {};
    checks_ = {};
    check_ = 0U;
    statistics_ = {};
}

void Rollback::press(const PlayerInput& input) {
    while (own_end_ <= now_ + delay_) {
        // Before the first controls take effect nothing is pressed.
        inputs_[player_][own_end_ % kRemembered] = own_end_ < delay_ ? PlayerInput{} : input;
        ++own_end_;
    }
}

bool Rollback::other_pressed(std::uint32_t period, const PlayerInput& input) {
    if (period < other_end_) return true;
    if (period > other_end_ || period >= now_ + kRemembered / 2U) return false;
    if (period < now_ && !has_wrong_ && guessed_[period % kRemembered] != input) {
        has_wrong_ = true;
        wrong_ = period;
    }
    inputs_[player_ ^ 1U][period % kRemembered] = input;
    ++other_end_;
    return true;
}

PlayerInput Rollback::others(std::uint32_t period) const {
    if (period < other_end_) return inputs_[player_ ^ 1U][period % kRemembered];
    return alone_ || other_end_ == 0U ? PlayerInput{} : inputs_[player_ ^ 1U][(other_end_ - 1U) % kRemembered];
}

void Rollback::run_one(bool shown) {
    std::array<PlayerInput, 2> players;
    players[player_] = own(now_);
    players[player_ ^ 1U] = guessed_[now_ % kRemembered] = others(now_);
    machine_.save(now_ % kSlots);
    // The state before this period is final when everything before it is.
    if (now_ != 0U && now_ % kCheckEvery == 0U && now_ <= other_end_ && now_ > check().period) {
        check_ = (check_ + 1U) % checks_.size();
        checks_[check_] = {now_, machine_.checksum(now_ % kSlots)};
    }
    machine_.run(two_players(players), shown);
    ++now_;
}

void Rollback::run() {
    if (own_end_ <= now_) press({});        // nobody said anything
    if (has_wrong_) {
        const auto until = now_;
        ++statistics_.corrections;
        statistics_.repeated += until - wrong_;
        statistics_.farthest = std::max(statistics_.farthest, until - wrong_);
        machine_.load(wrong_ % kSlots);
        now_ = wrong_;
        has_wrong_ = false;
        while (now_ < until) run_one(false);
    } else if (const auto period = now_ - now_ % kCheckEvery; period < now_ && period > check().period && period <= other_end_ && now_ - period < kSlots) {
        // Everything before it had been guessed right.
        check_ = (check_ + 1U) % checks_.size();
        checks_[check_] = {period, machine_.checksum(period % kSlots)};
    }
    for (const auto end = std::min(alone_ ? now_ : other_end_, now_); decided_end_ < end; ++decided_end_) {
        if (!decided) continue;
        std::array<PlayerInput, 2> players;
        players[player_] = own(decided_end_);
        players[player_ ^ 1U] = decided_end_ < other_end_ ? others(decided_end_) : guessed_[decided_end_ % kRemembered];
        decided(decided_end_, two_players(players));
    }
    run_one(true);
}

bool Rollback::agrees(const Check& other) const {
    return other.period == 0U || std::none_of(checks_.begin(), checks_.end(), [&](const Check& own) { return own.period == other.period && own.sum != other.sum; });
}

}  // namespace mslug2::runtime
