// The actor on which the routines of the later missions run (campaign_*.cpp). A member function named f_XXXXXX is the
// original routine at P1 0xXXXXXX (or P2, for 0x2XXXXX): registers it reads become parameters, registers its callers use
// become results. Everything else happens in work RAM through the accessors below. The services at the end are the
// verified native versions of the shared original routines; their bodies are in campaign_services.inc (stage_data.cpp).
#pragma once
#include "mslug2/recomp/diagnostics.h"
#include "mslug2/recomp/stage_data.h"

#include <cstdint>
#include <span>
#include <utility>

namespace mslug2::recomp {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s8 = std::int8_t;
using s16 = std::int16_t;
using s32 = std::int32_t;

struct CampaignActor {
    CartridgeRam& r;
    std::span<const u8> p1, p2;
    u32 a;                                // A6
    const NativeActorHost& host;
    NativeActorDispatchResult& out;
    bool ok = true;                       // false: something had no native answer; the caller drops the whole frame
    bool gone = false;                    // the actor left the object list; the original does not return from there
    u32 was_x = 0U, was_y = 0U;           // D2 / D3 after a motion refresh: the position it replaced
    u16 flags = 0U;                       // D6 after a terrain mover: what it ran into
    bool drew = false;                    // the last animation step walked a sprite's blocks, which clears D4 above its low byte
    std::optional<u8> time_left;          // D0's low byte after the last animation step: the time left of the frame
    std::optional<u16> hurt_word;         // D0 at the end of the hurt box list; none: unchanged

    // A register that still holds what the actor before this one in the list left in it.
    static constexpr u32 kFromElsewhere = 0x5A5AA5A5U;
    // A2 at the start of every frame's actors: the scene renderer ends with 0x07A84A for layer 0 (0x00297C). Nothing before
    // the score screen's texts loads another address, and no text of theirs has arguments to read there.
    static constexpr u32 kLayer0Scroll = 0x109204U;
    struct Registers { u16 d0 = 0U, d1 = 0U; };

    using Site = diagnostics::Site;
    // Something without a native answer: the caller drops the whole frame.
    void fail(const char* why = "no such case", u32 detail = 0U, [[maybe_unused]] Site site = Site::current()) {
        if (ok) MSLUG_DETAIL_AT("campaign", why, detail, site);
        static_cast<void>(why);
        static_cast<void>(detail);
        ok = false;
    }

    // --- The actor's own fields ---
    u8& byte(u32 off) { return r.bytes[(a + off) & 0xFFFFU]; }
    bool bit(u32 off, unsigned n) { return (byte(off) >> n & 1U) != 0U; }
    u16 word(u32 off) { return static_cast<u16>(byte(off) << 8U | byte(off + 1U)); }
    s16 sword(u32 off) { return static_cast<s16>(word(off)); }
    void word(u32 off, u32 value) {
        byte(off) = static_cast<u8>(value >> 8U);
        byte(off + 1U) = static_cast<u8>(value);
    }
    u32 lng(u32 off) { return static_cast<u32>(word(off)) << 16U | word(off + 2U); }
    void lng(u32 off, u32 value) {
        word(off, value >> 16U);
        word(off + 2U, value);
    }
    void set(u32 handler) { lng(0U, handler); }

