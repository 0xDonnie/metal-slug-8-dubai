// The enemies and bosses of "Metal Slug 8: Dubai" (tools/dubai). Nothing here is the original's: it is an enhancement for one mod,
// built on the services of the original's actors. It does something only when the program ROM holds the directory that
// tools/dubai/cast.py writes at P1 0x0DFE00, where the original has nothing; without the mod no actor ever names these handlers.
//
// An event script spawns the handler 0x0DFF00 with the number of a role in +0x6C; the other handlers are parts and shots.
// Everything an actor remembers is in its own record in work RAM, so saving, the online game and replays work as for any other.
#include "campaign_actor.h"
#include "dubai_pictures.h"

#include <algorithm>
#include <array>

namespace mslug2::recomp {
namespace {

constexpr u32 kDirectory = 0x0DFE00U, kMagic = 0x44554238U;
constexpr u32 kActor = 0x0DFF00U, kShot = 0x0DFF04U, kTentacle = 0x0DFF08U, kCar = 0x0DFF0CU, kWave = 0x0DFF10U, kRunning = 0x0DFF14U, kSpark = 0x0DFF18U;
constexpr u32 kTunes = 0x0DFF40U;                                  // the song of every boss, by role (tools/dubai/music.py)
constexpr u32 kPlayers[]{0x101494U, 0x10153CU}, kEffects = 0x1013ECU;

enum Role : u16 { rFalcon, rKraken, rSerpent, rScorpion, rGiant, rGenie, rRifle, rBlade, rShield, rJet, rRocket, rDrone, rDog, rTank, rParty, rRacer };
// Voices of the new ones: numbers that the original's program never asks for, with the recordings of tools/dubai/voices.py.
enum Voice : u16 { vFalcon = 0x10A9U, vKraken = 0x10AFU, vSerpent = 0x10B1U, vScorpion = 0x10B3U, vGiant = 0x10ABU, vGenie = 0x10BFU, vRacer = 0x10C6U, vDrone = 0x10EAU };
enum Shot : u16 { sFeather, sBolt, sBall, sOrb, sBomb, sMissile, sBarrel, sBox, sGrenade, sAcid, sLightning };

// Fields of a record that the original's services leave alone. A record has 0xA8 bytes.
constexpr u32 kRole = 0x6CU, kSide = 0x6EU, kKind = 0x70U, kSheet = 0x72U, kParent = 0x74U;
constexpr u32 kPhase = 0x78U, kTime = 0x7AU, kCount = 0x7CU, kLast = 0x7EU, kPicture = 0x80U, kFloor = 0x82U, kFull = 0x84U, kClock = 0x86U;
constexpr u32 kX = 0x88U, kY = 0x8CU, kVx = 0x90U, kVy = 0x94U, kGoalY = 0x98U, kFree = 0x9CU, kReady = 0xA0U;
constexpr u32 kSting = 0x74U, kStingBox = 0x90U;                    // the scorpion's: it needs neither parent nor speeds

struct DubaiActor : CampaignActor {
    // --- The directory ---
    u32 sheet(unsigned number) { return r32(kDirectory + 8U + 4U * number); }
    u32 box(unsigned number) { return r32(kDirectory + 8U + 4U * r32(kDirectory + 4U) + 4U * number); }

    // --- Colours: like 0x086098, but for a palette at any address ---
    void colours(u32 source) {
        const u8 held = byte(0x1BU);
        if (held >= 4U) return;
        u32 free = 0U, found = 0U;
        for (u32 slot = 0x100U; slot-- > 0x10U;) {
            const u32 record = 0x10921AU + slot * 16U;
            const auto users = r16(record);
            if (r32(record + 2U) == source && users != 0U && users < 0x8000U && (r8(record + 0x0BU) & 1U) == 0U) { found = slot; break; }
            if (free == 0U && users == 0U) free = slot;
        }
        const u32 slot = found != 0U ? found : free;
        if (slot == 0U) return;                                   // none left: it wears what it wears
        const u32 record = 0x10921AU + slot * 16U;
        if (found == 0U) {
            w32(record + 2U, source);
            w32(record + 6U, 0U);
            w8(record + 0x0CU, r8(record + 0x0CU) | 1U);
        }
        w16(record, r16(record) + 1U);
        w8(record + 0x0BU, 0U);
        byte(0x17U + held) = static_cast<u8>(slot);
        byte(0x12U) = static_cast<u8>(slot);
        byte(0x1BU) = static_cast<u8>(held + 1U);
    }
    void dress(unsigned number) {
        release_palettes();
        word(kSheet, number);
        const u32 at = sheet(number);
        if (at == 0U) return;
        const u32 first = r32(at + 4U);
        for (u32 k = 0U; k <= r16(at); ++k) colours(first + 32U * k);
    }

    // --- Pictures ---
    void depth(u16 value) { word(0x64U, value); word(0x1EU, value); }
    void show(unsigned picture, int dx = 0, int dy = 0) {          // offsets as for an actor that faces left
        const u32 at = sheet(word(kSheet));
        if (at == 0U) return;
        const u32 count = r16(at);
        if (picture >= r16(at + 2U)) return;
        const u8 flash = byte(0x5AU) & 7U, wears = byte(0x12U);
        const bool white = flash != 0U && (flash & 1U) == 0U && byte(0x1BU) > count;
        if (bit(0x13U, 0U)) dx = -dx;
        dx = dx * (byte(0x1CU) + 1) / 256;                          // what grows out of the ground stays together
        dy = dy * (byte(0x1DU) + 1) / 256;
        for (u32 part = r32(at + 8U + 4U * picture); ok; part += 6U) {
            const auto palette = r16(part);
            if (palette == 0xFFFFU) break;
            byte(0x12U) = byte(0x17U + (white ? count : palette));
            draw_at(r32(part + 2U), static_cast<u32>(static_cast<u16>(dx)) << 16U | static_cast<u16>(dy));
        }
        byte(0x12U) = wears;
    }
    void flash_fades() { if ((byte(0x5AU) & 7U) != 0U) byte(0x5AU) = static_cast<u8>((byte(0x5AU) & 7U) - 1U); }

    // --- Small helps ---
    void phase(u16 next) { word(kPhase, next); word(kTime, 0U); word(kCount, 0U); }
    s16 x() { return sword(0x3CU); }
    s16 y() { return sword(0x40U); }
    bool mirrored() { return bit(0x13U, 0U); }
    void face(bool right) { byte(0x13U) = static_cast<u8>((byte(0x13U) & ~1U) | (right ? 1U : 0U)); }
    u16 ahead(int distance) { return static_cast<u16>(mirrored() ? -distance : distance); }     // offsets are drawn facing left
    u32 speed_ahead(s32 speed) { return static_cast<u32>(mirrored() ? speed : -speed); }
    static s32 magnitude(s32 v) { return v < 0 ? -v : v; }
    bool every(u16 frames, u16 at = 0U) { return word(kTime) % frames == at; }
    unsigned level() { return r8(0x10FD8BU) & 7U; }                // 0 easiest .. 7
    u16 health(u32 base) {
        const bool both = r32(kPlayers[0]) != 0x214AU && r32(kPlayers[1]) != 0x214AU;
        return static_cast<u16>(std::min<u32>(0x7000U, base * (7U + level()) / 10U * (both ? 5U : 4U) / 4U));
    }
    // The nearest player who can be aimed at; 0: nobody.
    u32 prey() {
        u32 best = 0U;
        s32 least = 0x7FFF;
        for (u8 k = 0U; k < 2U; ++k) {
            const auto got = f_0032A8(k);
            if (!got.carry) continue;
            const s32 gap = magnitude(static_cast<s16>(r16(kPlayers[k] + 0x3CU)) - x());
            if (gap < least) { least = gap; best = kPlayers[k]; }
        }
        return best;
    }
    s16 prey_x(s16 otherwise = 0xA0) { const auto p = prey(); return p != 0U ? static_cast<s16>(r16(p + 0x3CU)) : otherwise; }
    s16 prey_y() { const auto p = prey(); return p != 0U ? static_cast<s16>(r16(p + 0x40U)) : sword(kFloor); }
    void face_prey() { face(prey_x(static_cast<s16>(mirrored() ? 0x200 : -0x100)) > x()); }

    // amplitude in pixels, angle 0..FFFF: 16.16
    s32 wave(s32 amplitude, u16 angle) {
        const auto one = [&](u8 at) { return static_cast<s32>(polar(static_cast<u32>(amplitude) << 9U, at).y); };
        const u8 at = static_cast<u8>(angle >> 8U);
        const s32 from = one(at), to = one(static_cast<u8>(at + 1U));
        return (from + (to - from) * static_cast<s32>(angle & 0xFFU) / 256) * 128;
    }

    // --- A place on the screen instead of in the map: for those who fly with the camera ---
    void put() {
        lng(0x28U, lng(kX) - r32(0x10E77EU));
        lng(0x2CU, lng(kY) - r32(0x10E782U));
        lng(0x38U, 0x10E76AU);
        refresh();
    }
    void take_place() { lng(kX, lng(0x3CU)); lng(kY, lng(0x40U)); }
    void glide() { lng(kX, lng(kX) + lng(kVx)); lng(kY, lng(kY) + lng(kVy)); put(); }
    void toward(s32 px, s32 py, int ease, s32 most) {               // speed to a point, soft
        const auto part = [&](u32 field, u32 speed, s32 goal) {
            const s32 want = std::clamp((goal * 65536 - static_cast<s32>(lng(field))) / ease, -most, most);
            const s32 has = static_cast<s32>(lng(speed));
            lng(speed, static_cast<u32>(has + (want - has) / 6));
        };
        part(kX, kVx, px);
        part(kY, kVy, py);
    }
    bool near_goal(s32 px, s32 py, s32 reach) { return magnitude(sword(kX) - px) <= reach && magnitude(sword(kY) - py) <= reach; }
    void find_floor() {                                             // the height of the ground here, on the screen
        const auto kept_y = lng(0x2CU);
        lng(0x2CU, lng(0x2CU) + 0x100000U);
        refresh();
        snap_to_floor();
        refresh();
        word(kFloor, word(0x40U));
        lng(0x2CU, kept_y);
        refresh();
    }

