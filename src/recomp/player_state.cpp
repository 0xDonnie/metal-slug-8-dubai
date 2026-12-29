#include "mslug2/recomp/diagnostics.h"
#include "rom_words.h"
#include "mslug2/recomp/stage_data.h"
#include "mslug2/recomp/motion.h"
#include <memory>
#include <new>
#include <algorithm>
#include <bit>

namespace mslug2::recomp {
using detail::arithmetic_shift;
using detail::be16;
using detail::be32;

std::uint32_t player_jump_vertical_tick(std::uint32_t field_34) noexcept {
    return field_34 + arithmetic_shift(0xffea0000U - field_34, 5);
}

PlayerJumpSetup make_player_jump_setup() noexcept {
    return {0x000a9000U, 0x00093feaU};
}

std::uint32_t player_jump_horizontal_tick(std::uint32_t field_30, std::uint32_t input) noexcept {
    std::uint32_t target = 0;
    unsigned shift = 5;
    if (input & 4U) { target = 0xfffc0000U; shift = 2; }
    if (input & 8U) { target = 0x00040000U; shift = 2; }
    return field_30 + arithmetic_shift(target - field_30, shift);
}

std::uint8_t player_jump_phase_flag(std::uint32_t field_34) noexcept {
    const auto high = field_34 >> 16;
    return static_cast<std::uint8_t>(high < 0x8000U || high == 0xffffU ? 0xff : 0);
}

std::uint32_t player_jump_collision_field(std::uint32_t saved, std::uint32_t after_collision,
                                           std::uint8_t flags_14) noexcept {
    if (saved & 0x80000000U) return after_collision;
    return (flags_14 & 2U) ? 0U : saved;
}

PlayerJumpMotion begin_player_jump_motion(std::uint32_t field_30, std::uint32_t field_34, std::uint32_t input) noexcept {
    return {player_jump_horizontal_tick(field_30, input), player_jump_vertical_tick(field_34)};
}

PlayerJumpMotionEnd finish_player_jump_motion(std::uint32_t eased_field_34, std::uint32_t after_collision,
                                               std::uint8_t flags_14) noexcept {
    const auto value = player_jump_collision_field(eased_field_34, after_collision, flags_14);
    return {value, player_jump_phase_flag(value)};
}
std::optional<PlayerPoseRecord> read_player_pose_record(
    std::span<const std::uint8_t> p2, std::size_t offset) noexcept {
    if (offset > p2.size() || p2.size() - offset < 18) return std::nullopt;
    if (be16(p2, offset) != 0x0440 || be16(p2, offset + 2) != 0 ||
        be16(p2, offset + 8) != 0x0440 || be16(p2, offset + 10) != 0) return std::nullopt;
    const auto legs = be32(p2, offset + 4);
    const auto torso = be32(p2, offset + 12);
    if (legs < 0x100000 || legs >= 0x19D0DE || torso < 0x100000 || torso >= 0x19D0DE)
        return std::nullopt;
    return PlayerPoseRecord{legs - 0x100000, torso - 0x100000, be16(p2, offset + 16)};
}

void initialize_player_animation(PlayerAnimationTrack& track, std::uint32_t script_address,
                                 std::uint16_t speed) noexcept {
    track = {script_address, 0, speed, 0, 0};
}

PlayerMovementSetup make_player_movement_setup() noexcept {
    return {0x0280, 0x003F, 0x01};
}

PlayerMovementTick tick_player_movement(PlayerMovementTick state) noexcept {
    if (state.field_84 != 0xFF) ++state.field_84;
    state.field_7e = static_cast<std::uint16_t>((state.field_7e >> 1) | (state.field_7e & 0x8000));
    return state;
}

PlayerInputResult filter_player_input(PlayerInputFilter input) noexcept {
    std::uint16_t mask = 0xFFFF;
    if (input.slot_0 >= 2) mask &= 0xFFBF;
    if ((input.slot_6 & 0x80) == 0 && (input.flags_98 & 1) == 0 && input.slot_4 <= input.slot_2)
        mask &= 0xFFEF;
    const std::uint32_t filtered = input.raw_input & ((static_cast<std::uint32_t>(mask) << 16) | mask);
    const std::uint32_t swapped = (filtered << 16) | (filtered >> 16);
    auto flags14 = static_cast<std::uint8_t>(input.flags_14 & 0xCF);
    if (swapped & 1) flags14 |= 0x20;
    if (swapped & 2) flags14 |= 0x10;
    auto flags98 = static_cast<std::uint8_t>(input.flags_98 & 0xF7);
    const auto direction_bit = (input.orientation & 1) ? 8U : 4U;
    if (swapped & direction_bit) flags98 |= 8;
    const auto low = static_cast<std::uint8_t>(swapped) & input.gate_9a;
    return {(swapped & 0xFFFFFF00U) | low, flags14, flags98,
            static_cast<std::uint8_t>(input.latched_99 | low)};
}

std::uint32_t player_running_velocity(std::uint8_t character_state, std::uint8_t flags) noexcept {
    const std::uint32_t magnitude = character_state == 2 ? 0x00020000U : 0x00030000U;
    return (flags & 1) ? 0U - magnitude : magnitude;
}

std::uint32_t player_jump_landing_transition(std::uint32_t current_handler,
                                             std::uint8_t flags_13) noexcept {
    return (flags_13 & 0x40U) != 0U ? kPlayerJumpLandingHandler : current_handler;
}

std::optional<PlayerRunningBranchResult> dispatch_player_running_branch(
    PlayerRunningBranchInput state) noexcept {
    if (state.input.orientation != state.flags_13) return std::nullopt;
    const auto ticked = tick_player_movement(state.movement);
    if ((state.flags_13 & 0x40U) == 0U) {
        return PlayerRunningBranchResult{
            ticked, state.flags_13, state.input.flags_14, state.input.flags_98,
            state.input.latched_99, std::nullopt, kPlayerRunningFallHandler, std::nullopt};
    }

    auto filtered = filter_player_input(state.input);
    auto flags_13 = state.flags_13;
    if ((filtered.flags_98 & 0x08U) != 0U) {
        if (state.field_96 != 2U) {
            return PlayerRunningBranchResult{
                ticked, flags_13, filtered.flags_14, filtered.flags_98,
                filtered.latched_99, filtered.value, kPlayerRunningTurnHandler, std::nullopt};
        }
        flags_13 ^= 0x01U;
    }

    if ((filtered.value & 0x0CU) == 0U) {
        const auto target = (ticked.field_7e != 0U) ? kPlayerRunningStopDecelHandler
                                                  : kPlayerRunningStopIdleHandler;
        return PlayerRunningBranchResult{
            ticked, flags_13, filtered.flags_14, filtered.flags_98,
            filtered.latched_99, filtered.value, target, std::nullopt};
    }
    if ((filtered.value & 0x20U) != 0U) {
        return PlayerRunningBranchResult{
            ticked, flags_13, filtered.flags_14, filtered.flags_98,
            filtered.latched_99, filtered.value, kPlayerRunningJumpEntryHandler, std::nullopt};
    }
    if ((filtered.value & 0x02U) != 0U) {
        return PlayerRunningBranchResult{
            ticked, flags_13, filtered.flags_14, filtered.flags_98,
            filtered.latched_99, filtered.value, kPlayerRunningCrouchHandler, std::nullopt};
    }
    if (state.field_9b != 0U && (filtered.flags_98 & 0x01U) != 0U) {
        auto second_input = state.input;
        second_input.orientation = flags_13;
        second_input.flags_14 = filtered.flags_14;
        second_input.flags_98 = filtered.flags_98;
        second_input.latched_99 = filtered.latched_99;
        filtered = filter_player_input(second_input);
        if ((filtered.value & 0x10U) != 0U) {
            return PlayerRunningBranchResult{
                ticked, flags_13, filtered.flags_14, filtered.flags_98,
                filtered.latched_99, filtered.value, kPlayerRunningSpecialHandler, std::nullopt};
        }
    }

    const auto vel = player_running_velocity(state.character_state, flags_13);
    return PlayerRunningBranchResult{
        ticked, flags_13, filtered.flags_14, filtered.flags_98,
        filtered.latched_99, filtered.value, kPlayerRunningContinueAddress, vel};
}

std::uint32_t clamp_player_collision_delta(std::uint32_t delta) noexcept {
    if (delta < 0x80000000U) return delta > 0x00FFFFFFU ? 0x00FFFFFFU : delta;
    return delta < 0xFF000000U ? 0xFF000000U : delta;
}

PlayerSecondaryPositions offset_player_secondary(PlayerSecondaryPositions positions,
    std::uint16_t x_offset, std::uint16_t y_offset, std::uint8_t flags) noexcept {
    if (flags & 1) x_offset = static_cast<std::uint16_t>(0U - x_offset);
    if (flags & 2) y_offset = static_cast<std::uint16_t>(0U - y_offset);
    positions.field_3c = static_cast<std::uint16_t>(positions.field_3c + x_offset);
    positions.field_40 = static_cast<std::uint16_t>(positions.field_40 + y_offset);
    positions.field_44 = static_cast<std::uint16_t>(positions.field_44 + x_offset);
    positions.field_48 = static_cast<std::uint16_t>(positions.field_48 + y_offset);
    return positions;
}

PlayerSecondaryPositions restore_player_secondary(PlayerSecondaryPositions positions,
    std::uint16_t x_offset, std::uint16_t y_offset, std::uint8_t flags) noexcept {
    if (flags & 1U) x_offset = static_cast<std::uint16_t>(0U - x_offset);
    if (flags & 2U) y_offset = static_cast<std::uint16_t>(0U - y_offset);
    positions.field_3c = static_cast<std::uint16_t>(positions.field_3c - x_offset);
    positions.field_40 = static_cast<std::uint16_t>(positions.field_40 - y_offset);
    positions.field_44 = static_cast<std::uint16_t>(positions.field_44 - x_offset);
    positions.field_48 = static_cast<std::uint16_t>(positions.field_48 - y_offset);
    return positions;
}

PlayerFramePosition player_frame_position(std::uint16_t x, std::uint16_t y,
    std::uint8_t attributes, std::int8_t x_offset, std::int8_t y_offset,
    std::uint8_t flags, std::uint8_t carry) noexcept {
    int dx = static_cast<int>(x_offset) * 2 + ((attributes >> 1) & 1);
    int dy = static_cast<int>(y_offset) * 2 + (attributes & 1);
    if (flags & 1) dx = -dx;
    if (flags & 2) dy = -dy;
    return {static_cast<std::uint16_t>(static_cast<int>(x) + dx - (carry & 1)),
            static_cast<std::uint16_t>(static_cast<int>(y) + dy - ((carry >> 1) & 1))};
}

std::optional<PlayerMovementRecord> read_player_movement_record(
    std::span<const std::uint8_t> p2, std::size_t offset) noexcept {
    if (offset > p2.size() || p2.size() - offset < 18) return std::nullopt;
    if (be16(p2, offset) != 0x3872 || be16(p2, offset + 4) != 0x3475 ||
        p2[offset + 8] != 0x04 || (p2[offset + 9] & 0xFE) != 0x40)
        return std::nullopt;
    const auto sprite = be32(p2, offset + 12);
    if (sprite < 0x100000 || sprite >= 0x19D0DE) return std::nullopt;
    const auto signed_byte = [](std::uint8_t value) {
        return static_cast<std::int8_t>(value < 0x80 ? value : static_cast<int>(value) - 0x100);
    };
    return PlayerMovementRecord{be16(p2, offset + 2), p2[offset + 6], p2[offset + 9],
        signed_byte(p2[offset + 10]), signed_byte(p2[offset + 11]), sprite - 0x100000, be16(p2, offset + 16)};
}

std::optional<PlayerMovementUpdate> advance_player_movement(
    std::span<const std::uint8_t> p2, PlayerMovementCursor& cursor, std::uint16_t speed) noexcept {
    auto resolve = [&](std::size_t offset) -> std::optional<std::size_t> {
        if (offset > p2.size() || p2.size() - offset < 2) return std::nullopt;
        if (be16(p2, offset) != 0x0800) return offset;
        if (p2.size() - offset < 6) return std::nullopt;
        const auto address = be32(p2, offset + 2);
        if (address < 0x200000 || address >= 0x300000) return std::nullopt;
        const auto target = static_cast<std::size_t>(address - 0x100000);
        if (target >= p2.size()) return std::nullopt;
        return target;
    };
    auto offset = resolve(cursor.record_offset);
    if (!offset) return std::nullopt;
    const auto first = read_player_movement_record(p2, *offset);
    if (!first) return std::nullopt;
    const PlayerMovementUpdate result{*offset, *first};
    auto time = add_player_animation_time(cursor.accumulator, speed);
    for (unsigned steps = 0; steps < 32; ++steps) {
        const auto record = read_player_movement_record(p2, *offset);
        if (!record || record->timing_word == 0 || record->timing_word > 0xFF) return std::nullopt;
        const auto consumed = consume_player_animation_delay(time, static_cast<std::uint8_t>(record->timing_word));
        if (!consumed) { cursor = {*offset, time}; return result; }
        if (*offset > p2.size() || p2.size() - *offset < 20 || p2[*offset + 18] == 0x28) return std::nullopt;
        time = *consumed;
        *offset += 18;
        if ((time >> 8) == 0) { cursor = {*offset, time}; return result; }
        offset = resolve(*offset);
        if (!offset) return std::nullopt;
    }
    return std::nullopt;
}

std::optional<PlayerIndexedFrame> select_player_secondary_frame(
    std::span<const std::uint8_t> p2, std::size_t command_offset, std::uint8_t index) noexcept {
    if (command_offset > p2.size() || p2.size() - command_offset < 4 ||
        be16(p2, command_offset) != 0x1075) return std::nullopt;
    const auto length = be16(p2, command_offset + 2);
    if (length == 0 || length > 0x7FFF || length % 8 != 0 ||
        length > p2.size() - command_offset - 4) return std::nullopt;
    const auto entries = static_cast<std::size_t>(length / 8);
    const auto selected = static_cast<std::size_t>(index) < entries ? static_cast<std::size_t>(index) : entries - 1;
    const auto at = command_offset + 4 + selected * 8;
    if (p2[at] != 0x04) return std::nullopt;
    const auto sprite = be32(p2, at + 4);
    if (sprite < 0x100000 || sprite >= 0x19D0DE) return std::nullopt;
    const auto signed_byte = [](std::uint8_t value) {
        return static_cast<std::int8_t>(value < 0x80 ? value : static_cast<int>(value) - 0x100);
    };
    return PlayerIndexedFrame{at, command_offset + 4 + length, sprite - 0x100000, p2[at + 1],
                              signed_byte(p2[at + 2]), signed_byte(p2[at + 3])};
}

std::optional<std::uint32_t> select_player_animation(std::span<const std::uint8_t> p1,
    std::size_t table_offset, std::uint8_t group, std::uint16_t character) noexcept {
    if (character > 3) return std::nullopt;
    const std::size_t index = (static_cast<std::size_t>(group) * 4 + character) * 4;
    if (table_offset > p1.size() || index > p1.size() - table_offset || p1.size() - table_offset - index < 4)
        return std::nullopt;
    const auto selected = be32(p1, table_offset + index);
    if (selected != 0) return selected;
    const auto fallback = static_cast<std::size_t>(character) * 4;
    if (fallback > p1.size() - table_offset || p1.size() - table_offset - fallback < 4) return std::nullopt;
    return be32(p1, table_offset + fallback);
}

PlayerUpperStateReset reset_player_upper_state() noexcept {
    return {0x00U, 0xFFU, 0xFFU, kPlayerUpperResetHandler};
}

std::optional<PlayerAnimationTrack> select_and_init_player_animation(
    std::span<const std::uint8_t> p1, std::size_t table_offset,
    std::uint8_t group, std::uint16_t character) noexcept {
    const auto script = select_player_animation(p1, table_offset, group, character);
    if (!script) return std::nullopt;
    PlayerAnimationTrack track{};
    initialize_player_animation(track, *script, 0x0100U);
    return track;
}

std::optional<PlayerAnimationTrack> select_and_init_player_secondary_animation(
    std::span<const std::uint8_t> p1, std::size_t table_offset,
    std::uint8_t group, std::uint16_t character) noexcept {
    return select_and_init_player_animation(p1, table_offset, group, character);
}

std::optional<bool> player_animation_table_has_entry(
    std::span<const std::uint8_t> p1, std::size_t table_offset,
    std::uint8_t group, std::uint16_t character) noexcept {
    if (character > 3U) return std::nullopt;
    const std::size_t index = (static_cast<std::size_t>(group) * 4U + character) * 4U;
    if (table_offset > p1.size() || index > p1.size() - table_offset ||
        p1.size() - table_offset - index < 4U) {
        return std::nullopt;
    }
    return be32(p1, table_offset + index) != 0U;
}

std::optional<PlayerAnimationTrack> select_and_init_player_direct_animation(
    std::span<const std::uint8_t> p1, std::size_t table_offset,
    std::uint16_t character) noexcept {
    if (character > 3U) return std::nullopt;
    const std::size_t index = static_cast<std::size_t>(character) * 4U;
    if (table_offset > p1.size() || index > p1.size() - table_offset ||
        p1.size() - table_offset - index < 4U) {
        return std::nullopt;
    }
    PlayerAnimationTrack track{};
    initialize_player_animation(track, be32(p1, table_offset + index), 0x0100U);
    return track;
}

std::optional<PlayerAnimationTrack> select_and_init_player_direct_secondary_animation(
    std::span<const std::uint8_t> p1, std::size_t table_offset,
    std::uint16_t character) noexcept {
    return select_and_init_player_direct_animation(p1, table_offset, character);
}

std::optional<PlayerRunningJumpEntry> enter_player_running_jump(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_animation(p1, kPlayerRunningJumpAnimTable, group, character);
    if (!track) return std::nullopt;
    return PlayerRunningJumpEntry{*track, 0x03U, make_player_jump_setup()};
}

std::optional<PlayerRunningEntry> enter_player_running(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    auto track = select_and_init_player_animation(p1, kPlayerRunningAnimTable, group, character);
    if (!track) return std::nullopt;
    const auto movement = make_player_movement_setup();
    track->speed = movement.animation_speed;
    return PlayerRunningEntry{kPlayerDefaultField50, 0x00U, *track, movement, kPlayerRunningTickHandler};
}

std::optional<PlayerRunningTurnEntry> enter_player_running_turn(
    std::span<const std::uint8_t> p1, std::uint8_t flags_13, std::uint8_t field_96,
    std::uint8_t field_90, std::uint8_t group, std::uint16_t character) noexcept {
    if (field_96 == 1U) {
        return PlayerRunningTurnEntry{
            kPlayerDefaultField50, flags_13, kPlayerTurnField96Eq1Handler,
            std::nullopt, std::nullopt, std::nullopt};
    }
    flags_13 ^= 0x01U;
    if (field_96 == 2U) {
        return PlayerRunningTurnEntry{
            kPlayerDefaultField50, flags_13, kPlayerRunningEntryHandler,
            std::nullopt, std::nullopt, std::nullopt};
    }
    const auto table = (static_cast<std::int8_t>(field_90) > 0)
        ? kPlayerTurnAnimTablePositive
        : kPlayerTurnAnimTableDefault;
    const auto track = select_and_init_player_animation(p1, table, group, character);
    if (!track) return std::nullopt;
    const auto upper = reset_player_upper_state();
    const auto field_60 = ((flags_13 & 0x01U) != 0U) ? 0xFFFD0000U : 0x00030000U;
    return PlayerRunningTurnEntry{
        kPlayerDefaultField50, flags_13, kPlayerTurnTickHandler, *track, upper, field_60};
}

std::optional<PlayerTurnBranchResult> dispatch_player_turn_branch(
    std::uint8_t flags_13, std::uint8_t field_96, PlayerInputFilter input) noexcept {
    if (input.orientation != flags_13) return std::nullopt;
    if ((flags_13 & 0x40U) == 0U) {
        return PlayerTurnBranchResult{
            input.flags_14, input.flags_98, input.latched_99,
            std::nullopt, kPlayerRunningFallHandler};
    }
    if (field_96 != 0U) {
        return PlayerTurnBranchResult{
            input.flags_14, input.flags_98, input.latched_99,
            std::nullopt, kPlayerRunningEntryHandler};
    }
    const auto filtered = filter_player_input(input);
    std::uint32_t target = kPlayerTurnContinueAddress;
    if ((filtered.value & 0x20U) != 0U) {
        target = kPlayerRunningJumpEntryHandler;
    } else if ((filtered.value & 0x02U) != 0U) {
        target = kPlayerRunningCrouchHandler;
    }
    return PlayerTurnBranchResult{
        filtered.flags_14, filtered.flags_98, filtered.latched_99,
        filtered.value, target};
}

PlayerLandingHandoffResult dispatch_player_landing_idle_handoff(PlayerInputFilter input) noexcept {
    const auto filtered = filter_player_input(input);
    const auto target = ((filtered.value & 0x51U) != 0U)
        ? kPlayerIdleSetupHandler
        : kPlayerIdleTickHandler;
    return PlayerLandingHandoffResult{filtered, target};
}

std::optional<PlayerIdleBranchResult> dispatch_player_idle_branch(
    std::uint8_t flags_13, std::uint8_t field_9b, PlayerInputFilter input) noexcept {
    if (input.orientation != flags_13) return std::nullopt;
    if ((flags_13 & 0x40U) == 0U) {
        return PlayerIdleBranchResult{
            input.flags_14, input.flags_98, input.latched_99,
            std::nullopt, kPlayerRunningFallHandler};
    }
    auto filtered = filter_player_input(input);
    if ((filtered.value & 0x04U) != 0U || (filtered.value & 0x08U) != 0U) {
        return PlayerIdleBranchResult{
            filtered.flags_14, filtered.flags_98, filtered.latched_99,
            filtered.value, kPlayerRunningEntryHandler};
    }
    if ((filtered.value & 0x20U) != 0U) {
        return PlayerIdleBranchResult{
            filtered.flags_14, filtered.flags_98, filtered.latched_99,
            filtered.value, kPlayerStandingJumpEntryHandler};
    }
    if ((filtered.value & 0x02U) != 0U) {
        return PlayerIdleBranchResult{
            filtered.flags_14, filtered.flags_98, filtered.latched_99,
            filtered.value, kPlayerRunningCrouchHandler};
    }
    if (field_9b != 0U && (filtered.flags_98 & 0x01U) != 0U) {
        auto second_input = input;
        second_input.flags_14 = filtered.flags_14;
        second_input.flags_98 = filtered.flags_98;
        second_input.latched_99 = filtered.latched_99;
        filtered = filter_player_input(second_input);
        if ((filtered.value & 0x10U) != 0U) {
            return PlayerIdleBranchResult{
                filtered.flags_14, filtered.flags_98, filtered.latched_99,
                filtered.value, kPlayerRunningSpecialHandler};
        }
    }
    return PlayerIdleBranchResult{
        filtered.flags_14, filtered.flags_98, filtered.latched_99,
        filtered.value, kPlayerIdleContinueAddress};
}

std::optional<PlayerLandingRecoveryEntry> enter_player_landing_recovery(
    std::span<const std::uint8_t> p1, std::uint8_t field_90, std::uint8_t field_96,
    std::uint8_t flags_98, std::uint8_t group, std::uint16_t character) noexcept {
    if (static_cast<std::int8_t>(field_90) > 0) {
        return PlayerLandingRecoveryEntry{
            0xFFU, kPlayerDefaultField50, field_90, flags_98,
            std::nullopt, std::nullopt, std::nullopt, kPlayerRunningStopDecelHandler};
    }
    if (field_96 != 0U) {
        return PlayerLandingRecoveryEntry{
            0xFFU, kPlayerDefaultField50, field_90, flags_98,
            0U, std::nullopt, std::nullopt, kPlayerRunningStopDecelHandler};
    }
    const auto track = select_and_init_player_animation(
        p1, kPlayerLandingRecoveryAnimTable, group, character);
    if (!track) return std::nullopt;
    const auto upper = reset_player_upper_state();
    return PlayerLandingRecoveryEntry{
        0xFFU, kPlayerDefaultField50, 0U, static_cast<std::uint8_t>(flags_98 & ~0x20U),
        0U, *track, upper, kPlayerLandingRecoveryHandler};
}

std::uint32_t player_turn_completion_transition(std::uint32_t current_handler,
                                                bool animation_finished) noexcept {
    return animation_finished ? kPlayerRunningEntryHandler : current_handler;
}

std::optional<PlayerStandingJumpEntry> enter_player_standing_jump(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_animation(
        p1, kPlayerStandingJumpAnimTable, group, character);
    if (!track) return std::nullopt;
    return PlayerStandingJumpEntry{
        0U, *track, kPlayerStandingJumpField50, 0x02U, make_player_jump_setup()};
}

std::optional<PlayerFallEntry> enter_player_fall(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_animation(
        p1, kPlayerStandingJumpAnimTable, group, character);
    if (!track) return std::nullopt;
    return PlayerFallEntry{
        kPlayerDefaultField50, 0xFFU, *track, 0x02U, 0x00U, kPlayerJumpTickHandler};
}

std::optional<PlayerLedgeFallPreEntry> enter_player_ledge_fall(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    const auto fall = enter_player_fall(p1, group, character);
    if (!fall) return std::nullopt;
    return PlayerLedgeFallPreEntry{0xFFF00000U, 0x00000000U, *fall};
}

std::optional<PlayerSpecialWalkEntry> enter_player_special_walk(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_animation(
        p1, kPlayerSpecialWalkAnimTable, group, character);
    if (!track) return std::nullopt;
    return PlayerSpecialWalkEntry{0U, *track, kPlayerSpecialWalkTickHandler};
}

std::optional<PlayerSpecialWalkFrameResult> step_player_special_walk_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13, std::uint8_t field_96,
    std::uint8_t flags_98, PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if (input.orientation != flags_13) return std::nullopt;
    if ((flags_13 & 0x40U) == 0U) {
        return PlayerSpecialWalkFrameResult{
            std::nullopt, kPlayerRunningFallHandler, std::nullopt, false, std::nullopt, 0U};
    }
    if (field_96 != 1U) {
        return PlayerSpecialWalkFrameResult{
            std::nullopt, kPlayerRunningEntryHandler, std::nullopt, false, std::nullopt, 0U};
    }
    const auto filtered = filter_player_input(input);
    if ((filtered.value & 0x0CU) == 0U) {
        return PlayerSpecialWalkFrameResult{
            filtered.value, kPlayerRunningStopDecelHandler, std::nullopt, false, std::nullopt, 0U};
    }
    if ((flags_98 & 0x08U) == 0U) {
        return PlayerSpecialWalkFrameResult{
            filtered.value, kPlayerRunningEntryHandler, std::nullopt, false, std::nullopt, 0U};
    }
    if ((filtered.value & 0x20U) != 0U) {
        return PlayerSpecialWalkFrameResult{
            filtered.value, kPlayerStandingJumpEntryHandler, std::nullopt, false, std::nullopt, 0U};
    }
    if ((filtered.value & 0x02U) != 0U) {
        return PlayerSpecialWalkFrameResult{
            filtered.value, kPlayerRunningCrouchHandler, std::nullopt, false, std::nullopt, 0U};
    }
    const auto field_60 = ((flags_13 & 0x01U) != 0U) ? 0x00030000U : 0xFFFD0000U;
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    return PlayerSpecialWalkFrameResult{
        filtered.value, kPlayerSpecialWalkContinueAddress, field_60, true,
        std::move(*vm), kPlayerOuterPostFrameHandler};
}

