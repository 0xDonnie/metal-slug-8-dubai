#include "world.h"

// The Mission 1 states off the recorded path (src/recomp/mission1_actors.inc), the SV-001's sinking, the rocket's
// animation callbacks and the ground probe on a blanked cell. tools/check_actor_states_reference.py compares the same
// code with MAME (families hider, grenadier, charger, segment, tank, turret, vault).
namespace {
#define M1_CHECK(condition) do { if (!(condition)) { std::cerr << "mission_one: " #condition "\n"; \
    return stage_failure(__FILE__, __LINE__); } } while (false)

constexpr std::uint32_t kSlot1 = 0x00101494U;

void hold(World& w, std::uint32_t actor) {   // a script that shows one frame for ever
    w.c16(0xF0000U, 0x0004U);
    w.w32(actor + 0x20U, 0xF0000U);
}
void player(World& w, std::uint16_t x, bool faces_right) {   // somebody to look at, on foot
    w.w32(kSlot1, 0x00093FEAU);
    w.w16(kSlot1 + 0x3CU, x); w.w16(kSlot1 + 0x40U, 0x70U);
    w.b(kSlot1 + 0x13U) = faces_right ? 0U : 1U;
}

int ground_probe() {
    // Flag 0x20 counts the first cell as empty but still tests the one 8 pixels below it (0x098596).
    auto grid = std::make_unique<std::array<std::uint8_t, 4096>>();
    constexpr std::uint8_t kSlope = 1U;   // terrain shape 4: it has a surface at a point inside its cell
    const auto at = [&](std::uint16_t y) -> std::uint8_t& { return (*grid)[terrain_grid_offset(0x40U, y) - 0x86U]; };
    const auto probe = [&](std::uint16_t flags) {
        return probe_terrain_ground_snap(kPrimaryTerrainGridObjectAddress, 0x00400000U, 0x00440000U, flags, 0U, 0xFFU, *grid);
    };
    const auto nothing = probe(0U), blank_nothing = probe(0x20U);
    M1_CHECK(nothing && blank_nothing && nothing->best_distance == 0x80000000U && blank_nothing->best_distance == 0x80000000U);
    at(0x44U) = kSlope;
    const auto inside = probe(0U), blanked = probe(0x20U);
    M1_CHECK(inside && blanked && inside->best_distance != 0x80000000U && blanked->best_distance == 0x80000000U);
    at(0x44U) = 0U;
    at(0x3CU) = kSlope;
    const auto below = probe(0U), blank_below = probe(0x20U);
    M1_CHECK(below && blank_below && below->best_distance != 0x80000000U && below->best_distance != inside->best_distance);
    M1_CHECK(blank_below->best_distance == below->best_distance && blank_below->best_shape == below->best_shape &&
             blank_below->best_cell == below->best_cell);
    return 0;
}

int slug_attack() {
    const auto a = World::actor;
    World w;
    w.ground();
    w.wide_box(0x69B9CU);
    w.add(0x0006AEB2U);
    w.b(a + 0x13U) = 0x41U;
    w.w16(a + 0x2CU, 0x70U); w.w16(a + 0x40U, 0x70U);
    w.w32(a + 0x70U, 0x000E0000U);          // its animation table: no scripts
    w.w16(0x10E882U, static_cast<std::uint16_t>(a));   // slot 1 rides it
    w.w16(0x10E7D6U, 0x0080U);              // D: the rider leaps off in the same frame
    M1_CHECK(w.run() && w.r32(a) == 0x0006B38EU && w.r16(0x10E882U) == 0U && w.b(0x10E882U + 0x1DU) == 1U);
    M1_CHECK(w.b(a + 0x83U) == 0xFFU && (w.b(a + 0x14U) & 0x80U) != 0U && w.r32(a + 0x60U) == 0xB000U && w.r16(a + 0x26U) == 0x58U);
    for (int k = 0; k < 12; ++k) M1_CHECK(w.run());
    M1_CHECK(w.r32(a + 0x60U) == 0x60000U && w.r16(a + 0x26U) == 0x300U);   // top speed 6 px a frame
    // The halt after a wall: six frames, then it rolls the other way.
    w.w32(a, 0x0006B420U); w.w32(a + 0x60U, 6U);
    for (int k = 0; k < 6; ++k) M1_CHECK(w.run() && w.r32(a) == 0x0006B420U);
    M1_CHECK(w.run() && w.r32(a) == 0x0006B46CU && w.r32(a + 0x60U) == 0xFFF60000U && w.b(a + 0x13U) % 2U == 0U && w.b(a + 0x1CU) == 0xFFU);
    M1_CHECK(w.r16(a + 0x26U) == 0x500U);
    return 0;
}