    // --- The address space: P1, work RAM and P2's second bank. An address elsewhere or an odd one clears ok; a write to ROM is lost. ---
    u8 r8(u32 at, Site site = Site::current()) {
        at &= 0xFFFFFFU;
        if (at < 0x100000U) return p1[at];
        if (at < 0x200000U) return r.bytes[at & 0xFFFFU];
        if (at < 0x300000U) return p2[at - 0x100000U];
        fail("unreadable address", at, site);
        return 0U;
    }
    u16 r16(u32 at, Site site = Site::current()) {
        if ((at & 1U) != 0U) { fail("odd address", at, site); return 0U; }
        return static_cast<u16>(r8(at, site) << 8U | r8(at + 1U, site));
    }
    u32 r32(u32 at, Site site = Site::current()) { return static_cast<u32>(r16(at, site)) << 16U | r16(at + 2U, site); }
    // The same for a value read before the test that decides whether it is used: an unreadable address gives zero.
    u8 peek8(u32 at) { return (at & 0xFFFFFFU) < 0x300000U ? r8(at) : u8{0U}; }
    u16 peek16(u32 at) { return (at & 1U) == 0U && (at & 0xFFFFFFU) < 0x300000U ? r16(at) : u16{0U}; }
    u32 peek32(u32 at) { return static_cast<u32>(peek16(at)) << 16U | peek16(at + 2U); }
    void w8(u32 at, u32 value, Site site = Site::current()) {
        at &= 0xFFFFFFU;
        if (at >= 0x100000U && at < 0x200000U) r.bytes[at & 0xFFFFU] = static_cast<u8>(value);
        else if (at >= 0x2FFFF0U) fail("unwritable address", at, site);
        // Below that is ROM, where a write through a null pointer (0x05BC22, for one) does nothing.
    }
    void w16(u32 at, u32 value, Site site = Site::current()) {
        at &= 0xFFFFFFU;
        if (at >= 0x3C0000U && at < 0x3C0010U && (at & 1U) == 0U) {
            out.lspc_writes.push_back({at, static_cast<u16>(value)});
            return;
        }
        if ((at & 1U) != 0U) { fail("odd address", at, site); return; }
        w8(at, value >> 8U, site);
        w8(at + 1U, value, site);
    }
    void w32(u32 at, u32 value, Site site = Site::current()) { w16(at, value >> 16U, site); w16(at + 2U, value, site); }

    // --- 68000 arithmetic that C++ writes differently ---
    static u32 shl(u32 value, u32 count) { return count < 32U ? value << count : 0U; }
    static u32 shr(u32 value, u32 count) { return count < 32U ? value >> count : 0U; }
    static u16 rol16(u16 value, u32 count) { return static_cast<u16>(value << (count & 15U) | value >> (-count & 15U)); }
    static u32 sar(s32 value, u32 count) { return static_cast<u32>(value >> (count < 32U ? count : 31U)); }
    template <unsigned Bits> static bool carries(u32 x, u32 y) {
        return ((static_cast<u64>(x) + y) >> Bits & 1U) != 0U;
    }
    template <unsigned Bits> static bool overflows_add(u32 x, u32 y) {
        return ((~(x ^ y) & (x ^ (x + y))) >> (Bits - 1U) & 1U) != 0U;
    }
    template <unsigned Bits> static bool overflows_sub(u32 x, u32 y) {
        return (((x ^ y) & (x ^ (x - y))) >> (Bits - 1U) & 1U) != 0U;
    }
    // The cycles of divu.w itself: they depend on the bits of the quotient.
    static u32 divu_cycles(u32 value, u16 by) {
        if ((value >> 16U) >= by) return 10U;
        u32 cycles = 76U;
        const u32 divisor = u32{by} << 16U;
        for (int bit = 0; bit < 15; ++bit) {
            const bool carry = (value & 0x80000000U) != 0U;
            value <<= 1U;
            if (!carry) cycles += value >= divisor ? 2U : 4U;
            if (carry || value >= divisor) value -= divisor;
        }
        return cycles;
    }
    // divu.w: remainder in the high word, quotient in the low one; unchanged when the quotient needs more than 16 bits.
    u32 divu(u32 value, u32 by) {
        by &= 0xFFFFU;
        if (by == 0U) { fail("division by zero"); return value; }
        const u32 quotient = value / by;
        return quotient > 0xFFFFU ? value : (value % by) << 16U | quotient;
    }
    // divs.w, likewise; the remainder takes the sign of the dividend.
    u32 divs(u32 value, u32 by) {
        const auto x = static_cast<std::int64_t>(static_cast<s32>(value));
        const auto y = static_cast<std::int64_t>(static_cast<s16>(by));
        if (y == 0) { fail("division by zero"); return value; }
        const auto quotient = x / y;
        return quotient < -0x8000 || quotient > 0x7FFF ? value : static_cast<u32>(x % y) << 16U | static_cast<u16>(quotient);
    }
    static u64 mul64(u32 x, u32 y) { return static_cast<u64>(x) * y; }               // 0x0B29C0
    template <class T> T need(const std::optional<T>& value, Site site = Site::current()) {
        if (!value) fail("a service declined", 0U, site);
        return value.value_or(T{});
    }