std::optional<PlayerLandingEntry> enter_player_landing(
    std::span<const std::uint8_t> p1, std::uint8_t character_state,
    std::uint8_t field_90, std::uint8_t field_96, std::uint8_t flags_98,
    std::uint8_t group, std::uint16_t character) noexcept {
    const auto recovery = enter_player_landing_recovery(
        p1, field_90, field_96, flags_98, group, character);
    if (!recovery) return std::nullopt;
    return PlayerLandingEntry{0xFFU, character_state == 0x02U, *recovery};
}

std::optional<PlayerIdleEntry> enter_player_idle(
    std::span<const std::uint8_t> p1, std::uint8_t character_state,
    std::uint8_t field_84, std::uint8_t flags_98, std::uint8_t group,
    std::uint16_t character, bool skip_prelude) noexcept {
    PlayerIdleEntry entry{};
    entry.flags_98 = flags_98;
    if (!skip_prelude) {
        if (character_state == 0x02U && field_84 >= 0x20U) {
            entry.target_address = kPlayerHeavyIdleSpecialHandler;
            return entry;
        }
        entry.flags_98 = static_cast<std::uint8_t>(flags_98 | 0x20U);
        entry.field_78 = 0xFFU;
        entry.field_79 = 0xFFU;
        entry.field_64 = 0x8834U;
        entry.field_1e = 0x8834U;
    }
    const auto track = select_and_init_player_animation(
        p1, kPlayerIdleAnimTable, group, character);
    if (!track) return std::nullopt;
    entry.field_50 = kPlayerDefaultField50;
    entry.field_8e = 0x00U;
    entry.track = *track;
    entry.field_60 = 0U;
    entry.field_94 = 0x00U;
    entry.target_address = kPlayerIdleTickHandler;
    return entry;
}

std::uint16_t read_stage_idle_mask(std::uint8_t byte_10c323, std::uint8_t d0_high_byte) noexcept {
    return static_cast<std::uint16_t>(
        ((static_cast<std::uint16_t>(d0_high_byte) << 8U) | byte_10c323) >> 2U);
}

std::uint16_t classify_stage_idle_mode(std::uint16_t word_10c31e, std::uint16_t word_10c320) noexcept {
    if (word_10c31e == 0U) return 1U;
    if (word_10c31e == 1U && word_10c320 == 0U) return 1U;
    if (word_10c31e == 5U) return 2U;
    return 0U;
}

std::optional<PlayerIdleContinuationResult> step_player_idle_continuation(
    std::span<const std::uint8_t> p1, std::span<const std::uint8_t> p2,
    PlayerIdleContinuationInput state, PlayerAnimationVmState vm_state) {
    std::uint32_t next_handler = state.current_handler;
    std::uint8_t f94 = state.field_94;
    P2RngState rng = state.rng;
    std::uint8_t rng_calls = 0U;
    bool ledge_called = false;
    std::int32_t ledge_offset = 0;

    if ((state.flags_98 & 0x20U) != 0U) {
        if (check_player_scroll_lock(state.byte_10c31c) &&
            state.character_state != 2U && state.character_state != 3U &&
            (static_cast<std::uint8_t>(read_stage_idle_mask(state.byte_10c323)) & state.field_5b) != 0U) {
            next_handler = kPlayerIdleSpecialEHandler;
        }
        if (state.surface_6a == 2U) {
            const auto has_f = player_animation_table_has_entry(
                p1, 0x091654U, state.group, state.character);
            if (!has_f) return std::nullopt;
            if (*has_f) {
                ledge_called = true;
                ledge_offset = ((state.flags_13 & 0x01U) != 0U) ? -16 : 16;
                if (!state.ledge_probe_carry) {
                    next_handler = kPlayerIdleSpecialFHandler;
                }
            }
        }
        if (state.field_90 == 0U) {
            f94 = (f94 == 0xFFU) ? 0xFFU : static_cast<std::uint8_t>(f94 + 1U);
            if (f94 >= 0x10U) {
                const auto w1 = next_p2_rng_word(rng);
                if (!w1) return std::nullopt;
                ++rng_calls;
                if (*w1 < static_cast<std::uint16_t>(f94)) {
                    f94 = 0x00U;
                    const auto has_b = player_animation_table_has_entry(
                        p1, 0x091594U, state.group, state.character);
                    if (!has_b) return std::nullopt;
                    if (*has_b) {
                        const auto w2 = next_p2_rng_word(rng);
                        if (!w2) return std::nullopt;
                        ++rng_calls;
                        if (*w2 < 0x4000U) {
                            next_handler = kPlayerIdleSpecialBHandler;
                        }
                    } else {
                        const auto has_a = player_animation_table_has_entry(
                            p1, 0x091554U, state.group, state.character);
                        if (!has_a) return std::nullopt;
                        if (*has_a) {
                            next_handler = kPlayerIdleSpecialAHandler;
                        }
                    }
                }
            }
            const auto mode = classify_stage_idle_mode(state.word_10c31e, state.word_10c320);
            if (mode == 1U) {
                const auto has_c = player_animation_table_has_entry(
                    p1, 0x0915D4U, state.group, state.character);
                if (!has_c) return std::nullopt;
                if (*has_c) {
                    const auto w = next_p2_rng_word(rng);
                    if (!w) return std::nullopt;
                    ++rng_calls;
                    if (*w < 0x0100U) next_handler = kPlayerIdleSpecialCHandler;
                }
            } else if (mode != 0U) {
                const auto has_d = player_animation_table_has_entry(
                    p1, 0x091614U, state.group, state.character);
                if (!has_d) return std::nullopt;
                if (*has_d) {
                    const auto w = next_p2_rng_word(rng);
                    if (!w) return std::nullopt;
                    ++rng_calls;
                    if (*w < 0x0100U) next_handler = kPlayerIdleSpecialDHandler;
                }
            }
        }
    }

    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    if (vm->carry) {
        next_handler = kPlayerIdleEntryHandler;
    }
    return PlayerIdleContinuationResult{
        true, ledge_called, ledge_offset, f94, rng_calls, rng,
        std::move(*vm), next_handler, kPlayerOuterPostFrameHandler};
}

std::optional<PlayerStandupOrIdleSpecialEntry> enter_player_standup_or_idle_special(
    std::span<const std::uint8_t> p1, std::uint32_t entry_address,
    std::uint8_t flags_98, std::uint8_t group, std::uint16_t character) noexcept {
    std::optional<std::uint32_t> field_50;
    std::optional<std::uint8_t> field_84;
    std::size_t table = 0U;
    switch (entry_address) {
    case kPlayerCrouchStandupHandler: table = 0x0912D4U; break;
    case kPlayerIdleSpecialAHandler: field_50 = kPlayerDefaultField50; table = 0x091554U; break;
    case kPlayerIdleSpecialBHandler: field_50 = kPlayerDefaultField50; table = 0x091594U; break;
    case kPlayerIdleSpecialCHandler: field_50 = kPlayerDefaultField50; table = 0x0915D4U; break;
    case kPlayerIdleSpecialDHandler: field_50 = kPlayerDefaultField50; table = 0x091614U; break;
    case kPlayerIdleSpecialEHandler: field_50 = kPlayerDefaultField50; table = 0x0916D4U; break;
    case kPlayerHeavyIdleSpecialHandler: field_84 = 0x00U; field_50 = kPlayerDefaultField50; table = 0x091714U; break;
    case kPlayerIdleSpecialFHandler: field_50 = kPlayerDefaultField50; table = 0x091654U; break;
    default: return std::nullopt;
    }
    const auto track = select_and_init_player_animation(p1, table, group, character);
    if (!track) return std::nullopt;
    return PlayerStandupOrIdleSpecialEntry{
        field_50, field_84, table, 0x00U, static_cast<std::uint8_t>(flags_98 & ~0x20U),
        0U, *track, reset_player_upper_state(), kPlayerLandingRecoveryHandler};
}

std::optional<PlayerTransformEntry> enter_player_transform(
    std::span<const std::uint8_t> p1, std::uint32_t entry_address,
    std::uint8_t flags_98, std::uint16_t character) noexcept {
    std::size_t table = 0U;
    if (entry_address == kPlayerTransformEnterHandler) {
        table = 0x0920F4U;
    } else if (entry_address == kPlayerTransformExitHandler) {
        table = 0x092104U;
    } else {
        return std::nullopt;
    }
    const auto track = select_and_init_player_direct_animation(p1, table, character);
    if (!track) return std::nullopt;
    return PlayerTransformEntry{
        table, *track, reset_player_upper_state(), 0x005AU,
        static_cast<std::uint8_t>(flags_98 | 0x04U), 0U, kPlayerTransformTickHandler};
}

std::optional<PlayerTransformFrameResult> step_player_transform_frame(
    std::span<const std::uint8_t> p2, PlayerTransformFrameInput state,
    PlayerAnimationVmState vm_state) {
    const bool grounded = (state.flags_13 & 0x40U) != 0U;
    std::uint32_t f30 = state.field_30;
    std::uint32_t f34 = state.field_34;
    std::uint32_t f60 = state.field_60;
    if (grounded) {
        f60 = static_cast<std::uint32_t>(
            f60 - static_cast<std::uint32_t>(static_cast<std::int32_t>(f60) >> 3));
    } else {
        const auto diff34 = static_cast<std::uint32_t>(0xFFEA0000U - f34);
        f34 = static_cast<std::uint32_t>(
            f34 + static_cast<std::uint32_t>(static_cast<std::int32_t>(diff34) >> 5));
        f30 = static_cast<std::uint32_t>(
            f30 - static_cast<std::uint32_t>(static_cast<std::int32_t>(f30) >> 5));
        if ((state.post_collision_flags_13 & 0x40U) != 0U) {
            f60 = state.post_collision_field_30.value_or(f30);
        }
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    std::uint8_t f92 = state.field_92;
    bool f92_written = false;
    std::uint32_t next_handler = kPlayerTransformTickHandler;
    if (vm->carry) {
        if (static_cast<std::int8_t>(state.weapon_id) >= 0) {
            f92 = 0x01U;
            f92_written = true;
        }
        next_handler = kPlayerIdleEntryHandler;
    }
    return PlayerTransformFrameResult{
        grounded, f30, f34, f60, f92, f92_written, std::move(*vm),
        next_handler, kPlayerOuterPostFrameHandler};
}

namespace {
std::uint32_t asr_u32(std::uint32_t v, unsigned shift) noexcept {
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(v) >> shift);
}

std::uint8_t set_facing_from_knockback(std::uint8_t flags_13, std::uint8_t field_59) noexcept {
    return (static_cast<std::int8_t>(field_59) >= 0)
        ? static_cast<std::uint8_t>(flags_13 | 0x01U)
        : static_cast<std::uint8_t>(flags_13 & ~0x01U);
}
} // namespace

std::optional<PlayerDeathDispatchResult> dispatch_player_death_entry(
    std::span<const std::uint8_t> p1, std::uint8_t flags_98, std::uint8_t field_17,
    std::uint16_t character, std::uint8_t character_state, std::uint8_t field_58) noexcept {
    if (character > 3U || p1.size() < 0x094298U) return std::nullopt;
    const auto sound_id = be16(p1, kPlayerDeathSoundTable + static_cast<std::size_t>(character) * 2U);
    std::uint32_t target = kPlayerGenericDeathEntryHandler;
    if (character_state == 2U) {
        target = kPlayerFatDeathEntryHandler;
    } else if (field_58 < 20U) {
        switch (field_58) {
        case 2U: target = kPlayerVaporizeDeathEntryHandler; break;
        case 7U: target = kPlayerDissolveDeathBEntryHandler; break;
        case 8U: target = kPlayerBurnDeathEntryHandler; break;
        case 16U: target = kPlayerDissolveDeathAEntryHandler; break;
        case 18U: target = kPlayerCollapseDeathEntryHandler; break;
        default: target = kPlayerGenericDeathEntryHandler; break;
        }
    }
    return PlayerDeathDispatchResult{
        static_cast<std::uint8_t>(flags_98 & ~0x80U), field_17, sound_id,
        0xE0ECU, 0xE0ECU, 0U, target};
}

std::optional<PlayerFatDeathEntry> enter_player_fat_death(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_direct_animation(p1, 0x092154U, character);
    if (!track) return std::nullopt;
    return PlayerFatDeathEntry{*track, reset_player_upper_state(), kPlayerFatDeathTickHandler};
}

std::optional<PlayerFatDeathFrameResult> step_player_fat_death_frame(
    std::span<const std::uint8_t> p2, std::uint32_t field_30, std::uint32_t field_34,
    PlayerAnimationVmState vm_state) {
    const auto f30 = static_cast<std::uint32_t>(field_30 - asr_u32(field_30, 5U));
    const auto f34 = static_cast<std::uint32_t>(field_34 - asr_u32(field_34, 5U));
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    const auto target = vm->carry ? kPlayerDeathDespawnTransitionAddress : kPlayerDeathOffscreenCheckHandler;
    return PlayerFatDeathFrameResult{f30, f34, true, std::move(*vm), target};
}

std::optional<PlayerCollapseDeathEntry> enter_player_collapse_death(
    std::span<const std::uint8_t> p1, std::uint8_t flags_13, std::uint8_t field_59,
    std::uint8_t group, std::uint16_t character) noexcept {
    if ((flags_13 & 0x40U) == 0U) {
        return PlayerCollapseDeathEntry{
            true, flags_13, kPlayerGenericDeathEntryHandler,
            std::nullopt, std::nullopt, std::nullopt};
    }
    const auto out_13 = set_facing_from_knockback(flags_13, field_59);
    const auto track = select_and_init_player_animation(p1, 0x091494U, group, character);
    if (!track) return std::nullopt;
    return PlayerCollapseDeathEntry{
        true, out_13, kPlayerCollapseDeathTickHandler,
        *track, reset_player_upper_state(), 0U};
}

std::optional<PlayerCollapseDeathFrameResult> step_player_collapse_death_frame(
    std::span<const std::uint8_t> p2, PlayerAnimationVmState vm_state) {
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    const auto next_h = vm->carry ? kPlayerDeathBlinkEntryHandler : kPlayerCollapseDeathTickHandler;
    return PlayerCollapseDeathFrameResult{
        true, std::move(*vm), next_h, kPlayerDeathOffscreenCheckHandler};
}

std::optional<PlayerBurnDeathEntry> enter_player_burn_death(
    std::span<const std::uint8_t> p1, std::uint8_t field_17, std::uint8_t flags_13,
    std::uint8_t field_59, std::uint8_t group, std::uint16_t character) noexcept {
    if (character > 3U || p1.size() < 0x090E64U) return std::nullopt;
    const auto pal0 = be16(p1, 0x090E54U + static_cast<std::size_t>(character) * 2U);
    const auto pal1 = be16(p1, 0x090E5CU + static_cast<std::size_t>(character) * 2U);
    const auto track = select_and_init_player_animation(p1, 0x091414U, group, character);
    if (!track) return std::nullopt;
    std::uint8_t out_13 = flags_13;
    std::uint32_t f30 = 0U;
    if (static_cast<std::int8_t>(field_59) >= 0) {
        out_13 = static_cast<std::uint8_t>(flags_13 | 0x01U);
        f30 = 0x00020000U;
    } else {
        out_13 = static_cast<std::uint8_t>(flags_13 & ~0x02U);
        f30 = 0xFFFE0000U;
    }
    return PlayerBurnDeathEntry{
        {pal0, pal1, 0x0051U}, field_17, out_13, 0xFFU,
        *track, reset_player_upper_state(), f30, 0x000A9000U, kPlayerBurnDeathTickHandler};
}