    // --- Shots, explosions ---
    u32 shoot(u16 kind, int dx, int dy, s32 vx, s32 vy, u16 more = 0U) {
        const auto child = spawn(kShot, 0x10U, kEffects);
        if (!child.made) return 0U;
        place(child.a0, ahead(dx), static_cast<u16>(dy));
        w16(child.a0 + kRole, kind);
        w16(child.a0 + kSide, more);
        w32(child.a0 + kVx, static_cast<u32>(vx));
        w32(child.a0 + kVy, static_cast<u32>(vy));
        w16(child.a0 + kReady, 0U);
        return child.a0;
    }
    u32 aim(u16 kind, int dx, int dy, u32 speed, int turn = 0, int up = 0x18) {
        const auto player = prey();
        const s16 from_x = static_cast<s16>(x() + static_cast<s16>(ahead(dx))), from_y = static_cast<s16>(y() + dy);
        u8 angle = mirrored() ? 0U : 0x80U;
        if (player != 0U) angle = static_cast<u8>(heading(static_cast<u16>(r16(player + 0x3CU) - from_x), static_cast<u16>(r16(player + 0x40U) + up - from_y)));
        const auto way = polar(speed, static_cast<u8>(angle + turn));
        return shoot(kind, dx, dy, static_cast<s32>(way.x), static_cast<s32>(way.y));
    }
    // In an arc that comes down where the player is; frames of flight.
    u32 lob(u16 kind, int dx, int dy, s32 frames, s32 miss = 0) {
        const s32 from = x() + static_cast<s16>(ahead(dx)), way = prey_x() + miss - from;
        const s32 fall = 0x3000;
        const s32 drop = (sword(kFloor) - (y() + dy)) * 65536;
        return shoot(kind, dx, dy, way * 65536 / frames, drop / frames + fall * frames / 2);
    }
    void boom(int dx, int dy, bool loud = true) {
        const auto child = spawn(0xD04F0U, 0x2CU, kEffects);
        if (child.made) place(child.a0, ahead(dx), static_cast<u16>(dy));
        if (loud) sound(0x102FU);
    }
    void burst(bool loud) {                                         // the impact of the original's shells
        const auto child = spawn(0x4C2EU, 0x2CU, kEffects);
        if (child.made) {
            place(child.a0, 0U, 4U);
            w32(child.a0 + 0x78U, 0x7E90U);
        }
        if (loud) sound(0x1021U);
    }
    void small_smoke(int dx, int dy) {
        const auto child = spawn(0x5066U, 0x2CU);
        if (!child.made) return;
        place(child.a0, ahead(dx), static_cast<u16>(dy));
        w16(child.a0 + 0x64U, 0x1001U);
        w16(child.a0 + 0x1EU, 0x1001U);
    }
    void ground_wave(int dx, int way, u16 picture, u16 life) {      // dust or sand that runs along the ground
        const auto child = spawn(kWave, 0x10U, kEffects);
        if (!child.made) return;
        place(child.a0, ahead(dx), 0U);
        w16(child.a0 + kRole, picture);
        w16(child.a0 + kSide, life);
        w16(child.a0 + kReady, 0U);
        w32(child.a0 + kVx, static_cast<u32>(way));
    }
    void shake() { f_09B132(); }

    // --- Being hit ---
    bool struck(unsigned boxes) {                                   // true once it has no health left
        lng(0x50U, box(boxes));
        hurt();
        byte(0x58U) = 0U;
        return bit(0x14U, 7U);
    }
    void open(bool yes) { byte(0x14U) = static_cast<u8>((byte(0x14U) & ~0x40U) | (yes ? 0U : 0x40U)); }
    void armour(bool half) { lng(0x54U, half ? box(dubai::box::half) : 0U); }
    void bump(unsigned what) { strike(box(what)); }
    bool weak(unsigned percent) { return word(0x4EU) * 100U < word(kFull) * percent; }
    void forget() { byte(0x67U) = 0xFFU; }                          // the event script counts it no more
    bool lost() {                                                   // far outside
        return x() < -0x68 || x() > 0x1D0 || y() < 0xC0 || y() > 0x260;
    }

    // ==================================================================================================================
    // The common ones
    // ==================================================================================================================
    void ground() {                                                 // along the ground at +0x60, or falling
        if (bit(0x13U, 6U)) {
            lng(0x30U, lng(0x60U));
            slide_surface();
        } else {
            fall_surface();
        }
    }
    void go(s32 speed) { lng(0x60U, static_cast<u32>(speed)); if (!bit(0x13U, 6U)) lng(0x30U, static_cast<u32>(speed)); }
    void wear(unsigned picture) { word(kPicture, picture); }

    void soldier_starts() {
        const u16 role = word(kRole);
        dress(role == rRifle ? dubai::android::sheet : dubai::guard::sheet);
        depth(0x8800U);
        word(0x4EU, role == rShield ? 60U : 1U);
        word(kFull, word(0x4EU));
        word(kClock, role == rShield ? 120U + random(40U) : 60U + random(70U));         // how near it comes
        snap_to_floor();
        refresh();
        lng(0x60U, 0U);
        lng(0x30U, 0U);
        lng(0x34U, 0U);
        if (word(kKind) == 2U) {                                    // from a roof
            lng(0x2CU, lng(0x2CU) + 0x900000U);
            byte(0x13U) &= static_cast<u8>(~0x40U);
            refresh();
        }
    }
    void soldier_dies() {
        forget();
        release_palettes();
        dress(dubai::android::sheet);
        byte(0x5AU) = 0U;
        lng(0x50U, 0U);
        go(mirrored() ? -0x10000 : 0x10000);
        sound(0x1021U);
        phase(20U);
    }
    void soldier_falls() {
        const u16 t = word(kTime);
        if (t == 14U) go(0);
        if (t == 30U) { boom(0, 0x10); }
        ground();
        if (t >= 64U && (t & 2U) != 0U) { if (t > 90U) leave(); return; }
        show(t < 14U ? dubai::android::hit : t < 30U ? dubai::android::knees : dubai::android::heap);
    }
    void soldier() {
        using namespace dubai;
        const u16 role = word(kRole), t = word(kTime);
        if (word(kPhase) == 20U) { soldier_falls(); return; }
        const s32 gap = prey_x(static_cast<s16>(x() + (mirrored() ? 200 : -200))) - x(), far = magnitude(gap);
        const bool inside = x() > 0x10 && x() < 0x130;
        const s32 pace = role == rBlade ? 0x1C000 : role == rShield ? 0x9000 : 0x14000;
        switch (word(kPhase)) {
        case 0:                                                     // comes
            if (every(8U)) face(gap > 0);
            go(mirrored() ? pace : -pace);
            wear(role == rRifle ? android::run0 + (t / 6U & 3U) : role == rBlade ? guard::blade_run0 + (t / 6U & 1U) :
                 role == rShield ? guard::shield_walk0 + (t / 11U & 1U) : guard::rocket_walk0 + (t / 9U & 1U));
            if (inside && (far < (role == rBlade ? 0x24 : sword(kClock)) || t > 170U)) { go(0); phase(role == rBlade ? 3U : 1U); }
            break;
        case 1:                                                     // aims
            face(gap > 0);
            go(0);
            wear(role == rRifle ? android::aim : role == rShield ? guard::shield_walk0 : guard::rocket_aim);
            if (role == rRifle && t == 0U && random(4U) == 0U) phase(4U);
            else if (t >= (role == rShield ? 20U : 34U) - 2U * level()) phase(2U);
            break;
        case 2:                                                     // fires
            wear(role == rRifle ? android::fire : role == rShield ? guard::shield_shoot : guard::rocket_fire);
            if (t == 0U) {
                if (role == rRocket) shoot(sMissile, -26, 26, static_cast<s32>(speed_ahead(0x8000)), 0);
                else shoot(sBolt, -26, role == rRifle ? 31 : 27, static_cast<s32>(speed_ahead(0x28000)), 0);
                sound(role == rRocket ? 0x1067U : 0x1022U);
            }
            if (role == rShield && t == 12U) { shoot(sBolt, -26, 27, static_cast<s32>(speed_ahead(0x28000)), 0); sound(0x1022U); }     // a second one
            if (role == rRifle && t >= 5U) wear(android::aim);
            if (t >= (role == rShield ? 24U : 16U)) {
                word(kLast, word(kLast) + 1U);
                word(kClock, 50U + random(80U));
                phase(word(kLast) % 2U == 0U && role != rRocket ? 0U : 5U);
            }
            break;
        case 3:                                                     // the sabre
            wear(t < 13U ? guard::blade_up : guard::blade_cut);
            if (t == 13U) sound(0x1021U);
            if (t >= 13U && t < 19U) bump(box::sabre);
            if (t >= 30U) phase(5U);
            break;
        case 4:                                                     // a grenade
            wear(t < 16U ? android::stand : android::throwing);
            if (t == 20U) lob(sGrenade, -14, 38, 52);
            if (t >= 40U) phase(5U);
            break;
        case 5:                                                     // waits
            wear(role == rRifle ? android::stand : role == rBlade ? guard::blade_run0 : role == rShield ? guard::shield_walk0 : guard::rocket_aim);
            if (t >= (role == rShield ? 30U : 46U)) phase(far < 0x28 && role == rRifle ? 6U : 0U);
            break;
        case 6:                                                     // springs back
            wear(android::jump);
            if (t == 0U) {
                face(gap > 0);
                byte(0x13U) &= static_cast<u8>(~0x40U);
                lng(0x34U, 0x50000U);
                lng(0x30U, speed_ahead(-0x18000));
            } else if (bit(0x13U, 6U)) {
                phase(1U);
            }
            break;
        default: phase(0U);
        }
        if (!bit(0x13U, 6U) && role == rRifle) wear(android::jump);
        ground();
        show(word(kPicture));
        if (struck(role == rShield ? box::guarded : box::soldier)) { soldier_dies(); return; }
        if (role == rShield && word(0x4EU) <= 20U) {                // the shield is gone: a common one now
            debris_shower(0U, 0x18U, 5U, 0U, 3U, 2U, 1U, 1U, 7U);
            sound(0x1021U);
            word(kRole, rRifle);
            word(0x4EU, 1U);
            dress(android::sheet);
            phase(6U);
        }
        if (lost() && word(kTime) > 60U) leave();
    }

