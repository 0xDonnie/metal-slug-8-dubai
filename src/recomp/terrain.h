#pragma once

#include "mslug2/recomp/cartridge.h"

#include <cstdint>
#include <span>

// P1 0x09745E..0x09ABAD: how actors move through the terrain, translated block by block. Every entry leaves in work RAM what
// the original leaves there, its scratch block 0x10C356..0x10C3B5 included, and adds the 68000's cycles along the path that it
// took to CartridgeRam::cycles (12 MHz, with the entry's RTS but without the caller's JSR).
namespace mslug2::recomp::detail {

class Terrain {
public:
    using u8 = std::uint8_t;
    using u16 = std::uint16_t;
    using u32 = std::uint32_t;

    Terrain(CartridgeRam& ram, std::span<const u8> p1, std::span<const u8> p2, u32 actor) noexcept
        : a6(actor), ram_(ram), p1_(p1), p2_(p2) {
        ok = usable(actor);
    }
    ~Terrain() { ram_.cycles += t; }
    Terrain(const Terrain&) = delete;
    Terrain& operator=(const Terrain&) = delete;

    // The registers that pass between the routines.
    u32 d0 = 0U, d1 = 0U, d2 = 0U, d3 = 0U, d6 = 0U, d7 = 0U, a0 = 0U, a1 = 0U, a6 = 0U;
    u16 d5 = 0U;
    u32 t = 0U;         // cycles
    bool ok = true;     // false: an address outside the machine's memory, the original's TRAP, or a search without an end

    // What an actor's movement calls.
    void open_bounds();             // 0x09745E: no screen edges
    void screen_bounds();           // 0x09746C: the screen edges of the player, or of the vehicle's driver
    void stand();                   // 0x099D0E
    void collide();                 // 0x099D6A
    void drop();                    // 0x099D50: through thin platforms
    void collide_on_screen();       // 0x099D74
    void slide();                   // 0x099EE2
    void slide_on_screen();         // 0x099EEC
    void snap(bool on_screen);      // 0x09A01C, 0x09A062: down to the highest floor below
    void scan_registry();           // 0x07844E: pushed by other actors -> D7
    // Searches.
    void drive();                   // 0x0982E2: from D0/D1 in A0's frame by D2/D3
    void surface_below();           // 0x098664
    bool find_kind();               // 0x098770: the cell at D0/D1 in A0's frame whose group is D7
    bool occupied();                // 0x0987D2: any shape there?
    bool ledge(u16 dx);             // 0x09A11C
    void between(u16 x, u16 y, u16 to_x, u16 to_y);     // 0x09A18E -> D6
    bool wall_beside(u16 dx, u16 dy);                   // 0x09A1D2
    bool floor_below(u16 dy);       // 0x09A21E -> D0.w pixels to it
    bool occupied_at(u16 dx, u16 dy);                   // 0x09A28C
    void place_child(u32 child, u8 through, u16 dx, u16 dy);    // 0x09A2C4
    bool floor_beside(u16 reach);   // 0x09A06A: moves the actor sideways to a wide floor at most this far below
    // Two wheels and the hull between them (0x09A446, 0x09A45A, 0x09A474, 0x09A488); the record W keeps them -> D0.w its angle
    void vehicle(u32 w, bool grounded, bool on_screen);
    // Motion.
    void refresh() { refresh_node(a6 + 0x28U); t += 8U; }       // 0x002ED6
    void refresh_node(u32 node);    // 0x002EDA
    void rebase();                  // 0x002F5A: D0..D3 from A0's frame to A1's
    void sprite_depth();            // 0x003094
    void project_speed();           // P2 0x2E0522: length D0, angle D1.w -> D0, D1

    // Big-endian memory: work RAM (64 KiB, repeated up to 0x1FFFFF), P1 and P2
    u32 L(u32 at) { return u32{W(at)} << 16U | W(at + 2U); }
    u16 W(u32 at);
    u8 B(u32 at);
    void sl(u32 at, u32 value) { sw(at, static_cast<u16>(value >> 16U)); sw(at + 2U, static_cast<u16>(value)); }
    void sw(u32 at, u16 value);
    void sb(u32 at, u8 value) {
        if ((at >> 20U) == 1U) ram_.bytes[at & 0xFFFFU] = value;
        else ok = false;
    }

private:
    enum class Axis { x, y };
    // Broken object lists can keep the original in a loop for good.
    bool going() {
        ok = ok && t < 20'000'000U;
        return ok;
    }
    // An actor or a vehicle's record: in work RAM and clear of the scratch block
    static constexpr bool usable(u32 at) {
        return at >= 0x100000U && at <= 0x10FF6AU && (at & 1U) == 0U && (at <= 0x10C2C0U || at >= 0x10C3B6U);
    }
    const u8* read(u32 at, u32 length);
    void cell(u16 x, u16 y);
    void platform_cell(u16 x, u16 y);
    void pass_shape();
    void distance_x();
    void distance_y();
    void orientation();
    void project();
    void project_down();
    void ceiling();
    void ground();
    template <Axis axis> void enter_cell();
    template <Axis axis> void step();
    void sweep();
    void first_object();
    void next_object();
    void next_platform();
    void bounds();
    void surface_at();
    void begin_surface();
    void to_object();
    void keep_surface();
    void highest_floor();
    void prepare(u8 snaps);
    void actor_position();
    void unblocked_motion(bool both);
    void drive_actor();
    void slide_from_surface();
    void angle_of_way();
    void aim(u32 w);
    void steer(u32 w);
    void sweep_wheel(u32 w);

    CartridgeRam& ram_;
    std::span<const u8> p1_, p2_;
};

}  // namespace mslug2::recomp::detail