int sinking() {
    const auto a = World::actor;
    World w;
    w.add(0x0006B282U);
    w.w32(a + 0x70U, 0x000E0000U);
    player(w, 0x80U, true);                 // only a live player who answers every frame keeps the tank ridden (0x0D4070)
    const auto ride = [&] { w.b(0x10E882U + 0x1CU) = 0U; return w.run(); };
    w.w16(0x10E882U, static_cast<std::uint16_t>(a));
    w.w32(a + 0x34U, 0x10000U); w.w16(a + 0x78U, 7U);
    M1_CHECK(ride() && w.r32(a) == 0x0006B2B2U && w.r16(a + 0x74U) == 5U && w.r32(a + 0x34U) == 0U && w.r16(a + 0x78U) == 0U);
    M1_CHECK(w.r16(0x10E882U) == static_cast<std::uint16_t>(a));   // the rider stays until the script says so
    // The rider's script lets it go.
    w.add(0x000659DAU, 0x00104EFCU);
    w.w32(0x00104EFCU + 0x0CU, a);
    w.c16(0xF0000U, 0x1406U); w.c32(0xF0002U, 0x0006B53EU); w.c16(0xF0006U, 0x0004U);
    w.w32(0x00104EFCU + 0x20U, 0xF0000U);
    M1_CHECK(w.run(0x00104EFCU) && w.b(a + 0x81U) == 0xFFU);
    M1_CHECK(ride() && w.r32(a) == 0x0006B2E0U && w.r16(0x10E882U) == 0U && w.b(0x10E882U + 0x1DU) == 2U && w.b(a + 0x83U) == 0xFFU);
    // +0x87 raises one splash at (0x24, 0x10); it leaves when the hull's script clears it.
    w.b(a + 0x87U) = 0xFFU;
    M1_CHECK(ride() && w.b(a + 0x88U) == 0xFFU && w.r32(w.r32(a + 8U)) == 0x0006BC30U);
    const auto splash = w.r32(a + 8U);
    M1_CHECK(ride() && w.r32(a + 8U) == splash);
    w.w32(splash, 0x0006BC48U); w.b(a + 0x87U) = 0U;
    M1_CHECK(w.run(splash) && w.b(a + 0x88U) == 0U && w.r32(splash) == kObjectDeadHandlerAddress);
    // While +0x86 is set, script 5 starts again at the latest after 30 frames.
    w.b(a + 0x86U) = 0xFFU; w.w16(a + 0x78U, 0x1EU);
    M1_CHECK(ride() && w.r32(a) == 0x0006B282U);
    return 0;
}