    // --- In the air: the one with the jet pack and the drone ---
    void flyer_starts() {
        const bool drone = word(kRole) == rDrone;
        dress(drone ? dubai::machines::sheet : dubai::guard::sheet);
        depth(0x8700U);
        word(0x4EU, !drone ? 4U : word(kKind) == 1U ? 10U : health(50U));
        word(kFull, word(0x4EU));
        find_floor();
        take_place();
        lng(kVx, 0U);
        lng(kVy, 0U);
        word(kClock, rng());
        word(kGoalY, word(kFloor) + (drone ? 88U : 78U) + random(24U));
        if (word(kKind) != 1U) face(x() < 0xA0);
    }
    void flyer() {
        using namespace dubai;
        const bool drone = word(kRole) == rDrone, chain = drone && word(kKind) == 1U;
        const u16 t = word(kTime);
        word(kClock, word(kClock) + 0x280U);
        if (word(kPhase) == 20U) {                                  // falls
            lng(kVy, lng(kVy) - 0x3000U);
            glide();
            if (every(5U)) small_smoke(0, 0x10);
            show(drone ? static_cast<unsigned>(machines::drone_broken) : guard::jet_fly);
            if (y() <= sword(kFloor) + 4) {
                boom(0, 0x10);
                if (drone) { emitter(0xCE850U); f_0062AE(4U); }
                leave();
            }
            return;
        }
        const s32 bob = wave(6, word(kClock)) >> 16;
        if (chain) {                                                // across the screen in a wave
            if (t == 0U) lng(kVx, word(kSide) != 0U ? 0x18000U : 0U - 0x18000U);
            lng(kX, lng(kX) + lng(kVx));
            lng(kY, (static_cast<u32>(sword(kFloor) + 72) << 16U) + static_cast<u32>(wave(28, static_cast<u16>(t * 0x300U))));
            face(static_cast<s32>(lng(kVx)) > 0);
            put();
            if (every(70U, 40U) && x() > 8 && x() < 0x138) aim(sBolt, 0, 6, 0x1C000U);
        } else {
            const s16 px = prey_x();
            const s32 side = x() > px ? 1 : -1;
            const bool low = word(kPhase) == 2U;                    // down to where every gun reaches it
            const s32 reach = word(kPhase) == 1U ? 0 : low ? 96 : 84;                                  // now and then right above
            toward(std::clamp<s32>(px + side * reach, 0x18, 0x128), low && t < 96U ? sword(kFloor) + 34 + bob / 2 : sword(kGoalY) + bob, low ? 20 : 34, 0x1A000);
            glide();
            if (every(8U)) face(px > x());
            if (word(kPhase) == 0U) {
                const u16 pause = drone ? 74U : 56U;
                if (t >= pause && x() > 8 && x() < 0x138) {
                    const u16 shots = drone ? 3U : 2U, k = static_cast<u16>(t - pause);
                    if (k % 9U == 0U) { aim(sBolt, drone ? -20 : -12, drone ? 4 : 14, 0x20000U); if (k == 0U) sound(0x1022U); }
                    if (k / 9U >= shots) {
                        word(kLast, word(kLast) + 1U);              // the drone comes down every second time
                        phase(!drone ? 1U : word(kLast) % 2U != 0U ? 2U : 1U);
                    }
                }
            } else if (word(kPhase) == 2U) {
                if (t == 0U) sound(vDrone);
                if (t == 70U && x() > 8 && x() < 0x138) { shoot(sBolt, -20, 0, static_cast<s32>(speed_ahead(0x24000)), 0); sound(0x1022U); }
                if (t >= 130U) phase(0U);
            } else {
                if (drone && t >= 30U && magnitude(px - x()) < 0x18 && word(kCount) == 0U) {
                    shoot(sBomb, 0, -4, 0, 0);
                    word(kCount, 1U);
                }
                if (!drone && (t == 26U || t == 40U) && x() > 8 && x() < 0x138) {     // one at the player, one to where the player is going
                    const u32 player = prey();
                    const s32 runs = player != 0U ? static_cast<s32>(r32(player + 0x30U)) : 0;
                    lob(sGrenade, 0, -4, 34, t == 26U ? 0 : std::clamp(runs / 0x800 * 34 / 32, -100, 100));
                }
                if (t >= (drone ? 100U : 64U)) phase(0U);
            }
        }
        if (drone) show((t / 2U & 1U) != 0U ? machines::drone1 : machines::drone0);
        else show(word(kPhase) == 0U && t > 42U ? guard::jet_fire : guard::jet_fly);
        if (struck(drone ? box::drone : box::airman)) {
            forget();
            lng(0x50U, 0U);
            byte(0x5AU) = 0U;
            sound(0x1021U);
            lng(kVy, 0x10000U);
            phase(20U);
            return;
        }
        if (chain && (x() < -0x40 || x() > 0x1C0) && t > 60U) leave();
    }

    // --- The robot dog ---
    void dog_starts() {
        dress(dubai::machines::sheet);
        depth(0x8810U);
        word(0x4EU, 10U);
        word(kFull, 10U);
        snap_to_floor();
        refresh();
        if (word(kKind) == 2U) {
            lng(0x2CU, lng(0x2CU) + 0x900000U);
            byte(0x13U) &= static_cast<u8>(~0x40U);
            refresh();
        }
        face(x() < 0xA0);
    }
    void dog() {
        using namespace dubai;
        const u16 t = word(kTime);
        const s32 gap = prey_x() - x();
        switch (word(kPhase)) {
        case 0:                                                     // runs
            go(mirrored() ? 0x28000 : -0x28000);
            wear(machines::dog0 + (t / 5U & 1U));
            if (bit(0x13U, 6U) && magnitude(gap) < 0x50 && magnitude(gap) > 0x20 && (gap > 0) == mirrored() && word(kLast) == 0U) phase(1U);
            else if ((mirrored() ? x() > 0x128 : x() < 0x18) && t > 30U) { face(!mirrored()); go(0); word(kLast, 0U); phase(2U); }
            break;
        case 1:                                                     // crouches, then leaps
            if (t < 12U) { go(0); wear(machines::dog0); break; }
            wear(machines::dog_leap);
            if (t == 12U) {
                byte(0x13U) &= static_cast<u8>(~0x40U);
                lng(0x34U, 0x48000U);
                lng(0x30U, speed_ahead(0x30000));
                sound(0x1022U);
            } else if (bit(0x13U, 6U)) {
                word(kLast, 1U);
                phase(0U);
            }
            break;
        default:                                                    // turns round
            wear(machines::dog0);
            if (t > 24U) phase(0U);
        }
        if (!bit(0x13U, 6U)) wear(machines::dog_leap);
        if (word(kPhase) == 1U && t > 12U) fall_surface();
        else ground();
        show(word(kPicture));
        if (word(kPhase) != 2U) bump(box::teeth);
        if (struck(box::dog)) {
            boom(0, 8);
            debris_shower(0U, 0x0CU, 6U, 0U, 3U, 2U, 1U, 1U, 7U);
            leave();
            return;
        }
        if (lost()) leave();
    }

    // --- The tank that floats: kind 0 light, 1 heavy ---
    void tank_starts() {
        dress(dubai::machines::sheet);
        depth(0x8820U);
        const bool heavy = word(kKind) == 1U;
        word(0x4EU, health(heavy ? 420U : 170U));
        word(kFull, word(0x4EU));
        snap_to_floor();
        refresh();
        face(x() < 0xA0);
        word(kClock, 0x58U + random(0x30U));
        sound(0x1072U);
    }
    void tank() {
        using namespace dubai;
        const bool heavy = word(kKind) == 1U;
        const u16 t = word(kTime);
        const s16 px = prey_x();
        const s32 gap = px - x();
        const int bob = static_cast<int>(wave(3, static_cast<u16>(r16(0x10000EU) * 0x300U + a)) >> 16) + 3;
        if (word(kPhase) == 20U) {
            if (every(9U)) { const auto up = static_cast<int>(random(36U)) + 6; boom(static_cast<int>(random(70U)) - 35, up, every(18U)); }   // one after the other: compilers differ in the order of arguments
            if (t == 50U) {
                shake();
                emitter(0xCE850U);
                f_0062AE(8U);
                forget();
            }
            show(machines::tank_wreck, 0, 0);
            ground();
            if (t > 50U && every(12U)) small_smoke(static_cast<int>(random(40U)) - 20, 24);
            if (t > 150U && (t & 2U) != 0U) byte(0x1DU) = byte(0x1DU) > 16U ? static_cast<u8>(byte(0x1DU) - 16U) : u8{0U};
            if (t > 180U) leave();
            return;
        }
        switch (word(kPhase)) {
        case 0: {
            const s32 want = magnitude(gap) - sword(kClock);
            const s32 pace = heavy ? 0x9000 : 0xE000;
            if (x() > 0x110) go(-pace);                             // always into the picture first: nobody can hit it outside,
            else if (x() < 0x30) go(pace);                          // and the camera may be waiting for its end
            else go(magnitude(want) < 6 ? 0 : ((want > 0) == (gap > 0) ? pace : -pace));
            if (every(16U)) face(gap > 0);
            if (t > (heavy ? 70U : 90U) && x() > 0x10 && x() < 0x130) phase(static_cast<u16>(1U + random(2U)));
            break;
        }
        case 1:                                                     // the cannon, straight
            go(0);
            if (t == 24U || (heavy && (t == 44U || t == 64U))) {
                aim(sBall, -46, 26, 0x24000U, 0, 0x10);
                sound(0x1067U);
                word(kLast, 10U);
            }
            if (t > (heavy ? 84U : 50U)) phase(0U);
            break;
        default:                                                    // and over the top
            go(0);
            if (t == 24U || t == 40U || (heavy && (t == 56U || t == 72U))) {
                lob(sBomb, -20, 40, 60, static_cast<s32>(random(60U)) - 30);
                sound(0x1067U);
                word(kLast, 10U);
            }
            if (t > (heavy ? 96U : 64U)) phase(0U);
        }
        if (word(kLast) != 0U) word(kLast, word(kLast) - 1U);
        ground();
        show(word(kLast) != 0U ? machines::tank_fire : machines::tank, word(kLast) > 6U ? 3 : 0, bob);
        bump(box::hull);
        if (struck(box::tank)) {
            lng(0x50U, 0U);
            byte(0x5AU) = 0U;
            go(0);
            phase(20U);
            return;
        }
        if (lost() && t > 200U) leave();
    }