    // --- Shared original routines ---
    // Animation, motion and display.
    void anim(u32 script, u16 speed);                                                // 0x002A0E
    bool tick();                                                                     // 0x002A4E: true at the script's end
    bool tick_track(u32 track);                                                      // 0x002A52: another track of its own
    void refresh();                                                                  // 0x002ED6
    struct Point { u32 x, y; };
    Point refresh_node(u32 node);                                                    // 0x002EDA
    void advance();                                                                  // 0x002F46
    void stop();                                                                     // 0x003642
    bool offscreen(u32 box, bool moving_away = true);                                // 0x0030B2 / 0x003170
    void palette(u16 id, u8 flags);                                                  // 0x086098
    void release_palettes();                                                         // 0x08617C
    void flash_palette(u16 id);                                                      // 0x002E00
    void fade_palette_slot(u8 slot, u16 id, u8 mode);                                // 0x085FFC
    void set_palette_slot(u8 slot, u16 id);                                          // 0x086042
    void front_layer();                                                              // 0x08091C
    void back_layer();                                                               // 0x08093E
    bool follow_path();                                                              // 0x010DEC

    // The object list.
    struct Child { u32 a0; bool made; };
    Child spawn(u32 handler, u16 room);                                              // 0x0022E4
    Child spawn(u32 handler, u16 room, u32 parent);                                  // 0x002344
    void free_children();                                                            // 0x0023BA
    void restart(u32 object, u32 handler);                                           // 0x0023D8
    void inherit(u32 child, u16 dx, u16 dy);                                         // 0x0036A0
    void place(u32 child, u16 dx, u16 dy);                                           // 0x002FFA
    u32 emitter(u32 record);                                                         // 0x006140
    void debris_shower(u16 dx, u16 dy, u16 count, u16 first_kind, u16 up_mask, u16 up_least, u16 side_mask, u16 side_least,
                       u16 kind_mask);                                               // 0x0CA70C, 0x0CA7BC, 0x0CA7DC
    void leave();                                                                    // 0x0023B0
    void leave_with_children();                                                      // 0x0023D4
    void run_state();                                                                // jmp to the handler at (A6)
    void enter(u32 handler);                                                         // jmp to a handler that (A6) does not name

    // Terrain. The movers return D7, the surface.
    void stand();                                                                    // 0x099D0E
    u32 collide_surface();                                                           // 0x099D6A
    u32 fall_surface();                                                              // 0x099D62
    u32 air_move_surface();                                                          // 0x099D74
    u32 slide_surface();                                                             // 0x099EE2
    u32 ground_move_surface();                                                       // 0x099EEC
    void snap_to_floor(bool bounded = false);                                        // 0x09A01C, 0x09A062
    bool floor_beside(u16 reach);                                                    // 0x09A06A
    u32 drop_surface();                                                              // 0x099D50
    u32 reference_x();                     // D4 after a terrain mover's last refresh
    u32 ground_offset(u32 surface);        // D0 after the movers along the ground
    struct Floor { u32 d0, d7; bool hit, zero; u32 d2, d3; u16 d6; };
    Floor floor_below(u16 dy);                                                       // 0x09A21E
    u8 sweep_child(u32 child, u8 d0, u16 dx, u16 dy);                                // 0x09A2C4
    u16 terrain_between(u16 x, u16 y, u16 to_x, u16 to_y);                           // 0x09A18E: D6
    bool wall_beside(u16 dx, u16 dy);                                                // 0x09A1D2
    bool surface_at(u16 dx, u16 dy, u32 d2, u32 d3);                                 // 0x09A28C
    bool ledge_ahead(u16 dx);                                                        // 0x09A11C
    u16 vehicle_terrain(u32 record, bool grounded, bool bounded);                    // 0x09A446..0x09A488
    void terrain_slot(u32 descriptor, u16 dx = 0U, u16 dy = 0U);                     // 0x0989E2 / 0x0989E6
    void free_terrain_slot();                                                        // 0x098956
    struct Tag { u32 d0, d1, a0; bool carry; };
    Tag surface_tag(u32 x, u32 y, u32 reference, u16 tag, u32 d2, u32 d3);           // 0x098770
    void water_wake(u16 size);                                                       // 0x076D7E

