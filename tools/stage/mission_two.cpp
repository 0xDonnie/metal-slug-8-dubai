#include "world.h"
#include <array>

// Mission 2's own actors (src/recomp/mission2_actors.inc) and the player states it brings: the mummy and the fat form, the
// respawn beside a floor and the pose at an edge. tools/check_actor_states_reference.py --family mission2 and
// tools/check_system_return.py --random compare the same code with MAME.
namespace {
#define M2_CHECK(condition) do { if (!(condition)) { std::cerr << "mission_two: " #condition "\n"; \
    return stage_failure(__FILE__, __LINE__); } } while (false)

constexpr std::uint32_t kSlot1 = 0x00101494U;

void player(World& w, std::uint32_t state, std::uint16_t x, std::uint16_t y) {
    if (w.r32(kSlot1 + 8U) == 0U) w.add(state, kSlot1);
    w.w32(kSlot1, state);
    w.w16(kSlot1 + 0x28U, x); w.w16(kSlot1 + 0x3CU, x);
    w.w16(kSlot1 + 0x2CU, y); w.w16(kSlot1 + 0x40U, y);
    w.w32(kSlot1 + 0x7AU, 0x00094EF0U); w.w16(kSlot1 + 0x8EU, 0xFFFFU); w.b(kSlot1 + 0x92U) = 0xFFU;   // no arms, no form change
    w.c16(0x100U, 0x100U);                                                    // palette slots
    w.no_hurtbox(0xF7714U);
    for (unsigned k = 0U; k < 16U; ++k) w.c16(0x90E44U + k * 2U, 0xFFFFU);    // no arm state restarts itself
    w.c32(0x8ED2CU, 0x001C0000U); w.c32(0x8ED30U, 0x010801E0U);               // how far a player may move
}
void hold(World& w, std::uint32_t actor) {   // a script that shows one frame for ever
    w.c16(0xF0000U, 0x0004U);
    w.w32(actor + 0x20U, 0xF0000U);
}
unsigned count(World& w, std::uint32_t handler) {
    unsigned found = 0U;
    for (std::uint32_t at = 0x101094U + 0x10U; at + 0xA8U < 0x108000U; at += 0xA8U) found += w.r32(at) == handler ? 1U : 0U;
    return found;
}

int area_end() {
    const auto a = World::actor;
    // The way out waits for a living player, walks everybody to +0x70 and ends the area once they are all inside +0x6C.
    World w;
    w.wide_box(0x54848U);
    w.add(0x54850U);
    w.w32(a + 0x6CU, 0x54848U); w.w16(a + 0x70U, 0x2A0U);
    w.w32(0x1011F4U, 0x00099306U);
    M2_CHECK(w.run() && w.r32(a) == 0x54850U && w.b(0x10C31DU) == 0U);
    player(w, 0x00093FEAU, 0x80U, 0x80U);
    M2_CHECK(w.run() && w.r32(a) == 0x54896U && w.r16(0x10E7EAU) == 0x2A0U && w.r32(0x10E7E6U) == 0x9F2B0U && w.b(0x10C521U) == 0xFFU);
    M2_CHECK(w.b(0x10C31DU) == 0xFFU);
    // The wipe covers three fix columns a frame, tells its parent and leaves.
    World v;
    v.c16(0x72FECU, 0x1234U); v.c16(0x72FEEU, 0xFFFFU);
    v.add(0x72D8CU);
    M2_CHECK(v.run() && v.r32(a) == 0x72D9AU && v.r16(a + 0x70U) == 0xFFE2U);
    int frames = 0;
    for (; frames < 60 && v.r32(a) == 0x72D9AU; ++frames) M2_CHECK(v.run());
    M2_CHECK(frames == 34 && v.r32(a) == kObjectDeadHandlerAddress && v.b(World::stage + 0x5EU) == 1U);
    return 0;
}