    // ==================================================================================================================
    // Bosses
    // ==================================================================================================================
    void boss_starts(unsigned number, u32 health_base, u16 tune) {
        dress(number);
        depth(0x8500U);                                              // behind the players, who are never hidden
        word(0x4EU, health(health_base));
        word(kFull, word(0x4EU));
        find_floor();
        take_place();
        lng(kVx, 0U);
        lng(kVy, 0U);
        lng(0x54U, 0U);
        f_0D7A80(tune);
    }
    // The end of a boss: many explosions, then the last one. True when it is over.
    bool boss_ends(int wide, int low, int high, u16 frames) {
        const u16 t = word(kTime);
        lng(0x50U, 0U);
        byte(0x5AU) = (t & 4U) != 0U && t < frames ? 2U : 0U;
        if (every(7U)) { const auto up = low + static_cast<int>(random(static_cast<u16>(high - low))); boom(static_cast<int>(random(static_cast<u16>(2 * wide))) - wide, up, every(14U)); }
        if (every(30U)) shake();
        if (t < frames) return false;
        for (int k = -2; k <= 2; ++k) boom(k * wide / 3, low + (high - low) * (k & 1 ? 2 : 1) / 3, k == 0);
        emitter(0xCE850U);
        emitter(0xCE8A2U);
        f_0062AE(12U);
        shake();
        return true;
    }
    bool boss_beaten(unsigned boxes) {
        if (!struck(boxes)) return false;
        byte(0x5AU) = 0U;
        phase(90U);
        return true;
    }

    // --- Downtown: the falcon ---
    void falcon() {
        using namespace dubai;
        const u16 t = word(kTime);
        const bool angry = weak(45U);
        const s16 floor = sword(kFloor);
        static constexpr std::array<u8, 4> kFlap{falcon::up, falcon::level, falcon::down, falcon::level};
        const u16 beat = word(kClock);
        word(kClock, beat + 1U);
        wear(kFlap[beat / 6U & 3U]);
        const auto side_of = [&](bool right) { return right ? 0x10C : 0x34; };
        if (word(kPhase) == 90U) {
            wear(falcon::dive);
            lng(kVx, 0U);
            lng(kVy, y() > floor + 30 ? 0U - 0xC000U : 0U);
            glide();
            show(word(kPicture));
            if (boss_ends(60, 0, 80, 130U)) leave();
            return;
        }
        switch (word(kPhase)) {
        case 0:                                                     // comes down from the right
            if (t == 0U) { lng(kX, 0x1A00000U); lng(kY, static_cast<u32>(floor + 190) << 16U); face(false); sound(vFalcon); }
            toward(0x10C, floor + 128, 26, 0x30000);
            if (t > 100U) phase(1U);
            break;
        case 1: {                                                   // feathers in a fan
            const bool right = x() > 0xA0;
            face(!right);
            toward(side_of(right), floor + 118 + (wave(12, static_cast<u16>(t * 0x300U)) >> 16), 24, 0x28000);
            const u16 volley = angry ? 26U : 38U;
            if (t >= 30U && (t - 30U) % volley == 0U && word(kCount) < (angry ? 4U : 3U)) {
                const int half = angry ? 3 : 2;
                for (int k = -half; k <= half; ++k) aim(sFeather, -40, 10, 0x26000U, k * 11);
                word(kCount, word(kCount) + 1U);
                sound(0x1022U);
            }
            if (t > 30U + volley * 4U) phase(2U);
            break;
        }
        case 2: {                                                   // across the screen with bombs
            if (t == 0U) word(kLast, x() > 0xA0 ? 1U : 0U);
            const bool left = word(kLast) != 0U;
            face(!left);
            const s32 pace = angry ? 0x34000 : 0x2A000;
            lng(kVx, static_cast<u32>(left ? -pace : pace));
            lng(kVy, static_cast<u32>(((floor + 134) * 65536 - static_cast<s32>(lng(kY))) / 20));
            if (every(angry ? 17U : 24U, 8U) && x() > 0 && x() < 0x140) shoot(sBomb, 0, -18, static_cast<s32>(lng(kVx)) / 3, 0);
            if (left ? x() < 0x20 : x() > 0x120) phase(3U);
            break;
        }
        case 3:                                                     // waits high up, then ...
            face_prey();
            toward(std::clamp<s32>(x() > 0xA0 ? 0x110 : 0x30, 0x20, 0x120), floor + 150, 18, 0x20000);
            if (t == 20U) sound(vFalcon);
            if (t >= (angry ? 34U : 50U)) {
                const s32 px = prey_x(), frames = angry ? 26 : 32;
                lng(kVx, static_cast<u32>((px - x()) * 65536 / frames));
                lng(kVy, static_cast<u32>((floor + 26 - y()) * 65536 / frames));
                face(px > x());
                phase(4U);
            }
            break;
        case 4:                                                     // ... the dive with its claws
            wear(falcon::dive);
            bump(box::talons);
            if (y() <= floor + 28) {
                lng(kY, static_cast<u32>(floor + 28) << 16U);
                lng(kVy, 0U);
                lng(kVx, static_cast<u32>(static_cast<s32>(lng(kVx)) / 3));
                shake();
                sound(0x1021U);
                ground_wave(-10, -0x28000, things::dust0, 22U);
                ground_wave(10, 0x28000, things::dust0, 22U);
                phase(5U);
            }
            break;
        case 5:                                                     // low for a moment: now it can be hit
            wear(t < 10U ? falcon::dive : falcon::level);
            lng(kVx, static_cast<u32>(static_cast<s32>(lng(kVx)) * 15 / 16));
            lng(kVy, 0U);
            if (x() < 0x20 || x() > 0x120) lng(kVx, 0U);
            if (t >= (angry ? 44U : 66U)) phase(6U);
            break;
        default:                                                    // up again
            toward(x() > 0xA0 ? 0x10C : 0x34, floor + 124, 18, 0x38000);
            if (t > 40U) phase(random(3U) == 0U && angry ? 3U : static_cast<u16>(1U + random(2U)));
        }
        glide();
        show(word(kPicture));
        if (boss_beaten(word(kPhase) == 5U ? box::falcon_low : box::falcon)) return;
    }

    // --- Marina: the kraken ---
    void tentacle_at(s32 px, u16 kind) {
        const auto child = spawn(kTentacle, 0x10U);
        if (!child.made) return;
        w16(child.a0 + kSide, kind);
        w16(child.a0 + kFloor, word(kFloor));
        w32(child.a0 + kX, static_cast<u32>(px) << 16U);
        w32(child.a0 + kY, static_cast<u32>(sword(kFloor)) << 16U);
        w32(child.a0 + kParent, a);
        w16(child.a0 + kReady, 0U);
        place(child.a0, 0U, 0U);
        w8(child.a0 + 0x67U, 0xFFU);
    }
    void tentacle() {
        using namespace dubai;
        if (word(kReady) == 0U) {
            word(kReady, 1U);
            dress(tentacle::sheet);
            depth(0x8810U);
            word(0x4EU, 90U);
            word(kFull, 90U);
            byte(0x1DU) = 8U;
            phase(0U);
            put();
        }
        const u32 body = lng(kParent);
        const u16 t = word(kTime);
        if (r16(body + kPhase) == 90U && word(kPhase) < 3U) phase(3U);
        face(prey_x() > x());
        unsigned picture = tentacle::coil;
        switch (word(kPhase)) {
        case 0:                                                     // something comes up here
            if (every(5U)) ground_wave(static_cast<int>(random(24U)) - 12, 0, things::dust0, 10U);
            if (t == 0U) sound(vKraken);
            if (t >= 38U) phase(1U);
            put();
            word(kTime, word(kTime) + 1U);
            return;
        case 1:
            byte(0x1DU) = static_cast<u8>(std::min<u32>(0xFFU, 8U + t * 18U));
            picture = t < 8U ? tentacle::coil : tentacle::straight;
            if (t > 2U) bump(box::tentacle_up);
            if (t >= 30U) phase(2U);
            break;
        case 2: {
            const u16 beat = t % 96U;
            picture = beat < 40U ? tentacle::straight : beat < 56U ? tentacle::curl : beat < 78U ? tentacle::strike : tentacle::curl;
            if (beat == 56U) { sound(0x1021U); shake(); }
            if (beat >= 56U && beat < 72U) bump(box::tentacle_down);
            if (t >= (word(kSide) != 0U ? 288U : 192U)) phase(3U);
            break;
        }
        default:                                                    // goes down again
            picture = tentacle::coil;
            byte(0x1DU) = static_cast<u8>(byte(0x1DU) > 24U ? byte(0x1DU) - 20U : 4U);
            if (byte(0x1DU) <= 24U) { leave(); return; }
        }
        put();
        show(picture);
        if (word(kPhase) < 3U && struck(box::tentacle)) {
            boom(0, 0x20);
            boom(0, 0x50, false);
            boom(0, 0x78, false);
            debris_shower(0U, 0x40U, 10U, 0U, 3U, 2U, 1U, 1U, 7U);
            if (r16(body + 0x4EU) > 60U) w16(body + 0x4EU, r16(body + 0x4EU) - 40U);
            leave();
            return;
        }
        flash_fades();
        word(kTime, word(kTime) + 1U);
    }
    void kraken() {
        using namespace dubai;
        const u16 t = word(kTime);
        const bool angry = weak(45U);
        const s16 floor = sword(kFloor);
        unsigned picture = kraken::shut;
        int sway = static_cast<int>(wave(3, static_cast<u16>(word(kClock) * 0x180U)) >> 16);
        word(kClock, word(kClock) + 1U);
        face(false);
        if (word(kPhase) == 90U) {
            if (t > 60U) byte(0x1DU) = static_cast<u8>(0xFFU - std::min<u32>(0xE0U, (t - 60U) * 2U));
            show((t & 8U) != 0U ? kraken::open : kraken::shut, (t & 2U) != 0U ? 2 : -2, 0);
            if (boss_ends(80, 0, 110, 170U)) leave();
            return;
        }
        switch (word(kPhase)) {
        case 0:                                                     // rises
            if (t == 0U) { lng(kX, 0xF00000U); lng(kY, static_cast<u32>(floor - 4) << 16U); byte(0x1DU) = 8U; sound(vKraken); }
            put();
            if (every(6U)) shake();
            if (every(4U)) ground_wave(static_cast<int>(random(140U)) - 70, 0, things::dust0, 12U);
            if (t < 60U) { word(kTime, t + 1U); return; }
            byte(0x1DU) = static_cast<u8>(std::min<u32>(0xFFU, 8U + (t - 60U) * 3U));
            if (t >= 150U) phase(1U);
            sway = 0;
            break;
        case 1: {                                                   // its arms come up around the player
            armour(true);
            const u16 many = angry ? 4U : 2U, gap = angry ? 40U : 62U;
            if (t % gap == 10U && word(kCount) < many) {
                tentacle_at(std::clamp<s32>(prey_x() + (word(kCount) % 2U != 0U ? 26 : 0), 0x10, 0x90), 0U);
                word(kCount, word(kCount) + 1U);
            }
            if (t >= gap * many + 60U) phase(2U);
            break;
        }
        case 2:                                                     // the furnace opens: hit it now
            armour(false);
            picture = t < 24U ? ((t & 4U) != 0U ? kraken::open : kraken::shut) : kraken::open;
            if (t == 4U) sound(vKraken);
            if (t >= 40U && (t - 40U) % (angry ? 18U : 26U) == 0U && t < 150U) {
                if (word(kCount) % 3U == 2U) for (int k = -1; k <= 1; ++k) aim(sBall, -52, 40, 0x20000U, k * 13);
                else lob(sBarrel, -52, 46, 56, static_cast<s32>(random(50U)) - 25);
                word(kCount, word(kCount) + 1U);
                sound(0x1067U);
            }
            if (t >= 190U) phase(3U);
            break;
        default: {                                                  // a stream along the ground
            armour(true);
            picture = t < 90U ? kraken::open : kraken::shut;
            if (t >= 30U && t < 90U && every(angry ? 12U : 18U)) {
                shoot(sBall, -52, 24, -0x28000, 0);
                sound(0x1022U);
            }
            if (t >= 110U) phase(1U);
        }
        }
        put();
        show(picture, 0, sway);
        bump(box::kraken_body);
        if (boss_beaten(picture == kraken::open ? box::kraken_open : box::kraken_shut)) return;
    }

