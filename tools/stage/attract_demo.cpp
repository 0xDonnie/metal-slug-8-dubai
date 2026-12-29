#include "world.h"
#include <array>

// The second attract demo's actors, animation callbacks and stage hooks (src/recomp/attract_demo.inc), the demo set-up
// 0x08E836 and the title sparks' leftover registers. The ROMs are synthetic: zero except for what a case writes.
// tools/check_system_return.py demo2 compares the same code with MAME.
namespace {
#define DEMO_CHECK(condition) do { if (!(condition)) { std::cerr << "attract_demo: " #condition "\n"; \
    return stage_failure(__FILE__, __LINE__); } } while (false)

int callbacks() {
    World w;
    const auto a = World::actor;
    w.add(0x000659DAU);
    // Step counters.
    w.b(a + 0x7CU) = 4U;
    DEMO_CHECK(w.callback(0x62DA6U) && w.b(a + 0x7CU) == 5U);
    DEMO_CHECK(w.callback(0x62DA6U) && w.b(a + 0x7CU) == 0U);
    w.b(a + 0x7CU) = 0x0BU;
    DEMO_CHECK(w.callback(0x62DBAU) && w.b(a + 0x7CU) == 0x0CU && w.b(a + 0x7BU) == 0xFFU);
    DEMO_CHECK(w.callback(0x62DBAU) && w.b(a + 0x7CU) == 0U && w.b(a + 0x7BU) == 0U);
    constexpr std::array<std::pair<std::uint32_t, std::uint8_t>, 3> huts{{{0x65376U, 0x11U}, {0x654DAU, 0x0FU}, {0x6563CU, 0x10U}}};
    for (const auto& [hut, steps] : huts) {
        w.b(a + 0x7AU) = static_cast<std::uint8_t>(steps - 2U);
        DEMO_CHECK(w.callback(hut) && w.b(a + 0x7AU) == steps - 1U && w.callback(hut) && w.b(a + 0x7AU) == 0U);
    }
    // Hurtboxes 0x03F992 + 0x20 * k: the one 0x0C bytes further while +0x8E bit 4 is set.
    constexpr std::array<std::uint32_t, 11> boxes{0x3FCACU, 0x3FCDCU, 0x3FD0CU, 0x3FD24U, 0x3FD54U, 0x3FD6CU, 0x3FD9CU, 0x3FCC4U,
                                                  0x3FCF4U, 0x3FD3CU, 0x3FD84U};
    for (std::uint32_t k = 0U; k < boxes.size(); ++k) {
        const auto entry = 0x3F992U + k * 0x20U;
        w.b(a + 0x8EU) = 0U;
        DEMO_CHECK(w.callback(entry) && w.r32(a + 0x50U) == boxes[k]);
        w.b(a + 0x8EU) = 0x10U;
        DEMO_CHECK(w.callback(entry) && w.r32(a + 0x50U) == boxes[k] + 0xCU);
    }
    DEMO_CHECK(w.callback(0x5D17CU) && w.b(a + 0x76U) == 0xFFU);
    w.w32(a + 0x60U, 0x8000U); w.b(a + 0x14U) = 0U;
    DEMO_CHECK(w.callback(0x62D90U) && w.r32(a + 0x60U) == 0x8000U && w.b(a + 0x13U) == 0U);
    w.b(a + 0x14U) = 1U;
    DEMO_CHECK(w.callback(0x62D90U) && w.r32(a + 0x60U) == 0xFFFF8000U && w.b(a + 0x13U) == 1U);
    w.b(a + 0x14U) = 0U;
    DEMO_CHECK(w.callback(0x62DD8U) && w.r32(a + 0x60U) == 0x14000U);
    w.b(a + 0x13U) = 0U;
    DEMO_CHECK(w.callback(0x62DD8U) && w.r32(a + 0x60U) == 0xFFFEC000U);
    // 0x08BA36: the payload in pixels, forward.
    DEMO_CHECK(w.callback(0x8BA36U, std::uint16_t{3U}) && w.r32(a + 0x30U) == 0xFFFD0000U && w.r32(a + 0x60U) == 0xFFFD0000U);
    w.b(a + 0x13U) = 1U;
    DEMO_CHECK(w.callback(0x8BA36U, std::uint16_t{3U}) && w.r32(a + 0x30U) == 0x30000U);
    // Coin tosses set +0x7B to 0 or 0xFF, one in two and one in four.
    for (const std::uint32_t toss : {0x62E0AU, 0x62E1AU, 0x62E2AU}) {
        unsigned set = 0U;
        for (int k = 0; k < 64; ++k) {
            DEMO_CHECK(w.callback(toss) && (w.b(a + 0x7BU) == 0U || w.b(a + 0x7BU) == 0xFFU));
            set += w.b(a + 0x7BU) & 1U;
        }
        DEMO_CHECK(toss == 0x62E0AU ? set > 20U && set < 44U : set > 4U && set < 30U);
    }
    // 0x06231E: the spin frame is a quarter of the movement angle, 0x30 with +0x7B set at rest.
    w.w32(a + 0x30U, 0U); w.w32(a + 0x34U, 0U);
    DEMO_CHECK(w.callback(0x6231EU) && w.b(a + 0x7CU) == 0x30U && w.b(a + 0x7BU) == 0xFFU);
    struct Course { std::uint32_t vx, vy; std::uint8_t frame; };
    for (const auto& course : {Course{0x20000U, 0U, 0x00U}, Course{0U, 0x20000U, 0x10U}, Course{0xFFFE0000U, 0U, 0x20U},
                               Course{0U, 0xFFFE0000U, 0x30U}}) {
        w.w32(a + 0x30U, course.vx); w.w32(a + 0x34U, course.vy);
        DEMO_CHECK(w.callback(0x6231EU) && w.b(a + 0x7CU) == course.frame && w.b(a + 0x7BU) == 0U);
    }
    // An address inside the families that is no entry of theirs is not a known callback.
    const auto before = std::make_unique<CartridgeRam>(w.ram());
    DEMO_CHECK(!w.callback(0x3F994U) && !w.callback(0x62E42U));
    (void)before;
    return 0;
}