std::optional<PlayerBurnDeathFrameResult> step_player_burn_death_frame(
    std::span<const std::uint8_t> p2, std::uint32_t field_30, std::uint32_t field_34,
    std::uint8_t field_76, std::uint8_t post_collision_flags_13,
    PlayerAnimationVmState vm_state) {
    const auto diff34 = static_cast<std::uint32_t>(0xFFEA0000U - field_34);
    const auto f34 = static_cast<std::uint32_t>(field_34 + asr_u32(diff34, 6U));
    const auto f30 = static_cast<std::uint32_t>(field_30 - asr_u32(field_30, 6U));
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    const auto next_h = vm->carry ? kPlayerDeathBlinkEntryHandler : kPlayerBurnDeathTickHandler;
    const std::uint8_t out_76 = ((post_collision_flags_13 & 0x40U) != 0U)
        ? std::uint8_t{0x00U}
        : field_76;
    return PlayerBurnDeathFrameResult{
        f30, f34, true, std::move(*vm), out_76, next_h, kPlayerDeathOffscreenCheckHandler};
}

std::optional<PlayerVaporizeDeathEntry> enter_player_vaporize_death(
    std::span<const std::uint8_t> p1, std::uint8_t flags_13, std::uint8_t field_59,
    std::uint32_t field_30, std::uint32_t field_34,
    std::uint8_t group, std::uint16_t character) noexcept {
    const bool grounded = (flags_13 & 0x40U) != 0U;
    const auto f30 = grounded ? 0U : field_30;
    const auto f34 = grounded ? 0U : field_34;
    const std::size_t table = grounded ? 0x091454U : 0x0914D4U;
    const auto track = select_and_init_player_animation(p1, table, group, character);
    if (!track) return std::nullopt;
    return PlayerVaporizeDeathEntry{
        true, f30, f34, table, *track, reset_player_upper_state(),
        set_facing_from_knockback(flags_13, field_59), 0xFFU, 0x0100U, kPlayerGenericDeathTickHandler};
}

std::optional<PlayerDissolveDeathEntry> enter_player_dissolve_death(
    std::span<const std::uint8_t> p1, std::uint32_t entry_address,
    std::uint8_t field_17, std::uint8_t group, std::uint16_t character) noexcept {
    if (character > 3U || p1.size() < 0x090E8CU) return std::nullopt;
    std::size_t first_tbl = 0U;
    if (entry_address == kPlayerDissolveDeathAEntryHandler) {
        first_tbl = 0x090E84U;
    } else if (entry_address == kPlayerDissolveDeathBEntryHandler) {
        first_tbl = 0x090E64U;
    } else {
        return std::nullopt;
    }
    const auto pal0 = be16(p1, first_tbl + static_cast<std::size_t>(character) * 2U);
    const auto pal1 = be16(p1, 0x090E64U + static_cast<std::size_t>(character) * 2U);
    const auto track = select_and_init_player_animation(p1, 0x0913D4U, group, character);
    if (!track) return std::nullopt;
    return PlayerDissolveDeathEntry{
        {pal0, pal1}, field_17, *track, reset_player_upper_state(),
        0x0080U, kPlayerGenericDeathLaunchAddress};
}

std::optional<PlayerWaterDeathEntry> enter_player_water_death(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    if (character > 3U || p1.size() < 0x090E74U) return std::nullopt;
    const auto pal = be16(p1, 0x090E6CU + static_cast<std::size_t>(character) * 2U);
    const auto track = select_and_init_player_animation(p1, 0x091354U, group, character);
    if (!track) return std::nullopt;
    return PlayerWaterDeathEntry{
        pal, 0x001EU, *track, reset_player_upper_state(), 0U, kPlayerWaterDeathTickHandler};
}

std::optional<PlayerWaterDeathFrameResult> step_player_water_death_frame(
    std::span<const std::uint8_t> p2, std::uint32_t field_30, std::uint32_t field_34,
    std::uint32_t field_40_fixed, std::uint16_t field_7e, bool water_probe_carry,
    std::uint32_t water_surface_y_fixed, std::uint8_t post_collision_flags_13,
    PlayerAnimationVmState vm_state) {
    const auto f30 = static_cast<std::uint32_t>(field_30 - asr_u32(field_30, 4U));
    std::uint16_t out_7e = field_7e;
    bool probed = false;
    std::uint32_t f34 = field_34;
    bool floated = false;
    if (out_7e != 0U) {
        out_7e = static_cast<std::uint16_t>(out_7e - 1U);
        probed = true;
        if (water_probe_carry) {
            const auto target_y = static_cast<std::uint32_t>(water_surface_y_fixed - 0x00080000U - field_40_fixed);
            f34 = asr_u32(target_y, 3U);
            floated = true;
        }
    }
    if (!floated) {
        const auto diff34 = static_cast<std::uint32_t>(0xFFF00000U - field_34);
        f34 = static_cast<std::uint32_t>(field_34 + asr_u32(diff34, 5U));
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    const auto target = ((post_collision_flags_13 & 0x40U) != 0U)
        ? kObjectDestroyHandler
        : kPlayerDeathOffscreenCheckHandler;
    return PlayerWaterDeathFrameResult{f30, f34, out_7e, probed, std::move(*vm), true, target};
}

std::optional<PlayerPitfallOrGenericDeathEntry> enter_player_pitfall_or_generic_death(
    std::span<const std::uint8_t> p1, std::uint32_t entry_address,
    std::uint8_t flags_98, std::uint8_t field_17, std::uint8_t flags_13,
    std::uint8_t field_59, std::uint16_t actor_x, bool water_probe_carry,
    std::uint16_t word_10c31e, std::uint16_t word_10c320,
    std::uint8_t group, std::uint16_t character) noexcept {
    PlayerPitfallOrGenericDeathEntry out{};
    out.flags_98 = flags_98;
    out.field_59 = field_59;
    out.flags_13 = flags_13;
    if (entry_address == kPlayerPitfallDeathEntryHandler) {
        if (character > 3U || p1.size() < 0x094298U) return std::nullopt;
        out.is_pitfall_entry = true;
        out.field_64 = 0xE0ECU;
        out.field_1e = 0xE0ECU;
        out.flags_98 = static_cast<std::uint8_t>(flags_98 & ~0x80U);
        out.field_12 = field_17;
        out.sound_id = be16(p1, kPlayerDeathSoundTable + static_cast<std::size_t>(character) * 2U);
        out.field_59 = ((static_cast<std::uint16_t>(actor_x - 0x00A0U) & 0x8000U) == 0U) ? 0xFFU : 0x00U;
        if (water_probe_carry && classify_stage_idle_mode(word_10c31e, word_10c320) == 2U) {
            out.target_address = kPlayerWaterDeathEntryHandler;
            return out;
        }
    } else if (entry_address != kPlayerGenericDeathEntryHandler &&
               entry_address != kPlayerGenericDeathLaunchAddress) {
        return std::nullopt;
    }

    if (entry_address != kPlayerGenericDeathLaunchAddress) {
        if (character > 3U || p1.size() < 0x090E5CU) return std::nullopt;
        out.palette_index = be16(p1, 0x090E54U + static_cast<std::size_t>(character) * 2U);
        const std::size_t table = ((flags_13 & 0x40U) != 0U) ? 0x091314U : 0x091394U;
        const auto track = select_and_init_player_animation(p1, table, group, character);
        if (!track) return std::nullopt;
        out.selected_table = table;
        out.track = *track;
        out.upper_reset = reset_player_upper_state();
        out.field_7e = 0x0020U;
    }

    out.field_34 = 0x000A9000U;
    if (static_cast<std::int8_t>(out.field_59) >= 0) {
        out.flags_13 = static_cast<std::uint8_t>(flags_13 | 0x01U);
        out.field_30 = 0x00020000U;
    } else {
        out.flags_13 = static_cast<std::uint8_t>(flags_13 & ~0x01U);
        out.field_30 = 0xFFFE0000U;
    }
    out.calls_096150 = true;
    out.field_76 = 0xFFU;
    out.flags_13 = static_cast<std::uint8_t>(out.flags_13 & ~0x40U);
    out.target_address = kPlayerGenericDeathTickHandler;
    return out;
}

std::optional<PlayerGenericDeathFrameResult> step_player_generic_death_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    std::uint32_t field_30, std::uint32_t field_34, std::uint32_t field_60,
    std::uint16_t field_7e, std::uint8_t field_76,
    std::uint8_t post_collision_flags_13, PlayerAnimationVmState vm_state) {
    const bool grounded = (flags_13 & 0x40U) != 0U;
    std::uint32_t f30 = field_30;
    std::uint32_t f34 = field_34;
    std::uint32_t f60 = field_60;
    if (grounded) {
        f60 = 0U;
    } else {
        const auto diff34 = static_cast<std::uint32_t>(0xFFEA0000U - field_34);
        f34 = static_cast<std::uint32_t>(field_34 + asr_u32(diff34, 5U));
        f30 = static_cast<std::uint32_t>(field_30 - asr_u32(field_30, 5U));
    }
    const auto ds = static_cast<std::int16_t>(static_cast<std::uint16_t>(field_7e - vm_state.track.speed));
    vm_state.track.speed = static_cast<std::uint16_t>(
        vm_state.track.speed + static_cast<std::uint16_t>(ds >> 4));
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    const auto next_h = vm->carry ? kPlayerDeathBlinkEntryHandler : kPlayerGenericDeathTickHandler;
    std::uint16_t out_7e = field_7e;
    std::uint8_t out_76 = field_76;
    if ((post_collision_flags_13 & 0x40U) != 0U) {
        f30 = 0U;
        out_7e = 0x0100U;
        out_76 = 0x00U;
    }
    return PlayerGenericDeathFrameResult{
        grounded, f30, f34, f60, out_7e, out_76, std::move(*vm),
        next_h, kPlayerDeathOffscreenCheckHandler};
}

PlayerDeathBlinkEntry enter_player_death_blink() noexcept {
    return PlayerDeathBlinkEntry{0x1EU, kPlayerDeathBlinkTickHandler};
}

std::optional<PlayerDeathBlinkFrameResult> step_player_death_blink_frame(
    std::span<const std::uint8_t> p2, std::uint8_t field_7e_byte,
    std::uint32_t field_34, PlayerAnimationVmState vm_state) {
    if (field_7e_byte == 0U) {
        return PlayerDeathBlinkFrameResult{
            true, 0U, 0U, field_34, false, false, std::nullopt,
            kPlayerDeathDespawnTransitionAddress};
    }
    const auto new_7e = static_cast<std::uint8_t>(field_7e_byte - 1U);
    const auto new_34 = static_cast<std::uint32_t>(field_34 + 0xFFFFB000U);
    const bool step_vm = (new_7e & 0x01U) != 0U;
    std::optional<PlayerAnimationVmStepResult> vm;
    if (step_vm) {
        vm = step_player_animation_vm(p2, std::move(vm_state));
        if (!vm) return std::nullopt;
    }
    return PlayerDeathBlinkFrameResult{
        false, new_7e, 0U, new_34, true, step_vm, std::move(vm),
        kPlayerDeathOffscreenCheckHandler};
}

PlayerDeathOffscreenResult check_player_death_offscreen(
    std::uint16_t actor_x, std::uint16_t actor_y, std::uint32_t current_handler) noexcept {
    const bool offscreen = (actor_x >= 0x0140U) ||
        (static_cast<std::uint16_t>(actor_y - 0x00C0U) >= 0x0200U);
    if (offscreen) {
        return PlayerDeathOffscreenResult{true, kPlayerDeathDespawnWaitHandler, true};
    }
    return PlayerDeathOffscreenResult{false, current_handler, false};
}

PlayerDeathDespawnWaitResult step_player_death_despawn_wait(
    std::uint8_t helper_08fbf0_result) noexcept {
    if (helper_08fbf0_result == 0U) {
        return PlayerDeathDespawnWaitResult{true, kObjectDestroyHandler};
    }
    return PlayerDeathDespawnWaitResult{false, kPlayerDeathDespawnWaitHandler};
}

PlayerVehicleRideEntry enter_player_vehicle_ride(std::uint8_t flags_13) noexcept {
    return PlayerVehicleRideEntry{
        0x00U, 0xFFU, 0xFFU, static_cast<std::uint8_t>(flags_13 & ~0x01U),
        0x00000000U, reset_player_upper_state(), kPlayerVehicleRideTickHandler};
}

PlayerVehicleRideTickResult step_player_vehicle_ride_frame(
    std::uint16_t slot_6e, std::uint8_t flags_13, std::uint8_t flags_98,
    bool helper_08f14c_carry, std::uint8_t helper_0d4320_state) noexcept {
    if (!helper_08f14c_carry) {
        return PlayerVehicleRideTickResult{
            true, false, static_cast<std::uint8_t>(flags_98 | 0x80U),
            std::nullopt, 0U, kPlayerOuterPostFrameHandler};
    }
    const auto cleared_98 = static_cast<std::uint8_t>(flags_98 & ~0x80U);
    if (helper_0d4320_state == 4U) {
        return PlayerVehicleRideTickResult{
            true, true, cleared_98,
            std::nullopt, 0U, kPlayerVehicleEjectArcEntryHandler};
    }
    if ((flags_13 & 0x40U) == 0U) {
        return PlayerVehicleRideTickResult{
            true, true, static_cast<std::uint8_t>(cleared_98 | 0x80U),
            std::nullopt, 0U, kPlayerOuterPostFrameHandler};
    }
    return PlayerVehicleRideTickResult{
        true, true, cleared_98,
        player_slot_mask_address(slot_6e) + 4U, 0x000CU, kPlayerVehicleLeapExitEntryHandler};
}

PlayerVehicleExitDispatchResult dispatch_player_vehicle_exit(
    std::uint8_t flags_13, std::uint8_t flags_14, std::uint8_t flags_98,
    std::uint8_t field_58, std::uint8_t exit_mode_d0, std::uint8_t cause_d1,
    bool helper_08f14c_carry) noexcept {
    PlayerVehicleExitDispatchResult out{};
    out.calls_0d3ebc = true;
    out.flags_13 = flags_13;
    out.flags_14 = flags_14;
    out.flags_98 = static_cast<std::uint8_t>(flags_98 & ~0x80U);
    out.field_58 = field_58;
    switch (exit_mode_d0) {
    case 0U:
        out.calls_08f14c = true;
        if (helper_08f14c_carry) {
            out.target_address = kPlayerVehicleLeapExitEntryHandler;
        } else {
            out.field_58 = cause_d1;
            out.flags_14 = static_cast<std::uint8_t>(flags_14 | 0x80U);
            out.target_address = kPlayerDeathEntryHandler;
        }
        return out;
    case 1U:
        out.target_address = kPlayerVehicleLeapExitEntryHandler;
        return out;
    case 2U:
        out.target_address = kPlayerVehicleDropExitEntryHandler;
        return out;
    case 3U:
        out.target_address = kPlayerIdleEntryHandler;
        return out;
    case 5U:
        out.flags_13 = static_cast<std::uint8_t>(flags_13 | 0x01U);
        out.target_address = kPlayerIdleEntryHandler;
        return out;
    case 4U:
        out.target_address = kPlayerVehicleEjectArcEntryHandler;
        return out;
    default:
        out.target_address = kPlayerVehicleLeapExitEntryHandler;
        return out;
    }
}

std::optional<PlayerVehicleEjectArcEntry> enter_player_vehicle_eject_arc(
    std::span<const std::uint8_t> p1, std::uint8_t field_19, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_direct_animation(p1, 0x091FF4U, character);
    if (!track) return std::nullopt;
    return PlayerVehicleEjectArcEntry{
        0x87F4U, 0x87F4U, field_19, 0x000DU, *track,
        0x00000000U, 0x000C0000U, 0x00100000U, kPlayerVehicleEjectArcTickHandler};
}

std::optional<PlayerVehicleEjectArcTickResult> step_player_vehicle_eject_arc_frame(
    std::span<const std::uint8_t> p2, std::uint32_t field_34, std::uint32_t field_7e_long,
    std::uint8_t post_collision_flags_13, std::uint16_t timer_82,
    std::uint32_t current_handler, PlayerAnimationVmState vm_state) {
    const auto next_7e = field_7e_long + arithmetic_shift(0xFFE80000U - field_7e_long, 4U);
    const auto next_34 = field_34 + arithmetic_shift(next_7e - field_34, 4U);
    auto vm = step_player_animation_vm(p2, vm_state);
    if (!vm) return std::nullopt;
    std::uint32_t next_handler = current_handler;
    if (static_cast<std::int32_t>(next_34) <= static_cast<std::int32_t>(0xFFFC0000U) ||
        (post_collision_flags_13 & 0x40U) != 0U) {
        next_handler = kPlayerVehicleEjectArcFinishHandler;
    }
    return PlayerVehicleEjectArcTickResult{
        true, true, next_7e, next_34, std::move(*vm), next_handler,
        static_cast<std::uint16_t>(timer_82 | 0x0006U), kPlayerOuterPostFrameHandler};
}

PlayerVehicleEjectArcFinishResult finish_player_vehicle_eject_arc(
    std::uint16_t timer_82, bool alloc_carry) noexcept {
    if (!alloc_carry) {
        return PlayerVehicleEjectArcFinishResult{
            kPlayerVehicleEjectSpawnHandler, 0x001DU, timer_82, false, kPlayerRunningFallHandler};
    }
    return PlayerVehicleEjectArcFinishResult{
        kPlayerVehicleEjectSpawnHandler, 0x001DU, 0x005AU, true, kPlayerVehicleEjectArcFinishContinue};
}

std::optional<PlayerVehicleLeapExitEntry> enter_player_vehicle_leap_exit(
    std::span<const std::uint8_t> p1, std::uint8_t group, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_animation(p1, 0x091694U, group, character);
    if (!track) return std::nullopt;
    return PlayerVehicleLeapExitEntry{
        *track, reset_player_upper_state(), 0x00000000U, 0x000B7000U, kPlayerVehicleLeapExitTickHandler};
}

PlayerVehicleLeapExitTickResult step_player_vehicle_leap_exit_frame(
    std::uint16_t slot_6e, std::uint16_t timer_82, bool helper_08f14c_carry) noexcept {
    std::optional<std::uint32_t> mask_addr;
    std::uint16_t mask_or = 0U;
    if (helper_08f14c_carry) {
        mask_addr = player_slot_mask_address(slot_6e) + 4U;
        mask_or = 0x000CU;
    }
    return PlayerVehicleLeapExitTickResult{
        mask_addr, mask_or, true, static_cast<std::uint16_t>(timer_82 | 0x001EU), kPlayerJumpTickHandler};
}

PlayerVehicleDropExitEntry enter_player_vehicle_drop_exit() noexcept {
    return PlayerVehicleDropExitEntry{0x00000000U, 0x00020000U, kPlayerRunningFallHandler};
}

PlayerUpperHitSoundResult dispatch_player_upper_hit_sound(
    std::uint8_t helper_077f98_d0, std::uint16_t target_word_8) noexcept {
    if (helper_077f98_d0 == 5U) {
        return PlayerUpperHitSoundResult{
            true, static_cast<std::uint16_t>((target_word_8 == 2U) ? 0x10FBU : 0x10F9U)};
    }
    if (helper_077f98_d0 == 4U) {
        return PlayerUpperHitSoundResult{true, std::uint16_t{0x1069U}};
    }
    return PlayerUpperHitSoundResult{true, std::nullopt};
}

std::int16_t compute_player_hmg_angle_jitter(std::uint8_t shot_counter_93) noexcept {
    const auto rem = static_cast<std::int16_t>(static_cast<std::uint16_t>(shot_counter_93) % 3U);
    return static_cast<std::int16_t>((rem - 1) * 2);
}