    // --- JLT: the train that is a serpent. The head's clock says where every car is: the same way, later. ---
    struct Spot { s32 x, y; };
    Spot track(u32 s, s16 floor) {                                  // s in 1/256 of the wave's angle units
        const auto angle = [&](u32 rate) { return static_cast<u16>(s * rate / 16U); };
        const s32 wide = wave(150, static_cast<u16>(angle(16U) + 0x4000U));
        const s32 slow = wave(26, angle(5U));
        return {0xA00000 + wide, (floor + 92) * 65536 + wave(62, static_cast<u16>(angle(32U) + 0x2000U)) + slow};
    }
    void ride(u32 s, s16 floor) {                                   // to the place on the track, turned along it
        const auto here = track(s, floor), next = track(s + 220U, floor);
        lng(kX, static_cast<u32>(here.x));
        lng(kY, static_cast<u32>(here.y));
        const s32 dx = (next.x - here.x) / 1024, dy = (next.y - here.y) / 1024;
        face(dx > 0);
        const auto angle = static_cast<s8>(heading(static_cast<u16>(magnitude(dx)), static_cast<u16>(-dy)));
        word(kPicture, static_cast<u16>(std::clamp((angle + 8) >> 4, -4, 4) + 4));
        put();
    }
    static constexpr u32 kCarGap = 0x0B40U;
    void car() {
        using namespace dubai;
        const u32 head = lng(kParent);
        if (word(kReady) == 0U) {
            word(kReady, 1U);
            dress(serpent::sheet);
            depth(static_cast<u16>(0x8510U + word(kSide) * 4U));
            word(0x4EU, 0x7000U);
            word(kFull, 0U);
            byte(0x67U) = 0xFFU;
            phase(0U);
        }
        if (r32(head) != kRunning || r16(head + kRole) != rSerpent) { boom(0, 0); leave(); return; }
        const u32 k = word(kSide), clock = r32(head + kFree), behind = kCarGap * k + 0x400U;
        const bool tail = word(kKind) != 0U, dying = r16(head + kPhase) == 90U;
        if (clock < behind) return;
        ride(clock - behind, static_cast<s16>(r16(head + kFloor)));
        const unsigned turn = word(kPicture), slot = turn == 0U ? 7U : turn - 1U;     // a car looks the same on its head
        show(tail ? serpent::tail_m90 + turn : (word(kFull) >= 70U ? serpent::burning_m67_5 : serpent::car_m67_5) + slot);
        if (dying) {
            if (r16(head + kTime) >= 20U + 16U * k) {
                boom(0, 0);
                debris_shower(0U, 0U, 6U, 0U, 3U, 2U, 1U, 1U, 7U);
                leave();
            }
            return;
        }
        bump(box::car);
        const u16 before = word(0x4EU);
        struck(box::car_hull);
        const u16 pain = static_cast<u16>(before - word(0x4EU));
        if (pain != 0U) {                                           // half of it reaches the head
            const u16 has = r16(head + 0x4EU), part = static_cast<u16>((pain + 1U) / 2U);
            if (has > part) {
                w16(head + 0x4EU, has - part);
            } else {
                w16(head + 0x4EU, 0U);
                w8(head + 0x14U, r8(head + 0x14U) | 0x80U);
            }
            const bool whole = word(kFull) < 70U;
            word(kFull, std::min<u32>(0x7FFFU, word(kFull) + pain));
            if (whole && word(kFull) >= 70U) { boom(0, 0); debris_shower(0U, 0U, 6U, 0U, 3U, 2U, 1U, 1U, 7U); }
            if (word(0x4EU) < 0x1000U) word(0x4EU, 0x7000U);
        }
        if (word(kFull) >= 70U && (r16(head + kClock) + k * 7U) % 20U == 0U) small_smoke(0, 8);
        if (!tail && word(kFull) < 70U && (r16(head + kClock) + k * 53U) % 330U == 0U && x() > 0 && x() < 0x140) aim(sBolt, 0, 0, 0x1C000U);
        flash_fades();
    }
    void serpent() {
        using namespace dubai;
        const u16 t = word(kTime);
        const bool angry = weak(45U);
        word(kClock, word(kClock) + 1U);
        if (word(kReady) == 1U) {                                   // hang the cars on
            word(kReady, 2U);
            lng(kFree, 0U);
            for (u16 k = 1U; k <= 7U; ++k) {
                const auto child = spawn(kCar, 0x10U);
                if (!child.made) break;
                place(child.a0, 0U, 0U);
                w16(child.a0 + kSide, k);
                w16(child.a0 + kKind, k == 7U ? 1U : 0U);
                w32(child.a0 + kParent, a);
                w16(child.a0 + kReady, 0U);
                w8(child.a0 + 0x67U, 0xFFU);
            }
        }
        if (word(kPhase) == 90U) {
            if (t > 140U) {
                lng(kVy, lng(kVy) - 0x3000U);
                lng(kY, std::max<s32>(static_cast<s32>(lng(kY) + lng(kVy)), (sword(kFloor) + 24) * 65536) & 0xFFFFFFFFU);
                put();
            }
            show(serpent::open_m90 + word(kPicture));
            if (boss_ends(40, -20, 30, 210U)) leave();
            return;
        }
        // Slower while it bites, quicker when it is angry.
        const bool mouth = word(kPhase) == 1U;
        lng(kFree, lng(kFree) + (mouth ? (angry ? 150U : 110U) : angry ? 250U : 190U));
        ride(lng(kFree), sword(kFloor));
        switch (word(kPhase)) {
        case 0:
            if (t >= (angry ? 110U : 170U) && x() > 0x20 && x() < 0x120) phase(1U);
            break;
        default:
            if (t == 0U) sound(vSerpent);
            if (t >= 26U && (t - 26U) % (angry ? 14U : 20U) == 0U && word(kCount) < (angry ? 5U : 3U)) {
                if (word(kCount) % 2U == 0U) for (int k = -1; k <= 1; ++k) aim(sOrb, -30, -4, 0x1E000U, k * 14);
                else aim(sBall, -30, -4, 0x28000U);
                word(kCount, word(kCount) + 1U);
                sound(0x1067U);
            }
            if (t >= 120U) phase(0U);
        }
        show((mouth ? serpent::open_m90 : serpent::shut_m90) + word(kPicture));
        bump(box::car);
        if (boss_beaten(box::serpent_head)) return;
    }