int hiding_rebel() {
    const auto a = World::actor;
    World w;
    w.ground();
    w.wide_box(0xC23AU); w.no_hurtbox(0xC242U);
    w.add(0x0000B2C2U);
    w.b(a + 0x13U) = 0x40U;
    w.w16(a + 0x2CU, 0x70U); w.w16(a + 0x40U, 0x70U);
    w.w16(a + 0x84U, 0x100U);
    player(w, 0xD0U, true);                 // on its right, looking away
    M1_CHECK(w.run() && w.r32(a) == 0x0000B328U && w.r32(a + 0x60U) == 0x10000U && w.b(a + 0x13U) % 2U == 0U && w.r32(a + 0x50U) == 0xC242U);
    M1_CHECK(w.r16(a + 0x86U) == 0U);
    player(w, 0xD0U, false);                // the player turns round: it hides after eight frames
    for (int k = 0; k < 7; ++k) M1_CHECK(w.run() && w.r32(a) == 0x0000B328U);
    M1_CHECK(w.run() && w.r32(a) == 0x0000B146U && w.r32(a + 0x50U) == 0U);
    w.w32(a, 0x0000B328U); w.w16(a + 0x86U, 3U);
    player(w, static_cast<std::uint16_t>(w.r16(a + 0x3CU) + 0x1FU), true);   // within 0x20: it strikes
    M1_CHECK(w.run() && w.r32(a) == 0x0000B3DAU && w.r16(a + 0x86U) == 0U);
    w.b(a + 0x5EU) = 0xFFU;
    w.ending(0xC4EAU);
    M1_CHECK(w.run() && (w.b(a + 0x5EU) & 4U) == 0U && w.r32(a) == 0x0000B3DAU);   // still close: again
    player(w, static_cast<std::uint16_t>(w.r16(a + 0x3CU) + 0x60U), true);
    M1_CHECK(w.run() && w.r32(a) == 0x0000B2D6U);                                  // too far: it follows
    w.w16(a + 0x7CU, 0x10U); w.w16(0x10E7A0U, 0x10U);                              // the scroll reached its trigger
    w.w32(a, 0x0000B3DAU);
    M1_CHECK(w.run() && w.r32(a) == 0x0000B146U);
    // The bundle: drops, lands, unrolls and walks off.
    World d;
    d.ground();
    d.wide_box(0xC23AU);
    for (const std::uint32_t script : {0xCCF2U, 0xCC16U, 0xCB20U}) d.ending(script);
    d.add(0x0000B9F0U);
    M1_CHECK(d.run() && d.r32(a) == 0x0000BA2CU && d.r16(a + 0x64U) == 0x8820U && (d.b(a + 0x13U) & 0x20U) != 0U);
    for (int k = 0; k < 60 && d.r32(a) == 0x0000BA2CU; ++k) M1_CHECK(d.run());
    M1_CHECK(d.r32(a) == 0x0000BA4AU && d.run() && d.r32(a) == 0x0000BA78U && d.run() && d.r32(a) == 0x0000BAA6U);
    M1_CHECK(d.run() && d.r32(a) == 0x0000BADEU && d.run() && d.r32(a) == 0x0000BAFCU && d.r32(a + 0x60U) == 0x20000U);
    return 0;
}

int grenadier_and_prop() {
    const auto a = World::actor;
    World w;
    w.wide_box(0x48C02U);
    w.add(0x00048730U);
    hold(w, a);
    w.c16(0x4A834U, 0x0004U);
    w.b(a + 0x13U) = 1U;
    w.w32(a + 0x74U, kSlot1);
    player(w, 0xD0U, false);
    M1_CHECK(w.run() && w.r32(a) == 0x00048786U && w.r32(a + 0x34U) == 0xE6667U && w.r32(a + 0x30U) == 0x40000U && w.r16(a + 0x2CU) == 0x8EU);
    M1_CHECK(w.run() && w.r32(a + 0x34U) == 0xE6667U - 0x19999U && w.r32(a) == 0x00048786U);
    w.w32(kSlot1, kObjectDeadHandlerAddress);   // its quarry is gone
    M1_CHECK(w.run() && (w.r32(a) == 0x00049DB4U || w.r32(a) == 0x00049DAEU));
    World p;
    p.wide_box(0x541A2U);
    p.add(0x00053FECU);
    M1_CHECK(p.run() && p.r32(a) == 0x00053FFEU && p.b(a + 0x67U) == 0xFFU && (p.b(a + 0x14U) & 0x80U) != 0U);
    return 0;
}