int throwers() {
    const auto a = World::actor;
    for (const bool right : {false, true}) {   // 0x062E40...: stage k / 4, four speeds
        for (const std::uint32_t entry : {0x62E40U, 0x62E8EU, 0x62EDCU + 3U * 0xEU}) {
            World w;
            w.add(0x000659DAU);
            w.b(a + 0x13U) = right ? 1U : 0U;
            const auto speed = entry < 0x62EDCU ? 0x18000U : 0x7000U;
            DEMO_CHECK(w.callback(entry));
            const auto item = w.newest();
            const auto kind = w.r16(item + 0x6CU);
            DEMO_CHECK(w.r32(item) == 0x0005DC6EU && (kind == 0x3FU || (entry < 0x62EDCU && kind == 0x3DU)));
            DEMO_CHECK(w.r32(item + 0x30U) == (right ? 0U - speed : speed) && w.r16(item + 0x70U) == (right ? 1U : 0U));
            DEMO_CHECK(w.r16(item + 0x72U) == (entry - 0x62E40U) / 0x4EU && w.r16(item + 0x6EU) == 0xFFFFU);
        }
    }
    {   // 0x0656A4: the hut throws +0x6E items, one frame in four, and stops at none
        World w;
        w.add(0x000659DAU);
        w.w16(a + 0x6EU, 2U); w.w32(a + 0x74U, 0x000F1000U);
        for (unsigned k = 0U; k < 8U; ++k) w.c16(0xF1000U + k * 2U, 0x10U + k);
        unsigned items = 0U;
        for (int k = 0; k < 64; ++k) {
            const auto left = w.r16(a + 0x6EU);
            DEMO_CHECK(w.callback(0x656A4U));
            if (w.r16(a + 0x6EU) == left) continue;
            const auto effect = w.newest(), item = w.r32(effect + 8U);
            DEMO_CHECK(w.r32(effect) == 0x000659A0U && w.r32(item) == 0x0005DC6EU);
            DEMO_CHECK(w.r16(item + 0x6CU) >= 0x10U && w.r16(item + 0x6CU) < 0x18U);
            DEMO_CHECK(w.r16(item + 0x34U) >= 5U && w.r16(item + 0x34U) <= 8U);
            ++items;
        }
        DEMO_CHECK(items == 2U && w.r16(a + 0x6EU) == 0U);
    }
    {   // 0x062DF0: a puff 8 pixels ahead and above, one frame in four
        World w;
        w.add(0x000659DAU);
        unsigned puffs = 0U;
        for (int k = 0; k < 24; ++k) {
            const auto last = w.newest();
            DEMO_CHECK(w.callback(0x62DF0U));
            if (w.newest() == last) continue;
            DEMO_CHECK(w.r32(w.newest()) == 0x0005E6E6U && w.r16(w.newest() + 0x28U) == 0x88U && w.r16(w.newest() + 0x2CU) == 0x88U);
            ++puffs;
        }
        DEMO_CHECK(puffs > 0U && puffs < 16U);
    }
    return 0;
}