    // --- The desert: the scorpion ---
    void scorpion_body(unsigned picture, int claw, bool shut, s32 tip_x, s32 tip_y, bool raised) {
        using namespace dubai;
        if (byte(0x1DU) < 0x48U) return;                            // almost under the sand: only the sand is seen
        // The far claw, the tail from its root to the tip, the body, the near claw.
        show(scorpion::claw_open, -58 - claw / 2, 44);
        constexpr s32 root_x = 66, root_y = 56;
        const bool strikes = tip_x < -10;                           // over its own back to the front
        const s32 top_x = strikes ? 40 + (tip_x + 10) / 3 : raised ? 104 : 92, top_y = strikes ? 196 : raised ? 150 : 138;
        for (int k = 1; k <= 8; ++k) {                              // a curve through a point high above the back
            const s32 u = k * 256 / 9, v = 256 - u;
            const s32 px = (v * v * root_x + 2 * u * v * top_x + u * u * tip_x) / 65536;
            const s32 py = (v * v * root_y + 2 * u * v * top_y + u * u * tip_y) / 65536;
            const s32 dx = v * (top_x - root_x) + u * (tip_x - top_x), dy = v * (top_y - root_y) + u * (tip_y - top_y);
            const auto angle = static_cast<u8>(heading(static_cast<u16>(dx / 128), static_cast<u16>(dy / 128)));
            show(scorpion::link_0 + ((angle + 8U) >> 4U & 7U), static_cast<int>(px), static_cast<int>(py) - 14);
        }
        show(scorpion::sting_0, static_cast<int>(tip_x), static_cast<int>(tip_y) - 28);
        show(picture);
        show(shut ? scorpion::claw_shut : scorpion::claw_open, -54 - claw, 34);
    }
    void scorpion() {
        using namespace dubai;
        const u16 t = word(kTime);
        const bool angry = weak(45U);
        const s16 px = prey_x();
        s32 tip_x = 10 + (wave(8, static_cast<u16>(word(kClock) * 0x200U)) >> 16), tip_y = 134 + (wave(5, static_cast<u16>(word(kClock) * 0x340U)) >> 16);
        int claw = 0;
        bool shut = false, raised = false;
        unsigned picture = scorpion::walk0;
        word(kClock, word(kClock) + 1U);
        const s16 gap = static_cast<s16>(mirrored() ? px - x() : x() - px);     // in front of it
        if (word(kPhase) == 90U) {
            tip_y -= std::min<int>(70, t / 2);
            byte(0x1DU) = static_cast<u8>(0xFFU - std::min<u32>(0x70U, t));
            scorpion_body(picture, 0, true, tip_x, tip_y, false);
            if (boss_ends(80, 0, 100, 150U)) leave();
            return;
        }
        switch (word(kPhase)) {
        case 0:                                                     // digs itself out
            if (t == 0U) { lng(kX, 0xE80000U); lng(kY, static_cast<u32>(sword(kFloor)) << 16U); byte(0x1DU) = 8U; sound(vScorpion); }
            put();
            if (every(4U)) ground_wave(static_cast<int>(random(130U)) - 65, 0, things::sand0, 12U);
            if (every(8U)) shake();
            if (t < 40U) { word(kTime, t + 1U); return; }
            byte(0x1DU) = static_cast<u8>(std::min<u32>(0xFFU, 8U + (t - 40U) * 5U));
            if (t >= 94U) phase(1U);
            break;
        case 1: {                                                   // walks
            const s32 want = gap - 104;
            const s32 pace = angry ? 0x12000 : 0xC000;
            const bool move = magnitude(want) > 8;
            if (move) {
                const s32 step = (want > 0) != mirrored() ? -pace : pace;
                lng(kX, static_cast<u32>(std::clamp<s32>(static_cast<s32>(lng(kX)) + step, 0x500000, 0xF00000)));
                picture = (t / 7U & 1U) != 0U ? scorpion::walk1 : scorpion::walk0;
                if (every(14U)) sound(0x1072U);
            }
            if (every(20U) && gap < -30) face(!mirrored());
            if (t >= (angry ? 60U : 96U)) phase(gap < 118 && random(2U) == 0U ? 2U : static_cast<u16>(3U + random(3U)));
            break;
        }
        case 2: {                                                   // the claws
            const u16 beat = t % 46U;
            claw = beat < 18U ? -static_cast<int>(beat) / 2 : beat < 26U ? static_cast<int>(beat - 18U) * 6 - 9 : 39 - static_cast<int>(beat - 26U) * 2;
            shut = beat >= 26U;
            if (beat == 25U) { sound(0x1021U); }
            if (beat >= 21U && beat < 30U) bump(box::claw);
            if (t >= (angry ? 137U : 91U)) phase(1U);
            break;
        }
        case 3: {                                                   // the sting comes down on the player
            if (t == 0U) word(kSting, static_cast<u16>(std::clamp<s32>(-gap, -150, -40)));
            const s32 goal = sword(kSting);
            raised = t < 34U;
            if (t < 34U) { tip_x += static_cast<s32>(t) / 2; tip_y += static_cast<s32>(t) / 3; }
            else if (t < 42U) { const s32 u = t - 33U; tip_x += (goal - tip_x) * u / 8; tip_y += (52 - tip_y) * u / 8; }
            else if (t < 64U) { tip_x = goal; tip_y = 52; }
            else { const s32 u = std::min<s32>(20, t - 63); tip_x = goal + (tip_x - goal) * u / 20; tip_y = 52 + (tip_y - 52) * u / 20; }
            if (t == 20U) sound(vScorpion);
            if (t >= 38U && t < 50U) {                              // the box follows the tip
                sting_strikes(tip_x, tip_y - 46);
            }
            if (t == 41U) {
                shake();
                sound(0x1021U);
                ground_wave(static_cast<int>(goal) - 26, -0x18000, things::sand0, 16U);
                ground_wave(static_cast<int>(goal) - 26, 0x18000, things::sand0, 16U);
            }
            if (t >= 84U) phase(angry && word(kLast) == 0U ? 3U : 1U);
            word(kLast, word(kPhase) == 3U && t >= 84U ? 1U : t >= 84U ? 0U : word(kLast));
            break;
        }
        case 4:                                                     // acid from above
            raised = true;
            tip_y += 8;
            if (t >= 24U && every(angry ? 9U : 13U) && t < 100U) {
                { const auto wide = static_cast<s32>(random(100U)) - 50; lob(sAcid, static_cast<int>(tip_x) - 36, static_cast<int>(tip_y) - 14, 50 + static_cast<s32>(random(16U)), wide); }
                sound(0x1022U);
            }
            if (t >= 124U) phase(1U);
            break;
        default:                                                    // into the sand, and out under the player
            if (t < 50U) {
                byte(0x1DU) = static_cast<u8>(t * 5U < 0xF0U ? 0xFFU - t * 5U : 8U);
                if (every(5U)) ground_wave(static_cast<int>(random(120U)) - 60, 0, things::sand0, 12U);
                if (t == 0U) sound(vScorpion);
                break;
            }
            if (t < 110U) {
                const s32 goal = std::clamp<s32>(px, 0x50, 0xF0);
                if (t < 86U) lng(kX, static_cast<u32>(static_cast<s32>(lng(kX)) + std::clamp((goal * 65536 - static_cast<s32>(lng(kX))) / 12, -0x40000, 0x40000)));
                put();
                if (every(4U)) ground_wave(static_cast<int>(random(50U)) - 25, 0, things::sand0, 12U);
                if (every(10U)) shake();
                word(kTime, t + 1U);
                return;                                             // nothing to see, nothing to hit
            }
            if (t == 110U) { sound(0x102FU); face(x() < 0xA0); for (int k = -2; k <= 2; ++k) ground_wave(k * 30, k * 0x8000, things::sand1, 20U); }
            byte(0x1DU) = static_cast<u8>(std::min<u32>(0xFFU, 8U + (t - 110U) * 14U));
            if (t < 124U) bump(box::scorpion_out);
            if (t >= 150U) phase(1U);
        }
        put();
        scorpion_body(picture, claw, shut, tip_x, tip_y, raised);
        if (word(kPhase) != 0U && word(kPhase) != 5U) bump(box::scorpion_body);
        if (boss_beaten(box::scorpion_hull)) return;
    }
    // An attack box in the actor's own record, as the original's wall 0x0C94A6 has it.
    void sting_strikes(s32 dx, s32 dy) {
        constexpr u32 at = kStingBox;
        word(at, static_cast<u16>(dx - 34));
        word(at + 2U, static_cast<u16>(dy - 8));
        word(at + 4U, 30U);
        word(at + 6U, 34U);
        word(at + 8U, 1U);
        word(at + 0x0AU, 0U);
        word(at + 0x0CU, 6U);
        word(at + 0x0EU, 0xFFFFU);
        strike(a + at);
    }

    // --- Al Quoz: the giant made of containers ---
    void giant() {
        using namespace dubai;
        const u16 t = word(kTime);
        const bool angry = weak(45U);
        const s16 px = prey_x();
        unsigned picture = giant::stand;
        int jolt = 0;
        if (word(kPhase) == 90U) {
            show(t < 90U ? giant::stand : giant::smash, (t & 2U) != 0U ? 2 : -2, 0);
            if (t > 90U) byte(0x1DU) = static_cast<u8>(0xFFU - std::min<u32>(0xA0U, (t - 90U) * 2U));
            if (boss_ends(70, 0, 140, 180U)) leave();
            return;
        }
        const s16 gap = static_cast<s16>(mirrored() ? px - x() : x() - px);
        switch (word(kPhase)) {
        case 0:                                                     // walks in from the right
            if (t == 0U) { lng(kX, 0x1B00000U); lng(kY, static_cast<u32>(sword(kFloor)) << 16U); face(false); sound(vGiant); }
            lng(kX, lng(kX) - 0x12000U);
            picture = (t / 16U & 1U) != 0U ? giant::walk : giant::stand;
            if (every(16U)) { shake(); sound(0x1021U); }
            if (x() <= 0xF0) phase(1U);
            break;
        case 1: {                                                   // walks
            const s32 pace = angry ? 0x13000 : 0xE000, want = gap - 92;
            if (magnitude(want) > 8) {
                const s32 step = (want > 0) != mirrored() ? -pace : pace;
                lng(kX, static_cast<u32>(std::clamp<s32>(static_cast<s32>(lng(kX)) + step, 0x480000, 0x1000000)));
                picture = (t / 14U & 1U) != 0U ? giant::walk : giant::stand;
                jolt = (t / 14U & 1U) != 0U ? 2 : 0;
                if (every(28U)) { shake(); sound(0x1021U); }
            }
            if (every(24U) && gap < -36) face(!mirrored());
            if (t >= (angry ? 36U : 54U)) phase(gap < 130 && random(3U) != 0U ? 2U : static_cast<u16>(3U + random(2U)));
            break;
        }
        case 2:                                                     // the hammer
            picture = t < 36U ? giant::raise : t < 74U ? giant::smash : giant::stand;
            jolt = t < 36U && t > 16U ? static_cast<int>(t & 2U) : 0;
            if (t == 4U) sound(vGiant);
            if (t >= 36U && t < 44U) bump(box::hammer);
            if (t == 37U) {
                shake();
                sound(0x102FU);
                for (int k = 0; k < 2; ++k) {
                    ground_wave(-70, k == 0 ? static_cast<int>(speed_ahead(0x2C000)) : static_cast<int>(speed_ahead(-0x2C000)), things::dust0, 60U);
                }
                debris_shower(ahead(-70), 8U, 8U, 0U, 3U, 3U, 1U, 1U, 7U);
            }
            if (t >= 92U) { word(kLast, word(kLast) + 1U); phase(angry && word(kLast) % 2U != 0U ? 2U : 1U); }
            break;
        case 3:                                                     // containers through the air
            picture = t % 40U < 22U ? giant::raise : giant::stand;
            if (t % 40U == 22U) {
                lob(sBox, -40, 120, 62, static_cast<s32>(random(70U)) - 35);
                if (angry) lob(sBox, -40, 120, 74, random(2U) != 0U ? 64 : -64);      // and one beside
                sound(0x1067U);
            }
            if (t >= (angry ? 158U : 118U)) phase(1U);
            break;
        default:                                                    // the furnace: burning barrels
            picture = (t & 8U) != 0U && t < 30U ? giant::walk : giant::stand;
            if (t >= 30U && every(angry ? 22U : 32U) && t < 130U) {
                shoot(sBarrel, -20, 74, static_cast<s32>(speed_ahead(0x12000 + static_cast<s32>(random(0x100U)) * 0xC0)), 0x18000);
                sound(0x1022U);
            }
            if (t >= 150U) phase(1U);
        }
        put();
        show(picture, 0, jolt);
        bump(box::giant_feet);
        if (boss_beaten(picture == giant::smash ? box::giant_bent : box::giant)) return;
    }