int charging_rebel() {
    const auto a = World::actor;
    for (const bool turn : {false, true}) {
        World w;
        w.ground();
        w.wide_box(0x8C03CU);
        w.add(turn ? 0x0008C5B0U : 0x0008C534U);
        w.b(a + 0x13U) = 0x40U;
        w.w16(a + 0x2CU, 0x70U); w.w16(a + 0x40U, 0x70U); w.w16(a + 0x6EU, 5U); w.w32(a + 0x60U, 0x10000U);
        w.c16(turn ? 0x8C2ECU : 0x8C286U, 0x0004U);
        M1_CHECK(w.run() && w.r32(a) == (turn ? 0x0008C5CEU : 0x0008C54EU) && w.r32(a + 0x60U) == 0U && w.r16(a + 0x6EU) == 4U);
        w.w32(a + 0x20U, 0U);   // no script counts as one that has ended
        M1_CHECK(w.run() && w.r32(a) == 0x0008C496U && w.r16(a + 0x6EU) == 3U);
    }
    // Two deaths recolour the body.
    const std::array<std::pair<std::uint32_t, std::uint16_t>, 2> recolours{{{0x8B6F4U, 0x385U}, {0x8B762U, 0x21AU}}};
    for (const auto& [callback, palette] : recolours) {
        World w;
        w.add(0x000659DAU);
        const auto want = std::make_unique<CartridgeRam>(w.ram());
        M1_CHECK(w.callback(callback));
        const auto slot = allocate_actor_palette_slot_in_work_ram(*want, a, palette, 0U);
        M1_CHECK(slot.valid && w.b(a + 0x12U) == want->bytes[a + 0x12U - 0x100000U]);
    }
    return 0;
}

int centipede() {
    const auto a = World::actor;
    constexpr std::uint32_t manager = 0x00104EFCU, front = 0x00104E54U;
    World w;
    w.wide_box(0xAE4C8U);
    w.add(0x000ACEA8U);
    hold(w, a);
    w.w32(a + 0x0CU, front); w.w32(front + 0x0CU, manager);
    w.b(manager + 0x94U) = 9U;
    w.b(a + 0x5EU) = 0xFFU; w.b(a + 0x94U) = 7U;
    w.w32(a + 0x34U, 0x50000U); w.w16(a + 0x92U, 5U); w.w16(a + 0x8CU, 2U); w.w16(a + 0x8AU, 0x1FU);
    M1_CHECK(w.run() && w.r32(a + 0x34U) == 0x50000U - 0xE000U && w.r16(a + 0x8CU) == 1U && w.b(a + 0x94U) == 7U && w.r16(a + 0x8AU) == 0x1FU);
    M1_CHECK(w.run() && w.r16(a + 0x8CU) == 5U && w.r32(w.r32(a + 8U)) == 0x00005066U && w.r16(w.r32(a + 8U) + 0x64U) == 0x1001U);
    w.w32(a, 0x000ACF78U);
    w.c16(0x68B0U, 0x0004U);
    w.wide_box(0xAD07EU);
    M1_CHECK(w.run() && w.r32(a) == 0x000AD04AU && w.b(manager + 0x94U) == 8U && w.b(a + 0x5FU) == 0xFFU && w.r32(a + 0x34U) == 0U);
    // A shot's burst lands within -7..+8 pixels and stays while it is on the screen.
    World s;
    s.add(0x000AC154U);
    s.b(a + 0x1AU) = 0x21U;
    s.w16(a + 0x2CU, 0x180U); s.w16(a + 0x40U, 0x180U);   // on the screen: Y 0x100..0x1FF
    s.c16(0x7E90U, 0x0004U);
    M1_CHECK(s.run() && s.r32(a) == 0x000AC19CU && s.b(a + 0x12U) == 0x21U && s.r16(a + 0x64U) == 0xE0EDU);
    M1_CHECK(s.r16(a + 0x28U) >= 0x79U && s.r16(a + 0x28U) <= 0x88U && s.r16(a + 0x2CU) >= 0x179U && s.r16(a + 0x2CU) <= 0x188U);
    s.w16(a + 0x28U, 0x141U);
    M1_CHECK(s.run() && s.r32(a) == kObjectDeadHandlerAddress);
    return 0;
}