std::optional<PlayerHmgShotSpawnPlan> plan_player_hmg_shot_spawn(
    std::uint32_t entry_address, std::uint16_t slot_6e, std::uint8_t flags_13,
    std::uint8_t field_5b, std::uint8_t field_8e, std::uint8_t shot_counter_93,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72,
    bool ammo_consume_carry, std::uint32_t polar_x_16_16, std::uint32_t polar_y_16_16) noexcept {
    std::optional<std::uint16_t> entry_angle;
    switch (entry_address) {
    case 0x095954U: entry_angle = 0x00C0U; break;
    case 0x09595CU: entry_angle = static_cast<std::uint16_t>(0x00C0U + static_cast<std::uint16_t>(compute_player_hmg_angle_jitter(shot_counter_93))); break;
    case 0x095968U: entry_angle = 0x00C8U; break;
    case 0x095970U: entry_angle = 0x00D0U; break;
    case 0x095978U: entry_angle = 0x00D8U; break;
    case 0x095980U: entry_angle = 0x00E0U; break;
    case 0x095988U: entry_angle = 0x00E8U; break;
    case 0x095990U: entry_angle = 0x00F0U; break;
    case 0x095998U: entry_angle = 0x00F8U; break;
    case 0x0959A0U: entry_angle = 0x0000U; break;
    case 0x0959A8U: entry_angle = static_cast<std::uint16_t>(compute_player_hmg_angle_jitter(shot_counter_93)); break;
    case 0x0959B0U: entry_angle = 0x0008U; break;
    case 0x0959B8U: entry_angle = 0x0010U; break;
    case 0x0959C0U: entry_angle = 0x0018U; break;
    case 0x0959C8U: entry_angle = 0x0020U; break;
    case 0x0959D0U: entry_angle = 0x0028U; break;
    case 0x0959D8U: entry_angle = 0x0030U; break;
    case 0x0959E0U: entry_angle = 0x0038U; break;
    case 0x0959E8U: entry_angle = 0x0040U; break;
    case 0x0959F0U: entry_angle = static_cast<std::uint16_t>(0x0040U + static_cast<std::uint16_t>(compute_player_hmg_angle_jitter(shot_counter_93))); break;
    default: return std::nullopt;
    }

    PlayerHmgShotSpawnPlan out{};
    std::uint16_t angle_word = *entry_angle;
    out.initial_angle_word = angle_word;
    out.ammo_slot_arg = slot_6e;
    out.ammo_weapon_arg = 3U;
    if (!ammo_consume_carry) {
        out.shot_counter_93 = shot_counter_93;
        return out;
    }

    out.spawned = true;
    out.alloc_handler = kPlayerHmgBulletHandler;
    out.alloc_type = 0x000EU;
    out.alloc_pool = kPlayerHmgBulletPool;
    out.child_field_5b = field_5b;
    out.shot_counter_93 = static_cast<std::uint8_t>(shot_counter_93 + 1U);
    if ((flags_13 & 0x01U) != 0U) {
        std::uint8_t low = static_cast<std::uint8_t>(angle_word & 0xFFU);
        low = static_cast<std::uint8_t>(static_cast<std::uint8_t>(0U - static_cast<std::uint8_t>(low - 0x40U)) + 0x40U);
        angle_word = static_cast<std::uint16_t>((angle_word & 0xFF00U) | low);
    }
    out.bullet_angle_6c = static_cast<std::uint8_t>(angle_word & 0xFFU);
    out.polar_speed_arg = 0x000C0000U;
    out.polar_angle_arg = angle_word;

    std::int16_t d2 = static_cast<std::int16_t>(polar_x_16_16 >> 16U);
    const auto d1 = static_cast<std::int16_t>(polar_y_16_16 >> 16U);
    std::int16_t d3 = d1;
    if (field_8e == 0xFFU) {
        d3 = static_cast<std::int16_t>(d3 + 0x0014);
    } else {
        if (static_cast<std::int8_t>(out.bullet_angle_6c) >= 0) {
            const auto half_d1 = static_cast<std::int16_t>(static_cast<std::int32_t>(d1) >> 1);
            d3 = static_cast<std::int16_t>(d3 + half_d1);
        }
        d2 = static_cast<std::int16_t>(d2 + secondary_x_70);
        d3 = static_cast<std::int16_t>(d3 + secondary_y_72 + 2);
    }
    out.offset_x_d2 = d2;
    out.offset_y_d3 = d3;
    out.tail_target = kPlayerProjectilePlaceTail;
    return out;
}

std::optional<PlayerLaserShotSpawnPlan> plan_player_laser_shot_spawn(
    std::span<const std::uint8_t> p1, std::uint16_t frame_index, std::uint16_t slot_6e,
    std::uint8_t field_8e, std::uint8_t field_90,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72) noexcept {
    if (frame_index >= 8U || p1.size() < 0x095B1AU) return std::nullopt;
    PlayerLaserShotSpawnPlan out{};
    out.consumes_ammo = ((frame_index & 1U) == 0U);
    out.ammo_slot_arg = slot_6e;
    out.ammo_weapon_arg = 4U;
    out.setup_00850a_slot = slot_6e;
    out.setup_00850a_dir = (field_8e == 0xFFU)
        ? std::int16_t{0}
        : static_cast<std::int16_t>(static_cast<std::int8_t>(field_90));
    out.setup_00850a_type = 4U;

    const auto read_s16 = [&](std::size_t at) {
        return static_cast<std::int16_t>(be16(p1, at));
    };
    if (field_8e == 0xFFU) {
        out.out_field_90 = 0x00U;
        out.selected_table = kPlayerLaserMuzzleCrouchTable;
        out.offset_x_d0 = read_s16(out.selected_table + static_cast<std::size_t>(frame_index) * 4U);
        out.offset_y_d1 = read_s16(out.selected_table + static_cast<std::size_t>(frame_index) * 4U + 2U);
    } else {
        out.out_field_90 = field_90;
        const auto s90 = static_cast<std::int8_t>(field_90);
        out.selected_table = (s90 == 0)
            ? kPlayerLaserMuzzleStraightTable
            : (s90 < 0 ? kPlayerLaserMuzzleDownTable : kPlayerLaserMuzzleUpTable);
        out.offset_x_d0 = static_cast<std::int16_t>(
            read_s16(out.selected_table + static_cast<std::size_t>(frame_index) * 4U) + secondary_x_70);
        out.offset_y_d1 = static_cast<std::int16_t>(
            read_s16(out.selected_table + static_cast<std::size_t>(frame_index) * 4U + 2U) + secondary_y_72);
    }
    out.spawn_0084d2_slot = slot_6e;
    out.spawn_0084d2_dir = static_cast<std::int16_t>(static_cast<std::int8_t>(out.out_field_90));
    return out;
}

namespace {
struct WeaponMuzzleLookup {
    std::size_t table_offset{};
    std::int16_t dx{};
    std::int16_t dy{};
    std::uint8_t angle{};
};

WeaponMuzzleLookup read_weapon_muzzle_lookup(
    std::span<const std::uint8_t> p1, std::uint8_t field_8e, std::uint8_t field_90,
    std::uint8_t character_state_91, std::int16_t secondary_x_70,
    std::int16_t secondary_y_72) noexcept {
    const auto read_s16 = [&](std::size_t at) {
        return static_cast<std::int16_t>((static_cast<std::uint16_t>(p1[at]) << 8U) | p1[at + 1U]);
    };
    if (field_8e == 0xFFU) {
        const std::size_t off = kPlayerWeaponMuzzleCrouchRow + static_cast<std::size_t>(character_state_91) * 4U;
        return {off, read_s16(off), read_s16(off + 2U), 0x00U};
    }
    const auto s90 = static_cast<std::int8_t>(field_90);
    const std::size_t row = (s90 < 0) ? 0U : (s90 == 0 ? 1U : 2U);
    const std::size_t off = kPlayerWeaponMuzzleOffsetTable +
        (row * 4U + static_cast<std::size_t>(character_state_91)) * 4U;
    const auto dx = static_cast<std::int16_t>(read_s16(off) + secondary_x_70);
    const auto dy = static_cast<std::int16_t>(read_s16(off + 2U) + secondary_y_72);
    const auto angle = static_cast<std::uint8_t>((static_cast<int>(row) - 1) * 64);
    return {off, dx, dy, angle};
}

std::optional<PlayerAmmoWeaponShotSpawnPlan> make_ammo_weapon_shot_plan(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint16_t weapon_arg,
    std::uint32_t alloc_handler, std::uint8_t flags_13, std::uint8_t field_5b,
    std::uint8_t field_8e, std::uint8_t field_90, std::uint8_t character_state_91,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72, bool ammo_consume_carry) noexcept {
    if (!ammo_consume_carry) {
        return PlayerAmmoWeaponShotSpawnPlan{
            slot_6e, weapon_arg, false, 0U, 0U, 0U, std::nullopt};
    }
    const auto placement = plan_player_projectile_placement(
        p1, slot_6e, flags_13, field_5b, field_8e, field_90,
        character_state_91, secondary_x_70, secondary_y_72);
    if (!placement) return std::nullopt;
    return PlayerAmmoWeaponShotSpawnPlan{
        slot_6e, weapon_arg, true, alloc_handler, 0x000EU, kPlayerHmgBulletPool, *placement};
}

PlayerGrenadeThrowSpawnPlan finish_grenade_throw_plan(
    bool infinite, std::uint8_t out_count, std::uint32_t handler, std::uint16_t slot_6e,
    std::optional<std::uint16_t> child_char_6e, std::uint8_t field_5b, std::uint8_t field_8e,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72) noexcept {
    const std::int16_t dx = (field_8e == 0xFFU) ? std::int16_t{0} : secondary_x_70;
    const std::int16_t dy = (field_8e == 0xFFU)
        ? std::int16_t{16}
        : static_cast<std::int16_t>(secondary_y_72 + 4);
    return PlayerGrenadeThrowSpawnPlan{
        infinite, true, out_count, handler, 0x000EU, kPlayerHmgBulletPool,
        slot_6e, child_char_6e, field_5b, true, dx, dy, kPlayerProjectilePlaceTail};
}
} // namespace

PlayerWeaponShotDispatchResult dispatch_player_weapon_shot(
    std::uint16_t slot_6e, std::uint8_t weapon_id) noexcept {
    const auto addr = static_cast<std::uint32_t>(
        0x0010C346U + static_cast<std::int32_t>(static_cast<std::int16_t>(slot_6e)));
    std::uint32_t target = kPlayerHandgunShotSpawnHandler;
    switch (weapon_id) {
    case 1U: target = kPlayerRocketShotSpawnHandler; break;
    case 0U: target = kPlayerShotgunShotSpawnHandler; break;
    case 3U: target = kPlayerHmgCrouchShotSpawnHandler; break;
    case 4U: target = kPlayerLaserAltShotSpawnHandler; break;
    case 2U: target = kPlayerFlameShotSpawnHandler; break;
    default: target = kPlayerHandgunShotSpawnHandler; break;
    }
    return PlayerWeaponShotDispatchResult{addr, target};
}

std::optional<PlayerProjectilePlacementPlan> plan_player_projectile_placement(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint8_t flags_13,
    std::uint8_t field_5b, std::uint8_t field_8e, std::uint8_t field_90,
    std::uint8_t character_state_91, std::int16_t secondary_x_70,
    std::int16_t secondary_y_72) noexcept {
    if (character_state_91 >= 4U || p1.size() < 0x095CF2U) return std::nullopt;
    const auto lk = read_weapon_muzzle_lookup(
        p1, field_8e, field_90, character_state_91, secondary_x_70, secondary_y_72);
    std::int16_t dx = lk.dx;
    std::uint8_t angle = lk.angle;
    if ((flags_13 & 0x01U) != 0U) {
        dx = static_cast<std::int16_t>(-dx);
        angle = static_cast<std::uint8_t>(0U - static_cast<std::uint8_t>(angle - 0x80U));
    }
    return PlayerProjectilePlacementPlan{
        true, lk.table_offset, angle, slot_6e, field_5b, dx, lk.dy, kPlayerProjectilePlaceTail};
}

std::optional<PlayerHmgCrouchShotSpawnPlan> plan_player_hmg_crouch_shot_spawn(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint8_t flags_13,
    std::uint8_t field_5b, std::uint8_t field_8e, std::uint8_t field_90,
    std::uint8_t character_state_91, std::uint8_t shot_counter_93,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72) noexcept {
    const auto placement = plan_player_projectile_placement(
        p1, slot_6e, flags_13, field_5b, field_8e, field_90,
        character_state_91, secondary_x_70, secondary_y_72);
    if (!placement) return std::nullopt;
    const auto next_93 = static_cast<std::uint8_t>(shot_counter_93 + 1U);
    const int rem_minus_1 = static_cast<int>(next_93 % 3U) - 1;
    const auto final_angle = static_cast<std::uint8_t>(placement->child_angle_6c + rem_minus_1 * 3);
    return PlayerHmgCrouchShotSpawnPlan{
        slot_6e, 3U, kPlayerHmgCrouchBulletHandler, 0x000EU, kPlayerHmgBulletPool,
        next_93, *placement, final_angle};
}

std::optional<PlayerLaserAltShotSpawnPlan> plan_player_laser_alt_shot_spawn(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint8_t field_8e,
    std::uint8_t field_90, std::uint8_t character_state_91,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72) noexcept {
    if (character_state_91 >= 4U || p1.size() < 0x095CF2U) return std::nullopt;
    const auto dir = static_cast<std::int16_t>(static_cast<std::int8_t>(field_90));
    const auto lk = read_weapon_muzzle_lookup(
        p1, field_8e, field_90, character_state_91, secondary_x_70, secondary_y_72);
    return PlayerLaserAltShotSpawnPlan{
        slot_6e, 4U, slot_6e, dir, 4U, lk.table_offset, lk.dx, lk.dy, slot_6e, dir};
}

std::optional<PlayerHandgunShotSpawnPlan> plan_player_handgun_shot_spawn(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint8_t flags_13,
    std::uint8_t field_5b, std::uint8_t field_8e, std::uint8_t field_90,
    std::uint8_t character_state_91, std::uint8_t shot_counter_93,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72) noexcept {
    const auto placement = plan_player_projectile_placement(
        p1, slot_6e, flags_13, field_5b, field_8e, field_90,
        character_state_91, secondary_x_70, secondary_y_72);
    if (!placement) return std::nullopt;
    const std::uint32_t handler = (character_state_91 == 2U)
        ? kPlayerHandgunFatBulletHandler
        : kPlayerHandgunNormalBulletHandler;
    return PlayerHandgunShotSpawnPlan{
        handler, 0x000EU, kPlayerHmgBulletPool,
        static_cast<std::uint8_t>(shot_counter_93 + 1U), *placement};
}

std::optional<PlayerAmmoWeaponShotSpawnPlan> plan_player_rocket_shot_spawn(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint8_t flags_13,
    std::uint8_t field_5b, std::uint8_t field_8e, std::uint8_t field_90,
    std::uint8_t character_state_91, std::int16_t secondary_x_70,
    std::int16_t secondary_y_72, bool ammo_consume_carry) noexcept {
    const std::uint32_t handler = (character_state_91 == 2U)
        ? kPlayerRocketFatBulletHandler
        : kPlayerRocketNormalBulletHandler;
    return make_ammo_weapon_shot_plan(
        p1, slot_6e, 1U, handler, flags_13, field_5b, field_8e, field_90,
        character_state_91, secondary_x_70, secondary_y_72, ammo_consume_carry);
}

std::optional<PlayerAmmoWeaponShotSpawnPlan> plan_player_shotgun_shot_spawn(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint8_t flags_13,
    std::uint8_t field_5b, std::uint8_t field_8e, std::uint8_t field_90,
    std::uint8_t character_state_91, std::int16_t secondary_x_70,
    std::int16_t secondary_y_72, bool ammo_consume_carry) noexcept {
    return make_ammo_weapon_shot_plan(
        p1, slot_6e, 0U, kPlayerShotgunBulletHandler, flags_13, field_5b, field_8e, field_90,
        character_state_91, secondary_x_70, secondary_y_72, ammo_consume_carry);
}

std::optional<PlayerAmmoWeaponShotSpawnPlan> plan_player_flame_shot_spawn(
    std::span<const std::uint8_t> p1, std::uint16_t slot_6e, std::uint8_t flags_13,
    std::uint8_t field_5b, std::uint8_t field_8e, std::uint8_t field_90,
    std::uint8_t character_state_91, std::int16_t secondary_x_70,
    std::int16_t secondary_y_72, bool ammo_consume_carry) noexcept {
    return make_ammo_weapon_shot_plan(
        p1, slot_6e, 2U, kPlayerFlameBulletHandler, flags_13, field_5b, field_8e, field_90,
        character_state_91, secondary_x_70, secondary_y_72, ammo_consume_carry);
}

PlayerGrenadeThrowSpawnPlan plan_player_grenade_throw_spawn(
    std::uint16_t slot_6e, std::uint8_t byte_10f001, std::uint8_t grenade_count,
    std::uint8_t grenade_type, std::uint8_t field_5b, std::uint8_t field_8e,
    std::uint8_t character_state_91, std::int16_t secondary_x_70,
    std::int16_t secondary_y_72) noexcept {
    const bool infinite = (byte_10f001 & 0x04U) != 0U;
    std::uint8_t out_count = grenade_count;
    if (!infinite) {
        if (grenade_count == 0U) {
            return PlayerGrenadeThrowSpawnPlan{};
        }
        out_count = static_cast<std::uint8_t>(grenade_count - 1U);
    }
    const bool crouch = (field_8e == 0xFFU);
    std::uint32_t handler = 0U;
    if (grenade_type == 1U) {
        if (character_state_91 == 2U) {
            handler = crouch ? kPlayerFirebombFatCrouchHandler : kPlayerFirebombFatStandHandler;
        } else {
            handler = crouch ? kPlayerFirebombCrouchHandler : kPlayerFirebombStandHandler;
        }
    } else {
        handler = crouch ? kPlayerGrenadeCrouchHandler : kPlayerGrenadeStandHandler;
    }
    return finish_grenade_throw_plan(
        infinite, out_count, handler, slot_6e, std::nullopt,
        field_5b, field_8e, secondary_x_70, secondary_y_72);
}

PlayerGrenadeThrowSpawnPlan plan_player_special_grenade_throw_spawn(
    std::uint16_t slot_6e, std::uint16_t character_id_6c, std::uint8_t byte_10f001,
    std::uint8_t grenade_count, std::uint8_t field_5b, std::uint8_t field_8e,
    std::int16_t secondary_x_70, std::int16_t secondary_y_72) noexcept {
    const bool infinite = (byte_10f001 & 0x04U) != 0U;
    std::uint8_t out_count = grenade_count;
    if (!infinite) {
        if (grenade_count == 0U) {
            return PlayerGrenadeThrowSpawnPlan{};
        }
        out_count = static_cast<std::uint8_t>(grenade_count - 1U);
    }
    return finish_grenade_throw_plan(
        infinite, out_count, kPlayerSpecialGrenadeHandler, slot_6e, character_id_6c,
        field_5b, field_8e, secondary_x_70, secondary_y_72);
}

PlayerWeaponAmmoConsumeResult consume_player_weapon_ammo(
    std::uint16_t slot_6e, std::uint8_t requested_weapon, std::uint8_t equipped_weapon,
    std::uint8_t byte_10f001, std::uint16_t ammo_word,
    std::uint8_t active_shots, std::uint8_t max_shots) noexcept {
    const auto slot = static_cast<std::uint16_t>(slot_6e & 0x0001U);
    if (requested_weapon != equipped_weapon) {
        return PlayerWeaponAmmoConsumeResult{false, slot, ammo_word, active_shots};
    }
    std::uint16_t out_ammo = ammo_word;
    if ((byte_10f001 & 0x08U) == 0U) {
        if (out_ammo == 0U) {
            return PlayerWeaponAmmoConsumeResult{false, slot, out_ammo, active_shots};
        }
        if (out_ammo != 0xFFFFU) {
            out_ammo = static_cast<std::uint16_t>(out_ammo - 1U);
        }
    }
    if (requested_weapon == 3U || requested_weapon == 4U) {
        return PlayerWeaponAmmoConsumeResult{true, slot, out_ammo, active_shots};
    }
    if (active_shots >= max_shots) {
        return PlayerWeaponAmmoConsumeResult{false, slot, out_ammo, active_shots};
    }
    return PlayerWeaponAmmoConsumeResult{
        true, slot, out_ammo, static_cast<std::uint8_t>(active_shots + 1U)};
}

std::optional<PlayerWeaponShotSlotReleaseResult> release_player_weapon_shot_slot(
    std::uint16_t slot_6e, std::uint8_t weapon_id,
    std::uint8_t equipped_weapon, std::uint8_t active_shots) noexcept {
    if (slot_6e >= 2U) return std::nullopt;
    if (weapon_id == equipped_weapon && active_shots != 0U) {
        return PlayerWeaponShotSlotReleaseResult{
            static_cast<std::uint8_t>(active_shots - 1U), true};
    }
    return PlayerWeaponShotSlotReleaseResult{active_shots, false};
}

PlayerPerActorWeaponResetPlan plan_player_per_actor_weapon_reset(std::uint32_t actor, std::uint16_t slot) noexcept {
    const auto byte_index=static_cast<std::int32_t>(std::bit_cast<std::int16_t>(slot));
    const auto doubled=static_cast<std::uint16_t>(static_cast<std::uint32_t>(slot)*2U);
    const auto word_index=static_cast<std::int32_t>(std::bit_cast<std::int16_t>(doubled));
    return PlayerPerActorWeaponResetPlan{
        actor, 0U, 0xFFU, 0U, 0U,
        static_cast<std::uint32_t>(0x0010C348 + byte_index), 10U,
        static_cast<std::uint32_t>(0x0010C34A + byte_index), 1U,
        static_cast<std::uint32_t>(0x0010C350 + word_index), 0U,
        0x0009280EU, 0x000D3E1CU};
}

std::optional<PlayerPerActorWeaponResetPlan> reset_player_weapons_in_work_ram(CartridgeRam& ram, std::uint32_t actor) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff66U ||
        (actor<0x10c354U && actor+0x99U>0x10c348U)) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    const auto slot=static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[base+0x6e])<<8)|ram.bytes[base+0x6f]);
    if (slot>1) return std::nullopt;
    const auto out=plan_player_per_actor_weapon_reset(actor,slot);
    ram.bytes[base+0x91]=out.field_91; ram.bytes[base+0x92]=out.field_92;
    ram.bytes[base+0x93]=out.field_93; ram.bytes[base+0x98]=out.flags_98;
    ram.bytes[out.grenade_count_address-0x100000U]=out.grenade_count;
    ram.bytes[out.grenade_type_address-0x100000U]=out.grenade_type;
    const auto word=static_cast<std::size_t>(out.extra_word_address-0x100000U);
    ram.bytes[word]=static_cast<std::uint8_t>(out.extra_word>>8); ram.bytes[word+1]=static_cast<std::uint8_t>(out.extra_word);
    return out;
}