    // --- The helipad: the genie ---
    void genie() {
        using namespace dubai;
        const u16 t = word(kTime);
        const bool second = weak(50U);
        const s16 floor = sword(kFloor);
        unsigned picture = second ? genie::broken : genie::folded;
        word(kClock, word(kClock) + 1U);
        const s32 bob = wave(7, static_cast<u16>(word(kClock) * 0x260U)) >> 16;
        if (word(kPhase) == 90U) {
            lng(kVx, 0U);
            lng(kVy, y() > floor + 70 ? 0U - 0x4000U : 0U);
            glide();
            show((t & 8U) != 0U ? genie::core : genie::broken, (t & 2U) != 0U ? 2 : -2, 0);
            if (boss_ends(70, -60, 70, 240U)) leave();
            return;
        }
        const bool right = x() > 0xA0;
        if (word(kPhase) != 5U) face(prey_x() > x());
        switch (word(kPhase)) {
        case 0:                                                     // out of a point of light
            if (t == 0U) { lng(kX, 0xE00000U); lng(kY, static_cast<u32>(floor + 96) << 16U); sound(vGenie); }
            byte(0x1CU) = byte(0x1DU) = static_cast<u8>(std::min<u32>(0xFFU, 4U + t * 3U));
            if (every(9U)) shake();
            if (t >= 96U) phase(1U);
            put();
            break;
        case 1:                                                     // floats; rings of light
            toward(right ? 0xF0 : 0x50, floor + 94 + bob, 30, 0x18000);
            glide();
            if (t >= 30U && every(second ? 30U : 44U)) {
                const int n = second ? 4 : 3;
                for (int k = 0; k < n; ++k) aim(sOrb, -30, 24, 0x1A000U, (2 * k - n + 1) * 9);
                sound(0x1022U);
            }
            if (t >= 150U) phase(static_cast<u16>(2U + random(second ? 4U : 3U)));
            break;
        case 2:                                                     // both hands: a stream of balls
            picture = genie::hands;
            toward(right ? 0xF4 : 0x4C, floor + 84 + bob, 26, 0x18000);
            glide();
            if (t == 6U) sound(vGenie);
            if (t >= 40U && every(second ? 7U : 10U) && t < 124U) {
                aim(sBall, -74, 22, 0x2C000U, static_cast<int>(random(14U)) - 7);
                if (every(2U)) sound(0x1067U);
            }
            if (t >= 140U) phase(1U);
            break;
        case 3:                                                     // the heart opens: hit it now
            picture = genie::core;
            toward(0xA0 + (right ? 40 : -40), floor + 88 + bob, 26, 0x18000);
            glide();
            if (t >= 44U && every(second ? 20U : 28U) && t < 190U) {
                const u8 first = static_cast<u8>(word(kClock) * 5U);
                for (unsigned k = 0U; k < 8U; ++k) {
                    const auto way = polar(0x1A000U, static_cast<u8>(first + k * 32U));
                    shoot(sBall, 0, 10, static_cast<s32>(way.x), static_cast<s32>(way.y));
                }
                sound(0x1067U);
            }
            if (t >= 210U) phase(1U);
            break;
        case 4:                                                     // lightning where the player stands
            toward(right ? 0xF8 : 0x48, floor + 104 + bob, 26, 0x18000);
            glide();
            picture = second ? genie::broken : genie::core;
            if (t >= 20U && every(second ? 26U : 38U) && t < 170U) {
                const s16 px = prey_x();
                shoot(sLightning, static_cast<int>(mirrored() ? x() - px : px - x()), static_cast<int>(floor - y()), 0, 0);
            }
            if (t >= 200U) phase(1U);
            break;
        default: {                                                  // vanishes, comes back on the other side
            const u32 size = t < 24U ? 0xFFU - t * 10U : t < 50U ? 8U : std::min<u32>(0xFFU, 8U + (t - 50U) * 10U);
            if (t == 0U) { sound(vGenie); word(kLast, right ? 0U : 1U); }
            if (t == 36U) { lng(kX, word(kLast) != 0U ? 0xF40000U : 0x4C0000U); face(word(kLast) == 0U); }
            byte(0x1CU) = byte(0x1DU) = static_cast<u8>(size);
            put();
            if (t == 74U) { for (int k = -2; k <= 2; ++k) aim(sOrb, -30, 24, 0x20000U, k * 12); sound(0x1067U); }
            if (t >= 90U) { byte(0x1CU) = byte(0x1DU) = 0xFFU; phase(1U); }
        }
        }
        if (byte(0x1DU) > 8U) show(picture);
        if (word(kPhase) == 5U && t >= 12U && t < 66U) return;
        armour(picture != genie::core);
        if (boss_beaten(picture == genie::core ? box::genie_core : box::genie)) { byte(0x1CU) = byte(0x1DU) = 0xFFU; return; }
    }

    // --- Jumeirah Road: the golden car ---
    void racer() {
        using namespace dubai;
        const u16 t = word(kTime);
        const bool angry = weak(45U);
        const s16 floor = sword(kFloor);
        unsigned picture = racer::drive;
        int jolt = 0;
        const auto at_floor = [&] { lng(kY, static_cast<u32>(floor) << 16U); };
        if (word(kPhase) == 90U) {
            at_floor();
            put();
            show(t < 80U ? racer::lifted : racer::slammed, (t & 2U) != 0U ? 2 : -2, 0);
            if (boss_ends(60, 0, 70, 160U)) leave();
            return;
        }
        const bool right = x() > 0xA0;
        switch (word(kPhase)) {
        case 0:                                                     // races in and brakes
            if (t == 0U) { lng(kX, 0x1C00000U); face(false); sound(vRacer); }
            lng(kX, static_cast<u32>(static_cast<s32>(lng(kX)) + std::max<s32>((0xF0 * 65536 - static_cast<s32>(lng(kX))) / 14, -0x60000)));
            if (every(5U) && x() < 0x150) ground_wave(50, 0, things::sand0, 12U);
            picture = t < 40U ? racer::drive : racer::brake;
            if (t >= 70U) phase(1U);
            break;
        case 1:                                                     // rockets from the roof
            picture = racer::brake;
            face(!right);
            if (t >= 26U && (t - 26U) % (angry ? 22U : 32U) == 0U && word(kCount) < (angry ? 4U : 3U)) {
                if (word(kCount) % 2U == 0U) shoot(sMissile, -44, 50, static_cast<s32>(speed_ahead(0x8000)), 0x8000);
                else lob(sBomb, -34, 58, 58, static_cast<s32>(random(50U)) - 25);
                word(kCount, word(kCount) + 1U);
                sound(0x1067U);
            }
            if (t >= 130U) phase(2U);
            break;
        case 2:                                                     // the engine roars: jump now
            face(!right);
            jolt = (t & 2U) != 0U ? 2 : -1;
            if (t == 0U) { sound(vRacer); word(kLast, right ? 1U : 0U); }
            if (every(4U)) ground_wave(56, static_cast<int>(speed_ahead(-0x10000)), things::dust0, 12U);
            if (t >= (angry ? 34U : 46U)) phase(3U);
            break;
        case 3: {                                                   // from one side to the other
            const bool left = word(kLast) != 0U;
            face(!left);
            const s32 most = angry ? 0x58000 : 0x48000, pace = std::min<s32>(most, 0x10000 + t * 0x4000);
            lng(kX, static_cast<u32>(static_cast<s32>(lng(kX)) + (left ? -pace : pace)));
            bump(box::ram);
            if (every(5U)) ground_wave(56, 0, things::dust0, 12U);
            if (left ? x() <= 0x48 : x() >= 0xF8) {
                lng(kX, left ? 0x480000U : 0xF80000U);
                shake();
                sound(0x1021U);
                word(kFree, word(kFree) + 1U);
                phase(angry && word(kFree) % 2U != 0U ? 2U : 4U);     // angry: at once again
            }
            break;
        }
        case 4: {                                                   // on its legs, the core open: hit it now
            face_prey();
            const u16 up = angry ? 84U : 110U;
            picture = t < 12U ? racer::brake : racer::lifted;
            if (t == 8U) sound(vRacer);
            if (t >= 34U && t < up - 20U && every(angry ? 14U : 20U)) { aim(sBall, -40, 34, 0x20000U, static_cast<int>(random(20U)) - 10); sound(0x1022U); }
            if (t >= up - 14U) jolt = (t & 2U) != 0U ? 2 : 0;       // the sign of the slam
            if (t >= up) phase(5U);
            break;
        }
        default:                                                    // down with everything
            picture = racer::slammed;
            if (t == 1U) {
                shake();
                sound(0x102FU);
                ground_wave(-56, static_cast<int>(speed_ahead(0x28000)), things::dust0, 60U);
                ground_wave(56, static_cast<int>(speed_ahead(-0x28000)), things::dust0, 60U);
            }
            if (t < 8U) bump(box::slam);
            if (t >= (angry ? 50U : 70U)) phase(1U);
        }
        at_floor();
        put();
        const bool bare = picture == racer::lifted || picture == racer::slammed;
        show(picture, 0, jolt);
        armour(!bare);
        if (boss_beaten(bare ? box::racer_up : box::racer)) return;
    }

