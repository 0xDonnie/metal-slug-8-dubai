#pragma once
#include "support.h"
#include <memory>

// A small synthetic cartridge for actor tests: ROMs that are zero except for what a case writes, an object list with free
// slots, dead players, empty combat pools and one terrain grid. An all-zero animation script holds its first frame.
struct World {
    std::unique_ptr<CartridgeRam> memory = std::make_unique<CartridgeRam>();
    std::vector<std::uint8_t> p1 = std::vector<std::uint8_t>(0x100000U, 0U), p2 = std::vector<std::uint8_t>(0x200000U, 0U);
    static constexpr std::uint8_t kFlatGround = 0x0BU;   // terrain shape 11: a cell filled to its top
    static constexpr std::uint32_t actor = 0x00104FA4U, scratch = 0x001015E4U, stage = 0x001013ECU;

    World() {
        // Object list 0x1010A4 <-> 0x1013EC, seventy free slots from 0x101734 on, dead players far from the actor.
        w32(0x1010A4U + 8U, stage); w32(stage + 4U, 0x1010A4U); w32(stage + 8U, 0x1010A4U); w32(0x1010A4U + 4U, stage);
        w32(0x105ACCU, 0x101734U);
        for (unsigned k = 0U; k < 70U; ++k) w32(0x101734U + k * 0xA8U + 8U, 0x101734U + (k + 1U) * 0xA8U);
        w16(0x105AD0U, 70U);
        for (const std::uint32_t player : {0x101494U, 0x10153CU}) {
            w32(player, kObjectDeadHandlerAddress);
            w16(player + 0x3CU, 0x0500U);
            w16(player + 0x40U, 0x0500U);
        }
        w16(kCombatPool0BaseAddress + kCombatPoolCursorOffset, 0x0300U);
        w16(kCombatPool1BaseAddress + kCombatPoolCursorOffset, 0x0300U);
        seed_p2_rng_in_work_ram(*memory, 0U);
        c32(kBuiltinTerrainListAddress, kPrimaryTerrainGridObjectAddress);   // the one terrain grid, then the end
        w32(kPrimaryTerrainGridObjectAddress + 0x2CU, 0x52000U); c32(0x52004U, 1U);   // the grid is in use
    }
    CartridgeRam& ram() { return *memory; }
    std::uint8_t& b(std::uint32_t a) { return memory->bytes[a - 0x100000U]; }
    void w16(std::uint32_t a, std::uint32_t v) { b(a) = static_cast<std::uint8_t>(v >> 8U); b(a + 1U) = static_cast<std::uint8_t>(v); }
    void w32(std::uint32_t a, std::uint32_t v) { w16(a, v >> 16U); w16(a + 2U, v); }
    std::uint16_t r16(std::uint32_t a) { return static_cast<std::uint16_t>((b(a) << 8U) | b(a + 1U)); }
    std::uint32_t r32(std::uint32_t a) { return (static_cast<std::uint32_t>(r16(a)) << 16U) | r16(a + 2U); }
    static void put16(std::vector<std::uint8_t>& rom, std::size_t a, std::uint32_t v) {
        rom[a] = static_cast<std::uint8_t>(v >> 8U); rom[a + 1U] = static_cast<std::uint8_t>(v);
    }
    void c16(std::size_t a, std::uint32_t v) { put16(p1, a, v); }
    void c32(std::size_t a, std::uint32_t v) { c16(a, v >> 16U); c16(a + 2U, v); }
    void wide_box(std::size_t a) { c16(a, 0xFC00U); c16(a + 2U, 0xFC00U); c16(a + 4U, 0x0C00U); c16(a + 6U, 0x0C00U); }

    void difficulty(std::size_t a, std::uint32_t v) {   // the same word for every level and player count
        p1[a + 1U] = 1U;
        for (unsigned k = 0U; k < 8U; ++k) c16(a + 2U + k * 2U, v);
    }

    void ending(std::size_t script) { c16(script, 0x0001U); c16(script + 2U, 0x2800U); }   // one frame, then its end

    void no_hurtbox(std::size_t a) { c16(a, 0x0102U); c16(a + 2U, 0x8000U); }

    void ground() {   // solid below Y 0x70
        for (unsigned x = 0U; x < 0x200U; x += 8U)
            for (unsigned y = 8U; y < 0x70U; y += 8U)
                b(kPrimaryTerrainGridObjectAddress + terrain_grid_offset(static_cast<std::uint16_t>(x), static_cast<std::uint16_t>(y))) = kFlatGround;
    }

    // An actor right after the stage actor, in the middle of the screen.
    void add(std::uint32_t handler, std::uint32_t a = actor) {
        const auto next = r32(stage + 8U);
        w32(stage + 8U, a); w32(a + 4U, stage); w32(a + 8U, next); w32(next + 4U, a); w32(a + 0x0CU, stage);
        w32(a, handler);
        w32(a + 0x28U, 0x00800000U); w32(a + 0x2CU, 0x00800000U); w32(a + 0x38U, kPrimaryTerrainGridObjectAddress);
        w16(a + 0x3CU, 0x80U); w16(a + 0x40U, 0x80U);
        w16(a + 0x26U, 0x0100U);
        b(a + 0x1CU) = b(a + 0x1DU) = 0xFFU;
    }
    bool run(std::uint32_t a = actor) {
        const auto result = dispatch_native_actor_in_work_ram(*memory, p1, p2, a, NativeActorHost{});
        return result.known && result.ok;
    }
    // The one-shot effect 0x0659DA only moves and animates, so it can carry any script: `callback`, then a held frame.
    bool callback(std::uint32_t address, std::optional<std::uint16_t> payload = std::nullopt) {
        constexpr std::uint32_t script = 0x000F0000U;
        const std::uint32_t length = payload ? 8U : 6U;
        c16(script, 0x1400U | length); c32(script + 2U, address);
        if (payload) c16(script + 6U, *payload);
        c16(script + length, 0x0004U);
        w32(actor, 0x000659DAU);
        w32(actor + 0x20U, script); w16(actor + 0x24U, 0U);
        return run();
    }
    std::uint32_t newest() { return r32(stage + 8U); }   // children go in right after their parent
};