int stage_hooks() {
    const auto script = [](World& w, std::uint32_t target) {
        w.c16(0xF0000U, 0x20U); w.c16(0xF0002U, 8U); w.c32(0xF0004U, target);
        w.c16(0xF0008U, 0x40U); w.c16(0xF000AU, 0U); w.c16(0xF000CU, 0U);
        w.w32(kStageCameraAddress + 0x6766U, 0xF0000U);
        StageLayerRamContext context{w.ram(), w.p1, w.p2, [](std::uint32_t, std::uint16_t) {}};
        return run_stage_camera_script_in_work_ram(context, {});
    };
    for (const std::uint32_t kind : {0U, 5U, 31U}) {
        World w;
        const auto target = 0xC9EEAU + kind * 6U;
        w.p1[target + 1U] = static_cast<std::uint8_t>(kind);
        w.c16(0xC9FEEU + kind * 4U, 0x120U + kind); w.c16(0xC9FF0U + kind * 4U, 0x90U);
        DEMO_CHECK(script(w, target).ok);
        const auto wall = w.newest();
        DEMO_CHECK(w.r32(wall) == 0x000C94A6U && w.r16(wall + 0x6CU) == kind && w.r32(wall + 0x38U) == 0x0010E76AU);
        DEMO_CHECK(w.r32(wall + 0x28U) == (0x120U + kind) << 16U && w.r32(wall + 0x2CU) == 0x00900000U);
    }
    World w;
    DEMO_CHECK(script(w, 0xC9D4CU).ok && w.r32(w.newest()) == 0x000C9212U && w.r16(w.newest() + 0x28U) == 0x500U &&
               w.r16(w.newest() + 0x2CU) == 0xE0U);
    // Placements of Mission 3's train that the demo never reaches.
    struct Placed { std::uint32_t hook, handler; std::uint16_t x, y; };
    for (const auto& p : {Placed{0xC9D1CU, 0xC9164U, 0xB60U, 0xFFA8U}, Placed{0xC9D7CU, 0xC92E0U, 0x730U, 0x28U},
                          Placed{0xC9E98U, 0xC91C4U, 0x6A0U, 0xFF80U}}) {
        World other;
        DEMO_CHECK(script(other, p.hook).ok);
        const auto prop = other.newest();
        DEMO_CHECK(other.r32(prop) == p.handler && other.r16(prop + 0x28U) == p.x && other.r16(prop + 0x2CU) == p.y &&
                   other.r32(prop + 0x38U) == 0x0010E76AU);
    }
    // An address between two hooks is none.
    const auto nothing = script(w, 0xC9D1EU);
    DEMO_CHECK(!nothing.ok && nothing.needs_host);
    return 0;
}