    // ==================================================================================================================
    // Shots and dust
    // ==================================================================================================================
    void shot() {
        using namespace dubai;
        const u16 kind = word(kRole);
        if (word(kReady) == 0U) {
            word(kReady, 1U);
            dress(things::sheet);
            depth(0x1002U);
            lng(0x30U, lng(kVx));
            lng(0x34U, lng(kVy));
            word(0x4EU, kind == sMissile || kind == sBarrel ? 1U : kind == sBox ? 40U : 1U);
            word(kTime, 0U);
            word(kPhase, 0U);
            if (kind != sBarrel && kind != sBox) face(static_cast<s32>(lng(kVx)) > 0);
        }
        const u16 t = word(kTime);
        unsigned picture = things::bolt, hits = box::small;
        bool falls = false, lands = true, target = false;
        switch (kind) {
        case sFeather: picture = things::feather; break;
        case sBolt: picture = things::bolt; break;
        case sBall: picture = things::ball; hits = box::ball; break;
        case sOrb: picture = things::orb; hits = box::ball; lands = false; break;
        case sBomb: picture = things::bomb; hits = box::ball; falls = true; break;
        case sGrenade: picture = things::grenade; falls = true; break;
        case sAcid: picture = things::acid; falls = true; break;
        case sMissile:
            picture = things::missile;
            hits = box::ball;
            target = true;
            if (t < 60U) lng(0x30U, lng(0x30U) + (mirrored() ? 0x1000U : 0U - 0x1000U));
            if (t < 80U) {                                          // steers a little up and down
                const s32 want = prey_y() + 0x16 - y();
                lng(0x34U, static_cast<u32>(std::clamp(want * 0x600, -0xC000, 0xC000)));
            }
            if (every(6U)) small_smoke(12, 0);
            break;
        case sBarrel: picture = things::barrel; hits = box::barrel; falls = true; target = true; break;
        case sBox: picture = things::box; hits = box::crate; falls = true; target = true; break;
        default: lightning(); return;
        }
        if (falls) lng(0x34U, lng(0x34U) - 0x3000U);
        bool ended = false;
        if (lands) {
            collide_surface();
            if (bit(0x13U, 7U) || bit(0x13U, 6U)) {
                if (kind == sBarrel && word(kPhase) < 3U) {         // bounces on
                    word(kPhase, word(kPhase) + 1U);
                    byte(0x13U) &= 0x3FU;
                    lng(0x34U, 0x28000U - 0x8000U * word(kPhase));
                    lng(0x30U, lng(kVx));
                } else {
                    ended = true;
                }
            }
        } else {
            advance();
        }
        const bool blink = kind == sOrb && (t & 2U) != 0U;
        show(picture, 0, blink ? 1 : 0);
        if (strike(box(hits)).hit_class != 0U) ended = true;
        if (target && !ended && struck(kind == sBox ? box::crate_hull : box::soft)) ended = true;
        flash_fades();
        word(kTime, t + 1U);
        if (ended) {
            if (kind == sFeather || kind == sBolt || kind == sOrb) small_smoke(0, 0);
            else {
                if (kind == sBomb || kind == sBarrel || kind == sBox || kind == sMissile) boom(0, 4);
                else burst(kind != sAcid);
                if (kind == sBomb || kind == sBox || kind == sBarrel || kind == sGrenade || kind == sMissile) bump(box::blast);
                if (kind == sBox) debris_shower(0U, 8U, 8U, 0U, 3U, 2U, 1U, 1U, 7U);
            }
            leave();
            return;
        }
        if (x() < -0x28 || x() > 0x168 || y() < 0xE0 || y() > 0x230 || t > 480U) leave();
    }
    void lightning() {                                              // first a sign on the ground, then the bolt
        using namespace dubai;
        const u16 t = word(kTime);
        refresh();
        if (t < 36U) {
            if ((t & 4U) != 0U) show(things::orb, 0, 8);
        } else {
            if (t == 36U) { sound(0x102FU); shake(); }
            byte(0x13U) = static_cast<u8>((byte(0x13U) & ~1U) | (t / 3U & 1U));
            for (int k = 0; k < 4; ++k) show(things::lightning, 0, k * 60);
            if (t < 50U) bump(box::column);
            if (t >= 54U) { leave(); return; }
        }
        word(kTime, t + 1U);
    }
    void ground_dust() {
        using namespace dubai;
        const u16 first = word(kRole);
        if (word(kReady) == 0U) {
            word(kReady, 1U);
            dress(things::sheet);
            depth(0x1003U);
            word(kTime, 0U);
            snap_to_floor();
            lng(0x30U, lng(kVx));
            lng(0x34U, 0U);
            face(static_cast<s32>(lng(kVx)) > 0);
        }
        const u16 t = word(kTime), life = word(kSide);
        advance();
        const unsigned base = first == things::dust1 ? things::dust0 : first == things::sand1 ? things::sand0 : first;
        show(base + ((t / 4U + (first != base ? 1U : 0U)) & 1U));
        if (lng(kVx) != 0U && life >= 16U) {
            if (t == 6U && life >= 50U) snap_to_floor();
            bump(box::ripple);
        }
        word(kTime, t + 1U);
        if (t >= life || x() < -0x20 || x() > 0x160) leave();
    }

    // ==================================================================================================================
    // The last scene, behind the staff roll (tools/dubai/finale.py)
    // ==================================================================================================================
    // The four on the terrace. They also lead the camera along the coast and light the fireworks.
    void party() {
        using namespace dubai;
        constexpr s32 kWay = 736;                                   // how far the camera goes
        constexpr u16 kGoes = 270U;
        const u16 t = word(kTime);
        const s32 at = -static_cast<s32>(r32(0x10C538U)) / 65536;   // how far the terrace has gone
        const bool hurry = r8(0x105BD0U) != 0U;                     // a button makes the roll faster
        const bool goes = t >= kGoes && at < kWay;                  // the layers move by themselves: the camera, and the names with it, stay
        for (u32 layer = 0U; layer < 4U; ++layer) w8(0x10E758U + layer, goes ? 1U : 0U);
        w32(0x10E750U, goes ? 0U - (hurry ? 0x20000U : 0xA800U) : 0U);
        lng(0x38U, 0x10C538U);
        lng(0x2CU, 0x300000U);
        for (unsigned k = 0U; k < 4U; ++k) {
            const s32 place = 142 + 46 * static_cast<s32>(k);
            if (place - at < -60) continue;
            lng(0x28U, static_cast<u32>(place) << 16U);
            refresh();
            const u16 own = static_cast<u16>(t - 96U - 14U * k);    // one after the other they begin to cheer
            const bool cheers = t >= 96U + 14U * k && t < 400U && own % 40U < 26U;
            show((cheers ? heroes::marco_up : heroes::marco) + k, 0, cheers && own % 40U < 4U ? 2 : 0);
        }
        const auto made = [&](u16 kind, s32 sx, s32 sy) {
            const auto child = spawn(kSpark, 0x10U, kEffects);
            if (!child.made) return;
            w16(child.a0 + kRole, kind);
            w32(child.a0 + kX, static_cast<u32>(sx) << 16U);
            w32(child.a0 + kY, static_cast<u32>(0x100 + sy) << 16U);
            w16(child.a0 + kReady, 0U);
        };
        if (t % 16U == 0U && at < 560) made(3U, 440 + static_cast<s32>(random(24U)) - at, 92);      // smoke from the breast of the genie
        if (t >= 60U && t % 34U == 0U) { const auto up = 0x94 + static_cast<s32>(random(0x40U)); const auto across = 30 + static_cast<s32>(random(256U)); made(random(3U), across, up); }
        word(kTime, t == 0xFFF0U ? 0xFF00U : t + 1U);
    }
    void spark() {
        using namespace dubai;
        if (word(kReady) == 0U) {
            byte(0x1CU) = byte(0x1DU) = 0xFFU;
            byte(0x5AU) = 0U;
            byte(0x13U) = 0U;
            const bool smoke = word(kRole) == 3U;
            dress(smoke ? things::sheet : sparks::sheet);
            depth(smoke ? 0x8700U : 0x8400U);
            word(kTime, 0U);
            word(kReady, 1U);
        }
        const u16 t = word(kTime);
        if (word(kRole) == 3U) {                                    // smoke: up, and with the terrace
            lng(kX, lng(kX) + r32(0x10E750U) - 0x3000U);
            lng(kY, lng(kY) + 0x9000U);
            put();
            if (t < 44U || t % 2U == 0U) show(t < 14U ? things::dust0 : things::dust1);
            word(kTime, t + 1U);
            if (t >= 62U) leave();
            return;
        }
        put();
        const unsigned step = t < 2U ? 0U : t < 5U ? 1U : t < 10U ? 2U : t < 17U ? 3U : t < 25U ? 4U : 5U;
        if (t < 25U || t % 2U == 0U) show(sparks::gold0 + 6U * word(kRole) + step);
        word(kTime, t + 1U);
        if (t >= 36U) leave();
    }

    // ==================================================================================================================
    void start_role() {
        using namespace dubai;
        byte(0x1CU) = byte(0x1DU) = 0xFFU;
        lng(0x50U, 0U);
        lng(0x54U, 0U);
        byte(0x58U) = 0U;
        byte(0x5AU) = 0U;
        for (u32 at = kPhase; at < kReady; at += 2U) word(at, 0U);
        if (word(kRole) == rParty) {
            dress(heroes::sheet);
            depth(0x8600U);
            forget();                                               // the roll waits for nobody but its own lines
            phase(0U);
            word(kReady, 1U);
            set(kRunning);
            return;
        }
        find_floor();
        switch (word(kRole)) {
        case rFalcon: boss_starts(falcon::sheet, 900U, r16(kTunes + 2U * rFalcon)); break;
        case rKraken: boss_starts(kraken::sheet, 1000U, r16(kTunes + 2U * rKraken)); break;
        case rSerpent: boss_starts(serpent::sheet, 720U, r16(kTunes + 2U * rSerpent)); break;
        case rScorpion: boss_starts(scorpion::sheet, 1200U, r16(kTunes + 2U * rScorpion)); break;
        case rGiant: boss_starts(giant::sheet, 2300U, r16(kTunes + 2U * rGiant)); break;
        case rGenie: boss_starts(genie::sheet, 1300U, r16(kTunes + 2U * rGenie)); break;
        case rRacer: boss_starts(racer::sheet, 1300U, r16(kTunes + 2U * rRacer)); break;
        case rJet: case rDrone: flyer_starts(); break;
        case rDog: dog_starts(); break;
        case rTank: tank_starts(); break;
        default: soldier_starts();
        }
        phase(0U);
        word(kReady, 1U);
        set(kRunning);
    }
    void role() {
        const u16 phase_before = word(kPhase), time_before = word(kTime);
        switch (word(kRole)) {
        case rFalcon: falcon(); break;
        case rKraken: kraken(); break;
        case rSerpent: serpent(); break;
        case rScorpion: scorpion(); break;
        case rGiant: giant(); break;
        case rGenie: genie(); break;
        case rRacer: racer(); break;
        case rJet: case rDrone: flyer(); break;
        case rDog: dog(); break;
        case rTank: tank(); break;
        case rParty: party(); break;
        default: soldier();
        }
        if (gone) return;
        flash_fades();
        if (word(kPhase) == phase_before && word(kTime) == time_before) word(kTime, time_before + 1U);     // a new phase begins at 0
    }
    void run(u32 handler) {
        switch (handler) {
        case kActor: start_role(); role(); break;     // its record may still hold what another one left there
        case kRunning: role(); break;
        case kShot: shot(); break;
        case kTentacle: tentacle(); break;
        case kCar: car(); break;
        case kWave: ground_dust(); break;
        case kSpark: spark(); break;
        default: leave();
        }
    }
};
}  // namespace

bool is_dubai_actor(std::uint32_t handler) noexcept { return handler >= kActor && handler <= kSpark && (handler & 3U) == 0U; }

bool run_dubai_actor(CampaignActor& actor, std::uint32_t handler) {
    if (actor.r32(kDirectory) != kMagic) return false;
    DubaiActor own{{actor.r, actor.p1, actor.p2, actor.a, actor.host, actor.out}};
    own.run(handler);
    actor.ok &= own.ok;
    actor.gone = own.gone;
    return true;
}

}  // namespace mslug2::recomp