int rocket() {
    const auto a = World::actor;
    World w;
    w.add(0x000659DAU);
    w.b(0x10C346U) = 1U; w.b(0x10C344U) = 2U; w.w16(0x10C34CU, 2U); w.b(a + 0x91U) = 1U; w.b(a + 0x5BU) = 3U;
    M1_CHECK(w.callback(0x95DB2U) && w.r16(0x10C34CU) == 1U && w.b(0x10C342U) == 1U);
    const auto shot = w.newest();
    M1_CHECK(w.r32(shot) == 0x0004D29CU && w.b(shot + 0x5BU) == 3U && w.b(shot + 0x6CU) == 0U);
    M1_CHECK(w.callback(0x95DB2U) && w.r16(0x10C34CU) == 0U && w.b(0x10C342U) == 2U && w.newest() != shot);
    const auto second = w.newest();
    M1_CHECK(w.callback(0x95DB2U) && w.newest() == second && w.b(0x10C342U) == 2U);   // empty
    w.w16(0x10C34CU, 5U);
    M1_CHECK(w.callback(0x95DB2U) && w.newest() == second && w.r16(0x10C34CU) == 4U);   // two in flight: the round is lost
    w.b(0x10C346U) = 3U;
    M1_CHECK(w.callback(0x95DB2U) && w.r16(0x10C34CU) == 4U);                           // another weapon by now
    w.b(0x10C346U) = 1U; w.b(0x10C342U) = 0U; w.b(a + 0x91U) = 2U;
    M1_CHECK(w.callback(0x95DB2U) && w.r32(w.newest()) == 0x0004D4E4U && w.b(0x10C342U) == 1U);   // the fat form's own rocket

    for (const std::uint8_t angle : {std::uint8_t{0U}, std::uint8_t{0x40U}, std::uint8_t{0xC0U}}) {   // level, up, down
        World f;
        f.wide_box(0x4D28CU);
        for (const std::uint32_t script : {0x4CF3EU, 0x4CF02U, 0x4CFF6U, 0x4D036U}) f.c16(script, 0x0004U);
        f.add(0x0004D29CU);
        f.b(a + 0x6CU) = angle; f.b(0x10C346U) = 1U; f.b(0x10C342U) = 1U;
        M1_CHECK(f.run() && f.r32(a) == 0x0004D334U && f.r16(a + 0x64U) == 0xE000U && ((f.b(a + 0x13U) & 2U) != 0U) == (angle == 0xC0U));
        M1_CHECK(f.run() && f.r32(a + (angle == 0U ? 0x30U : 0x34U)) == (angle == 0xC0U ? 0xFFFFA000U : 0x6000U));
        M1_CHECK(f.r32(f.r32(a + 8U)) == 0x0004D6C2U);   // smoke on the first frame of flight
        if (angle == 0U) {      // without a target the pull is what the hit test leaves in D0: the sign of the box's left edge
            for (const std::uint16_t left : {std::uint16_t{0U}, std::uint16_t{0xFFFCU}}) {
                f.c16(0x4D170U, left); f.c16(0x4D174U, 0x0010U); f.c16(0x4D176U, 0x0010U); f.c16(0x4D17AU, 0xFFFFU);
                f.w32(a, 0x0004D334U); f.w32(a + 0x34U, 0U); f.w32(a + 0x7CU, 0U); f.w32(a + 0x80U, 0U);
                f.w32(a + 0x3CU, 0x00800000U); f.w32(a + 0x40U, 0x01800000U);
                M1_CHECK(f.run() && f.r32(a + 0x34U) == (left == 0U ? 0U : 0xFFFFFC00U));
            }
        }
        f.w32(a, 0x0004D488U);
        M1_CHECK(f.run() && f.r32(a) == 0x0004D4CCU && f.b(0x10C342U) == 0U);
        f.w32(a + 0x20U, 0U);   // no script counts as one that has ended
        M1_CHECK(f.run() && f.r32(a) == kObjectDeadHandlerAddress);
    }
    // The impact flash 0x04D1C0: offset (mirrored with the shot), its own script and attack box.
    World i;
    i.add(0x000659DAU);
    i.c16(0xF0000U, 0x1412U); i.c32(0xF0002U, 0x4D1C0U); i.c16(0xF0006U, 0x0010U); i.c16(0xF0008U, 0x0004U);
    i.c32(0xF000AU, 0x6758U); i.c32(0xF000EU, 0x4D150U); i.c16(0xF0012U, 0x0004U);
    i.w32(a + 0x20U, 0xF0000U); i.b(a + 0x13U) = 1U;
    M1_CHECK(i.run());
    const auto flash = i.newest();
    M1_CHECK(i.r32(flash) == 0x0004D22EU && i.r32(flash + 0x20U) == 0x6758U && i.r32(flash + 0x6CU) == 0x4D150U);
    M1_CHECK(i.r16(flash + 0x28U) == 0x70U && i.r16(flash + 0x2CU) == 0x84U && i.b(flash + 0x13U) == 1U);
    i.wide_box(0x4D226U);
    i.c16(0x6758U, 0x0004U);
    M1_CHECK(i.run(flash) && i.r32(flash) == 0x0004D250U && i.run(flash) && i.r32(flash) == 0x0004D266U);
    return 0;
}