    // Combat, players and sound.
    bool hurt();                                                                     // 0x078186
    struct Strike { u16 hit_class; u32 target; std::optional<u32> d2, d3; u32 miss_d0; };
    Strike strike(u32 box);                                                          // 0x077F98
    void registry(u32 descriptor);                                                   // 0x0783F4
    void react(bool second_table = false);                                           // 0x08B78E / 0x08B8A2
    int boarding_player(u32 box);                                                    // 0x0D3F20
    void bcd_add(u32 value, u32 score_end);                                          // 0x0CBA88
    void mission_complete();                                                         // 0x08FB48
    void sound(u16 id);                                                              // 0x002624
    void stop_sound(u16 id);                                                         // 0x0026B6
    u8 credits(u16 slot);                                                            // 0x0024F6
    bool can_start(u16 slot);                                                        // 0x00252E
    void join_clock();                                                               // 0x098E20
    void drop_last_life_item(u16 slot);                                              // 0x09000C
    void latch_inputs();                                                             // 0x09F106
    void checkpoint_tick();                                                          // 0x08FEFC
    void draw_at(u32 sprite, u32 offset);                                            // 0x0808E0
    void mission_frame();                                                            // 0x08F95C
    void level_label();                                                              // 0x08E5FC

    // Numbers.
    u16 rng();                                                                       // P2 0x2E0050
    u16 track_done(u32 track, bool ended);                                           // D7 behind it: 0xFFFF at the end
    struct Count { bool ended; u8 d0; };
    Count tick_count();                                                              // 0x002A4E: the time left, D0
    u32 refresh_y_long();                                                            // 0x002ED6: D5
    bool rng_was_minus();                                                            // the N flag it leaves
    u16 random(u16 range);                                                           // P2 0x2E007C
    u16 difficulty(u32 table);                                                       // 0x0207EA
    u32 difficulty_mask();                                                           // the D2 it leaves
    Point polar(u32 speed, u8 angle);                                                // P2 0x2E0506
    Point polar_by_word(u32 speed, u16 angle) { return polar(speed, static_cast<u8>(angle >> 8U)); }   // P2 0x2E0522
    u16 heading(u16 dx, u16 dy);                                                     // P2 0x2E053E
    struct Aim { u16 angle; u32 table; };
    Aim heading_and_table(u16 dx, u16 dy, u32 a0);                                   // the same with its A0

    // Scenes and stage layers.
    void scene_sprites(u32 script);                                                  // 0x0028F2
    void scene_camera(u32 script);                                                   // 0x09B180
    void layer_rect(u32 layer, u32 descriptor, u16 d0, u16 d1, u16 d2, u16 d3, u16 d4, u16 d5);   // 0x096C10
    void hide_layer(u32 layer);                                                      // 0x09684A
    void layer_rect_and_sync(u32 layer, u16 d0, u16 d1, u16 d2, u16 d3);             // 0x096E7C
    void redraw_layer(u32 layer);                                                    // 0x096ED0
    bool next_map_picture();                                                         // 0x0180A8

    // Menus (campaign_menus.cpp).
    void memory_card();                                                              // 0xC00468
    void memory_card_error();                                                        // 0xC0046E
    u16 sound_d1(u16 id);                                                            // the D1 that 0x002624 leaves
    void free_object(u32 a0);                                                        // 0x002434
    void default_card_data();                                                        // 0x086D16
    u16 menu_text_width(u32 a0);                                                     // 0x078E62
    void draw_menu_text(u32 writer);                                                 // 0x07A004

    // --- What an address names (campaign_dispatch.cpp). False: none of these routines. ---
    bool run_named_state(u32 handler);
    bool run_animation_callback(u32 callback, u32 payload);
    bool run_stage_hook(u32 target);

    // --- The routines ---
#include "campaign_routines.inc"
};

bool is_campaign_actor(std::uint32_t handler) noexcept;
// A state of the earlier missions with a translation of its own elsewhere too; that one covers what the one here declines.
bool has_second_translation(std::uint32_t handler) noexcept;

// Actors of a mod, dubai_actors.cpp. False: the program ROM has no such actors.
bool is_dubai_actor(std::uint32_t handler) noexcept;
bool run_dubai_actor(CampaignActor& actor, std::uint32_t handler);

}  // namespace mslug2::recomp