int actors() {
    const auto a = World::actor;
    {   // 0x0659A0: the one-shot effect takes its palette by +0x6C
        World w;
        w.add(0x000659A0U);
        w.w16(a + 0x6CU, 2U); w.c16(0x65214U + 4U, 0x0123U);
        DEMO_CHECK(w.run() && w.r32(a) == 0x000659DAU && w.r16(a + 0x64U) == 0xE0EDU && w.b(a + 0x1BU) == 1U);
        DEMO_CHECK(w.r32(kPaletteSlotTableWorkRamAddress + w.b(a + 0x12U) * 16U + 2U) == 0x200000U + 0x123U * 32U);
    }
    {   // 0x05E6E6: sinks for fifteen frames, blinks for fifteen more, then leaves
        World w;
        w.wide_box(0x5EFFEU);
        w.add(0x0005E6E6U);
        unsigned frames = 0U, blinking = 0U;
        while (w.r32(a) != kObjectDeadHandlerAddress && frames < 60U) {
            DEMO_CHECK(w.run());
            ++frames;
            blinking += w.r32(a) != kObjectDeadHandlerAddress && (w.b(a + 0x14U) & 8U) != 0U;
        }
        DEMO_CHECK(frames == 31U && blinking == 15U);
    }
    {   // 0x0C9212: the prop waits for 0x10E84C, the wall's last panel
        World w;
        w.wide_box(0xCB6A0U);
        w.add(0x000C9212U);
        DEMO_CHECK(w.run() && w.r32(a) == 0x000C9242U && w.run() && w.r32(a) == 0x000C9242U);
        w.w16(0x10E84CU, 0xFFFFU);
        DEMO_CHECK(w.run() && w.r32(a) == 0x000C925AU);
    }
    {   // 0x0C94A6: a panel stands with its record's hit points and blast box
        for (std::uint32_t kind = 0U; kind < 7U; ++kind) {
            World w;
            w.add(0x000C94A6U);
            w.w16(a + 0x6CU, kind);
            const auto record = 0xCA7FCU + kind * 0x22U;
            w.c16(record, 5U + kind); w.c32(record + 2U, 0xF2000U); w.c32(record + 0x18U, 0xF2100U);
            w.wide_box(0xF2100U);
            w.c16(0xF2002U, 0x30U); w.c16(0xF2004U, 0x20U); w.c16(0xF2006U, 0x40U); w.c16(0xF2008U, 0x50U);
            w.b(0x10E82CU + kind) = 0xFFU;   // the panel is broken already: no hurtbox to register
            DEMO_CHECK(w.run() && w.r32(a) == 0x000C9526U && w.r16(a + 0x4EU) == 5U + kind && w.r32(a + 0x6EU) == record);
            DEMO_CHECK(w.r16(a + 0x76U) == 0x20U && w.r16(a + 0x78U) == 0x10U && w.r16(a + 0x7AU) == 0x60U && w.r16(a + 0x7CU) == 0x70U);
        }
    }
    {   // 0x05C186: the obstacle's part. Two palettes: +0x12 shows the first, a hit flashes with the second (+0x15).
        World w;
        w.add(0x0005BEFEU);
        const std::uint32_t part = a + 0xA8U;
        w.add(0x0005C186U, part);
        w.w32(part + 0x0CU, a);
        DEMO_CHECK(w.run(part) && w.r32(part) == 0x0005C1D2U && w.b(part + 0x1BU) == 2U);
        DEMO_CHECK(w.b(part + 0x12U) == w.b(part + 0x17U) && w.b(part + 0x15U) == w.b(part + 0x18U) && w.b(part + 0x12U) != w.b(part + 0x15U));
        DEMO_CHECK(w.r32(kPaletteSlotTableWorkRamAddress + w.b(part + 0x15U) * 16U + 2U) == 0x200000U + 0x318U * 32U);
        w.b(a + 0x78U) = 0xFFU;   // the obstacle starts: the part follows its stage from the next frame on
        DEMO_CHECK(w.run(part) && w.r32(part) == 0x0005C1E8U);
    }
    {   // A kill without a hit class would jump to itself for ever in the original (0x03B5D0, 0x03DD70): declined.
        for (const std::uint32_t handler : {0x3B5D0U, 0x3DD70U}) {
            World w;
            w.add(handler);
            DEMO_CHECK(!w.run());
        }
    }
    {   // An address inside a state is no state.
        for (const std::uint32_t handler : {0x3A278U, 0x3D7A4U, 0xC92E2U}) {
            World w;
            w.add(handler);
            DEMO_CHECK(!dispatch_native_actor_in_work_ram(w.ram(), w.p1, w.p2, a, NativeActorHost{}).known);
        }
    }
    {   // 0x08CE16 + 0xE * k share one routine; +0x7F is the entry's own immediate.
        constexpr std::array<std::uint8_t, 8> kinds{0x02U, 0x10U, 0x12U, 0xE0U, 0x04U, 0x08U, 0x0CU, 0x0EU};
        for (std::uint32_t k = 0U; k < 8U; ++k) {
            World w;
            const auto handler = 0x8CE16U + k * 0xEU;
            w.add(handler);
            w.w16(a + 0x74U, 7U);
            for (const std::uint32_t table : {0xF9866U, 0xF97E4U, 0xF98E8U}) w.difficulty(table, 0x0100U);
            DEMO_CHECK(w.run() && w.r32(a) == 0x0008CF58U && w.b(a + 0x7FU) == kinds[k]);
        }
    }
    return 0;
}