PlayerResetAllWeaponsStatePlan plan_player_reset_all_weapons_state(
    bool p1_alive, std::uint16_t p1_slot, bool p2_alive, std::uint16_t p2_slot) noexcept {
    return PlayerResetAllWeaponsStatePlan{
        true, true,
        p1_alive ? std::optional{plan_player_per_actor_weapon_reset(0x00101494U, p1_slot)} : std::nullopt,
        p2_alive ? std::optional{plan_player_per_actor_weapon_reset(0x0010153CU, p2_slot)} : std::nullopt};
}

PlayerWeaponSpawnResetPlan plan_player_weapon_spawn_reset(
    std::uint16_t slot_6e, std::uint8_t character_state_91) noexcept {
    const auto slot = static_cast<std::uint16_t>(slot_6e & 0x0001U);
    const bool resets = (character_state_91 == 0U);
    return PlayerWeaponSpawnResetPlan{
        0U,
        static_cast<std::uint32_t>(0x0010C342U + slot),
        static_cast<std::uint32_t>(0x0010C340U + slot),
        resets,
        static_cast<std::uint32_t>(0x0010C346U + slot),
        0xFFU,
        static_cast<std::uint32_t>(0x0010C34CU + slot * 2U),
        0xFFFFU};
}

std::optional<PlayerInitialSpawnReset> reset_player_initial_spawn_in_work_ram(CartridgeRam& ram,
    std::uint32_t actor) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff62U ||
        (actor<0x10c350U && actor+0x9dU>0x10c340U)) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    const auto slot=static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[base+0x6e])<<8)|ram.bytes[base+0x6f]);
    const auto weapon=plan_player_weapon_spawn_reset(slot,ram.bytes[base+0x91]);
    const auto flags13=static_cast<std::uint8_t>(ram.bytes[base+0x13]&0xfeU);
    const auto flags14=static_cast<std::uint8_t>(ram.bytes[base+0x14]|0x80U);
    ram.bytes[base+0x13]=flags13; ram.bytes[base+0x9c]=weapon.field_9c;
    ram.bytes[weapon.active_shots_address-0x100000U]=0; ram.bytes[weapon.aux_byte_address-0x100000U]=0;
    if (weapon.resets_to_handgun) {
        ram.bytes[weapon.weapon_address-0x100000U]=weapon.weapon_byte;
        const auto at=static_cast<std::size_t>(weapon.ammo_address-0x100000U);
        ram.bytes[at]=static_cast<std::uint8_t>(weapon.ammo_word>>8); ram.bytes[at+1]=static_cast<std::uint8_t>(weapon.ammo_word);
    }
    ram.bytes[base+0x14]=flags14;
    return PlayerInitialSpawnReset{weapon,flags13,flags14,0x000023baU};
}

std::optional<std::uint32_t> finish_player_initial_entry_in_work_ram(CartridgeRam& ram, std::uint32_t actor) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff86U) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    ram.bytes[base+0x79]=0; ram.bytes[base+0x78]=0;
    constexpr std::uint32_t next=0x00092c60U;
    for (unsigned i=0;i<4;++i) ram.bytes[base+i]=static_cast<std::uint8_t>(next>>(24U-8U*i));
    return next;
}

std::optional<PlayerInitialWaitGate> plan_player_initial_wait_gate(std::uint8_t global_10c312,
    std::optional<bool> helper_carry) noexcept {
    if (global_10c312!=0) return PlayerInitialWaitGate{false,false,std::nullopt};
    if (!helper_carry) return std::nullopt;
    if (*helper_carry) return PlayerInitialWaitGate{true,false,std::nullopt};
    return PlayerInitialWaitGate{true,true,0x00092c7aU};
}

std::optional<PlayerInitialPaletteHandoffs> plan_player_initial_palette_handoffs(std::span<const std::uint8_t> p1,
    std::uint8_t state_91, std::array<std::uint16_t,3> character_snapshots) noexcept {
    const std::uint32_t table=state_91==3 ? 0x00090e7cU : 0x00090e54U;
    std::array<std::uint16_t,3> palettes{};
    for (std::size_t i=0;i<palettes.size();++i) {
        if (character_snapshots[i]>3) return std::nullopt;
        const auto at=static_cast<std::size_t>(table)+2U*character_snapshots[i];
        if (at+2U>p1.size()) return std::nullopt;
        palettes[i]=be16(p1,at);
    }
    return PlayerInitialPaletteHandoffs{table,0x00086098U,palettes,1};
}

PlayerInitialPaletteCopyHandoff plan_player_initial_palette_copy(std::uint8_t field_18_before_upload,
    std::uint8_t field_17_after_upload) noexcept {
    return {0x00085ffcU,0x00076d8aU,field_18_before_upload,0,8,field_17_after_upload};
}

PlayerInitialSetupHandoffs plan_player_initial_setup_handoffs(std::uint8_t flags_14,
    std::uint16_t slot_before_849c, std::uint16_t slot_before_8fe56, std::uint8_t result_8fe56) noexcept {
    return {{0x0000849cU,0x00092a48U,0x0008fe56U,0x0008ff8aU},
        {slot_before_849c,slot_before_8fe56},static_cast<std::uint8_t>(flags_14&0x7fU),result_8fe56,0x00092d60U};
}

PlayerWeaponClearToHandgunPlan plan_player_weapon_clear_to_handgun(std::uint16_t slot_6e) noexcept {
    const auto signed_slot=static_cast<std::int32_t>(std::bit_cast<std::int16_t>(slot_6e));
    const auto doubled=static_cast<std::uint16_t>(static_cast<std::uint32_t>(slot_6e)*2U);
    const auto signed_doubled=static_cast<std::int32_t>(std::bit_cast<std::int16_t>(doubled));
    return PlayerWeaponClearToHandgunPlan{
        0U, 0U,
        static_cast<std::uint32_t>(0x0010C346U + signed_slot), 0xFFU,
        static_cast<std::uint32_t>(0x0010C34C + signed_doubled), 0xFFFFU};
}

std::optional<PlayerCanopyEntry> enter_player_canopy(std::uint32_t entry_address) noexcept {
    std::uint32_t script = 0U;
    if (entry_address == kPlayerCanopyEntryAHandler) {
        script = 0x002F1F7AU;
    } else if (entry_address == kPlayerCanopyEntryBHandler) {
        script = 0x002F2024U;
    } else {
        return std::nullopt;
    }
    PlayerAnimationTrack track{};
    initialize_player_animation(track, script, 0x0100U);
    return PlayerCanopyEntry{
        track, 0U, 0U, true, 0x038DU, 0U, kPlayerCanopyTickHandler};
}

std::optional<PlayerCanopyTickResult> step_player_canopy_frame(
    std::span<const std::uint8_t> p2, bool parent_alive, std::uint8_t parent_flags_14,
    std::uint8_t flags_13, std::uint8_t parent_field_5f, std::uint16_t parent_field_1e,
    std::uint32_t parent_upper_handler_7a, PlayerAnimationVmState self_vm,
    PlayerAnimationVmState parent_vm) {
    if (!parent_alive || (parent_flags_14 & 0x80U) != 0U) {
        return PlayerCanopyTickResult{kPlayerCanopyDetachEntryHandler};
    }
    const std::uint16_t f28 = ((flags_13 & 0x01U) != 0U) ? 0x0004U : 0xFFFCU;
    if (parent_field_5f == 2U) {
        return PlayerCanopyTickResult{kPlayerCanopyDetachEntryHandler, f28};
    }
    if (parent_field_5f == 1U) {
        return PlayerCanopyTickResult{kPlayerCanopyFoldEntryHandler, f28};
    }
    auto s_vm = step_player_animation_vm(p2, std::move(self_vm));
    auto p_vm = step_player_animation_vm(p2, std::move(parent_vm));
    if (!s_vm || !p_vm) return std::nullopt;
    return PlayerCanopyTickResult{
        kPlayerCanopyTickHandler, f28, parent_field_1e, true,
        std::move(*s_vm), std::move(*p_vm), parent_upper_handler_7a};
}

PlayerCanopyDetachEntry enter_player_canopy_detach(std::uint8_t flags_14) noexcept {
    PlayerAnimationTrack track{};
    initialize_player_animation(track, 0x002F20CAU, 0x0100U);
    return PlayerCanopyDetachEntry{
        static_cast<std::uint8_t>(flags_14 | 0x08U), track, true, 0U, kPlayerCanopyDetachTickHandler};
}

std::optional<PlayerCanopySimpleTickResult> step_player_canopy_detach_frame(
    std::span<const std::uint8_t> p2, PlayerAnimationVmState vm_state) {
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    const bool destroy = vm->carry;
    return PlayerCanopySimpleTickResult{
        false, std::nullopt, true, std::move(*vm), destroy,
        destroy ? kObjectDestroyHandler : kPlayerCanopyDetachTickHandler};
}

PlayerCanopyFoldEntry enter_player_canopy_fold() noexcept {
    PlayerAnimationTrack track{};
    initialize_player_animation(track, 0x002F2112U, 0x0100U);
    return PlayerCanopyFoldEntry{track, kPlayerCanopyFoldTickHandler};
}

std::optional<PlayerCanopySimpleTickResult> step_player_canopy_fold_frame(
    std::span<const std::uint8_t> p2, std::uint16_t parent_field_1e, PlayerAnimationVmState vm_state) {
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    const bool destroy = vm->carry;
    return PlayerCanopySimpleTickResult{
        true, static_cast<std::uint16_t>(parent_field_1e - 1U), true, std::move(*vm), destroy,
        destroy ? kObjectDestroyHandler : kPlayerCanopyFoldTickHandler};
}

PlayerFioGlassesSpawnPlan plan_player_fio_glasses_spawn(
    std::uint16_t character_id_6c, std::uint8_t flags_13) noexcept {
    if (character_id_6c != 3U) {
        return PlayerFioGlassesSpawnPlan{};
    }
    return PlayerFioGlassesSpawnPlan{
        true, kPlayerFioGlassesEntryHandler, 0x002CU,
        ((flags_13 & 0x01U) != 0U) ? std::int16_t{-8} : std::int16_t{8},
        std::int16_t{32}, true, true};
}

PlayerFioGlassesEntry enter_player_fio_glasses(
    std::uint8_t flags_13, std::uint32_t parent_field_30, std::uint32_t parent_field_34) noexcept {
    PlayerAnimationTrack track{};
    initialize_player_animation(track, 0x002F21C8U, 0x0000U);
    const std::uint32_t boost = (static_cast<std::int32_t>(parent_field_30) < 0)
        ? 0xFFFF0000U
        : 0x00010000U;
    return PlayerFioGlassesEntry{
        static_cast<std::uint8_t>(flags_13 | 0x20U), 0xE0EDU, 0xE0EDU, track,
        0x0005U, 0U, parent_field_30 + boost, parent_field_34, kPlayerFioGlassesTickHandler};
}

std::optional<PlayerFioGlassesTickResult> step_player_fio_glasses_frame(
    std::span<const std::uint8_t> p2, std::uint32_t field_30, std::uint32_t field_34,
    std::uint8_t flags_13, std::uint8_t flags_14, std::uint16_t field_7e,
    std::uint16_t post_collision_actor_y_40, PlayerAnimationVmState vm_state) {
    const auto next_30 = field_30 - arithmetic_shift(field_30, 4U);
    std::uint32_t d0 = next_30 << 1U;
    if (static_cast<std::int32_t>(d0) < 0) {
        d0 = 0U - d0;
    }
    d0 = static_cast<std::uint32_t>(d0 - 0x00060000U);
    std::uint32_t next_34 = field_34 + arithmetic_shift(d0 - field_34, 4U);
    std::uint16_t target_spd = 0x0080U;
    if ((flags_13 & 0x40U) != 0U) {
        next_34 = 0U;
        target_spd = 0x0400U;
    }
    const auto spd_diff = static_cast<std::int16_t>(static_cast<std::uint16_t>(target_spd - vm_state.track.speed));
    vm_state.track.speed = static_cast<std::uint16_t>(
        vm_state.track.speed + static_cast<std::uint16_t>(static_cast<std::int16_t>(static_cast<std::int32_t>(spd_diff) >> 3)));

    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) return std::nullopt;
    std::uint16_t out_7e = field_7e;
    std::uint8_t out_14 = flags_14;
    if (vm->carry) {
        out_7e = static_cast<std::uint16_t>(out_7e + 1U);
        if (out_7e >= 0x000FU) {
            out_14 = static_cast<std::uint8_t>(out_14 | 0x08U);
        }
        if (out_7e >= 0x001EU) {
            return PlayerFioGlassesTickResult{
                next_30, next_34, true, std::move(*vm), out_7e, out_14, true, kObjectDestroyHandler};
        }
    }
    const bool below_y = static_cast<std::int16_t>(static_cast<std::uint16_t>(post_collision_actor_y_40 - 0x0100U)) < 0;
    return PlayerFioGlassesTickResult{
        next_30, next_34, true, std::move(*vm), out_7e, out_14, below_y,
        below_y ? kObjectDestroyHandler : kPlayerFioGlassesTickHandler};
}