int refused_before() {   // branches inside translated states that used to be refused
    const auto a = World::actor;
    // The rider's side of a dismount, 0x094898: reason 2 (the vehicle sank) is a small hop, unknown reasons leap off.
    for (const std::uint8_t reason : {std::uint8_t{1U}, std::uint8_t{2U}, std::uint8_t{6U}, std::uint8_t{4U}}) {
        World w;
        w.c32(0x917D4U, 0xF0000U); w.c32(0x91694U, 0xF0000U); w.c16(0xF0000U, 0x0004U);   // fall and leap scripts, on foot
        player(w, 0x80U, true);
        w.w32(kSlot1, 0x0009482EU);
        w.w32(kSlot1 + 0x7AU, 0x00094EF0U); w.w16(kSlot1 + 0x8EU, 0xFFFFU); w.b(kSlot1 + 0x92U) = 0xFFU;   // no arms, no form change
        w.no_hurtbox(0xF7714U);
        w.c32(0x91CD4U, 0xF0000U);                                                // the arms in a fall
        for (unsigned k = 0U; k < 16U; ++k) w.c16(0x90E44U + k * 2U, 0xFFFFU);    // no arm state restarts itself
        w.c32(0x8ED2CU, 0x001C0000U); w.c32(0x8ED30U, 0x010801E0U);               // how far a player may move
        w.w32(kSlot1 + 0x28U, 0x00800000U); w.w32(kSlot1 + 0x2CU, 0x01800000U); w.w16(kSlot1 + 0x40U, 0x180U);
        w.b(kSlot1 + 0x98U) = 0x80U;                 // seated until now
        w.w32(0x10E882U + 6U, kPrimaryTerrainGridObjectAddress);   // the frame, X and Y the rider is left at
        w.w32(0x10E882U + 0x0AU, 0x00800000U); w.w32(0x10E882U + 0x0EU, 0x01800000U);
        w.b(0x10E882U + 0x1DU) = reason;
        const auto result = run_player_actor_in_work_ram(w.ram(), w.p1, w.p2, kSlot1, 0U);
        if (reason == 4U) {                          // 0x0948FA, the ejection: not translated
            M1_CHECK(!result.ok);
            continue;
        }
        M1_CHECK(result.ok && (w.b(kSlot1 + 0x98U) & 0x80U) == 0U);
        const auto vy = static_cast<std::int32_t>(w.r32(kSlot1 + 0x34U));
        M1_CHECK(reason == 2U ? vy > 0 && vy < 0x20000 : vy > 0x20000);
        M1_CHECK(w.r32(kSlot1) == (reason == 2U ? 0x00093FEAU : 0x000949D2U));
    }
    {   // The sunbathing rebel 0x08E03A falls (0x08D95A) when there is no ground below it.
        World w;
        w.wide_box(0x8E170U);
        w.difficulty(0xF98E8U, 0U);
        w.add(0x0008E03AU);
        M1_CHECK(w.run() && w.r32(a) == 0x0008D988U);
    }
    for (const bool wet : {false, true}) {   // A soldier set down in water (+0x6A = 3) waits there, 0x040F98.
        World w;
        w.ground();
        w.wide_box(0x42A2EU); w.no_hurtbox(0x429F2U);
        w.difficulty(0xF87BCU, 0x40U); w.difficulty(0xF8810U, 0x20U); w.difficulty(0xF8822U, 0x40U);
        player(w, 0x20U, true);
        w.add(0x00040CFCU);
        w.b(a + 0x6AU) = wet ? 3U : 0U;
        for (unsigned k = 0U; k < 8U; ++k) w.p1[0xF0100U + k] = wet ? 3U : 0U;   // the surface class of every terrain group
        w.w32(0x10C360U, 0xF0100U);
        M1_CHECK(w.run());
        M1_CHECK(wet == (w.r32(a) == 0x00040FAEU && w.r32(a + 0x20U) == 0x00042A5EU));
    }
    for (const std::uint16_t left : {std::uint16_t{0x1EU}, std::uint16_t{0x1DU}}) {
        // The street merchant 0x05B284 calls a child on stage; with 0x1D slots or fewer left it goes on without one.
        World w;
        w.wide_box(0x5B222U);
        w.add(0x0005B284U);
        w.w16(0x105AD0U, left); w.w16(0x10E7A0U, 0x40U); w.w16(a + 0x6CU, 0x20U);
        M1_CHECK(w.run() && w.r32(a) == 0x0005B2DAU);
        constexpr std::uint32_t kListEnd = 0x1010A4U;   // children go in right after their parent
        M1_CHECK((w.r32(a + 8U) == kListEnd) == (left == 0x1DU) && w.r16(World::scratch + 0x6CU) == (left == 0x1DU ? 0x20U : 0U));
        // The gun callback 0x0D5D2A likewise: shell and flash, or neither.
        World g;
        g.wide_box(0xD650AU);
        g.add(0x000659DAU);
        g.w16(0x105AD0U, static_cast<std::uint16_t>(left + 1U)); g.w32(a + 0x70U, 0x12345678U);
        if (left == 0x1DU) g.w16(0x105AD0U, left);
        M1_CHECK(g.callback(0xD5D2AU) && (g.r32(a + 8U) == kListEnd) == (left == 0x1DU));
        M1_CHECK(left == 0x1DU ? g.r32(World::scratch + 0x70U) == 0x12345678U
                               : g.r32(g.r32(a + 8U)) == 0x000D5E72U && g.r32(g.r32(g.r32(a + 8U) + 8U) + 0x70U) == 0x12345678U);
    }
    return 0;
}
}  // namespace

int stage_mission_one() {
    for (const auto test : {ground_probe, slug_attack, sinking, hiding_rebel, grenadier_and_prop, charging_rebel, centipede, rocket, refused_before})
        if (const int failed = test()) return failed;
    return EXIT_SUCCESS;
}