int enemies() {
    const auto a = World::actor;
    // Gunner: three entries differ in the angle steps they aim with. With +0x6C it starts out moving, 0x03A276,
    // and stops (0x03A6CA) in the same frame when there is no player (0x003400).
    struct Gunner { std::uint32_t entry; std::uint8_t mask, rounding; };
    for (const auto& gunner : {Gunner{0x39FA2U, 0xC0U, 0x20U}, Gunner{0x39FB6U, 0xE0U, 0x10U}, Gunner{0x39FCAU, 0xF0U, 0x08U}}) {
        World w;
        w.ground();
        w.difficulty(0xF6EC0U, 0x0040U); w.no_hurtbox(0x3C326U);
        w.add(gunner.entry);
        DEMO_CHECK(w.run() && w.r32(a) == 0x0003A14AU && w.b(a + 0x8AU) == gunner.mask && w.b(a + 0x89U) == gunner.rounding);
        DEMO_CHECK(w.r32(a + 0x50U) == 0x0003C326U && w.r16(a + 0x7AU) == 0x40U - 1U && w.r16(a + 0x4EU) == 1U);
        DEMO_CHECK((w.b(a + 0x13U) & 0x40U) != 0U && w.r16(a + 0x40U) == 0x70U);
        World moving;
        moving.ground();
        moving.difficulty(0xF6EC0U, 0x0040U); moving.no_hurtbox(0x3C326U);
        moving.add(gunner.entry);
        moving.wide_box(0x3C3A6U);
        moving.w16(a + 0x6CU, 1U);
        DEMO_CHECK(moving.run() && moving.r32(a) == 0x0003A6CAU && moving.r32(a + 0x60U) == 0x40000U && moving.r32(a + 0x20U) == 0x0003C590U);
    }
    {   // The gunner's shot: direction +0x87 through the P2 sine table, times the difficulty's speed.
        World w;
        w.difficulty(0xF6F56U, 0x0100U); w.wide_box(0x3C3B6U);
        World::put16(w.p2, 0x1E0106U + 4U * 0x20U, 0x0080U); World::put16(w.p2, 0x1E0086U + 4U * 0x20U, 0xFF80U);
        w.add(0x0003B9C8U);
        w.b(a + 0x87U) = 4U;
        DEMO_CHECK(w.run() && w.r32(a) == 0x0003BA44U && w.r32(a + 0x30U) == 0x8000U && w.r32(a + 0x34U) == 0xFFFF8000U);
        DEMO_CHECK((w.b(a + 0x13U) & 0x20U) != 0U && w.r16(a + 0x64U) == 0xE0EFU);
    }
    for (const bool walking : {false, true}) {   // Shield soldier: his shield is an actor of its own. With +0x6E he walks,
        // until there is no player.
        World w;
        w.ground();
        w.difficulty(0xF742CU, 0x0020U); w.difficulty(0xF7316U, 0x0030U); w.difficulty(0xF7242U, 0x0007U);
        for (const std::uint32_t boxes : {0x3FCACU, 0x3FCB8U, 0x3FCC4U, 0x3FCD0U}) w.no_hurtbox(boxes);
        w.add(0x0003D648U);
        w.w16(a + 0x70U, 0xFFFFU); w.w16(a + 0x6EU, walking ? 1U : 0U);
        if (walking) {
            w.difficulty(0xF7284U, 0x0180U); w.wide_box(0x3FE4AU);
            DEMO_CHECK(w.run() && w.r32(a) == 0x0003D904U && w.r32(a + 0x20U) == 0x0003FF0EU && w.r32(a + 0x60U) == 0x18000U);
            continue;
        }
        DEMO_CHECK(w.run() && w.r32(a) == 0x0003D6C4U);
        const auto shield = w.r32(a + 0x70U);
        DEMO_CHECK(w.r32(shield) == 0x0003EC04U && w.r32(shield + 0x0CU) == a && w.b(shield + 0x8EU) == (w.b(a + 0x8EU) & 0xFDU));
        DEMO_CHECK(w.b(a + 0x15U) != w.b(a + 0x12U));   // the flash palette is his own
        DEMO_CHECK(w.run(shield) && w.r32(shield) == 0x0003EC76U && w.r16(shield + 0x4EU) == 7U && w.run() && w.r32(a) == 0x0003D6C4U);
        w.b(shield + 0x14U) |= 0x80U;   // its last hit: the shield flies off and its bearer goes on without it (0x03DCCE)
        DEMO_CHECK(w.run(shield) && w.r32(shield) == 0x0003ED52U && w.r32(shield + 0x50U) == 0U && w.r32(a) == 0x0003DCCEU);
    }
    for (const bool thrower : {false, true}) {   // Rebel variant 0x0BE5EC, thrower 0x0BE614
        World w;
        w.ground();
        w.difficulty(0xF9866U, 0x0100U); w.difficulty(0xF97E4U, 0x0100U);
        w.wide_box(0xBE30CU);
        w.add(thrower ? 0x000BE614U : 0x000BE5ECU);
        w.w16(a + 0x6EU, 0x20U); w.w16(a + 0x70U, 0x300U); w.w16(a + 0x72U, 0U);
        w.b(a + 0x13U) = 0x40U;
        w.w16(a + 0x2CU, 0x70U); w.w16(a + 0x40U, 0x70U);
        DEMO_CHECK(w.run() && w.b(a + 0x90U) == (thrower ? 1U : 0U) && w.r32(a + 0x74U) == (thrower ? 0xBE314U : 0x73E0EU));
        DEMO_CHECK(w.r16(a + 0x70U) == 0xFFU && w.r16(a + 0x88U) == 0x20U && w.r16(a + 0x8AU) == 0xFFFFU);
        DEMO_CHECK(w.r32(a) == 0x000BE6D0U);
    }
    {   // 0x06BFBE: the platform holds terrain slot 0x06BF86 until it leaves its box
        World w;
        w.wide_box(0x6BF7EU);
        w.add(0x0006BFBEU);
        DEMO_CHECK(w.run() && w.r32(a) == 0x0006BFEEU && w.r32(kDynamicTerrainSlotBaseAddress + 0x26U) == 0x0006BF86U);
    }
    for (const bool free_fall : {false, true}) {   // Tumbling body 0x08BEC8: with +0x72 set it falls through solid ground
        World w;
        for (unsigned y = 8U; y < 0x100U; y += 8U)
            w.b(kPrimaryTerrainGridObjectAddress + terrain_grid_offset(0x80U, static_cast<std::uint16_t>(y))) = World::kFlatGround;
        w.add(0x0008BEC8U);
        w.w16(a + 0x2CU, 0x100U); w.w16(a + 0x40U, 0x100U);
        w.w32(a + 0x34U, 0xFFF40000U);
        w.b(a + 0x72U) = free_fall ? 0xFFU : 0U;
        w.c16(0xF0000U, 0x0004U); w.w32(a + 0x20U, 0xF0000U);   // a held frame: the end of its script would remove it
        DEMO_CHECK(w.run() && w.r16(a + 0x40U) == (free_fall ? 0xF4U : 0x100U));
        DEMO_CHECK(((w.b(a + 0x13U) & 0x40U) != 0U) == !free_fall);
    }
    return 0;
}