namespace {

PlayerMummyGroundedFrameResult mummy_ungrounded_early(
    const PlayerInputFilter& input, std::uint32_t target_address) noexcept {
    return PlayerMummyGroundedFrameResult{
        std::nullopt, input.flags_14, input.flags_98, input.latched_99,
        std::nullopt, target_address, false, std::nullopt, 0U, 0U};
}

PlayerMummyGroundedFrameResult mummy_input_early(
    const PlayerInputResult& filtered, std::optional<std::uint32_t> field_60,
    std::uint32_t target_address) noexcept {
    return PlayerMummyGroundedFrameResult{
        filtered.value, filtered.flags_14, filtered.flags_98, filtered.latched_99,
        field_60, target_address, false, std::nullopt, 0U, 0U};
}

std::optional<PlayerMummySimpleEntry> make_mummy_simple_entry(
    std::span<const std::uint8_t> p1, std::size_t table_offset, std::uint16_t character,
    bool reset_upper, std::optional<std::uint32_t> field_60, std::uint32_t handler) noexcept {
    const auto track = select_and_init_player_direct_animation(p1, table_offset, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerMummySimpleEntry{
        reset_upper ? std::optional<PlayerUpperStateReset>(reset_player_upper_state()) : std::nullopt,
        *track, field_60, handler};
}

} // namespace

std::optional<PlayerMummyWalkEntry> enter_player_mummy_walk(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    auto track = select_and_init_player_direct_animation(p1, 0x092014U, character);
    if (!track) {
        return std::nullopt;
    }
    track->speed = 0x0080U;
    return PlayerMummyWalkEntry{*track, 1U, kPlayerMummyWalkTickHandler};
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_walk_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if ((flags_13 & 0x40U) == 0U) {
        return mummy_ungrounded_early(input, kPlayerMummyFallEntryHandler);
    }
    const PlayerInputResult f = filter_player_input(input);
    if ((f.flags_98 & 0x08U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyWalkTurnHandler);
    }
    if ((f.value & 0x000CU) == 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyIdleEntryHandler);
    }
    if ((f.value & 0x0020U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyJumpPrepEntryHandler);
    }
    if ((f.value & 0x0002U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchEntryHandler);
    }
    const std::uint32_t field_60 = ((flags_13 & 0x01U) != 0U) ? 0xFFFE8000U : 0x00018000U;
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const std::uint32_t next_handler =
        vm->carry ? kPlayerMummyWalkEntryHandler : kPlayerMummyWalkTickHandler;
    return PlayerMummyGroundedFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, field_60,
        kPlayerMummyWalkTickHandler, true, std::move(*vm), next_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummyJumpPrepEntry> enter_player_mummy_jump_prep(
    std::span<const std::uint8_t> p1, std::uint32_t field_60, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_direct_animation(p1, 0x092024U, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerMummyJumpPrepEntry{
        3U, *track, field_60, 0U, 3U, kPlayerMummyJumpPrepTickHandler};
}

std::optional<PlayerMummyJumpPrepFrameResult> step_player_mummy_jump_prep_frame(
    std::span<const std::uint8_t> p2, std::uint16_t field_7e,
    std::uint32_t current_handler, PlayerAnimationVmState vm_state) {
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const bool underflow = (field_7e == 0U);
    const auto out_7e = static_cast<std::uint16_t>(field_7e - 1U);
    return PlayerMummyJumpPrepFrameResult{
        true,
        std::move(*vm),
        out_7e,
        underflow ? std::optional<std::uint32_t>(0x00090000U) : std::nullopt,
        underflow ? kPlayerMummyAirborneTickHandler : current_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummyFallEntry> enter_player_mummy_fall(
    std::span<const std::uint8_t> p1, std::uint32_t entry_address, std::uint16_t character) noexcept {
    if (entry_address != kPlayerMummyLedgeFallEntryHandler &&
        entry_address != kPlayerMummyFallEntryHandler) {
        return std::nullopt;
    }
    const auto track = select_and_init_player_direct_animation(p1, 0x092034U, character);
    if (!track) {
        return std::nullopt;
    }
    const bool is_ledge = (entry_address == kPlayerMummyLedgeFallEntryHandler);
    return PlayerMummyFallEntry{
        is_ledge,
        is_ledge ? std::optional<std::uint32_t>(0xFFF00000U) : std::nullopt,
        is_ledge ? std::optional<std::uint32_t>(0U) : std::nullopt,
        2U,
        0xFFU,
        *track,
        kPlayerMummyAirborneTickHandler};
}

std::optional<PlayerMummyAirborneFrameResult> step_player_mummy_airborne_frame(
    std::span<const std::uint8_t> p2, std::uint32_t field_30, std::uint32_t field_34,
    PlayerInputFilter input, std::uint8_t post_collision_flags_13,
    std::uint32_t current_handler, PlayerAnimationVmState vm_state) {
    const std::uint32_t next_34 =
        field_34 + arithmetic_shift(0xFFF20000U - field_34, 5U);
    const PlayerInputResult f = filter_player_input(input);
    std::uint32_t target_x = 0U;
    unsigned shift_x = 5U;
    if ((f.value & 0x04U) != 0U) {
        target_x = 0xFFFC2000U;
        shift_x = 3U;
    }
    if ((f.value & 0x08U) != 0U) {
        target_x = 0x0003E000U;
        shift_x = 3U;
    }
    const std::uint32_t next_30 =
        field_30 + arithmetic_shift(target_x - field_30, shift_x);
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const std::uint32_t next_handler =
        ((post_collision_flags_13 & 0x40U) != 0U)
            ? kPlayerMummyLandingEntryHandler
            : current_handler;
    return PlayerMummyAirborneFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, next_30, next_34,
        true, std::move(*vm), next_handler, kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummySimpleEntry> enter_player_mummy_landing(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    return make_mummy_simple_entry(
        p1, 0x092074U, character, false, 0U, kPlayerMummyLandingTickHandler);
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_landing_frame(
    std::span<const std::uint8_t> p2, PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    const PlayerInputResult f = filter_player_input(input);
    if ((f.value & 0x20U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyJumpPrepEntryHandler);
    }
    if ((f.value & 0x40U) != 0U && (f.value & 0x02U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchGrenadeEntryHandler);
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const std::uint32_t next_handler =
        vm->carry ? kPlayerMummyIdleEntryHandler : kPlayerMummyLandingTickHandler;
    return PlayerMummyGroundedFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, std::nullopt,
        kPlayerMummyLandingTickHandler, true, std::move(*vm), next_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummySimpleEntry> enter_player_mummy_crouch(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    return make_mummy_simple_entry(
        p1, 0x092084U, character, true, 0U, kPlayerMummyCrouchTransTickHandler);
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_crouch_trans_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if ((flags_13 & 0x40U) == 0U) {
        return mummy_ungrounded_early(input, kPlayerMummyLedgeFallEntryHandler);
    }
    const PlayerInputResult f = filter_player_input(input);
    if ((f.value & 0x02U) == 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyStandupHandler);
    }
    if ((f.value & 0x10U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchFireEntryHandler);
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const std::uint32_t next_handler =
        vm->carry ? kPlayerMummyCrouchIdleEntryHandler : kPlayerMummyCrouchTransTickHandler;
    return PlayerMummyGroundedFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, std::nullopt,
        kPlayerMummyCrouchTransTickHandler, true, std::move(*vm), next_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummySimpleEntry> enter_player_mummy_crouch_idle(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    return make_mummy_simple_entry(
        p1, 0x092094U, character, true, 0U, kPlayerMummyCrouchIdleTickHandler);
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_crouch_idle_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if ((flags_13 & 0x40U) == 0U) {
        return mummy_ungrounded_early(input, kPlayerMummyLedgeFallEntryHandler);
    }
    const PlayerInputResult f = filter_player_input(input);
    if ((f.value & 0x0CU) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchWalkEntryHandler);
    }
    if ((f.value & 0x02U) == 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyStandupHandler);
    }
    if ((f.value & 0x20U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyJumpPrepEntryHandler);
    }
    if ((f.value & 0x40U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchGrenadeEntryHandler);
    }
    if ((f.value & 0x10U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchFireEntryHandler);
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    return PlayerMummyGroundedFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, std::nullopt,
        kPlayerMummyCrouchIdleTickHandler, true, std::move(*vm),
        kPlayerMummyCrouchIdleTickHandler, kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummySimpleEntry> enter_player_mummy_crouch_walk(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    return make_mummy_simple_entry(
        p1, 0x0920A4U, character, true, std::nullopt, kPlayerMummyCrouchWalkTickHandler);
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_crouch_walk_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if ((flags_13 & 0x40U) == 0U) {
        return mummy_ungrounded_early(input, kPlayerMummyLedgeFallEntryHandler);
    }
    const PlayerInputResult f = filter_player_input(input);
    std::uint32_t field_60 = 0U;
    if ((f.value & 0x04U) != 0U) {
        field_60 = 0xFFFF0000U;
    } else if ((f.value & 0x08U) != 0U) {
        field_60 = 0x00010000U;
    } else {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchIdleEntryHandler);
    }
    if ((f.flags_98 & 0x08U) != 0U) {
        return mummy_input_early(f, field_60, kPlayerMummyCrouchTurnEntryHandler);
    }
    if ((f.value & 0x02U) == 0U) {
        return mummy_input_early(f, field_60, kPlayerMummyStandupHandler);
    }
    if ((f.value & 0x20U) != 0U) {
        return mummy_input_early(f, field_60, kPlayerMummyJumpPrepEntryHandler);
    }
    if ((f.value & 0x40U) != 0U) {
        return mummy_input_early(f, field_60, kPlayerMummyCrouchGrenadeEntryHandler);
    }
    if ((f.value & 0x10U) != 0U) {
        return mummy_input_early(f, field_60, kPlayerMummyCrouchFireEntryHandler);
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    return PlayerMummyGroundedFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, field_60,
        kPlayerMummyCrouchWalkTickHandler, true, std::move(*vm),
        kPlayerMummyCrouchWalkTickHandler, kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummyCrouchTurnEntry> enter_player_mummy_crouch_turn(
    std::span<const std::uint8_t> p1, std::uint8_t flags_13,
    std::uint8_t field_96, std::uint16_t character) noexcept {
    const auto flipped = static_cast<std::uint8_t>(flags_13 ^ 0x01U);
    if (field_96 == 2U) {
        return PlayerMummyCrouchTurnEntry{
            flipped, kPlayerMummyCrouchWalkEntryHandler, std::nullopt, std::nullopt};
    }
    const auto track = select_and_init_player_direct_animation(p1, 0x092064U, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerMummyCrouchTurnEntry{
        flipped, kPlayerMummyCrouchTurnTickHandler, *track, reset_player_upper_state()};
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_crouch_turn_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if ((flags_13 & 0x40U) == 0U) {
        return mummy_ungrounded_early(input, kPlayerMummyLedgeFallEntryHandler);
    }
    const PlayerInputResult f = filter_player_input(input);
    if ((f.value & 0x02U) == 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyStandupHandler);
    }
    if ((f.value & 0x40U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchGrenadeEntryHandler);
    }
    if ((f.value & 0x10U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchFireEntryHandler);
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const std::uint32_t next_handler =
        vm->carry ? kPlayerMummyCrouchIdleEntryHandler : kPlayerMummyCrouchTurnTickHandler;
    return PlayerMummyGroundedFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, std::nullopt,
        kPlayerMummyCrouchTurnTickHandler, true, std::move(*vm), next_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummyCrouchAttackEntry> enter_player_mummy_crouch_attack(
    std::span<const std::uint8_t> p1, std::uint32_t entry_address,
    std::uint8_t latched_99, std::uint8_t gate_9a, std::uint16_t character) noexcept {
    std::size_t table_offset = 0U;
    std::uint8_t mask = 0U;
    if (entry_address == kPlayerMummyCrouchGrenadeEntryHandler) {
        table_offset = 0x0920C4U;
        mask = 0xBFU;
    } else if (entry_address == kPlayerMummyCrouchFireEntryHandler) {
        table_offset = 0x0920B4U;
        mask = 0xEFU;
    } else {
        return std::nullopt;
    }
    const auto track = select_and_init_player_direct_animation(p1, table_offset, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerMummyCrouchAttackEntry{
        reset_player_upper_state(),
        table_offset,
        *track,
        static_cast<std::uint8_t>(latched_99 & mask),
        static_cast<std::uint8_t>(gate_9a & mask),
        0U,
        0U,
        kPlayerMummyCrouchAttackTickHandler};
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_crouch_attack_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if ((flags_13 & 0x40U) == 0U) {
        return mummy_ungrounded_early(input, kPlayerMummyLedgeFallEntryHandler);
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    std::uint32_t next_handler =
        vm->carry ? kPlayerMummyCrouchIdleEntryHandler : kPlayerMummyCrouchAttackTickHandler;
    const PlayerInputResult f = filter_player_input(input);
    std::uint32_t d0 = f.value;
    if (vm->state.actor_bytes[0x74U] != 0U) {
        if ((d0 & 0x10U) != 0U) {
            d0 &= ~0x10U;
            next_handler = kPlayerMummyCrouchFireEntryHandler;
        }
        if ((d0 & 0x40U) != 0U) {
            d0 &= ~0x40U;
            next_handler = kPlayerMummyCrouchGrenadeEntryHandler;
        }
        if ((d0 & 0x02U) == 0U) {
            next_handler = kPlayerMummyStandupHandler;
        }
        if ((f.flags_98 & 0x08U) != 0U) {
            next_handler = kPlayerMummyCrouchTurnEntryHandler;
        }
    }
    if ((d0 & 0x20U) != 0U) {
        next_handler = kPlayerMummyJumpPrepEntryHandler;
    }
    return PlayerMummyGroundedFrameResult{
        d0, f.flags_14, f.flags_98, f.latched_99, std::nullopt,
        kPlayerMummyCrouchAttackTickHandler, true, std::move(*vm), next_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerParachuteEntry> enter_player_parachute(
    std::span<const std::uint8_t> p1, std::uint8_t group_91, std::uint16_t character,
    std::uint8_t flags_98) noexcept {
    const auto track = select_and_init_player_animation(p1, 0x091894U, group_91, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerParachuteEntry{
        0xFFU,
        0U,
        0U,
        2U,
        static_cast<std::uint8_t>(flags_98 | 0x04U),
        0U,
        0xFFF80000U,
        0xE0ECU,
        0xE0ECU,
        0x0078U,
        kPlayerCanopyEntryAHandler,
        0x001DU,
        *track,
        kPlayerParachuteTickHandler};
}

std::optional<PlayerParachuteTickResult> step_player_parachute_frame(
    std::uint32_t field_30, std::uint32_t field_34, std::uint32_t actor_y_40,
    P2RngState& rng, PlayerInputFilter input, std::uint8_t post_collision_flags_13) noexcept {
    std::uint32_t target_y = 0xFFFF0000U;
    const std::uint32_t y_excess = actor_y_40 - 0x01C00000U;
    if (static_cast<std::int32_t>(y_excess) >= 0) {
        target_y -= arithmetic_shift(y_excess, 5U);
    }
    const std::uint32_t vy_delta = arithmetic_shift(target_y - field_34, 3U);
    const std::uint32_t next_34 = field_34 + vy_delta;
    const auto rng_word = next_p2_rng_word(rng);
    if (!rng_word) {
        return std::nullopt;
    }
    const std::uint32_t d0_rng = (vy_delta & 0xFFFF0000U) | *rng_word;
    const std::uint32_t vx_delta = arithmetic_shift((d0_rng - field_30) - 0x00008000U, 4U);
    const std::uint32_t next_30 = field_30 + vx_delta;

    const PlayerInputResult f = filter_player_input(input);
    const bool jump_pressed = (f.value & 0x20U) != 0U;
    const auto y_hi = static_cast<std::uint16_t>(actor_y_40 >> 16U);
    const bool low_fire = (y_hi < 0x01C0U) && ((f.value & 0x10U) != 0U);
    if (jump_pressed || low_fire) {
        return PlayerParachuteTickResult{
            true, next_30, 0x00020000U, *rng_word, f.value, f.flags_14, f.flags_98,
            f.latched_99, false, kPlayerInvulnEffectHandler, 0x000EU,
            std::uint8_t{2U}, std::nullopt, std::nullopt, std::nullopt,
            kPlayerParachuteDetachEntryHandler};
    }

    if ((post_collision_flags_13 & 0x40U) != 0U) {
        return PlayerParachuteTickResult{
            true, next_30, next_34, *rng_word, f.value, f.flags_14, f.flags_98,
            f.latched_99, true, kPlayerInvulnEffectHandler, 0x000EU,
            std::uint8_t{1U}, std::uint16_t{0x8834U}, std::uint16_t{0x8834U},
            std::nullopt, kPlayerIdleEntryHandler};
    }

    const auto vy_hi = static_cast<std::int16_t>(next_34 >> 16U);
    const std::uint8_t out_76 = (vy_hi >= -1) ? 0xFFU : 0x00U;
    return PlayerParachuteTickResult{
        true, next_30, next_34, *rng_word, f.value, f.flags_14, f.flags_98,
        f.latched_99, true, std::nullopt, std::nullopt, std::nullopt,
        std::nullopt, std::nullopt, out_76, kPlayerOuterPostFrameSkipUpperHandler};
}

std::optional<PlayerParachuteDetachEntry> enter_player_parachute_detach(
    std::span<const std::uint8_t> p1, std::uint8_t group_91, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_animation(p1, 0x0917D4U, group_91, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerParachuteDetachEntry{
        0x000F7714U, *track, 2U, 0U, 0U, kPlayerParachuteDetachTickHandler};
}

std::optional<PlayerParachuteDetachTickResult> step_player_parachute_detach_frame(
    std::span<const std::uint8_t> p2, std::uint32_t field_34,
    std::uint8_t post_collision_flags_13, std::uint32_t current_handler,
    PlayerAnimationVmState vm_state) {
    const std::uint32_t next_34 =
        field_34 + arithmetic_shift(0xFFEA0000U - field_34, 5U);
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const std::uint32_t next_handler =
        ((post_collision_flags_13 & 0x40U) != 0U)
            ? kPlayerJumpLandingHandler
            : current_handler;
    return PlayerParachuteDetachTickResult{
        true, next_34, true, std::move(*vm), next_handler, kPlayerOuterPostFrameHandler};
}

PlayerInitialEntryPrelude initialize_player_entry_prelude(std::uint32_t d0, std::uint16_t slot,
    std::uint8_t flags_14, std::uint8_t field_5b) noexcept {
    return {(d0&0xffff0000U)|slot,0x000f7714U,0x8834U,0x8834U,
        static_cast<std::uint8_t>(flags_14|0x80U),
        static_cast<std::uint8_t>(field_5b|(1U<<(slot&7U)))};
}

std::optional<PlayerInitialEntryPrelude> initialize_player_entry_prelude_in_work_ram(CartridgeRam& ram,
    std::uint32_t actor, std::uint32_t d0) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff90U) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    const auto slot=static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[base+0x6e])<<8)|ram.bytes[base+0x6f]);
    const auto out=initialize_player_entry_prelude(d0,slot,ram.bytes[base+0x14],ram.bytes[base+0x5b]);
    ram.bytes[base+0x14]=out.flags_14;
    ram.bytes[base+0x64]=static_cast<std::uint8_t>(out.field_64>>8); ram.bytes[base+0x65]=static_cast<std::uint8_t>(out.field_64);
    ram.bytes[base+0x1e]=static_cast<std::uint8_t>(out.field_1e>>8); ram.bytes[base+0x1f]=static_cast<std::uint8_t>(out.field_1e);
    for (unsigned i=0;i<4;++i) ram.bytes[base+0x50+i]=static_cast<std::uint8_t>(out.field_50>>(24U-8U*i));
    ram.bytes[base+0x5b]=out.field_5b;
    return out;
}

std::optional<PlayerInitialPreludeAndReset> initialize_player_entry_through_weapon_reset(CartridgeRam& ram,
    std::uint32_t actor, std::uint32_t d0) noexcept {
    auto staged=std::unique_ptr<CartridgeRam>(new(std::nothrow) CartridgeRam(ram));
    if (!staged) return std::nullopt;
    const auto prelude=initialize_player_entry_prelude_in_work_ram(*staged,actor,d0);
    if (!prelude) return std::nullopt;
    const auto reset=reset_player_weapons_in_work_ram(*staged,actor);
    if (!reset) return std::nullopt;
    ram=*staged;
    return PlayerInitialPreludeAndReset{*prelude,*reset};
}

PlayerInitialModeDispatch dispatch_player_initial_mode(std::uint8_t field_9c, std::uint32_t d7,
    std::uint32_t d6, std::uint8_t field_78, std::uint16_t field_7e) noexcept {
    PlayerInitialModeDispatch result{0x0009308cU,field_7e,field_78,0,false};
    if (field_9c!=0) { result.handler=0x00092e00U; return result; }
    switch (static_cast<std::uint16_t>(d7)) {
    case 1: result.handler=0x0009390aU; result.field_78=0xff; result.field_78_write_count=2; break;
    case 2: result.handler=0x00092f0cU; break;
    case 3: result.handler=0x00092e00U; break;
    case 4: result.handler=0x00092dd8U; result.field_7e=static_cast<std::uint16_t>(d6); result.field_7e_written=true; break;
    case 5: result.handler=0x00093092U; break;
    default: break;
    }
    return result;
}

std::optional<PlayerInitialModeDispatch> dispatch_player_initial_mode_in_work_ram(CartridgeRam& ram,
    std::uint32_t actor, std::uint32_t d7, std::uint32_t d6) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff62U) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    const auto word=static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[base+0x7e])<<8)|ram.bytes[base+0x7f]);
    const auto out=dispatch_player_initial_mode(ram.bytes[base+0x9c],d7,d6,ram.bytes[base+0x78],word);
    for (unsigned i=0;i<out.field_78_write_count;++i) ram.bytes[base+0x78]=out.field_78;
    if (out.field_7e_written) {
        ram.bytes[base+0x7e]=static_cast<std::uint8_t>(out.field_7e>>8);
        ram.bytes[base+0x7f]=static_cast<std::uint8_t>(out.field_7e);
    }
    for (unsigned i=0;i<4;++i) ram.bytes[base+i]=static_cast<std::uint8_t>(out.handler>>(24U-8U*i));
    return out;
}

PlayerInitialHeightHandoff plan_player_initial_height_handoff(std::uint16_t actor_y,
    std::uint16_t boundary_y, std::uint16_t limit, bool helper_carry) noexcept {
    const auto difference=static_cast<std::uint16_t>(actor_y-boundary_y);
    return {difference<limit ? difference : limit,0x00002ed6U,0x0009a06aU,
        helper_carry ? 0x0009308cU : 0x00093092U};
}

PlayerInitialDelaySetupHandoffs plan_player_initial_delay_setup_handoffs(std::uint32_t actor,
    std::uint16_t slot_after_refresh, std::uint16_t y_after_refresh,
    std::uint16_t boundary_after_refresh, std::uint16_t field_40_after_first_helper) noexcept {
    return {{0x00002ed6U,0x0009f1e8U,0x00002eaaU,0x0009a062U},slot_after_refresh,
        static_cast<std::uint16_t>(y_after_refresh-boundary_after_refresh),0,
        field_40_after_first_helper,actor+0x28U,0,0x00092e36U};
}

std::optional<std::uint32_t> initialize_player_initial_delay_in_work_ram(CartridgeRam& ram, std::uint32_t actor) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff80U) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    const bool nonzero_slot=ram.bytes[base+0x6e]!=0 || ram.bytes[base+0x6f]!=0;
    ram.bytes[base+0x7e]=0; ram.bytes[base+0x7f]=0;
    if (nonzero_slot) ram.bytes[base+0x7f]=0x0f;
    for (std::size_t i=0x30; i<0x38; ++i) ram.bytes[base+i]=0;
    ram.bytes[base]=0; ram.bytes[base+1]=9; ram.bytes[base+2]=0x2e; ram.bytes[base+3]=0x58;
    return 0x00092e58U;
}

PlayerInitialDelayTick tick_player_initial_delay(std::uint16_t timer_7e) noexcept {
    const auto next=static_cast<std::uint16_t>(timer_7e-1U);
    if (timer_7e!=0) return {next,false,std::nullopt,std::nullopt,std::nullopt,0x00092eecU};
    return {next,true,0x00096658U,0x000022e4U,0x000eU,0x00092e70U};
}

std::optional<PlayerInitialDelayTick> tick_player_initial_delay_in_work_ram(CartridgeRam& ram, std::uint32_t actor) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff80U) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    const auto timer=static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[base+0x7e])<<8)|ram.bytes[base+0x7f]);
    const auto out=tick_player_initial_delay(timer);
    ram.bytes[base+0x7e]=static_cast<std::uint8_t>(out.timer_7e>>8); ram.bytes[base+0x7f]=static_cast<std::uint8_t>(out.timer_7e);
    return out;
}

std::optional<PlayerInitialDelayTick> initialize_and_tick_player_initial_delay_in_work_ram(CartridgeRam& ram,
    std::uint32_t actor) noexcept {
    if (!initialize_player_initial_delay_in_work_ram(ram,actor)) return std::nullopt;
    return tick_player_initial_delay_in_work_ram(ram,actor);
}

std::optional<PlayerInitialDelayExpired> plan_player_initial_delay_expired(std::span<const std::uint8_t> p1,
    std::uint8_t field_91, std::uint8_t field_9c) noexcept {
    PlayerInitialDelayExpired out{field_91==3 ? 0x0009327aU : 0x0009390aU,0x00092eecU,
        0x78,0x8834,0x8834,0,0,field_9c,false,std::nullopt};
    if (field_9c>=6) return out;
    const auto at=static_cast<std::size_t>(0x92ef4U)+4U*field_9c;
    if (at+4U>p1.size()) return std::nullopt;
    const auto handler=be32(p1,at);
    if (handler==0) { out.field_9c=0; out.field_9c_written=true; }
    else out.extra_spawn=PlayerInitialExtraSpawn{handler,0x001013ecU,0x00002344U,0x00002ffaU,0,0,0x001dU};
    return out;
}

std::optional<PlayerInitialDelayExpired> apply_player_initial_delay_expired_in_work_ram(CartridgeRam& ram,
    std::uint32_t actor, std::span<const std::uint8_t> p1) noexcept {
    if (actor<0x100000U || (actor&1U)!=0 || actor>0x10ff62U) return std::nullopt;
    const auto base=static_cast<std::size_t>(actor-0x100000U);
    const auto out=plan_player_initial_delay_expired(p1,ram.bytes[base+0x91],ram.bytes[base+0x9c]);
    if (!out) return std::nullopt;
    const auto put16=[&](std::size_t at,std::uint16_t value) {
        ram.bytes[base+at]=static_cast<std::uint8_t>(value>>8); ram.bytes[base+at+1]=static_cast<std::uint8_t>(value);
    };
    put16(0x82,out->field_82); ram.bytes[base+0x79]=out->field_79; ram.bytes[base+0x78]=out->field_78;
    put16(0x64,out->field_64); put16(0x1e,out->field_1e);
    for (unsigned i=0;i<4;++i) ram.bytes[base+i]=static_cast<std::uint8_t>(out->handler>>(24U-8U*i));
    if (out->field_9c_written) ram.bytes[base+0x9c]=out->field_9c;
    return out;
}

std::optional<PlayerDropSpawnEntry> enter_player_drop_spawn(
    std::span<const std::uint8_t> p1, std::uint32_t entry_address,
    std::uint8_t group_91, std::uint16_t character) noexcept {
    if (entry_address != kPlayerDropSpawnWithInitHandler &&
        entry_address != kPlayerDropSpawnEntryHandler) {
        return std::nullopt;
    }
    const auto track = select_and_init_player_animation(p1, 0x091514U, group_91, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerDropSpawnEntry{
        entry_address == kPlayerDropSpawnWithInitHandler,
        0xFFU,
        0xFFU,
        0U,
        0U,
        0U,
        0U,
        0xE0ECU,
        0xE0ECU,
        *track,
        reset_player_upper_state(),
        kPlayerDropSpawnTickHandler};
}

std::optional<PlayerDropSpawnTickResult> step_player_drop_spawn_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_98,
    std::uint32_t current_handler, PlayerAnimationVmState vm_state) {
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    if (vm->carry) {
        return PlayerDropSpawnTickResult{
            true,
            0x0078U,
            true,
            std::move(*vm),
            kPlayerInvulnEffectHandler,
            std::uint16_t{0x000EU},
            static_cast<std::uint8_t>(flags_98 | 0x04U),
            std::uint16_t{0x8834U},
            std::uint16_t{0x8834U},
            kPlayerCrouchIdlePostFireEntry,
            kPlayerOuterPostFrameHandler};
    }
    return PlayerDropSpawnTickResult{
        true,
        0x0078U,
        true,
        std::move(*vm),
        std::nullopt,
        std::nullopt,
        flags_98,
        std::nullopt,
        std::nullopt,
        current_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerRestorePaletteIdleResult> plan_player_restore_normal_palette_idle(
    std::span<const std::uint8_t> p1, std::uint16_t character,
    std::uint8_t slot_17, std::uint8_t slot_18, std::uint8_t flags_98) noexcept {
    if (character > 3U || p1.size() < 0x090E54U + 8U) {
        return std::nullopt;
    }
    const std::uint16_t palette_id =
        be16(p1, 0x090E54U + static_cast<std::size_t>(character) * 2U);
    return PlayerRestorePaletteIdleResult{
        palette_id,
        slot_17,
        slot_18,
        0U,
        8U,
        static_cast<std::uint8_t>(flags_98 | 0x04U),
        reset_player_upper_state(),
        kPlayerIdleEntryHandler};
}

std::optional<PlayerMummyTransformEntry> enter_player_mummy_transform(
    std::span<const std::uint8_t> p1, std::uint8_t group_91, std::uint16_t character,
    std::uint8_t slot_18, std::uint8_t flags_14, std::uint8_t flags_98,
    bool alloc_0963c0_succeeded) noexcept {
    if (character > 3U || p1.size() < 0x090E8CU + 8U) {
        return std::nullopt;
    }
    const auto track = select_and_init_player_animation(p1, 0x0912D4U, group_91, character);
    if (!track) {
        return std::nullopt;
    }
    const std::uint16_t palette_id =
        be16(p1, 0x090E8CU + static_cast<std::size_t>(character) * 2U);
    return PlayerMummyTransformEntry{
        0U,
        static_cast<std::uint8_t>(flags_14 & 0x7FU),
        static_cast<std::uint8_t>(flags_98 | 0x04U),
        alloc_0963c0_succeeded ? std::uint8_t{0x00U} : std::uint8_t{0xFFU},
        slot_18,
        palette_id,
        reset_player_upper_state(),
        *track,
        kPlayerMummyWrapEffectHandler,
        0U,
        kPlayerMummyTransformTickHandler};
}

std::optional<PlayerMummyTransformTickResult> step_player_mummy_transform_frame(
    std::span<const std::uint8_t> p1, std::span<const std::uint8_t> p2,
    std::uint16_t character, std::uint8_t slot_17, std::uint8_t slot_18,
    std::uint16_t field_82, std::uint8_t flags_98,
    std::uint32_t current_handler, PlayerAnimationVmState vm_state) {
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const auto out_98 = static_cast<std::uint8_t>(flags_98 | 0x04U);
    if (vm->state.actor_bytes[0x5EU] == 0U) {
        return PlayerMummyTransformTickResult{
            static_cast<std::uint16_t>(field_82 | 0x000EU),
            out_98,
            0U,
            0U,
            true,
            std::move(*vm),
            false,
            std::nullopt,
            std::nullopt,
            std::nullopt,
            std::nullopt,
            std::nullopt,
            std::nullopt,
            current_handler,
            kPlayerOuterPostFrameHandler};
    }
    if (character > 3U || p1.size() < 0x090E7CU + 8U) {
        return std::nullopt;
    }
    const std::uint16_t palette_id =
        be16(p1, 0x090E7CU + static_cast<std::size_t>(character) * 2U);
    return PlayerMummyTransformTickResult{
        0x005AU,
        out_98,
        0U,
        0U,
        true,
        std::move(*vm),
        true,
        palette_id,
        slot_17,
        slot_18,
        reset_player_upper_state(),
        kPlayerInvulnEffectHandler,
        std::uint16_t{0x000EU},
        kPlayerMummyIdleEntryHandler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummySimpleEntry> enter_player_mummy_standup(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    return make_mummy_simple_entry(
        p1, 0x0920D4U, character, true, 0U, kPlayerMummyStandupTickHandler);
}

PlayerMummyBridgeTickResult step_player_mummy_standup_frame(PlayerInputFilter input) noexcept {
    const PlayerInputResult f = filter_player_input(input);
    const std::uint32_t target =
        ((f.value & 0x50U) != 0U) ? kPlayerMummyIdleEntryHandler : kPlayerMummyIdleTickHandler;
    return PlayerMummyBridgeTickResult{f.value, f.flags_14, f.flags_98, f.latched_99, target};
}

std::optional<PlayerMummyIdleEntry> enter_player_mummy_idle(
    std::span<const std::uint8_t> p1, std::uint16_t character) noexcept {
    const auto track = select_and_init_player_direct_animation(p1, 0x092004U, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerMummyIdleEntry{0xFFU, 0xFFU, 0U, *track, 0U, kPlayerMummyIdleTickHandler};
}

std::optional<PlayerMummyGroundedFrameResult> step_player_mummy_idle_frame(
    std::span<const std::uint8_t> p2, std::uint8_t flags_13,
    PlayerInputFilter input, PlayerAnimationVmState vm_state) {
    if ((flags_13 & 0x40U) == 0U) {
        return mummy_ungrounded_early(input, kPlayerMummyFallEntryHandler);
    }
    const PlayerInputResult f = filter_player_input(input);
    if ((f.value & 0x0CU) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyWalkEntryHandler);
    }
    if ((f.value & 0x20U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyJumpPrepEntryHandler);
    }
    if ((f.value & 0x02U) != 0U) {
        return mummy_input_early(f, std::nullopt, kPlayerMummyCrouchEntryHandler);
    }
    auto vm = step_player_animation_vm(p2, std::move(vm_state));
    if (!vm) {
        return std::nullopt;
    }
    const std::uint32_t next_handler =
        vm->carry ? kPlayerMummyIdleEntryHandler : kPlayerMummyIdleTickHandler;
    return PlayerMummyGroundedFrameResult{
        f.value, f.flags_14, f.flags_98, f.latched_99, std::nullopt,
        kPlayerMummyIdleTickHandler, true, std::move(*vm), next_handler,
        kPlayerOuterPostFrameHandler};
}

std::optional<PlayerMummyWalkTurnEntry> enter_player_mummy_walk_turn(
    std::span<const std::uint8_t> p1, std::uint8_t flags_13,
    std::uint8_t field_96, std::uint8_t field_90, std::uint16_t character) noexcept {
    const auto flipped = static_cast<std::uint8_t>(flags_13 ^ 0x01U);
    if (field_96 == 2U) {
        return PlayerMummyWalkTurnEntry{
            flipped, kPlayerMummyWalkEntryHandler, std::nullopt, std::nullopt, std::nullopt};
    }
    const std::size_t table_offset = (field_90 != 0U) ? 0x092054U : 0x092044U;
    const auto track = select_and_init_player_direct_animation(p1, table_offset, character);
    if (!track) {
        return std::nullopt;
    }
    return PlayerMummyWalkTurnEntry{
        flipped, kPlayerMummyWalkTurnTickHandler, table_offset, *track,
        reset_player_upper_state()};
}

PlayerMummyBridgeTickResult step_player_mummy_walk_turn_frame(PlayerInputFilter input) noexcept {
    const PlayerInputResult f = filter_player_input(input);
    const std::uint32_t target =
        ((f.value & 0x50U) != 0U) ? kPlayerMummyWalkEntryHandler : kPlayerMummyWalkTickHandler;
    return PlayerMummyBridgeTickResult{f.value, f.flags_14, f.flags_98, f.latched_99, target};
}

PlayerClearSlotToHandgunPlan plan_player_clear_slot_to_handgun(
    std::uint16_t raw_slot, bool actor_active) noexcept {
    const auto slot = static_cast<std::uint8_t>(raw_slot & 1U);
    const std::uint32_t actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
    return PlayerClearSlotToHandgunPlan{
        slot,
        actor_address,
        actor_active,
        actor_active
            ? std::optional<PlayerWeaponClearToHandgunPlan>(plan_player_weapon_clear_to_handgun(slot))
            : std::nullopt};
}

PlayerStageTransitionResetPlan plan_player_stage_transition_reset(
    bool p1_active, std::uint32_t p1_handler, std::uint8_t p1_flags_14,
    bool p2_active, std::uint32_t p2_handler, std::uint8_t p2_flags_14) noexcept {
    const auto plan_slot = [](std::uint32_t actor_address, bool active,
                              std::uint32_t handler, std::uint8_t flags_14) noexcept {
        const bool updated = active && (handler != kPlayerSpawnFreshInitHandler);
        return PlayerStageTransitionSlotPlan{
            actor_address,
            updated,
            updated ? kPlayerSpawnStageRespawnHandler : handler,
            updated ? static_cast<std::uint8_t>(flags_14 | 0x80U) : flags_14,
            0U,
            0U};
    };
    return PlayerStageTransitionResetPlan{
        0x0010C354U,
        0x0100U,
        plan_slot(0x00101494U, p1_active, p1_handler, p1_flags_14),
        plan_slot(0x0010153CU, p2_active, p2_handler, p2_flags_14)};
}

bool is_player_stage_respawn_pending(std::uint32_t handler) noexcept {
    return handler == kPlayerSpawnStageRespawnHandler;
}

std::uint16_t normalize_player_spawn_floor_y(std::uint16_t value) noexcept {
    return (static_cast<std::int16_t>(value) < 0) ? std::uint16_t{0x0100U} : value;
}

std::uint16_t read_player_spawn_floor_y(std::uint16_t word_10c354) noexcept {
    return word_10c354;
}

std::optional<PlayerSlotCounterUpdate> increment_player_slot_counter(
    std::uint16_t slot, std::uint8_t current_value) noexcept {
    if (slot >= 2U) {
        return std::nullopt;
    }
    return PlayerSlotCounterUpdate{
        static_cast<std::uint8_t>(slot),
        0x0010C340U + static_cast<std::uint32_t>(slot),
        static_cast<std::uint8_t>(current_value + 1U)};
}

std::optional<PlayerSlotCounterUpdate> decrement_player_slot_counter(
    std::uint16_t slot, std::uint8_t current_value) noexcept {
    if (slot >= 2U) {
        return std::nullopt;
    }
    const auto out_value = (current_value == 0U)
        ? std::uint8_t{0U}
        : static_cast<std::uint8_t>(current_value - 1U);
    return PlayerSlotCounterUpdate{
        static_cast<std::uint8_t>(slot),
        0x0010C340U + static_cast<std::uint32_t>(slot),
        out_value};
}

std::optional<PlayerSpawnInitEntry> enter_player_spawn_init(
    std::uint32_t entry_address, std::uint16_t slot_6e,
    std::uint8_t flags_13, std::uint8_t flags_14, std::uint8_t field_5b) noexcept {
    if (entry_address != kPlayerSpawnFreshInitHandler &&
        entry_address != kPlayerSpawnStageRespawnHandler) {
        return std::nullopt;
    }
    const bool fresh = (entry_address == kPlayerSpawnFreshInitHandler);
    const auto out_5b = fresh
        ? static_cast<std::uint8_t>(field_5b | static_cast<std::uint8_t>(1U << (slot_6e & 7U)))
        : field_5b;
    return PlayerSpawnInitEntry{
        fresh,
        static_cast<std::uint8_t>(flags_13 & ~0x01U),
        static_cast<std::uint8_t>(flags_14 | 0x80U),
        out_5b,
        0U,
        0U,
        fresh ? std::optional<std::uint16_t>(std::uint16_t{0x8834U}) : std::nullopt,
        fresh ? std::optional<std::uint16_t>(std::uint16_t{0x8834U}) : std::nullopt,
        fresh ? std::optional<std::uint32_t>(0x000F7714U) : std::nullopt,
        fresh,
        true,
        true,
        kPlayerSpawnWaitDispatchHandler};
}

std::optional<PlayerSpawnWaitDispatchResult> step_player_spawn_wait_dispatch(
    std::span<const std::uint8_t> p1, std::uint8_t byte_10c312, bool call_098c3a_carry,
    std::uint8_t group_91, std::uint16_t character, std::uint8_t field_17,
    std::uint8_t flags_14, std::uint8_t returned_field_9c,
    std::uint16_t spawn_mode_d7, std::uint16_t spawn_param_d6) noexcept {
    if (byte_10c312 != 0U || !call_098c3a_carry) {
        return PlayerSpawnWaitDispatchResult{
            true, false, std::nullopt, 0U, 0U, flags_14, 0U,
            std::nullopt, std::nullopt, std::nullopt, kPlayerSpawnWaitDispatchHandler};
    }
    if (character > 3U || p1.size() < 0x090E7CU + 8U) {
        return std::nullopt;
    }
    const std::size_t table = (group_91 == 3U) ? 0x090E7CU : 0x090E54U;
    const std::uint16_t palette_id =
        be16(p1, table + static_cast<std::size_t>(character) * 2U);
    const auto out_14 = static_cast<std::uint8_t>(flags_14 & 0x7FU);
    std::optional<std::uint8_t> field_78;
    std::optional<std::uint16_t> field_7e;
    std::uint32_t next_handler = kPlayerDropSpawnWithInitHandler;
    if (returned_field_9c != 0U) {
        next_handler = kPlayerVehicleSpawnEntryHandler;
    } else if (spawn_mode_d7 == 2U) {
        next_handler = kPlayerParachuteEntryHandler;
    } else if (spawn_mode_d7 == 1U) {
        field_78 = 0xFFU;
        next_handler = kPlayerIdleEntryHandler;
    } else if (spawn_mode_d7 == 3U) {
        next_handler = kPlayerVehicleSpawnEntryHandler;
    } else if (spawn_mode_d7 == 4U) {
        field_7e = spawn_param_d6;
        next_handler = kPlayerSpawnFloorProbeHandler;
    } else if (spawn_mode_d7 == 5U) {
        next_handler = kPlayerDropSpawnEntryHandler;
    }
    return PlayerSpawnWaitDispatchResult{
        false,
        true,
        palette_id,
        3U,
        field_17,
        out_14,
        returned_field_9c,
        reset_player_upper_state(),
        field_78,
        field_7e,
        next_handler};
}

PlayerSpawnFloorProbeResult step_player_spawn_floor_probe(
    std::uint16_t actor_y_40, std::uint16_t word_10c354, std::uint16_t field_7e,
    bool probe_09a06a_carry) noexcept {
    const auto diff = static_cast<std::uint16_t>(actor_y_40 - word_10c354);
    const std::uint16_t probe = (diff < field_7e) ? diff : field_7e;
    const std::uint32_t target = probe_09a06a_carry
        ? kPlayerDropSpawnWithInitHandler
        : kPlayerDropSpawnEntryHandler;
    return PlayerSpawnFloorProbeResult{true, probe, target};
}

PlayerVehicleSpawnEntry enter_player_vehicle_spawn(
    std::uint16_t slot_6e, std::uint16_t actor_x_3c, std::uint16_t word_10e77e,
    std::uint16_t actor_y_40) noexcept {
    return PlayerVehicleSpawnEntry{
        true,
        static_cast<std::uint16_t>(actor_x_3c - word_10e77e),
        actor_y_40,
        true,
        (slot_6e == 0U) ? std::uint16_t{0U} : std::uint16_t{15U},
        0U,
        0U,
        kPlayerVehicleSpawnTickHandler};
}

std::optional<PlayerVehicleSpawnTickResult> step_player_vehicle_spawn_frame(
    std::span<const std::uint8_t> p1, std::uint16_t field_7e,
    std::uint8_t group_91, std::uint8_t field_9c, std::uint32_t current_handler) noexcept {
    const bool underflow = (field_7e == 0U);
    const auto out_7e = static_cast<std::uint16_t>(field_7e - 1U);
    if (!underflow) {
        return PlayerVehicleSpawnTickResult{
            out_7e, false, std::nullopt, std::nullopt, std::nullopt,
            std::nullopt, std::nullopt, std::nullopt, std::nullopt,
            field_9c, std::nullopt, std::nullopt, std::nullopt, true, current_handler};
    }
    const std::uint32_t next_handler =
        (group_91 == 3U) ? kPlayerMummyIdleEntryHandler : kPlayerIdleEntryHandler;
    std::uint8_t out_9c = field_9c;
    std::optional<std::uint32_t> veh_handler, veh_a1;
    std::optional<std::uint16_t> veh_type;
    if (field_9c < 6U) {
        if (p1.size() < kPlayerSpawnVehicleTableOffset + 24U) {
            return std::nullopt;
        }
        const std::uint32_t entry =
            be32(p1, kPlayerSpawnVehicleTableOffset + static_cast<std::size_t>(field_9c) * 4U);
        if (entry == 0U) {
            out_9c = 0U;
        } else {
            veh_handler = entry;
            veh_type = std::uint16_t{0x001DU};
            veh_a1 = 0x001013ECU;
        }
    }
    return PlayerVehicleSpawnTickResult{
        out_7e,
        true,
        kPlayerInvulnEffectHandler,
        std::uint16_t{0x000EU},
        std::uint16_t{0x0078U},
        std::uint8_t{0U},
        std::uint8_t{0U},
        std::uint16_t{0x8834U},
        std::uint16_t{0x8834U},
        out_9c,
        veh_handler,
        veh_type,
        veh_a1,
        true,
        next_handler};
}

std::optional<PlayerWeaponPickupPlan> plan_player_weapon_pickup(
    std::span<const std::uint8_t> p1, std::uint16_t slot, std::uint16_t weapon_id,
    bool actor_active, std::uint8_t group_91, std::uint8_t prev_weapon,
    std::uint16_t prev_ammo) noexcept {
    if (slot >= 2U || weapon_id >= 5U || p1.size() < kPlayerWeaponVoiceIdTableOffset + 10U) {
        return std::nullopt;
    }
    const std::uint32_t actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
    if (!actor_active) {
        return PlayerWeaponPickupPlan{
            false, static_cast<std::uint8_t>(slot), actor_address,
            false, std::nullopt, std::nullopt, std::nullopt, false, std::nullopt, std::nullopt};
    }
    if (group_91 == 3U) {
        return PlayerWeaponPickupPlan{
            false, static_cast<std::uint8_t>(slot), actor_address,
            true, std::nullopt, std::nullopt, std::nullopt, false, std::nullopt, std::nullopt};
    }
    const std::uint8_t shot_cap = p1[kPlayerWeaponShotCapTableOffset + weapon_id];
    const std::uint16_t voice_id =
        be16(p1, kPlayerWeaponVoiceIdTableOffset + static_cast<std::size_t>(weapon_id) * 2U);
    const auto w_byte = static_cast<std::uint8_t>(weapon_id);
    const bool new_weapon = (prev_weapon != w_byte);
    std::uint16_t out_ammo = 0U;
    if (new_weapon) {
        out_ammo = be16(p1, kPlayerWeaponInitAmmoTableOffset + static_cast<std::size_t>(weapon_id) * 2U);
    } else {
        const auto add_ammo =
            be16(p1, kPlayerWeaponAddAmmoTableOffset + static_cast<std::size_t>(weapon_id) * 2U);
        const auto sum = static_cast<std::uint16_t>(prev_ammo + add_ammo);
        out_ammo = (sum < 0x03E8U) ? sum : std::uint16_t{0x03E7U};
    }
    return PlayerWeaponPickupPlan{
        true,
        static_cast<std::uint8_t>(slot),
        actor_address,
        true,
        std::uint8_t{1U},
        w_byte,
        shot_cap,
        new_weapon,
        out_ammo,
        voice_id};
}

PlayerSetAllInvulnPlan plan_player_set_all_invuln_timer(
    bool force_max_09253e, std::uint16_t timer,
    bool p1_active, std::uint16_t p1_field_82, std::uint8_t p1_flags_14, std::uint8_t p1_flags_98,
    bool p2_active, std::uint16_t p2_field_82, std::uint8_t p2_flags_14, std::uint8_t p2_flags_98) noexcept {
    const std::uint16_t requested = force_max_09253e ? std::uint16_t{0xFFFFU} : timer;
    const auto plan_slot = [requested](std::uint32_t addr, bool active,
                                       std::uint16_t cur_82, std::uint8_t f14, std::uint8_t f98) noexcept {
        const bool updated = active && (requested >= cur_82);
        return PlayerInvulnSlotUpdate{
            addr,
            updated,
            updated ? requested : cur_82,
            updated ? static_cast<std::uint8_t>(f14 | 0x40U) : f14,
            updated ? static_cast<std::uint8_t>(f98 & ~0x04U) : f98};
    };
    return PlayerSetAllInvulnPlan{
        requested,
        plan_slot(0x00101494U, p1_active, p1_field_82, p1_flags_14, p1_flags_98),
        plan_slot(0x0010153CU, p2_active, p2_field_82, p2_flags_14, p2_flags_98)};
}

PlayerSetAllVictoryPlan plan_player_set_all_victory_state(
    bool p1_active, bool p2_active) noexcept {
    const auto plan_slot = [](std::uint32_t addr, bool active) noexcept {
        return PlayerVictorySlotUpdate{
            addr,
            active,
            active ? std::uint8_t{0xFFU} : std::uint8_t{0U},
            active ? std::uint8_t{6U} : std::uint8_t{0U}};
    };
    return PlayerSetAllVictoryPlan{
        plan_slot(0x00101494U, p1_active),
        plan_slot(0x0010153CU, p2_active)};
}

PlayerGrenadeTypePickupPlan plan_player_grenade_type_pickup(
    std::uint16_t raw_slot, std::uint8_t grenade_type,
    bool vehicle_0d41a8_carry, std::uint8_t current_type) noexcept {
    const auto slot = static_cast<std::uint8_t>(raw_slot & 1U);
    const std::uint32_t addr = 0x0010C34AU + static_cast<std::uint32_t>(slot);
    if (vehicle_0d41a8_carry) {
        return PlayerGrenadeTypePickupPlan{true, true, false, slot, addr, false, current_type};
    }
    if (grenade_type != 1U && grenade_type != 2U) {
        return PlayerGrenadeTypePickupPlan{false, false, false, slot, addr, false, current_type};
    }
    const bool changed = (current_type != grenade_type);
    return PlayerGrenadeTypePickupPlan{
        changed, false, true, slot, addr, changed, changed ? grenade_type : current_type};
}

PlayerAmmoBoxPickupPlan plan_player_ammo_box_pickup(
    std::uint16_t raw_slot, std::uint8_t current_weapon,
    std::uint16_t current_ammo, std::uint16_t add_amount) noexcept {
    const auto slot = static_cast<std::uint8_t>(raw_slot & 1U);
    const std::uint32_t addr = 0x0010C34CU + static_cast<std::uint32_t>(slot) * 2U;
    if (current_weapon >= 5U || current_ammo >= 0x03E7U) {
        return PlayerAmmoBoxPickupPlan{false, slot, addr, current_ammo, std::nullopt};
    }
    const auto sum = static_cast<std::uint16_t>(current_ammo + add_amount);
    const std::uint16_t out = (sum < 0x03E8U) ? sum : std::uint16_t{0x03E7U};
    return PlayerAmmoBoxPickupPlan{true, slot, addr, out, kPlayerPickupReloadSoundId};
}

PlayerGrenadeAmmoPickupPlan plan_player_grenade_ammo_pickup(
    std::uint8_t slot_byte, bool actor_active, std::uint16_t actor_slot_6e,
    std::uint16_t add_amount, std::uint8_t vehicle_0d41a8_d1,
    std::uint8_t current_grenades, std::uint8_t current_grenade_type) noexcept {
    const std::uint32_t actor_address = (slot_byte == 0U) ? 0x00101494U : 0x0010153CU;
    if (!actor_active) {
        return PlayerGrenadeAmmoPickupPlan{
            false, actor_address, false, false, 0U, current_grenades, 0U, std::nullopt};
    }
    if (vehicle_0d41a8_d1 != 0U) {
        return PlayerGrenadeAmmoPickupPlan{
            true, actor_address, true, false, 0U,
            current_grenades, vehicle_0d41a8_d1, kPlayerPickupReloadSoundId};
    }
    const std::uint32_t grenade_address = 0x0010C348U + static_cast<std::uint32_t>(actor_slot_6e);
    if (current_grenades >= 0x63U) {
        return PlayerGrenadeAmmoPickupPlan{
            false, actor_address, true, false, grenade_address,
            current_grenades, 0U, std::nullopt};
    }
    const auto sum = static_cast<std::uint8_t>((add_amount & 0xFFU) + current_grenades);
    const std::uint8_t out = (sum < 0x64U) ? sum : std::uint8_t{0x63U};
    return PlayerGrenadeAmmoPickupPlan{
        true, actor_address, true, true, grenade_address,
        out, current_grenade_type, kPlayerPickupReloadSoundId};
}

std::uint32_t player_pickup_vehicle_jump_target() noexcept {
    return kPlayerPickupVehicleJumpTarget;
}

PlayerFoodPickupPlan plan_player_food_pickup(
    std::uint16_t raw_slot, std::uint8_t flags_98, std::uint16_t word_10c31e,
    std::uint16_t current_fatness) noexcept {
    const auto slot = static_cast<std::uint8_t>(raw_slot & 1U);
    const std::uint32_t actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
    const auto out_98 = static_cast<std::uint8_t>(flags_98 | 0x10U);
    const std::uint32_t fat_addr = 0x0010C350U + static_cast<std::uint32_t>(slot) * 2U;
    if (word_10c31e != 3U) {
        return PlayerFoodPickupPlan{
            slot, actor_address, out_98, false, fat_addr, current_fatness, std::nullopt};
    }
    const auto next_fat = static_cast<std::uint16_t>(current_fatness + 0x0100U);
    return PlayerFoodPickupPlan{
        slot,
        actor_address,
        out_98,
        true,
        fat_addr,
        next_fat,
        (next_fat >= 0x0780U) ? std::optional<std::uint8_t>(std::uint8_t{2U}) : std::nullopt};
}

PlayerForceFatStatePlan plan_player_force_fat_state(
    std::uint8_t slot_byte, bool actor_active, std::uint8_t group_91) noexcept {
    const std::uint32_t actor_address = (slot_byte == 0U) ? 0x00101494U : 0x0010153CU;
    const bool write = actor_active && group_91 != 2U && group_91 != 3U;
    return PlayerForceFatStatePlan{
        write, actor_address, write, write ? std::uint8_t{2U} : group_91};
}

PlayerDietMedicinePickupPlan plan_player_diet_medicine_pickup(
    std::uint16_t raw_slot, bool actor_active, std::uint8_t group_91) noexcept {
    const auto slot = static_cast<std::uint8_t>(raw_slot & 1U);
    const std::uint32_t actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
    const std::uint32_t fat_addr = 0x0010C350U + static_cast<std::uint32_t>(slot) * 2U;
    const bool ok = actor_active && group_91 == 2U;
    return PlayerDietMedicinePickupPlan{ok, slot, actor_address, ok, fat_addr};
}

PlayerMummyCurePickupPlan plan_player_mummy_cure_pickup(
    std::uint8_t slot_byte, bool actor_active, std::uint8_t group_91) noexcept {
    const std::uint32_t actor_address = (slot_byte == 0U) ? 0x00101494U : 0x0010153CU;
    const bool ok = actor_active && group_91 == 3U;
    return PlayerMummyCurePickupPlan{ok, actor_address, ok};
}

PlayerVehicleOrAirborneQueryResult query_player_vehicle_or_airborne_falling(
    const PlayerVehicleOrAirborneQueryState& state) noexcept {
    if (state.precheck_carry_set) {
        return PlayerVehicleOrAirborneQueryResult{0U, -1, false};
    }
    const std::uint32_t actor_address = (state.slot_byte == 0U) ? 0x00101494U : 0x0010153CU;
    if (!state.actor_active || (state.flags_14 & 0x80U) != 0U) {
        return PlayerVehicleOrAirborneQueryResult{actor_address, -1, false};
    }
    if (state.field_9c != 0U) {
        return PlayerVehicleOrAirborneQueryResult{
            actor_address, static_cast<std::int8_t>(state.field_9c), true};
    }
    if (state.state_group_91 == 3U || state.velocity_y_34 >= 0 || (state.flags_13 & 0x40U) != 0U) {
        return PlayerVehicleOrAirborneQueryResult{actor_address, -1, false};
    }
    return PlayerVehicleOrAirborneQueryResult{actor_address, 0, true};
}

PlayerStateGroupQueryResult read_player_state_group(
    std::uint8_t slot_byte,
    std::uint8_t p1_state_group_91,
    std::uint8_t p2_state_group_91) noexcept {
    if (slot_byte == 0U) {
        return PlayerStateGroupQueryResult{0x00101494U, p1_state_group_91};
    }
    return PlayerStateGroupQueryResult{0x0010153CU, p2_state_group_91};
}

PlayerInvulnBlinkQueryResult query_player_invuln_blink_flags(
    const PlayerInvulnBlinkQueryState& state) noexcept {
    const std::uint16_t slot = static_cast<std::uint16_t>(state.slot_word & 1U);
    const std::uint32_t actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
    if (!state.actor_active || (state.flags_14 & 0x80U) != 0U) {
        return PlayerInvulnBlinkQueryResult{actor_address, 0U, 0U, 0U};
    }
    const std::uint8_t d1 = (state.invuln_timer_82 != 0U) ? 0xFFU : 0U;
    const std::uint8_t d2 = ((state.flags_98 & 0x04U) != 0U) ? 0xFFU : 0U;
    const std::uint8_t d3 =
        (state.invuln_timer_82 >= 0x0010U && (state.invuln_timer_82 & 1U) != 0U) ? 0xFFU : 0U;
    return PlayerInvulnBlinkQueryResult{actor_address, d1, d2, d3};
}

PlayerWeaponIdIndexedResult read_player_weapon_id_indexed(
    std::uint16_t slot_word,
    std::uint8_t byte_10c346,
    std::uint8_t byte_10c348) noexcept {
    const std::uint16_t slot = static_cast<std::uint16_t>(slot_word & 1U);
    const std::uint32_t ram_address = 0x0010C346U + static_cast<std::uint32_t>(slot) * 2U;
    const std::uint8_t weapon_id = (slot == 0U) ? byte_10c346 : byte_10c348;
    return PlayerWeaponIdIndexedResult{slot, ram_address, weapon_id};
}

PlayerAimAngleResult compute_player_aim_angle(const PlayerAimAngleState& state) noexcept {
    const std::uint32_t actor_address = (state.slot_byte == 0U) ? 0x00101494U : 0x0010153CU;
    std::uint8_t angle = 0U;
    if (state.field_8e != 0xFFU && state.vertical_aim_90 != 0) {
        angle = (state.vertical_aim_90 > 0) ? 0x3CU : 0xC4U;
    }
    if ((state.flags_13 & 0x01U) != 0U) {
        const auto shifted = static_cast<std::uint8_t>(angle - 0x40U);
        const auto negated = static_cast<std::uint8_t>(-static_cast<std::int8_t>(shifted));
        angle = static_cast<std::uint8_t>(negated + 0x40U);
    }
    return PlayerAimAngleResult{actor_address, angle};
}

PlayerMeleeTargetQueryResult query_player_melee_target_eligible(
    const PlayerMeleeTargetQueryState& state) noexcept {
    const std::uint16_t slot = static_cast<std::uint16_t>(state.slot_word & 1U);
    const std::uint32_t actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
    const bool facing_left = (state.flags_13 & 0x01U) != 0U;
    const bool expected_left = (state.expected_facing_d1 != 0U);
    if (!state.actor_active ||
        (facing_left != expected_left) ||
        (state.flags_14 & 0x80U) != 0U ||
        (state.flags_13 & 0x40U) == 0U ||
        state.state_group_91 == 3U ||
        state.state_group_91 == 2U) {
        return PlayerMeleeTargetQueryResult{actor_address, 0U, -1, false};
    }
    const std::uint32_t mask_address = player_slot_mask_address(slot);
    if (state.slot_mask_word == 0U || (state.slot_mask_word & 0xFFEFU) != 0U) {
        return PlayerMeleeTargetQueryResult{actor_address, mask_address, -1, false};
    }
    return PlayerMeleeTargetQueryResult{actor_address, mask_address, 0, true};
}

PlayerHudAmmoQueryResult query_player_hud_ammo(const PlayerHudAmmoQueryState& state) noexcept {
    if (state.vehicle_state_d0 == 0U || state.vehicle_state_d0 == 5U) {
        const auto doubled = static_cast<std::int16_t>(static_cast<std::uint16_t>(state.slot_word << 1U));
        const auto ammo_ram_address = static_cast<std::uint32_t>(
            static_cast<std::int32_t>(0x0010C34CU) + static_cast<std::int32_t>(doubled));
        return PlayerHudAmmoQueryResult{true, ammo_ram_address, state.player_ammo_word};
    }
    return PlayerHudAmmoQueryResult{false, 0U, 0xFFFFU};
}

PlayerDirectGrenadeInfoResult read_player_direct_grenade_info(
    std::uint16_t slot_word,
    std::uint8_t grenade_count,
    std::uint8_t grenade_type) noexcept {
    const std::uint16_t slot = static_cast<std::uint16_t>(slot_word & 1U);
    return PlayerDirectGrenadeInfoResult{
        slot,
        0x0010C348U + static_cast<std::uint32_t>(slot),
        0x0010C34AU + static_cast<std::uint32_t>(slot),
        grenade_count,
        grenade_type};
}

PlayerHudGrenadeQueryResult query_player_hud_grenade_info(
    const PlayerHudGrenadeQueryState& state) noexcept {
    const std::uint16_t slot = static_cast<std::uint16_t>(state.slot_word & 1U);
    if (state.vehicle_state_d0 == 0U || state.vehicle_state_d0 == 2U || state.vehicle_state_d0 == 5U) {
        const auto direct = read_player_direct_grenade_info(
            slot, state.player_grenade_count, state.player_grenade_type);
        return PlayerHudGrenadeQueryResult{
            true, false, 0U, 0U, direct.grenade_count_d0, direct.grenade_type_d1, direct};
    }
    if (state.vehicle_state_d0 == 1U) {
        const std::uint32_t mask_address = player_slot_mask_address(slot);
        if ((state.slot_mask_word & 0x0002U) != 0U) {
            const std::uint32_t actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
            if ((state.flags_13 & 0x40U) != 0U) {
                const auto direct = read_player_direct_grenade_info(
                    slot, state.player_grenade_count, state.player_grenade_type);
                return PlayerHudGrenadeQueryResult{
                    true, true, mask_address, actor_address,
                    direct.grenade_count_d0, direct.grenade_type_d1, direct};
            }
            return PlayerHudGrenadeQueryResult{
                false, true, mask_address, actor_address,
                state.vehicle_bombs_d1, state.vehicle_bomb_type_d2, std::nullopt};
        }
        return PlayerHudGrenadeQueryResult{
            false, true, mask_address, 0U,
            state.vehicle_bombs_d1, state.vehicle_bomb_type_d2, std::nullopt};
    }
    return PlayerHudGrenadeQueryResult{
        false, false, 0U, 0U,
        state.vehicle_bombs_d1, state.vehicle_bomb_type_d2, std::nullopt};
}

PlayerShotCapCheckResult check_player_shot_cap_two(
    std::uint16_t slot_word,
    std::uint16_t index_d7,
    std::uint8_t shot_count_byte) noexcept {
    const std::uint16_t masked_slot = static_cast<std::uint16_t>(slot_word & 1U);
    const auto counter_address = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(0x0010C340U) +
        static_cast<std::int32_t>(static_cast<std::int16_t>(index_d7)));
    return PlayerShotCapCheckResult{
        masked_slot,
        counter_address,
        shot_count_byte < 2U,
        shot_count_byte == 2U};
}

PlayerGrenadeChildSpawnPlan plan_player_consume_and_spawn_grenade_child(
    const PlayerGrenadeChildSpawnState& state) noexcept {
    const std::uint16_t slot = static_cast<std::uint16_t>(state.slot_word & 1U);
    const std::uint32_t grenade_ram_address = 0x0010C348U + static_cast<std::uint32_t>(slot);
    bool decremented = false;
    std::uint8_t next_count = state.grenade_count;
    if ((state.flags_10f001 & kPlayerInfiniteGrenadesBitMask) == 0U) {
        if (state.grenade_count == 0U) {
            return PlayerGrenadeChildSpawnPlan{
                false, false, slot, grenade_ram_address, 0U,
                0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U};
        }
        decremented = true;
        next_count = static_cast<std::uint8_t>(state.grenade_count - 1U);
    }
    const std::uint32_t player_actor_address = (slot == 0U) ? 0x00101494U : 0x0010153CU;
    const std::uint32_t child_routine =
        (state.state_group_91 == 2U) ? kPlayerGrenadeFatChildRoutineAddress
                                     : kPlayerGrenadeNormalChildRoutineAddress;
    return PlayerGrenadeChildSpawnPlan{
        true,
        decremented,
        slot,
        grenade_ram_address,
        next_count,
        player_actor_address,
        child_routine,
        kPlayerGrenadeChildSpawnArg,
        kPlayerGrenadeChildSpawnAnchorAddress,
        state.caller_field_5b,
        slot,
        0U,
        kPlayerGrenadeChildTailJumpAddress};
}

PlayerMummyWrapFxEntryPlan plan_player_mummy_wrap_fx_entry() noexcept {
    return PlayerMummyWrapFxEntryPlan{
        kPlayerMummyWrapFxPaletteId,
        0U,
        kPlayerMummyWrapFxAnimScript,
        0x0100U,
        0U,
        kPlayerMummyWrapFxAlignRoutine,
        kPlayerMummyWrapFxSoundId,
        kPlayerMummyWrapFxTickHandler};
}

PlayerMummyWrapFxTickResult step_player_mummy_wrap_fx_frame(
    const PlayerMummyWrapFxTickState& state) noexcept {
    return PlayerMummyWrapFxTickResult{
        state.parent_field_1e,
        state.self_field_5e,
        true,
        state.anim_vm_carry,
        state.anim_vm_carry ? 0x000023B0U : 0U};
}

PlayerLandingDustFxEntryPlan plan_player_landing_dust_fx_entry() noexcept {
    return PlayerLandingDustFxEntryPlan{
        kPlayerLandingDustFxAnimScript,
        0x0100U,
        kPlayerLandingDustFxPaletteId,
        0U,
        kPlayerLandingDustFxTickHandler};
}

PlayerLandingDustFxTickResult step_player_landing_dust_fx_frame(
    std::uint16_t parent_field_1e, bool anim_vm_carry) noexcept {
    return PlayerLandingDustFxTickResult{
        static_cast<std::uint16_t>(parent_field_1e - 1U),
        true,
        anim_vm_carry,
        anim_vm_carry ? 0x000023B0U : 0U};
}

std::optional<PlayerDebrisFxEntryPlan> plan_player_debris_fx_entry(
    std::span<const std::uint8_t> p1,
    std::uint16_t field_6c_word,
    std::uint8_t flags_13,
    std::int32_t initial_velocity_x_30,
    std::int32_t initial_velocity_y_34) noexcept {
    const auto anim_offset =
        static_cast<std::int32_t>(kPlayerDebrisFxAnimTable) +
        static_cast<std::int32_t>(static_cast<std::int16_t>(static_cast<std::uint16_t>(field_6c_word << 2U)));
    const auto pal_offset =
        static_cast<std::int32_t>(kPlayerDebrisFxPaletteTable) +
        static_cast<std::int32_t>(static_cast<std::int16_t>(static_cast<std::uint16_t>(field_6c_word << 1U)));
    if (anim_offset < 0 || pal_offset < 0 ||
        static_cast<std::size_t>(anim_offset) + 4U > p1.size() ||
        static_cast<std::size_t>(pal_offset) + 2U > p1.size()) {
        return std::nullopt;
    }
    const auto anim_script_a1 = be32(p1, static_cast<std::size_t>(anim_offset));
    const auto palette_id = be16(p1, static_cast<std::size_t>(pal_offset));
    const std::uint16_t vy_hi = 0x0004U;
    const std::uint16_t vx_hi =
        ((flags_13 & 0x01U) != 0U) ? static_cast<std::uint16_t>(0xFFFCU) : static_cast<std::uint16_t>(0x0004U);
    const auto out_vx = static_cast<std::int32_t>(
        (static_cast<std::uint32_t>(vx_hi) << 16U) |
        (static_cast<std::uint32_t>(initial_velocity_x_30) & 0x0000FFFFU));
    const auto out_vy = static_cast<std::int32_t>(
        (static_cast<std::uint32_t>(vy_hi) << 16U) |
        (static_cast<std::uint32_t>(initial_velocity_y_34) & 0x0000FFFFU));
    return PlayerDebrisFxEntryPlan{
        anim_script_a1,
        0x0100U,
        palette_id,
        0U,
        out_vx,
        out_vy,
        1U,
        kPlayerDebrisFxTickHandler};
}

PlayerDebrisFxTickResult step_player_debris_fx_frame(
    const PlayerDebrisFxTickState& state) noexcept {
    const auto eased_vx = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(state.velocity_x_30) -
        static_cast<std::uint32_t>(state.velocity_x_30 >> 4));
    const auto vy_diff = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(kPlayerDebrisFxTerminalVy) -
        static_cast<std::uint32_t>(state.velocity_y_34));
    const auto eased_vy = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(state.velocity_y_34) +
        static_cast<std::uint32_t>(vy_diff >> 4));
    std::int32_t out_vy = eased_vy;
    std::uint8_t out_bounce = state.bounce_count_7e;
    bool bounced = false;
    if ((state.post_collision_flags_13 & 0x40U) != 0U) {
        const bool borrow = (out_bounce == 0U);
        out_bounce = static_cast<std::uint8_t>(out_bounce - 1U);
        if (borrow) {
            return PlayerDebrisFxTickResult{
                eased_vx,
                eased_vy,
                eased_vy,
                out_bounce,
                false,
                false,
                true,
                0x000023B0U};
        }
        bounced = true;
        out_vy = static_cast<std::int32_t>(0U - static_cast<std::uint32_t>(eased_vy));
    }
    const auto y_diff = static_cast<std::int16_t>(
        static_cast<std::uint16_t>(state.post_collision_y_40 - 0x0100U));
    const bool despawns = (y_diff < 0);
    return PlayerDebrisFxTickResult{
        eased_vx,
        eased_vy,
        out_vy,
        out_bounce,
        bounced,
        true,
        despawns,
        despawns ? 0x000023B0U : 0U};
}

PlayerIndicatorArrowFxEntryPlan plan_player_indicator_arrow_fx_entry(
    std::uint16_t parent_slot_6e) noexcept {
    if (parent_slot_6e == 0U) {
        return PlayerIndicatorArrowFxEntryPlan{
            0xFFFEU,
            0xFFFEU,
            kPlayerIndicatorArrowP1PaletteId,
            0U,
            kPlayerIndicatorArrowP1AnimScript,
            0x0100U,
            kPlayerIndicatorArrowWaitHandler};
    }
    return PlayerIndicatorArrowFxEntryPlan{
        0xFFFEU,
        0xFFFEU,
        kPlayerIndicatorArrowP2PaletteId,
        0U,
        kPlayerIndicatorArrowP2AnimScript,
        0x0100U,
        kPlayerIndicatorArrowWaitHandler};
}

PlayerIndicatorArrowFxWaitResult step_player_indicator_arrow_fx_wait_grounded(
    std::uint8_t parent_flags_13) noexcept {
    const bool grounded = (parent_flags_13 & 0x40U) != 0U;
    return PlayerIndicatorArrowFxWaitResult{
        grounded,
        grounded,
        grounded ? kPlayerIndicatorArrowTickHandler : kPlayerIndicatorArrowWaitHandler};
}

PlayerIndicatorArrowFxTickResult step_player_indicator_arrow_fx_frame(
    std::uint16_t parent_x_3c, std::uint16_t parent_y_40, bool anim_vm_carry) noexcept {
    return PlayerIndicatorArrowFxTickResult{
        kPlayerIndicatorArrowHelperRoutine,
        parent_x_3c,
        parent_y_40,
        anim_vm_carry,
        anim_vm_carry ? 0x000023B0U : 0U};
}

} // namespace mslug2::recomp