int weapons() {
    const auto a = World::actor;
    // The shotgun's blast loses an eighth of its speed, rounded down also when negative (0x04D9BC).
    World w;
    w.add(0x4D9BCU);
    hold(w, a);
    w.w32(a + 0x30U, 0xFFFFFFFFU); w.w32(a + 0x34U, 9U);
    M2_CHECK(w.run() && w.r32(a + 0x30U) == 0U && w.r32(a + 0x34U) == 8U);
    // Grenades by the thrower's form: the mummy's by character, the fat one's, thrown upright (0x04D28) or from a crouch.
    struct Case { std::uint32_t handler, script, up; };
    for (const auto& c : {Case{0x4CDAU, 0x450CU, 0x85B6AU}, Case{0x4D28U, 0x41F8U, 0x6448FU}, Case{0x4D5EU, 0x41F8U, 0x85B6AU}}) {
        World g;
        g.add(c.handler);
        g.b(a + 0x13U) = 1U;
        g.w16(a + 0x6CU, 1U); g.w16(a + 0x6EU, 2U);
        g.c32(0x4CCAU + 2U * 4U, 0x450CU);
        g.c16(c.script, 0x0004U);
        g.w16(a + 0x2CU, 0x180U); g.w16(a + 0x40U, 0x180U);   // on the screen: Y 0x100..0x23F
        M2_CHECK(g.run() && g.r32(a) == 0x4E54U && g.r32(a + 0x20U) == c.script && g.b(0x10C341U) == 1U && g.r32(a + 0x84U) == 0xFFF053A0U);
        M2_CHECK((g.b(a + 0x13U) & 0x21U) == 0x20U && g.r16(a + 0x64U) == 0xE000U && (g.r32(a + 0x30U) & 0x80000000U) != 0U && g.r32(a + 0x34U) < c.up);
    }
    World past;
    past.add(0x4CDAU);
    past.w16(a + 0x6EU, 4U);   // a fifth character takes the first one's script and the palette word behind the table
    past.c32(0x4CCAU, 0x4300U); past.c16(0x4300U, 0x0004U);
    past.w16(a + 0x2CU, 0x180U); past.w16(a + 0x40U, 0x180U);
    M2_CHECK(past.run() && past.r32(a) == 0x4E54U && past.r32(a + 0x20U) == 0x4300U);
    M2_CHECK(past.r32(kPaletteSlotTableWorkRamAddress + past.b(a + 0x12U) * 16U + 2U) == 0x200000U);
    return 0;
}

int shaft_machine() {
    const auto a = World::actor;
    // An orb takes its course from the tables in the second half of the P2 ROM: speed times cosine and sine.
    World w;
    w.add(0x217CEU);
    for (unsigned k = 0U; k < 0x100U; ++k) World::put16(w.p2, 0x1E0106U + k * 2U, 3U);
    for (unsigned k = 0U; k < 0x40U; ++k) World::put16(w.p2, 0x1E0086U + k * 2U, 0xFFFEU);
    w.difficulty(0xF0DC0U, 0x300U); w.difficulty(0xF0D7EU, 7U);
    w.wide_box(0x222CCU); w.no_hurtbox(0x222ACU);
    player(w, 0x00093FEAU, 0xF0U, 0x70U);
    M2_CHECK(w.run() && w.r32(a) == 0x21998U && w.r16(a + 0x60U) == 0x300U && w.r16(a + 0x4EU) == 7U && w.r32(a + 0x30U) == 0x900U);
    M2_CHECK(w.r32(a + 0x34U) == (w.b(a + 0x83U) < 0x40U ? 0xFFFFFA00U : 0x900U) && w.b(a + 0x82U) == ((w.b(a + 0x83U) + 4U) & 0xFFU) >> 3U);
    // Its script's callback: a random length of 0x40..0x1E0 for the next pause.
    World c;
    c.add(0x659DAU);
    M2_CHECK(c.callback(0x21D9CU) && c.r16(a + 0x26U) >= 0x40U && (c.r16(a + 0x26U) & ~0x1E0U) == 0U);
    // The machine: a pose respawns its parts, and it changes at half its health.
    World m;
    m.ground();
    m.p1[0x2249CU] = 5U; m.p1[0x2249DU] = 9U; m.p1[0x2249EU] = 0xFFU;
    m.difficulty(0xF0A6EU, 3500U);
    m.no_hurtbox(0x22264U);
    m.add(0x20958U);
    M2_CHECK(m.run() && m.r32(a) == 0x20A58U && m.r16(a + 0x4EU) == 3500U && m.r16(a + 0x7CU) == 1750U && m.b(a + 0x82U) == 3U);
    M2_CHECK(count(m, 0x215E0U) == 2U && count(m, 0x000D7AA8U) == 1U && m.b(a + 0x86U) == 1U);
    return 0;
}