// 0x05D20A: ten rounds, a hundred for weapons 3 and 4, up to 999; refused without a weapon.
int ammunition_crate() {
    const auto pick_up = [](World& w, std::uint16_t player) {
        w.add(0x0005DDB4U);
        w.w32(World::actor + 0x80U, 0xF3000U);
        return run_item_pickup_callback_in_work_ram(w.ram(), w.p1, World::actor, 0x0005D20AU, player, 0U);
    };
    struct Case { std::uint16_t player; std::uint8_t weapon1, weapon2, grenades1; std::uint16_t held, left; };
    for (const auto& c : {Case{0U, 1U, 0U, 0U, 50U, 60U}, Case{0U, 3U, 0U, 0U, 50U, 150U}, Case{0U, 4U, 0U, 0U, 950U, 999U},
                          Case{0U, 0xFFU, 0U, 0U, 50U, 50U}, Case{0U, 1U, 0U, 0U, 999U, 999U},
                          // The ROM indexes the weapon bytes by twice the player: player 2 gets the hundred when
                          // player 1 holds 3 or 4 grenades, whatever weapon player 2 carries.
                          Case{1U, 0xFFU, 1U, 3U, 50U, 150U}, Case{1U, 0xFFU, 3U, 10U, 50U, 60U}}) {
        World w;
        w.b(0x10C346U) = c.weapon1; w.b(0x10C347U) = c.weapon2; w.b(0x10C348U) = c.grenades1;
        w.w16(0x10C34CU + c.player * 2U, c.held);
        DEMO_CHECK(pick_up(w, c.player) && w.r16(0x10C34CU + c.player * 2U) == c.left);
    }
    return 0;
}

// The generator's N flag and the demo set-up, whose mission reset draws one number.
int generator_and_setup() {
    World w;
    bool differs = false;
    for (int k = 0; k < 64; ++k) {
        const auto cursor = w.r32(kP2RngCursorPtrAddress);
        auto next = cursor + 2U;
        if (next >= kP2RngCursorPtrAddress) next -= kP2RngTableByteSize;
        auto stored = next + 0x2EU;
        if (stored >= kP2RngCursorPtrAddress) stored -= kP2RngTableByteSize;
        const auto drawn = next_p2_rng_word_in_work_ram(w.ram());
        DEMO_CHECK(drawn && p2_rng_stored_word_is_negative(w.ram()) == ((w.r16(stored) & 0x8000U) != 0U));
        differs |= p2_rng_stored_word_is_negative(w.ram()) != ((*drawn & 0x8000U) != 0U);
    }
    DEMO_CHECK(differs);

    World d;
    const std::uint32_t director = 0x0010114CU;
    d.w32(director, 0x0008E836U);
    d.c16(0x8E828U, 0xFFFFU); d.c16(0x8E82AU, 0xFFFFU);   // table entry 0 without players
    d.w32(0x105C6AU, 0x12345678U); d.w16(0x105BDEU, 0x5555U); d.b(0x10C35DU) = 0x55U;
    const auto result = dispatch_native_actor_in_work_ram(d.ram(), d.p1, d.p2, director, NativeActorHost{});
    DEMO_CHECK(result.known && result.ok && d.r32(director) == 0x0008E906U);
    World seeded;   // the same seed 0, one draw
    const auto draw = next_p2_rng_word_in_work_ram(seeded.ram());
    DEMO_CHECK(draw && d.r16(0x105CC4U) == (*draw & 7U) && d.r32(kP2RngCursorPtrAddress) == seeded.r32(kP2RngCursorPtrAddress));
    DEMO_CHECK(d.r32(0x105C6AU) == 0U && d.r16(0x105BDEU) == 0U && d.b(0x10C35DU) == 0U && d.r32(0x10C314U) == 0x0008ED2CU);
    return 0;
}

// 0x077978: a spark's first position keeps the high halves of D2 / D3 the actor before it left: the previous spark's
// second X and last block Y, or 0 and the glow's Y after a letter.
int title_sparks() {
    World w;
    const std::uint32_t letter = World::actor, first = World::actor + 0xA8U, second = first + 0xA8U;
    const auto metasprite = [&](std::size_t at, std::uint16_t y, std::uint8_t height) {
        w.p2[at] = 1U; World::put16(w.p2, at + 4U, y); w.p2[at + 6U] = 1U; w.p2[at + 7U] = height;
    };
    metasprite(0x50000U, 0x0007U, 1U);
    metasprite(0x51000U, 0x0028U, 2U);
    for (unsigned k = 0U; k < 3U; ++k) w.c32(0x7796CU + k * 4U, 0x7747CU);
    w.c16(0x7747CU, 0x0440U); w.c32(0x77480U, 0x00150000U); w.c16(0x77484U, 0x0001U);
    w.c16(0x77486U, 0x0440U); w.c32(0x7748AU, 0x00150000U); w.c16(0x7748EU, 0x00FFU);
    const auto glow = 0x77384U + 2U * 8U;
    w.c16(glow, 0x0400U); w.c32(glow + 4U, 0x00151000U);
    w.add(0x00077978U, second);
    w.add(0x00077978U, first);
    w.add(0x0007792AU, letter);
    w.w32(first + 0x0CU, letter); w.w32(second + 0x0CU, letter);
    w.b(letter + 0x6EU) = 2U;
    w.w16(letter + 0x3CU, 0x00C0U); w.w16(letter + 0x40U, 0x0100U);
    const auto fraction = [&](std::uint32_t spark, std::uint32_t off) {   // of the position before this frame's step
        return static_cast<std::uint16_t>(w.r32(spark + off) - w.r32(spark + off + 8U));
    };
    DEMO_CHECK(w.run(first) && w.r32(first) == 0x00077A3AU);
    DEMO_CHECK(fraction(first, 0x6CU) == 0U && fraction(first, 0x70U) == 0x0100U + 0x28U);
    DEMO_CHECK(w.run(second) && fraction(second, 0x6CU) == w.r16(first + 0x7CU));
    const auto last = w.r16(first + 0x40U);
    const auto up = (w.b(first + 0x13U) & 2U) != 0U;   // mirrored: ~7 + 16
    DEMO_CHECK(fraction(second, 0x70U) == static_cast<std::uint16_t>(last + (up ? 8U : 7U)));
    // Behind any other actor the leftovers are unknown.
    World other;
    other.add(0x00077978U);
    const auto before = std::make_unique<CartridgeRam>(other.ram());
    DEMO_CHECK(!other.run() && other.ram().bytes == before->bytes);
    return 0;
}