int buried_find() {
    const auto a = World::actor;
    World w;
    w.add(0x4824EU);
    w.wide_box(0x48326U); w.wide_box(0x4832EU);
    w.c32(0x48356U, 0x00005000U);
    w.w16(a + 0x6CU, 1U);
    M2_CHECK(w.run() && w.r32(a) == 0x4824EU);
    player(w, 0x00093FEAU, 0x88U, 0x80U);
    M2_CHECK(w.run() && w.r32(a) == 0x4826AU && w.r16(a + 0x72U) == 0U && w.r32(0x10E86EU) == 0x5000U);
    return 0;
}

int slugnoid() {
    const auto a = World::actor;
    World w;
    w.ground();
    w.add(0x9DED0U);
    hold(w, a);
    w.wide_box(0x9D982U);
    w.w16(a + 0x2CU, 0xA0U); w.w16(a + 0x40U, 0xA0U);
    w.w32(a + 0x30U, 0x10000U);
    M2_CHECK(w.run() && w.r32(a + 0x30U) != 0x10000U);
    // Off the screen it only goes when it also moves away (0x0030B2): standing it stays, falling out below it goes.
    w.c32(0x9D982U, 0U); w.c32(0x9D986U, 0U);
    w.w32(a, 0x9DD68U);
    w.w16(a + 0x28U, 0x300U); w.w16(a + 0x3CU, 0x300U);
    M2_CHECK(w.run() && w.r32(a) == 0x9DD68U);
    w.w16(a + 0x28U, 0x80U); w.w16(a + 0x3CU, 0x80U);
    w.w16(a + 0x2CU, 0xFF80U); w.w16(a + 0x40U, 0xFF80U);
    w.b(0x105B0AU) = 1U;   // the frame number: the last position is kept once a frame (0x002F1C)
    M2_CHECK(w.run() && w.r32(a) == kObjectDeadHandlerAddress);
    return 0;
}

int player_forms() {
    const auto a = kSlot1;
    // Wrapped up: when the bandages say so (+0x5E), the mummy's body takes over and the player stands, safe for 0x5A frames,
    // this one included.
    World w;
    w.ground();
    player(w, 0x000931BAU, 0x80U, 0x80U);
    hold(w, a);
    w.b(a + 0x91U) = 3U; w.b(a + 0x5EU) = 0xFFU;
    w.w32(a + 0x30U, 0x30000U);
    M2_CHECK(w.run(a) && w.r32(a) == 0x0009327AU && w.r16(a + 0x82U) == 0x59U && w.r32(a + 0x30U) == 0U && count(w, 0x00096658U) == 1U);
    World held;
    player(held, 0x000931BAU, 0x80U, 0x80U);
    hold(held, a);
    held.b(a + 0x91U) = 3U;
    M2_CHECK(held.run(a) && held.r32(a) == 0x000931BAU && held.r16(a + 0x82U) == 0x0DU);
    // A mummy walks at 1.5 pixels a frame.
    player(w, 0x000932A2U, 0x80U, 0x70U);
    w.b(a + 0x13U) = 0x40U; w.b(a + 0x5EU) = 0U;
    w.w16(0x10E7D6U, 0x0008U); w.b(a + 0x9AU) = 0xFFU;   // the way he faces
    for (unsigned k = 0U; k < 16U; ++k) for (const std::uint32_t table : {0x92014U, 0x91954U}) w.c32(table + k * 4U, 0xF0000U);   // legs, arms
    M2_CHECK(w.run(a) && w.r32(a) == 0x0009334AU && w.r32(a + 0x60U) == 0x18000U);
    // The fat form's landing raises dust.
    for (const std::uint8_t form : {std::uint8_t{0U}, std::uint8_t{2U}}) {
        World f;
        f.ground();
        player(f, 0x0009387EU, 0x80U, 0x70U);
        f.b(a + 0x91U) = form; f.b(a + 0x13U) = 0x40U;
        M2_CHECK(f.run(a) && count(f, 0x00096464U) == (form == 2U ? 1U : 0U));
    }
    return 0;
}