// 0x0CBF16: the score scene's set-up starts its camera script, which runs up to its first wait.
int score_scene() {
    World w;
    w.add(0x000CBF16U);
    w.c16(0x100U, 0x100U);   // palette slots
    w.c16(0xCBAC4U, 0x0004U); w.c16(0xCBACAU, 0x0003U); w.c16(0xCBACCU, 0x00FFU); w.c16(0xCBAD2U, 0xFFFFU);
    w.c16(0x78FFCU, 0xFFFFU); w.c16(0x7902EU, 0xFFFFU);
    w.c16(0xCBAD4U, 0x20U); w.c16(0xCBAD6U, 8U); w.c32(0xCBAD8U, kRasterShimmerInstallAddress);
    w.c16(0xCBADCU, 0x40U); w.c16(0xCBADEU, 0U);
    DEMO_CHECK(w.run() && w.r32(World::actor) == 0x000CBF5AU);
    DEMO_CHECK(w.r32(kStageCameraAddress + 0x6766U) == 0x000CBADCU && w.r32(0x100006U) == kRasterShimmerVblankCallback);
    return 0;
}

// The end of a game, which leads back to the attract sequence.
int game_over() {
    const auto a = World::actor;
    {   // 0x08F88C: nobody left to continue. The red fade's countdown starts in the same frame (0x08F8B6 -> 0x08F8BC).
        World w;
        w.add(kMissionDirectorActorHandler);
        w.b(0x100088U) = 2U;
        init_combat_system_in_work_ram(w.ram());                        // what the stage frame after it needs, and a
        w.c16(0x8F008U, 0x40U); w.w32(0x10E766U, 0x0008F008U);          // stage script that waits
        DEMO_CHECK(w.run() && w.r32(a) == 0x0008F8BCU && w.r16(a + 0x76U) == 0x1FU);
        DEMO_CHECK(w.run() && w.r32(a) == 0x0008F8BCU && w.r16(a + 0x76U) == 0x1EU);
    }
    {   // 0x08F8DE -> 0x09B180: the Game Over picture starts from a reset camera and limits
        World w;
        w.c16(0x8EFDEU, 0x0004U); w.c16(0x8EFE4U, 0x0003U); w.c16(0x8EFE6U, 0x00FFU); w.c16(0x8EFECU, 0xFFFFU);
        w.c16(0x78FFCU, 0xFFFFU); w.c16(0x7902EU, 0xFFFFU);
        w.c16(0x100U, 0x100U);                                          // palette slots, which 0x085FFC checks
        w.c16(0x8F008U, 0x40U); w.c16(0x8F00AU, 0U);
        w.add(0x0008F8DEU);
        w.w16(0x10E7BAU, 0x0080U); w.w16(0x10E7BCU, 0x0170U);
        w.w32(0x10E7D2U, 0x12345678U); w.b(0x10E750U) = w.b(0x10E75CU) = w.b(0x10E765U) = 3U;
        DEMO_CHECK(w.run() && w.r32(a) == 0x0008F94CU && w.r16(a + 0x76U) == 0x63U);
        DEMO_CHECK(w.r16(0x10E7BAU) == 0xA0U && w.r16(0x10E7BCU) == 0x180U && w.r32(0x10E7D2U) == 0U);
        DEMO_CHECK(w.b(0x10E750U) == 0U && w.b(0x10E75CU) == 0U && w.b(0x10E765U) == 0U);
    }
    return 0;
}
}  // namespace

int stage_attract_demo() {
    for (const auto test : {callbacks, throwers, stage_hooks, actors, enemies, ammunition_crate, generator_and_setup, title_sparks, score_scene,
                            game_over})
        if (const int failed = test()) return failed;
    return EXIT_SUCCESS;
}