int respawn_beside_a_floor() {
    const auto a = kSlot1;
    for (const bool any : {true, false}) {
        World w;
        if (any)   // a floor below Y 0x70 from X 0xA0 on
            for (unsigned x = 0xA0U; x < 0x200U; x += 8U)
                for (unsigned y = 8U; y < 0x70U; y += 8U)
                    w.b(kPrimaryTerrainGridObjectAddress + terrain_grid_offset(static_cast<std::uint16_t>(x), static_cast<std::uint16_t>(y))) = World::kFlatGround;
        player(w, 0x00092DD8U, 0x60U, 0xC0U);
        w.w16(a + 0x7EU, 0x80U);
        M2_CHECK(w.run(a) && w.r32(a) != 0x00092DD8U);
        if (any) M2_CHECK(w.r16(a + 0x28U) >= 0xA0U && w.r16(a + 0x28U) < 0xC0U && w.r16(a + 0x2CU) <= 0x78U);
        else M2_CHECK(w.r16(a + 0x28U) == 0x60U && w.r16(a + 0x2CU) > 0x78U);
    }
    return 0;
}
int weapon_crates() {
    const auto a = World::actor;
    // A crate names the weapon it gives (table 0x09247C), also when it only adds rounds to the same weapon (0x092500).
    constexpr std::array<std::uint32_t, 5> callbacks{0x5D188U, 0x5D194U, 0x5D18EU, 0x5D182U, 0x5D19AU};   // by weapon
    for (std::uint32_t weapon = 0U; weapon < 5U; ++weapon) {
        for (const bool refill : {false, true}) {
            World w;
            w.wide_box(0x5EFF6U); w.w16(0x105CC6U, 0xFC00U); w.w16(0x105CC8U, 0xFC00U); w.w16(0x105CCAU, 0x0C00U); w.w16(0x105CCCU, 0x0C00U);
            for (std::uint32_t k = 0U; k < 5U; ++k) {
                w.c16(0x92468U + k * 2U, 100U + k); w.c16(0x92472U + k * 2U, 10U + k); w.c16(0x9247CU + k * 2U, 0x1121U + k);
            }
            w.c32(0x5F1DAU + 0x10U, callbacks[weapon]); w.c32(0x5F1DAU + 0x14U, 0x5D51EU);
            w.no_hurtbox(0xF7714U);
            w.w32(kSlot1, 0x00093FEAU); w.w16(kSlot1 + 0x3CU, 0x80U); w.w16(kSlot1 + 0x40U, 0x80U);
            w.w16(0x10153CU + 0x3CU, 0x2000U);   // slot 2 is dead, but its position counts all the same
            w.add(0x5DDB4U);
            hold(w, a);
            w.w16(a + 0x6EU, 0xFFFFU); w.w16(a + 0x84U, 0x20U); w.w32(a + 0x80U, 0x5F1DAU);
            w.b(0x10C346U) = static_cast<std::uint8_t>(refill ? weapon : 0xFFU); w.w16(0x10C34CU, 7U);
            M2_CHECK(w.run());
            M2_CHECK(w.b(0x10C346U) == weapon && w.r16(0x10C34CU) == (refill ? 17U + weapon : 100U + weapon));
            M2_CHECK(w.b(0x105AD8U) == 0x11U && w.b(0x105AD9U) == 0x21U + weapon);
        }
    }
    return 0;
}
}  // namespace

int stage_mission_two() {
    for (const auto test : {area_end, weapons, shaft_machine, buried_find, slugnoid, player_forms, respawn_beside_a_floor, weapon_crates})
        if (const int failed = test()) return failed;
    return EXIT_SUCCESS;
}
