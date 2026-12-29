// Generated from the original code by the drafting tool described in docs/reconstruction.md ("Later missions"), then
// compared with MAME state by state.
// Routines that belong to Mission 3.
#include "campaign_actor.h"

namespace mslug2::recomp {

// P1 0x005B04..0x005B59, state
void CampaignActor::f_005B04() {
    lng(0x60U, 0U);
    if ((u8(rng()) & 2U) != 0U) {
        anim(0x75B6U, 0x100U);
        palette(0x278U, 0U);
    } else {
        anim(0x7478U, 0x100U);
        palette(0x277U, 0U);
    }
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    byte(0x90U) = 1U;
    byte(0x91U) = 1U;
    const auto d0 = u8(rng());
    word(0x88U, (d0 & 0x3EU) + 0x50U);
    f_005D74();
}

// P1 0x005B5A..0x005BAF, state
void CampaignActor::f_005B5A() {
    lng(0x60U, 0U);
    if ((u8(rng()) & 2U) != 0U) {
        anim(0x75B6U, 0x100U);
        palette(0x278U, 0U);
    } else {
        anim(0x7478U, 0x100U);
        palette(0x277U, 0U);
    }
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    byte(0x90U) = 1U;
    byte(0x91U) = 1U;
    const auto d0 = u8(rng());
    word(0x88U, u8((d0 & 0x3EU) - 0x10U));
    f_005D74();
}

// P1 0x005BB0..0x005C0F, state
void CampaignActor::f_005BB0() {
    const auto d0 = u16(rng());
    word(0x60U, (d0 & 0x700U) + 0x100U);
    if ((d0 & 2U) != 0U) {
        anim(0x6FB0U, 0x100U);
        palette(0x20AU, 0U);
        f_005CA2();
        return;
    }
    anim(0x6F46U, 0x100U);
    palette(0x20AU, 0U);
    f_005CA2();
}

// P1 0x006274..0x0062A9, routine
void CampaignActor::f_006274() {
    auto d0 = u16(0x10U);
    while (ok) {
        const auto got = spawn(0x5B5AU, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0U, 8U);
        const auto v = u16(d0 - 1U);
        if (s16(v) <= 0) break;
        d0 = v;
    }
}

// P1 0x0063CE..0x00640F, routine
void CampaignActor::f_0063CE(u16 d0) {
    const auto got = spawn(0x5F6CU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w8(a0 + 0x92U, 1U);
    w16(a0 + 0x6CU, 0U);
    w16(a0 + 0x6EU, d0);
    w16(a0 + 0x70U, 0x3FU);
    w16(a0 + 0x72U, 0x1FU);
}

// P1 0x006410..0x00644F, routine
void CampaignActor::f_006410(u16 d0) {
    const auto got = spawn(0x5F6CU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w8(a0 + 0x92U, 0U);
    w16(a0 + 0x6CU, 0U);
    w16(a0 + 0x6EU, d0);
    w16(a0 + 0x70U, 0x7FU);
    w16(a0 + 0x72U, 0x1FU);
}

// P1 0x012BA8..0x012BB5, routine
void CampaignActor::f_012BA8() {
    emitter(0x14108U);
}

// P1 0x012BF8..0x012C39, routine
void CampaignActor::f_012BF8() {
    byte(0x85U) = u8(word(0x6CU));
    byte(0x86U) = u8(word(0x6EU));
    byte(0x87U) = u8(word(0x70U));
    byte(0x88U) = u8(word(0x72U));
    byte(0x89U) = u8(word(0x74U));
    byte(0x8AU) = u8(word(0x76U));
    byte(0x8BU) = u8(word(0x78U));
    byte(0x8CU) = u8(word(0x7AU));
}

// P1 0x012C3A..0x012C53, routine
void CampaignActor::f_012C3A() {
    lng(0x30U, lng(0x30U) + (u32(sword(0x80U)) << 8));
    lng(0x34U, lng(0x34U) + (u32(sword(0x82U)) << 8));
}

// P1 0x014438..0x014489, state
void CampaignActor::f_014438() {
    release_palettes();
    palette(0x219U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    word(0x4EU, 1U);
    anim(0x14618U, 0x100U);
    if (word(0x6CU) != 0U) byte(0x13U) |= 1U;
    snap_to_floor();
    set(0x1448AU);
}

// P1 0x01448A..0x0144BF, state
void CampaignActor::f_01448A() {
    refresh();
    f_003094();
    tick();
    if (!hurt()) {
        f_0145E6();
        if (gone) return;
        return;
    }
    if (bit(0x14U, 7U)) set(0x144C0U);
    byte(0x58U) = 0U;
    f_0145E6();
    if (gone) return;
}

// P1 0x0144C0..0x0144DF, state
void CampaignActor::f_0144C0() {
    anim(0x1473EU, 0x100U);
    sound(0x103FU);
    set(0x144E0U);
    f_0144E0();
}

// P1 0x0144E0..0x0144F7, state
void CampaignActor::f_0144E0() {
    refresh();
    f_003094();
    tick();
    f_0145E6();
    if (gone) return;
}

// P1 0x0144F8..0x01455F, state
void CampaignActor::f_0144F8() {
    release_palettes();
    palette(0x3D5U, 0U);
    palette(0x219U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    lng(0x50U, 0x1460CU);
    word(0x4EU, 1U);
    anim(0x147AAU, 0x100U);
    if (word(0x6CU) != 0U) byte(0x13U) |= 1U;
    snap_to_floor();
    set(0x14560U);
}

// P1 0x014560..0x014595, state
void CampaignActor::f_014560() {
    refresh();
    f_003094();
    tick();
    if (!hurt()) {
        f_0145E6();
        if (gone) return;
        return;
    }
    if (bit(0x14U, 7U)) set(0x14596U);
    byte(0x58U) = 0U;
    f_0145E6();
    if (gone) return;
}

// P1 0x014596..0x0145CD, state
void CampaignActor::f_014596() {
    if (f_00373E()) byte(0x12U) = byte(0x17U);
    lng(0x50U, 0U);
    anim(0x147F2U, 0x100U);
    sound(0x103FU);
    set(0x145CEU);
    f_0145CE();
}

// P1 0x0145CE..0x0145E5, state
void CampaignActor::f_0145CE() {
    refresh();
    f_003094();
    tick();
    f_0145E6();
    if (gone) return;
}

// P1 0x0145E6..0x014603, routine
void CampaignActor::f_0145E6() {
    if (!offscreen(0x14604U)) return;
    byte(0x5EU) = 0xFFU;
    leave();
}

// P1 0x0283DA..0x0283F3, state
void CampaignActor::f_0283DA() {
    f_0291BA();
    byte(0x94U) &= 0xFEU;
    byte(0x94U) &= 0xFDU;
    byte(0x94U) &= 0xFBU;
    f_02843E();
}

// P1 0x0283F4..0x02840D, state
void CampaignActor::f_0283F4() {
    f_0291BA();
    byte(0x94U) |= 1U;
    byte(0x94U) &= 0xFDU;
    byte(0x94U) |= 4U;
    f_02843E();
}

// P1 0x02840E..0x028427, state
void CampaignActor::f_02840E() {
    f_0291BA();
    byte(0x94U) |= 1U;
    byte(0x94U) |= 2U;
    byte(0x94U) |= 4U;
    f_02843E();
}

// P1 0x028428..0x02843D, state
void CampaignActor::f_028428() {
    f_0291BA();
    byte(0x94U) &= 0xFEU;
    byte(0x94U) &= 0xFDU;
    byte(0x94U) |= 4U;
    f_02843E();
}

// P1 0x02843E..0x02855D, routine
void CampaignActor::f_02843E() {
    snap_to_floor();
    stop();
    f_029206();
    refresh();
    flash_palette(0x306U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    word(0x84U, u16(difficulty(0xF655AU)));
    word(0x86U, u16(difficulty(0xF659CU)));
    byte(0x89U) = 0U;
    word(0x4EU, 0x64U);
    lng(0x50U, 0x295C6U);
    registry(0x29672U);
    const auto got = spawn(0x28E24U, 0xEU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    bool carry_2{};
    if (!carry) {
        carry_2 = carry;
    } else {
        inherit(a0, 0U, 0U);
        carry_2 = true;
    }
    if (carry_2) {
        lng(0x78U, a0);
        w8(a0 + 0x94U, byte(0x94U));
        w8(a0 + 0x93U, byte(0x93U));
    }
    if (!bit(0x94U, 2U)) {
        const auto got_2 = spawn(0x28D18U, 0xEU);
        const auto a0_2 = u32(got_2.a0);
        const auto carry_3 = got_2.made;
        bool carry_4{};
        if (!carry_3) {
            carry_4 = carry_3;
        } else {
            inherit(a0_2, 0U, 0U);
            carry_4 = true;
        }
        if (carry_4) {
            lng(0x74U, a0_2);
            w8(a0_2 + 0x94U, byte(0x94U));
        }
    }
    u16 d1{};
    if (sword(0x3CU) <= 0xE0) {
        byte(0x13U) |= 1U;
        byte(0x94U) |= 0x80U;
        d1 = u16(0x60U);
    } else {
        byte(0x13U) &= 0xFEU;
        byte(0x94U) &= 0x7FU;
        d1 = u16(0xE0U);
    }
    word(0x80U, d1);
    f_00638E(u16(0U));
    if (!bit(0x94U, 6U)) {
        f_0285C2();
        return;
    }
    f_0286D6();
}

// P1 0x02855E..0x0285A1, state
void CampaignActor::f_02855E() {
    stop();
    if (lng(0x74U) != 0U) f_0292D4(u8(0U), 0x2977AU, lng(0x74U));
    f_0292D4(u8(0U), 0x2974EU, lng(0x78U));
    anim(0x297E6U, 0x100U);
    set(0x285A2U);
    f_0285A2();
}

// P1 0x0285A2..0x0285C1, state
void CampaignActor::f_0285A2() {
    fall_surface();
    tick();
    if (!bit(0x13U, 6U)) {
        f_028C7E();
        return;
    }
    set(0x286D6U);
    f_028C7E();
}

// P1 0x0285C2..0x028681, state
void CampaignActor::f_0285C2() {
    stop();
    if (bit(0x94U, 6U)) {
        f_0286D6();
        return;
    }
    sound(0x109EU);
    stop();
    lng(0x60U, bit(0x94U, 7U) ? 0x30000U : 0xFFFD0000U);
    byte(0x88U) = 0U;
    if (f_029350()) {
        if (lng(0x74U) != 0U) f_0292D4(u8(2U), 0x2977AU, lng(0x74U));
        f_0292D4(u8(1U), 0x2974EU, lng(0x78U));
        anim(0x29986U, 0x100U);
    } else {
        if (lng(0x74U) != 0U) f_0292D4(u8(1U), 0x2977AU, lng(0x74U));
        f_0292D4(u8(1U), 0x2974EU, lng(0x78U));
        anim(0x2987AU, 0x100U);
    }
    f_0293C6();
    set(0x28682U);
    f_028682();
}

// P1 0x028682..0x0286D5, state
void CampaignActor::f_028682() {
    f_099FDC();
    if (bit(0x14U, 0U)) set(0x2875AU);
    if (lng(0x30U) == 0U) set(0x2875AU);
    tick();
    if (f_029384()) set(0x28754U);
    if (!f_0293A4()) {
        strike(0x29642U);
        f_028C6E();
        return;
    }
    set(0x2875AU);
    strike(0x29642U);
    f_028C6E();
}

// P1 0x0286D6..0x02871F, state
void CampaignActor::f_0286D6() {
    stop();
    word(0x82U, 0xFU);
    if (lng(0x74U) != 0U) f_0292D4(u8(0U), 0x2977AU, lng(0x74U));
    f_0292D4(u8(0U), 0x2974EU, lng(0x78U));
    anim(0x297E6U, 0x100U);
    set(0x28720U);
    f_028720();
}

// P1 0x028720..0x028753, state
void CampaignActor::f_028720() {
    f_029336();
    tick();
    if (!bit(0x94U, 6U)) {
        const auto v = u32(word(0x82U));
        word(0x82U, v - 1U);
        if (u16(v) == 1U) set(0x287FEU);
    }
    if (!f_0293A4()) {
        f_028C6E();
        return;
    }
    set(0x28870U);
    f_028C6E();
}

// P1 0x028754..0x028759, state
void CampaignActor::f_028754() {
    byte(0x94U) = u8(byte(0x94U) ^ 0x80U);
    f_02875A();
}

// P1 0x02875A..0x028779, state
void CampaignActor::f_02875A() {
    const auto d0 = lng(0x60U);
    byte(0x88U) = 0U;
    lng(0x6CU, 0U - (s32(d0) >> 4));
    stop_sound(0x109EU);
    set(0x2877AU);
    f_02877A();
}

// P1 0x02877A..0x0287FD, state
void CampaignActor::f_02877A() {
    f_099FDC();
    lng(0x60U, lng(0x60U) + lng(0x6CU));
    if (lng(0x6CU) != 0U && (lng(0x60U) & 0xFFFFFF00U) == 0U) {
        lng(0x6CU, 0U);
        lng(0x60U, 0U);
        if (lng(0x74U) != 0U) f_0292D4(u8(3U), 0x2977AU, lng(0x74U));
        f_0292D4(u8(2U), 0x2974EU, lng(0x78U));
        anim(0x29A3CU, 0x100U);
    }
    f_0293C6();
    if (!tick()) {
        f_0293A4();
        f_028C6E();
        return;
    }
    set(0x286D6U);
    f_0293A4();
    f_028C6E();
}

// P1 0x0287FE..0x02884D, state
void CampaignActor::f_0287FE() {
    if (bit(0x94U, 6U)) {
        f_0286D6();
        return;
    }
    if (f_0293A4()) {
        f_028870();
        return;
    }
    if (lng(0x74U) != 0U) f_0292D4(u8(4U), 0x2977AU, lng(0x74U));
    f_0292D4(u8(3U), 0x2974EU, lng(0x78U));
    anim(0x29B78U, 0x100U);
    set(0x2884EU);
    f_02884E();
}

// P1 0x02884E..0x02886F, state
void CampaignActor::f_02884E() {
    f_029336();
    if (!tick()) {
        strike(0x29642U);
        f_028C6E();
        return;
    }
    set(0x285C2U);
    strike(0x29642U);
    f_028C6E();
}

// P1 0x028870..0x0288C9, state
void CampaignActor::f_028870() {
    stop();
    if (byte(0x89U) != 0U) {
        f_0288F6();
        return;
    }
    word(0x82U, 0x32U);
    byte(0x94U) |= 0x10U;
    if (lng(0x74U) != 0U) f_0292D4(u8(5U), 0x2977AU, lng(0x74U));
    f_0292D4(u8(5U), 0x2974EU, lng(0x78U));
    anim(0x29D4EU, 0x100U);
    set(0x288CAU);
    f_0288CA();
}

// P1 0x0288CA..0x0288E5, state
void CampaignActor::f_0288CA() {
    f_029336();
    tick();
    const auto v = u32(word(0x82U));
    word(0x82U, v - 1U);
    if (u16(v) != 1U) {
        f_028CE8();
        return;
    }
    set(0x288E6U);
    f_028CE8();
}

// P1 0x0288E6..0x0288F5, state
void CampaignActor::f_0288E6() {
    byte(0x89U) = u8(difficulty(0xF65CEU));
    f_0288F6();
}

// P1 0x0288F6..0x028989, state
void CampaignActor::f_0288F6() {
    word(0x86U, u16(difficulty(0xF659CU)));
    if (bit(0x94U, 4U)) {
        if (lng(0x74U) != 0U) f_0292D4(u8(9U), 0x2977AU, lng(0x74U));
        f_0292D4(u8(6U), 0x2974EU, lng(0x78U));
        anim(0x2A126U, 0x100U);
        set(0x2898AU);
        f_02898A();
        return;
    }
    if (lng(0x74U) != 0U) f_0292D4(u8(8U), 0x2977AU, lng(0x74U));
    f_0292D4(u8(6U), 0x2974EU, lng(0x78U));
    anim(0x29FB6U, 0x100U);
    set(0x2898AU);
    f_02898A();
}

// P1 0x02898A..0x0289D7, state
void CampaignActor::f_02898A() {
    f_029336();
    const auto carry = tick();
    if (carry && s8(byte(0x89U)) <= 0) set(0x289D8U);
    if (s8(byte(0x89U)) <= 0) {
        f_028CE8();
        return;
    }
    word(0x86U, word(0x86U) - 1U);
    if (sword(0x86U) > 0) {
        f_028CE8();
        return;
    }
    byte(0x89U) = u8(byte(0x89U) - 1U);
    if (s8(byte(0x89U)) <= 0) {
        f_028CE8();
        return;
    }
    set(0x288F6U);
    f_028CE8();
}

// P1 0x0289D8..0x028A3B, state
void CampaignActor::f_0289D8() {
    byte(0x89U) = 0U;
    word(0x84U, u16(difficulty(0xF655AU)));
    if (!bit(0x94U, 4U)) {
        f_0286D6();
        return;
    }
    byte(0x94U) &= 0xEFU;
    if (lng(0x74U) != 0U) f_0292D4(u8(7U), 0x2977AU, lng(0x74U));
    f_0292D4(u8(0U), 0x2974EU, lng(0x78U));
    anim(0x29F12U, 0x100U);
    set(0x28A3CU);
    f_028A3C();
}

// P1 0x028A3C..0x028A53, state
void CampaignActor::f_028A3C() {
    f_029336();
    if (!tick()) {
        f_028C6E();
        return;
    }
    set(0x286D6U);
    f_028C6E();
}

// P1 0x028A54..0x028A93, state
void CampaignActor::f_028A54() {
    if (lng(0x74U) != 0U) f_0292D4(u8(0xDU), 0x2977AU, lng(0x74U));
    f_0292D4(u8(8U), 0x2974EU, lng(0x78U));
    anim(0x2A2C6U, 0x100U);
    lng(0x74U, 0U);
    stop();
    stop_sound(0x109EU);
    set(0x28B1EU);
    f_028B1E();
}

// P1 0x028A94..0x028ACF, state
void CampaignActor::f_028A94() {
    if (lng(0x74U) != 0U) f_0292D4(u8(0xAU), 0x2977AU, lng(0x74U));
    f_0292D4(u8(8U), 0x2974EU, lng(0x78U));
    anim(0x2A20CU, 0x100U);
    stop();
    stop_sound(0x109EU);
    set(0x28B1EU);
    f_028B1E();
}

// P1 0x028AD0..0x028B1D, state
void CampaignActor::f_028AD0() {
    if (lng(0x74U) != 0U) f_0292D4(u8(0xBU), 0x2977AU, lng(0x74U));
    f_0292D4(u8(8U), 0x2974EU, lng(0x78U));
    anim(0x2A2C6U, 0x100U);
    stop();
    stop_sound(0x109EU);
    set(0x28B1EU);
    f_028B1E();
}

// P1 0x028B1E..0x028B57, state
void CampaignActor::f_028B1E() {
    f_029336();
    if (tick()) set(0x287FEU);
    f_0293A4();
    if (!bit(0x13U, 6U)) set(0x2855EU);
    if (!hurt()) {
        f_028CA2();
        return;
    }
    byte(0x58U) = 0U;
    f_028CA2();
}

// P1 0x028B58..0x028B9F, state
void CampaignActor::f_028B58() {
    f_029306(lng(0x78U), 0x28E6EU);
    if (lng(0x74U) != 0U) f_0292D4(u8(0xCU), 0x2977AU, lng(0x74U));
    f_0292D4(u8(0xAU), 0x2974EU, lng(0x78U));
    anim(0x2A434U, 0x100U);
    byte(0x90U) = 0U;
    stop();
    f_090670();
    lng(0x50U, 0U);
    set(0x28BFEU);
    f_028BFE();
}

// P1 0x028BA0..0x028BFD, state
void CampaignActor::f_028BA0() {
    f_029306(lng(0x78U), 0x28FBEU);
    if (lng(0x74U) != 0U) f_0292D4(u8(0xDU), 0x2977AU, lng(0x74U));
    f_0292D4(u8(0xAU), 0x2974EU, lng(0x78U));
    anim(0x2A4BAU, 0x100U);
    byte(0x90U) = 0U;
    stop();
    f_090670();
    lng(0x50U, 0U);
    set(0x28BFEU);
    f_028BFE();
}

// P1 0x028BFE..0x028C35, state
void CampaignActor::f_028BFE() {
    f_029336();
    f_02941A();
    const auto carry = tick();
    if (carry && !bit(0x94U, 0U)) set(0x28C66U);
    if (!offscreen(0x29688U)) return;
    set(0x28D08U);
}

// P1 0x028C36..0x028C65, state
void CampaignActor::f_028C36() {
    f_029306(lng(0x78U), 0x28FBEU);
    byte(0x90U) = 0U;
    lng(0x50U, 0U);
    stop();
    f_090670();
    f_029280();
    f_02945E();
    set(0x28D08U);
}

// P1 0x028C66..0x028C6D, state
void CampaignActor::f_028C66() {
    f_02945E();
    f_028D08();
}

// P1 0x028C6E..0x028C7D, routine
void CampaignActor::f_028C6E() {
    if (bit(0x13U, 6U)) {
        f_028C7E();
        return;
    }
    set(0x2855EU);
    f_028C7E();
}

// P1 0x028C7E..0x028CA1, routine
void CampaignActor::f_028C7E() {
    if (!hurt()) {
        f_028CA2();
        return;
    }
    set(0x28A94U);
    if (!f_003658()) {
        byte(0x58U) = 0U;
        f_028CA2();
        return;
    }
    set(0x28AD0U);
    byte(0x58U) = 0U;
    f_028CA2();
}

// P1 0x028CA2..0x028CE7, routine
void CampaignActor::f_028CA2() {
    if (bit(0x14U, 7U)) {
        set(0x28B58U);
        if (f_003658()) set(0x28BA0U);
        if (!bit(0x13U, 6U)) set(0x28C36U);
    }
    if (!offscreen(0x29688U)) return;
    set(0x28D08U);
}

// P1 0x028CE8..0x028D07, routine
void CampaignActor::f_028CE8() {
    if (!bit(0x13U, 6U)) set(0x2855EU);
    if (!hurt()) {
        f_028CA2();
        return;
    }
    byte(0x58U) = 0U;
    f_028CA2();
}

// P1 0x028D08..0x028D0D, state
void CampaignActor::f_028D08() {
    leave();
}

// P1 0x028D10..0x028D15, state
void CampaignActor::f_028D10() {
    leave_with_children();
}

// P1 0x028D18..0x028D55, state
void CampaignActor::f_028D18() {
    f_029206();
    f_003076(u16(0U), u16(0U));
    flash_palette(0x306U);
    word(0x4EU, u16(difficulty(0xF64B6U)));
    anim(0x29814U, 0x100U);
    set(0x28D56U);
    f_028D56();
}

// P1 0x028D56..0x028E17, state
void CampaignActor::f_028D56() {
    f_0292A4();
    tick();
    if (!bit(0x14U, 7U)) {
        if (byte(0x91U) == 1U) {
            strike(0x29602U);
            strike(0x29612U);
        }
        if (byte(0x91U) == 2U) {
            strike(0x29622U);
            strike(0x29632U);
        }
    }
    if (hurt()) {
        byte(0x14U) &= 0x7FU;
        byte(0x58U) = 0U;
    }
    if (byte(0x5EU) != 0x33U && byte(0x5EU) != 0x77U && sword(0x4EU) <= 0) {
        byte(0x5EU) = 0x33U;
        sound(0x102DU);
        w32(lng(0xCU), 0x28A54U);
    }
    if (byte(0x5EU) == 0x77U) set(0x28E18U);
    if (f_0022C2().carry) return;
    set(0x28D10U);
}

// P1 0x028E18..0x028E23, state
void CampaignActor::f_028E18() {
    w32(lng(0xCU) + 0x74U, 0U);
    f_028D10();
}

// P1 0x028E24..0x028E57, state
void CampaignActor::f_028E24() {
    byte(0x92U) = 0xFFU;
    palette(0x21DU, 0U);
    anim(0x2984CU, 0x100U);
    f_003076(u16(0U), u16(0U));
    set(0x28E58U);
    f_028E58();
}

// P1 0x028E58..0x028E6D, state
void CampaignActor::f_028E58() {
    f_029232();
    word(0x26U, r16(lng(0xCU) + 0x26U));
    tick();
}

// P1 0x028E6E..0x028EB9, state
void CampaignActor::f_028E6E() {
    const auto v = byte(0x93U);
    u8 d0{};
    if (s8(v) < 2) {
        d0 = v;
    } else {
        const auto d0_2 = u8(rng());
        d0 = d0_2;
    }
    const u32 v_2 = d0 & 1U;
    byte(0x93U) = u8(v_2);
    if (u8(v_2) != 0U) {
        anim(0x2A64AU, 0x100U);
        set(0x28EBAU);
        f_028EBA();
        return;
    }
    anim(0x2A5F6U, 0x100U);
    set(0x28EBAU);
    f_028EBA();
}

// P1 0x028EBA..0x028EE5, state
void CampaignActor::f_028EBA() {
    f_029232();
    if (tick()) set(0x28F6AU);
    hurt();
    if (!bit(0x14U, 7U)) return;
    set(0x28EE6U);
}

// P1 0x028EE6..0x028EFB, state
void CampaignActor::f_028EE6() {
    anim(0x2A468U, 0x100U);
    set(0x28EFCU);
    f_028EFC();
}

// P1 0x028EFC..0x028F1B, state
void CampaignActor::f_028EFC() {
    f_029232();
    if (r8(lng(0xCU) + 0x90U) != 0U) {
        tick();
        return;
    }
    set(0x28F1CU);
    tick();
}

// P1 0x028F1C..0x028F3D, state
void CampaignActor::f_028F1C() {
    f_08B6C2();
    stop();
    anim(0x8AAA0U, 0x100U);
    set(0x28F3EU);
    f_028F3E();
}

// P1 0x028F3E..0x028F69, state
void CampaignActor::f_028F3E() {
    refresh();
    if (tick()) set(0x28D10U);
    if (!offscreen(0x296A0U, false)) return;
    set(0x28D10U);
}

// P1 0x028F6A..0x028FBD, state
void CampaignActor::f_028F6A() {
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    word(0x2CU, word(0x2CU) + 8U);
    if (byte(0x93U) == 0U) {
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        lng(0x34U, 0x22222U);
        lng(0x70U, 0xFFFFB72FU);
        lng(0x30U, 0xFFFEEEEFU);
        f_08B6C2();
        f_08E21A();
        return;
    }
    f_08B6C2();
    word(0x2CU, word(0x2CU) + 4U);
    release_palettes();
    word(0x6CU, 2U);
    word(0x70U, 0x1EU);
    word(0x6EU, 0x1EU);
    word(0x72U, 0x5AU);
    word(0x74U, 0U);
    f_08CBE6();
    byte(0x7FU) = 0xE2U;
    f_08CE86();
}

// P1 0x028FBE..0x028FDB, state
void CampaignActor::f_028FBE() {
    f_029232();
    tick();
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    f_08B91E();
}

// P1 0x028FDC..0x028FEF, state
void CampaignActor::f_028FDC() {
    anim(0x2A680U, 0x100U);
    f_029006();
}

// P1 0x028FF0..0x029005, state
void CampaignActor::f_028FF0() {
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    anim(0x2A722U, 0x100U);
    f_029006();
}

// P1 0x029006..0x029025, routine
void CampaignActor::f_029006() {
    palette(0x208U, 0U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    set(0x29026U);
    f_029026();
}

// P1 0x029026..0x02903D, state
void CampaignActor::f_029026() {
    refresh();
    if (!tick()) return;
    set(0x28D10U);
}

// P1 0x02903E..0x029071, state
void CampaignActor::f_02903E() {
    byte(0x8BU) = 0xCU;
    const auto d0 = u32(difficulty(0xF6610U));
    word(0x60U, d0);
    const u32 v = d0 >> 8;
    byte(0x8AU) = r8(v + 0x296ECU);
    word(0x84U, r16(s16(v + v) + 0x296FCU));
    word(0x82U, 0x5AU);
    f_029072();
}

// P1 0x029072..0x0290B1, state
void CampaignActor::f_029072() {
    palette(0x223U, 0U);
    word(0x4EU, 5U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    anim(0x2A7BAU, 0x100U);
    f_0293EA();
    set(0x290B2U);
    f_0290B2();
}

// P1 0x0290B2..0x0290C5, state
void CampaignActor::f_0290B2() {
    word(0x84U, word(0x84U) - 1U);
    if (sword(0x84U) > 0) {
        f_0290C6();
        return;
    }
    set(0x2913AU);
    f_0290C6();
}

// P1 0x0290C6..0x029139, state
void CampaignActor::f_0290C6() {
    word(0x82U, word(0x82U) - 1U);
    if (sword(0x82U) <= 0) set(0x290C6U);
    collide_surface();
    if (bit(0x13U, 7U)) set(0x2919AU);
    tick();
    if (u16(u32(strike(0x29652U).hit_class)) != 0U) set(0x2919AU);
    hurt();
    if (bit(0x14U, 7U)) set(0x2919AU);
    if (!offscreen(0x29698U, false)) return;
    set(0x28D10U);
}

// P1 0x02913A..0x02914F, state
void CampaignActor::f_02913A() {
    word(0x84U, 0x258U);
    lng(0x7CU, f_0034B0().a0);
    set(0x29150U);
    f_029150();
}

// P1 0x029150..0x029199, state
void CampaignActor::f_029150() {
    word(0x84U, word(0x84U) + 1U);
    if (s8(word(0x84U)) <= s8(byte(0x8AU))) {
        f_0290C6();
        return;
    }
    word(0x84U, 0U);
    const auto d0 = u8(f_003594(lng(0x7CU)));
    const auto v = u32(u8(d0 + 8U) >> 3);
    if (u8(v) != byte(0x8BU)) byte(0x8BU) = u8(byte(0x8BU) + (u8(v) >= byte(0x8BU) ? 1U : 0U - 1U));
    byte(0x8BU) = u8(byte(0x8BU) & 0x1FU);
    f_0293EA();
    f_0290C6();
}

// P1 0x02919A..0x0291B9, state
void CampaignActor::f_02919A() {
    release_palettes();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    lng(0x50U, 0U);
    f_00507E();
}

// P1 0x0291BA..0x029205, routine
void CampaignActor::f_0291BA() {
    byte(0x94U) = 0U;
    word(0x8CU, word(0x72U));
    word(0x8EU, word(0x74U));
    if (word(0x6CU) != 0U) byte(0x94U) |= 0x40U;
    if (word(0x6EU) != 0U) byte(0x94U) |= 8U;
    byte(0x93U) = u8(word(0x70U));
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    word(0x72U, 0U);
    word(0x74U, 0U);
}

// P1 0x029206..0x029231, routine
void CampaignActor::f_029206() {
    if (bit(0x94U, 3U)) {
        palette(0x21CU, 0U);
        return;
    }
    palette(0x21BU, 0U);
}

// P1 0x029232..0x02927F, routine
void CampaignActor::f_029232() {
    u16 d0{};
    if ((r8(lng(0xCU) + 0x13U) & 1U) != 0U) {
        byte(0x13U) |= 1U;
        d0 = u16(0U - 0x10U);
    } else {
        byte(0x13U) &= 0xFEU;
        d0 = u16(0x10U);
    }
    word(0x28U, d0);
    word(0x2CU, 0x18U);
    refresh();
    const auto v = r16(lng(0xCU) + 0x1EU);
    word(0x1EU, byte(0x92U) != 0xFFU ? v : v - 1U);
}

// P1 0x029280..0x0292A3, animation callback
void CampaignActor::f_029280() {
    if (word(0x8CU) == 0xFFFFU) return;
    f_05E520(u16(0U), u16(0U), word(0x8CU), word(0x8EU), u8(0U));
}

// P1 0x0292A4..0x0292D3, routine
void CampaignActor::f_0292A4() {
    refresh();
    const auto a0 = lng(0xCU);
    if ((r8(a0 + 0x13U) & 1U) != 0U) {
        byte(0x13U) |= 1U;
        word(0x1EU, r16(a0 + 0x1EU));
        return;
    }
    byte(0x13U) &= 0xFEU;
    word(0x1EU, r16(a0 + 0x1EU));
}

// P1 0x0292D4..0x029305, routine
void CampaignActor::f_0292D4(u8 d0, u32 a0, u32 a1) {
    if (a1 == 0U) return;
    const auto v = u16(d0 & 0xFU);
    const auto v_2 = u16(v + v);
    const auto d0_2 = r32(a0 + s16(v_2 + v_2));
    if (d0_2 != 0U) {
        const auto self = std::exchange(a, a1);
        anim(d0_2, 0x100U);
        a = self;
    }
}

// P1 0x029306..0x029315, routine
void CampaignActor::f_029306(u32 d0, u32 a1) {
    if (d0 == 0U) return;
    w32(d0, a1);
}

// P1 0x02932E..0x029335, routine
auto CampaignActor::f_02932E(u16 d0) -> R02932E {
    if (bit(0x94U, 7U)) return {d0, false};
    return {u16(0U - d0), true};
}

// P1 0x029336..0x02934F, routine
void CampaignActor::f_029336() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x6CU, 0U);
    lng(0x70U, 0U);
    collide_surface();
}

// P1 0x029350..0x029383, routine
bool CampaignActor::f_029350() {
    if (bit(0x13U, 0U)) {
        if (!bit(0x94U, 7U)) return true;
        return false;
    }
    if (bit(0x94U, 7U)) return true;
    return false;
}

// P1 0x029384..0x0293A3, routine
bool CampaignActor::f_029384() {
    const auto v = u32(word(0x3CU));
    const auto got = f_02932E(u16(0U));
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) return u16(v) < u16(d0 + word(0x80U));
    return u16(d0 + word(0x80U)) < u16(v);
}

// P1 0x0293A4..0x0293C5, routine
bool CampaignActor::f_0293A4() {
    const auto v = word(0x84U);
    word(0x84U, v - 1U);
    if (s16(v) > 1) return false;
    word(0x84U, 0U);
    if (sword(0x3CU) > 0x120) return false;
    return true;
}

// P1 0x0293C6..0x0293E9, routine
void CampaignActor::f_0293C6() {
    const auto v = u32(byte(0x88U));
    byte(0x88U) = u8(byte(0x88U) + 1U);
    const auto v_2 = u8(v >> 4);
    word(0x26U, (((s8(v_2) <= 3 ? v_2 : 3U) & 3U) + 1U) << 7);
}

// P1 0x0293EA..0x029419, routine
void CampaignActor::f_0293EA() {
    const auto v = u16((byte(0x8BU) & 0x1FU) << 4);
    const auto v_2 = r16(s16(v) + 0x2E0086U);
    const auto v_3 = word(0x60U);
    lng(0x30U, u32(s16(r16(s16(v) + 0x2E0106U)) * s16(v_3)));
    lng(0x34U, u32(s16(v_2) * s16(v_3)));
}

// P1 0x02941A..0x02942D, routine
void CampaignActor::f_02941A() {
    if (s8(byte(0x90U)) <= 0) return;
    byte(0x90U) = u8(byte(0x90U) - 1U);
}

// P1 0x02942E..0x02945D, animation callback
void CampaignActor::f_02942E() {
    const auto got = spawn(0x5096U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w16(a0 + 0x64U, 0x1001U);
    w16(a0 + 0x1EU, 0x1001U);
}

// P1 0x02945E..0x029491, routine
void CampaignActor::f_02945E() {
    sound(0x1033U);
    const auto got = spawn(0x5096U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        f_0062AA();
        return;
    }
    inherit(a0, 0U, 0U);
    f_0062AA();
}

// P1 0x029492..0x0294E9, animation callback
void CampaignActor::f_029492() {
    sound(0x1064U);
    const auto got = spawn(0x28FF0U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFD8U, 0x30U);
    const auto got_2 = spawn(0x2903EU, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) return;
    inherit(a0_2, 0xFFD8U, 0x3EU);
}

// P1 0x0294EA..0x029517, animation callback
void CampaignActor::f_0294EA() {
    sound(0x1064U);
    const auto got = spawn(0x28FDCU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0U, 0U);
}

// P1 0x029518..0x029527, animation callback
void CampaignActor::f_029518() {
    palette(0x20EU, 0U);
}

// P1 0x029528..0x029537, animation callback
void CampaignActor::f_029528() {
    palette(0x21AU, 0U);
}

// P1 0x029538..0x02957F, animation callback
void CampaignActor::f_029538() {
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    if (!bit(0x94U, 0U)) {
        registry(0U);
        return;
    }
    f_09B664(bit(0x94U, 1U) ? 0x296CAU : 0x296A8U);
    strike(0x29662U);
    registry(0U);
}

// P1 0x02CCBC..0x02CCE7, routine
void CampaignActor::f_02CCBC() {
    const auto v = u16(byte(0x7FU) & 7U);
    if (s16(v) >= 4) byte(0x13U) |= 1U;
    lng(0x98U, r32(s16(v << 2) + 0x2D034U));
    word(0x9CU, 0U);
    byte(0x9EU) = 0U;
}

// P1 0x02CCE8..0x02CD17, routine
void CampaignActor::f_02CCE8() {
    if (bit(0x82U, 7U)) {
        anim(0x2D238U, 0x100U);
        return;
    }
    anim(0x2D12CU, 0x100U);
}

// P1 0x02CD18..0x02CD4F, routine
void CampaignActor::f_02CD18() {
    const auto v = u8(((((0U & 0xFFFF0000U) | word(0xA2U)) << 5) >> 16) & 0x1FU);
    u8 d0{};
    if (byte(0x7CU) == 0U) {
        d0 = v;
    } else {
        const auto v_2 = u8(byte(0x7CU) & 3U);
        const auto v_3 = byte(0x7CU);
        byte(0x7CU) = u8(byte(0x7CU) - 1U);
        d0 = u8(v + ((v_3 & 4U) == 0U ? v_2 : 0U - v_2));
    }
    byte(0x7DU) = u8(d0 & 0x1FU);
}

// P1 0x02CD50..0x02CD6F, routine
void CampaignActor::f_02CD50(u32 d0) {
    const auto v = word(0xA2U);
    byte(0x7DU) = u8(((s16(v) >= 0xC0 ? (d0 & 0xFFFF0000U) | u16(v - 1U) : (d0 & 0xFFFF0000U) | u16(v + 1U)) >> 3) & 0x1FU);
}

// P1 0x02CD70..0x02CD93, routine
void CampaignActor::f_02CD70(u16 d0) {
    const auto a0 = lng(0xCU);
    word(0x1EU, r16(a0 + 0x1EU));
    word(0x1EU, r8(a0 + 0x7DU) <= 0xFU ? d0 + 1U : d0 - 1U);
}

// P1 0x02CD94..0x02CDAB, routine
bool CampaignActor::f_02CD94() {
    if (r8(lng(0xCU) + 0x7EU) == 0U) return true;
    return false;
}

// P1 0x02CDEA..0x02CDF5, animation callback
void CampaignActor::f_02CDEA() {
    lng(0x6CU, u32(s32(lng(0x60U)) >> 7));
}

// P1 0x02CDF6..0x02CE01, animation callback
void CampaignActor::f_02CDF6() {
    lng(0x6CU, u32(s32(lng(0x60U)) >> 4));
}

// P1 0x02CE02..0x02CE37, routine
bool CampaignActor::f_02CE02() {
    u16 d1{};
    u16 d3{};
    u16 d2{};
    if (bit(0x82U, 1U)) {
        d1 = u16(0x28U);
        d3 = u16(0x158U);
        d2 = u16(0x168U);
    } else {
        d1 = u16(0x44U);
        d3 = u16(0x180U);
        d2 = u16(0x190U);
    }
    if (byte(0x81U) != 0U) return f_02CE74(d2, d3);
    word(0x78U, d1);
    return floor_below(0xFFD0U).hit;
}

// P1 0x02CE38..0x02CE73, routine
bool CampaignActor::f_02CE38() {
    u16 d1{};
    u16 d3{};
    u16 d2{};
    if (bit(0x82U, 1U)) {
        d1 = u16(0x10U);
        d3 = u16(0x140U);
        d2 = u16(0x150U);
    } else {
        d1 = u16(0x2CU);
        d3 = u16(0x168U);
        d2 = u16(0x178U);
    }
    if (byte(0x81U) != 0U) return f_02CE74(d2, d3);
    word(0x78U, d1);
    return floor_below(0xFFD0U).hit;
}

// P1 0x02CE74..0x02CE93, routine
bool CampaignActor::f_02CE74(u16 d2, u16 d3) {
    if (s16(byte(0x81U) == 1U ? d2 : d3) > sword(0x40U)) return true;
    return false;
}

// P1 0x02CE94..0x02CED1, routine
void CampaignActor::f_02CE94() {
    const auto d0 = lng(0x30U);
    const auto d1 = lng(0x60U);
    if (s32(d1 - d0) < 0 != overflows_sub<32>(d1, d0) || d1 == d0) {
        lng(0x30U, lng(0x60U));
        lng(0x6CU, 0U);
    }
    if (s32(lng(0x34U)) < 0) return;
    lng(0x70U, 0U);
    lng(0x34U, 0U);
}

// P1 0x02CED2..0x02CEF7, animation callback
void CampaignActor::f_02CED2() {
    const auto got = spawn(0x52C8U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0x10U, 0U);
}

// P1 0x02D650..0x02D655, state
void CampaignActor::f_02D650() {
    byte(0x13U) |= 1U;
    f_02D656();
}

// P1 0x02D656..0x02D69D, state
void CampaignActor::f_02D656() {
    f_02E922();
    byte(0x8FU) |= 1U;
    palette(0x244U, 0U);
    snap_to_floor();
    word(0x4EU, u16(difficulty(0xF6B06U)));
    byte(0x8FU) &= 0xFDU;
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    byte(0x5FU) = 0U;
    f_02D740();
}

// P1 0x02D69E..0x02D6A3, state
void CampaignActor::f_02D69E() {
    byte(0x13U) |= 1U;
    f_02D6A4();
}

// P1 0x02D6A4..0x02D6D7, state
void CampaignActor::f_02D6A4() {
    f_02E922();
    byte(0x8FU) &= 0xFEU;
    f_02D704();
    const auto got = spawn(0x2E26EU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    lng(0x50U, 0x2EFACU);
    sound(0x105EU);
    const auto d0 = u16(difficulty(0xF6B48U));
    const u16 d0_2 = f_02E9C8(d0);
    const u32 d0_3 = u32(s16(0U - d0_2)) << 8;
    lng(0x60U, d0_3);
    lng(0x74U, d0_3);
    anim(0x2F448U, 0x100U);
    set(0x2DBACU);
    f_02DBAC();
}

// P1 0x02D6D8..0x02D6DD, state
void CampaignActor::f_02D6D8() {
    byte(0x13U) |= 1U;
    f_02D6DE();
}

// P1 0x02D6DE..0x02D6EB, state
void CampaignActor::f_02D6DE() {
    f_02E922();
    byte(0x8FU) |= 1U;
    f_02D6FC();
}

// P1 0x02D6EC..0x02D6F1, state
void CampaignActor::f_02D6EC() {
    byte(0x13U) |= 1U;
    f_02D6F2();
}

// P1 0x02D6F2..0x02D6FB, state
void CampaignActor::f_02D6F2() {
    f_02E922();
    byte(0x8FU) &= 0xFEU;
    f_02D6FC();
}

// P1 0x02D6FC..0x02D703, routine
void CampaignActor::f_02D6FC() {
    f_02D704();
    f_02D740();
}

// P1 0x02D704..0x02D73F, routine
void CampaignActor::f_02D704() {
    palette(0x346U, 0U);
    snap_to_floor();
    word(0x4EU, u16(difficulty(0xF6C32U)));
    byte(0x8FU) |= 2U;
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    byte(0x5FU) = 0U;
}

// P1 0x02D740..0x02D7D7, routine
void CampaignActor::f_02D740() {
    sound(0x105DU);
    if (bit(0x8FU, 0U)) {
        const auto got = spawn(0x2DF9CU, 0xEU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0U, 0U);
    }
    lng(0x50U, bit(0x8FU, 1U) ? 0x2EFACU : 0x2EFA0U);
    if (bit(0x8FU, 1U)) {
        f_02DA1A();
        return;
    }
    byte(0x8FU) |= 0x80U;
    const auto d0 = u16(difficulty(0xF6B48U));
    const u16 d0_2 = f_02E9C8(d0);
    const u32 d0_3 = u32(s16(0U - d0_2)) << 8;
    lng(0x60U, d0_3);
    lng(0x74U, d0_3);
    anim(0x2F14CU, 0x100U);
    set(0x2D7D8U);
    f_02D7D8();
}

// P1 0x02D7D8..0x02D819, state
void CampaignActor::f_02D7D8() {
    f_099FDC();
    if (bit(0x14U, 0U)) set(0x2D81AU);
    tick();
    if (f_02E9E0()) set(0x2D81AU);
    word(0x84U, word(0x84U) - 1U);
    if (sword(0x84U) > 0) {
        f_02DB22();
        return;
    }
    set(0x2D81AU);
    f_02DB22();
}

// P1 0x02D81A..0x02D869, state
void CampaignActor::f_02D81A() {
    sound(0x1060U);
    byte(0x8FU) &= 0x7FU;
    if (bit(0x8FU, 1U)) {
        anim(0x2F346U, 0x100U);
    } else {
        anim(0x2F238U, 0x100U);
    }
    lng(0x70U, 0U - (s32(lng(0x60U)) >> 5));
    set(0x2D86AU);
    f_02D86A();
}

// P1 0x02D86A..0x02D8F1, state
void CampaignActor::f_02D86A() {
    f_099FDC();
    const u32 d0 = !bit(0x14U, 0U) ? lng(0x60U) + lng(0x70U) : 0U;
    lng(0x60U, d0);
    const u32 d0_2 = d0 & 0xFFFFFF00U;
    if (d0_2 == 0U) {
        lng(0x70U, d0_2);
        lng(0x60U, d0_2);
    }
    if ((r16(0x10000EU) & 7U) == 0U) {
        const auto got = spawn(0x2E6D8U, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0xFFE8U, 0U);
        w32(a0 + 0x30U, lng(0x70U));
        w16(a0 + 0x1EU, r16(a0 + 0x1EU) + 1U);
    }
    const auto carry_2 = tick();
    if (!carry_2 || lng(0x60U) != 0U) {
        f_02DB22();
        return;
    }
    set(0x2D8F2U);
    f_02DB22();
}

// P1 0x02D8F2..0x02D923, state
void CampaignActor::f_02D8F2() {
    byte(0x8FU) &= 0x7FU;
    stop();
    if (bit(0x8FU, 1U)) {
        word(0x80U, u16(difficulty(0xF6C96U)));
        anim(0x2F3CEU, 0x100U);
        set(0x2D992U);
        f_02D992();
        return;
    }
    word(0x80U, 0xAU);
    anim(0x2F270U, 0x100U);
    set(0x2D924U);
    f_02D924();
}

// P1 0x02D924..0x02D93D, state
void CampaignActor::f_02D924() {
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_02D93E();
        return;
    }
    byte(0x5EU) = 8U;
    set(0x2D93EU);
    f_02D93E();
}

// P1 0x02D93E..0x02D96B, state
void CampaignActor::f_02D93E() {
    f_02E9BA();
    tick();
    if (byte(0x5FU) == 4U) set(0x2D9B4U);
    if (sword(0x3CU) > 0) {
        f_02DB22();
        return;
    }
    set(0x2DDBEU);
    f_02DB22();
}

// P1 0x02D992..0x02D9B3, state
void CampaignActor::f_02D992() {
    f_02E9BA();
    tick();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_02DB22();
        return;
    }
    set(0x2D9B4U);
    f_02DB22();
}

// P1 0x02D9B4..0x02D9F7, state
void CampaignActor::f_02D9B4() {
    sound(0x105EU);
    byte(0x8FU) &= 0x7FU;
    if (bit(0x8FU, 1U)) {
        anim(0x2F3ECU, 0x100U);
        set(0x2D9F8U);
        f_02D9F8();
        return;
    }
    anim(0x2F280U, 0x100U);
    set(0x2D9F8U);
    f_02D9F8();
}

// P1 0x02D9F8..0x02DA19, state
void CampaignActor::f_02D9F8() {
    f_099FDC();
    lng(0x60U, lng(0x60U) + lng(0x70U));
    if (!tick()) {
        f_02DB22();
        return;
    }
    set(0x2DA1AU);
    f_02DB22();
}

// P1 0x02DA1A..0x02DA8F, state
void CampaignActor::f_02DA1A() {
    const auto got = spawn(0x2E32AU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto d0 = u16(difficulty(0xF6C64U));
    lng(0x74U, u32(s16(0U - f_02E9C8(d0))) << 8);
    byte(0x8FU) |= 0x80U;
    if (bit(0x8FU, 1U)) {
        anim(0x2F2BEU, 0x100U);
        set(0x2DA90U);
        f_02DA90();
        return;
    }
    anim(0x2F17EU, 0x100U);
    set(0x2DA90U);
    f_02DA90();
}

// P1 0x02DA90..0x02DACB, state
void CampaignActor::f_02DA90() {
    f_099FDC();
    f_02E97E();
    if (bit(0x14U, 0U)) set(0x2DACCU);
    tick();
    if (u16(u32(strike(0x2EFFCU).hit_class)) == 0U) {
        f_02DB22();
        return;
    }
    set(0x2DACCU);
    f_02DB22();
}

// P1 0x02DACC..0x02DAD5, state
void CampaignActor::f_02DACC() {
    sound(0x1021U);
    f_02DAD6();
}

// P1 0x02DAD6..0x02DAF7, routine
void CampaignActor::f_02DAD6() {
    byte(0x8FU) &= 0x7FU;
    f_090670();
    anim(0x2F206U, 0x100U);
    set(0x2DAF8U);
    f_02DAF8();
}

// P1 0x02DAF8..0x02DB21, state
void CampaignActor::f_02DAF8() {
    f_02E9BA();
    if (tick()) set(0x2DDBEU);
    if (!offscreen(0x2F024U)) return;
    set(0x2DDBEU);
}

// P1 0x02DB22..0x02DB31, routine
void CampaignActor::f_02DB22() {
    if (bit(0x13U, 6U)) {
        f_02DB32();
        return;
    }
    set(0x2DACCU);
    f_02DB32();
}

// P1 0x02DB32..0x02DB65, routine
void CampaignActor::f_02DB32() {
    byte(0x5FU) = 0U;
    hurt();
    byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) set(0x2DACCU);
    if (!offscreen(0x2F024U)) return;
    set(0x2DDBEU);
}

// P1 0x02DBAC..0x02DBF9, state
void CampaignActor::f_02DBAC() {
    f_099FDC();
    f_02E97E();
    if (bit(0x14U, 0U)) set(0x2DC16U);
    tick();
    const auto v = word(0x3CU);
    if (bit(0x13U, 0U)) {
        if (s16(v) < sword(0x7CU)) {
            f_02DBFA();
            return;
        }
        set(0x2DC16U);
        f_02DBFA();
        return;
    }
    if (s16(v) > sword(0x7CU)) {
        f_02DBFA();
        return;
    }
    set(0x2DC16U);
    f_02DBFA();
}

// P1 0x02DBFA..0x02DC15, routine
void CampaignActor::f_02DBFA() {
    if (u16(u32(strike(0x2F00CU).hit_class)) == 0U) {
        f_02DB32();
        return;
    }
    set(0x2DD5AU);
    f_02DB32();
}

// P1 0x02DC16..0x02DC2B, state
void CampaignActor::f_02DC16() {
    anim(0x2F476U, 0x100U);
    set(0x2DC2CU);
    f_02DC2C();
}

// P1 0x02DC2C..0x02DC47, state
void CampaignActor::f_02DC2C() {
    f_099FDC();
    f_02E97E();
    if (!tick()) {
        f_02DBFA();
        return;
    }
    set(0x2DC48U);
    f_02DBFA();
}

// P1 0x02DC48..0x02DCD5, state
void CampaignActor::f_02DC48() {
    sound(0x105CU);
    const auto got = spawn(0x2E390U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0x18U, 8U);
    const auto d0 = u32(s32(lng(0x60U)) >> 1);
    w32(a0 + 0x30U, d0);
    lng(0x34U, 0xAAAAAU);
    lng(0x6CU, 0xFFFED098U);
    lng(0x30U, 0U);
    lng(0x30U, u32(s32(d0) >> 1));
    word(0x2CU, word(0x2CU) + 0x20U);
    byte(0x13U) |= 0x20U;
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x2F4A4U, 0x100U);
    set(0x2DCD6U);
    f_02DCD6();
}

// P1 0x02DCD6..0x02DD41, state
void CampaignActor::f_02DCD6() {
    if (f_02E94E()) set(0x2DD42U);
    tick();
    if (sword(0x40U) <= 0x120) set(0x2DD42U);
    if (u16(u32(strike(0x2F00CU).hit_class)) != 0U) set(0x2DD68U);
    hurt();
    byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) set(0x2DD68U);
    if (!offscreen(0x2F024U)) return;
    set(0x2DDBEU);
}

// P1 0x02DD42..0x02DD59, state
void CampaignActor::f_02DD42() {
    word(0x2CU, 0x120U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    f_0054D6();
}

// P1 0x02DD5A..0x02DD67, state
void CampaignActor::f_02DD5A() {
    sound(0x1023U);
    f_02DAD6();
}

// P1 0x02DD68..0x02DD93, state
void CampaignActor::f_02DD68() {
    sound(0x1023U);
    byte(0x8FU) &= 0x7FU;
    f_090670();
    anim(0x2F222U, 0x100U);
    set(0x2DD94U);
    f_02DD94();
}

// P1 0x02DD94..0x02DDBD, state
void CampaignActor::f_02DD94() {
    f_02E9BA();
    if (tick()) set(0x2DDBEU);
    if (!offscreen(0x2F024U)) return;
    set(0x2DDBEU);
}

// P1 0x02DDBE..0x02DDC7, state
void CampaignActor::f_02DDBE() {
    lng(0x50U, 0U);
    leave();
}

// P1 0x02DDCA..0x02DDCF, state
void CampaignActor::f_02DDCA() {
    leave_with_children();
}

// P1 0x02DDD2..0x02DDD7, state
void CampaignActor::f_02DDD2() {
    leave();
}

// P1 0x02DDDA..0x02DDFF, state
void CampaignActor::f_02DDDA() {
    f_02E91C();
    palette(0x346U, 0U);
    anim(0x2F2BEU, 0x100U);
    f_02DE2E();
}

// P1 0x02DE00..0x02DE2D, state
void CampaignActor::f_02DE00() {
    f_02E91C();
    byte(0x8FU) |= 1U;
    byte(0x8FU) |= 4U;
    palette(0x244U, 0U);
    anim(0x2F17EU, 0x100U);
    f_02DE2E();
}

// P1 0x02DE2E..0x02DEE7, routine
void CampaignActor::f_02DE2E() {
    refresh();
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    byte(0x13U) |= 1U;
    byte(0x5FU) = 0U;
    lng(0x50U, 0x2EFA0U);
    lng(0x60U, (u16(difficulty(0xF6CC8U)) & 0x7FFFU) << 8);
    word(0x4EU, u16(difficulty(0xF6B06U)));
    const auto d0 = lng(0x60U);
    lng(0x30U, sword(0x3CU) <= sword(0x7CU) ? d0 : 0U - d0);
    if (bit(0x8FU, 0U)) {
        const auto got_2 = spawn(0x2E21AU, 0xEU);
        const auto a0_2 = u32(got_2.a0);
        const auto carry_2 = got_2.made;
        if (carry_2) inherit(a0_2, 0U, 0U);
        set(0x2DEE8U);
        f_02DEE8();
        return;
    }
    const auto got = spawn(0x2E26EU, 0xEU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        set(0x2DEE8U);
        f_02DEE8();
        return;
    }
    inherit(a0, 0U, 0U);
    set(0x2DEE8U);
    f_02DEE8();
}

// P1 0x02DEE8..0x02DF13, state
void CampaignActor::f_02DEE8() {
    if (word(0x7CU) == 0xFFC0U) {
        f_02DF14();
        return;
    }
    const auto v = u32(word(0x7EU));
    if (u16(v) == 0U) {
        f_02DF14();
        return;
    }
    if (s16(v) >= s16(r16(0x10E7A0U))) {
        f_02DF14();
        return;
    }
    word(0x7CU, 0xFFC0U);
    set(0x2DF14U);
    f_02DF14();
}

// P1 0x02DF14..0x02DF9B, state
void CampaignActor::f_02DF14() {
    advance();
    f_003094();
    tick();
    const auto d0 = lng(0x60U);
    const u32 d1 = d0 >> 3;
    if (sword(0x3CU) <= sword(0x7CU)) {
        lng(0x30U, lng(0x30U) + d1);
        if (s32(d0) < s32(lng(0x30U))) lng(0x30U, d0);
    } else {
        const u32 d0_2 = 0U - d0;
        lng(0x30U, lng(0x30U) - d1);
        if (s32(d0_2) > s32(lng(0x30U))) lng(0x30U, d0_2);
    }
    const auto v = u16(word(0x3CU) - word(0x7CU));
    if (bit(0x8FU, 2U) && s16(s16(v) >= 0 ? v : 0U - v) < 8) byte(0x8FU) &= 0xFBU;
    if (!bit(0x8FU, 0U)) {
        f_02DB32();
        return;
    }
    f_02ECE6();
    f_02DB32();
}

// P1 0x02DF9C..0x02DFC5, state
void CampaignActor::f_02DF9C() {
    byte(0x8CU) = 1U;
    word(0x82U, 8U);
    byte(0x5EU) = 0U;
    palette(0x245U, 0U);
    f_003076(u16(0U), u16(0U));
    f_02DFC6();
}

// P1 0x02DFC6..0x02DFEF, state
void CampaignActor::f_02DFC6() {
    const auto v = u16(byte(0x5EU) & 0xFU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x2F034U), 0x100U);
    byte(0x5FU) = 1U;
    set(0x2DFF0U);
    f_02DFF0();
}

// P1 0x02DFF0..0x02E01B, state
void CampaignActor::f_02DFF0() {
    const u16 d0 = f_02EA0E();
    if (d0 == 8U) {
        byte(0x8AU) = 0U;
        byte(0x5FU) = 2U;
        anim(0x2F732U, 0x100U);
        set(0x2E096U);
        f_02E096();
        return;
    }
    if (d0 == 9U) {
        f_02E1DA();
        return;
    }
    tick();
    if (!f_02EB20()) {
        f_02E208();
        return;
    }
    set(0x2E01CU);
    f_02E208();
}

// P1 0x02E01C..0x02E055, state
void CampaignActor::f_02E01C() {
    byte(0x8CU) = u8(byte(0x8CU) - 1U);
    if (s8(byte(0x8CU)) > 0) {
        word(0x82U, 1U);
    } else {
        byte(0x8CU) = 1U;
        word(0x82U, 1U);
    }
    anim(0x2F702U, 0x100U);
    set(0x2E056U);
    f_02E056();
}

// P1 0x02E056..0x02E075, state
void CampaignActor::f_02E056() {
    if (f_02EA0E() == 9U) {
        f_02E1DA();
        return;
    }
    if (!tick()) {
        f_02E208();
        return;
    }
    set(0x2DFC6U);
    f_02E208();
}

// P1 0x02E096..0x02E0B5, state
void CampaignActor::f_02E096() {
    if (f_02EA0E() == 9U) {
        f_02E1DA();
        return;
    }
    if (!tick()) {
        f_02E208();
        return;
    }
    set(0x2E0B6U);
    f_02E208();
}

// P1 0x02E0B6..0x02E0BF, state
void CampaignActor::f_02E0B6() {
    word(0x82U, 6U);
    f_02E0D0();
}

// P1 0x02E0D0..0x02E0E7, routine
void CampaignActor::f_02E0D0() {
    byte(0x8CU) = u8(difficulty(0xF6B6AU));
    byte(0x8BU) = 0U;
    byte(0x5FU) = 3U;
    anim(0x2F748U, 0x100U);
    set(0x2E124U);
    f_02E124();
}

// P1 0x02E0E8..0x02E123, state
void CampaignActor::f_02E0E8() {
    byte(0x8BU) = u8(byte(0x8BU) + 1U);
    byte(0x8CU) = u8(byte(0x8CU) - 1U);
    if (s8(byte(0x8CU)) <= 0) {
        word(0x82U, u16(difficulty(0xF6B9CU)));
        f_02E0D0();
        return;
    }
    word(0x82U, u16(difficulty(0xF6BDEU)));
    byte(0x5FU) = 3U;
    anim(0x2F748U, 0x100U);
    set(0x2E124U);
    f_02E124();
}

// P1 0x02E124..0x02E163, state
void CampaignActor::f_02E124() {
    if (f_02EA0E() == 9U) {
        f_02E1DA();
        return;
    }
    if (!f_02EA9E()) {
        tick();
        f_02E208();
        return;
    }
    word(0x82U, word(0x82U) - 1U);
    if (sword(0x82U) > 0) {
        tick();
        f_02E208();
        return;
    }
    word(0x82U, 0U);
    if (sword(0x3CU) < 0x10) {
        tick();
        f_02E208();
        return;
    }
    set(0x2E164U);
    tick();
    f_02E208();
}

// P1 0x02E164..0x02E191, state
void CampaignActor::f_02E164() {
    const auto v = u16(byte(0x8AU) & 7U);
    const auto v_2 = r16(s16(v + v) + 0x2F0ACU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x2F074U), 0x100U);
    set(0x2E192U);
    f_02E192();
}

// P1 0x02E192..0x02E1B1, state
void CampaignActor::f_02E192() {
    if (f_02EA0E() == 9U) {
        f_02E1DA();
        return;
    }
    if (!tick()) {
        f_02E208();
        return;
    }
    set(0x2E0E8U);
    f_02E208();
}

// P1 0x02E1DA..0x02E207, routine
void CampaignActor::f_02E1DA() {
    f_02EA0E();
    const auto got = spawn(0x2E730U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        set(0x2DDBEU);
        return;
    }
    inherit(a0, 0U, 0U);
    set(0x2DDBEU);
}

// P1 0x02E208..0x02E219, routine
void CampaignActor::f_02E208() {
    if (f_0022C2().carry) return;
    set(0x2DDBEU);
}

// P1 0x02E21A..0x02E253, state
void CampaignActor::f_02E21A() {
    palette(0x245U, 0U);
    anim(0x2F82CU, 0x100U);
    f_003076(u16(0U), u16(0U));
    word(0x64U, 0x881CU);
    word(0x1EU, 0x881CU);
    set(0x2E254U);
    f_02E254();
}

// P1 0x02E254..0x02E26D, state
void CampaignActor::f_02E254() {
    f_02EA68();
    if (f_003094() == 9U) {
        f_02E1DA();
        return;
    }
    tick();
    f_02E208();
}

// P1 0x02E26E..0x02E29B, state
void CampaignActor::f_02E26E() {
    f_003076(u16(0U), u16(0U));
    palette(0x177U, 0U);
    anim(0x2FD0AU, 0x100U);
    set(0x2E29CU);
    f_02E29C();
}

// P1 0x02E29C..0x02E2E1, state
void CampaignActor::f_02E29C() {
    refresh();
    tick();
    if (r8(lng(0xCU) + 0x5EU) == 9U) set(0x2E2E2U);
    if (offscreen(0x2F024U, false)) set(0x2DDCAU);
    if (f_0022C2().carry) return;
    set(0x2DDCAU);
}

// P1 0x02E2E2..0x02E2FD, state
void CampaignActor::f_02E2E2() {
    f_00305A();
    anim(0x2FD38U, 0x100U);
    set(0x2E2FEU);
    f_02E2FE();
}

// P1 0x02E2FE..0x02E329, state
void CampaignActor::f_02E2FE() {
    refresh();
    if (tick()) set(0x2DDCAU);
    if (!offscreen(0x2F024U, false)) return;
    set(0x2DDCAU);
}

// P1 0x02E32A..0x02E347, state
void CampaignActor::f_02E32A() {
    f_003076(u16(!bit(0x13U, 0U) ? 0x14U : u32(u16(0U - 0x14U))), u16(0U));
    set(0x2E348U);
    f_02E348();
}

// P1 0x02E348..0x02E38F, state
void CampaignActor::f_02E348() {
    refresh();
    if ((r16(0x10000EU) & 3U) == 0U) {
        const auto got = spawn(0x51A2U, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0U, 0U);
    }
    if (f_0022C2().carry) return;
    set(0x2DDD2U);
}

// P1 0x02E390..0x02E395, state
void CampaignActor::f_02E390() {
    leave();
}

// P1 0x02E398..0x02E3B3, state
void CampaignActor::f_02E398() {
    release_palettes();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    lng(0x50U, 0U);
    f_00507E();
}

// P1 0x02E3B4..0x02E449, state
void CampaignActor::f_02E3B4() {
    palette(0x35DU, 0U);
    palette(0x364U, 0U);
    palette(0x365U, 0U);
    word(0x4EU, 8U);
    if (sword(0x2CU) <= 0x178) {
        lng(0x34U, 0x5B05BU);
        lng(0x6CU, 0xFFFFDFA3U);
        lng(0x30U, 0xB60BU);
    } else {
        lng(0x34U, 0x22222U);
        lng(0x6CU, 0xFFFFDB98U);
        lng(0x30U, 0x22222U);
    }
    byte(0x13U) |= 0x20U;
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x2FAB6U, 0x100U);
    set(0x2E44AU);
    f_02E44A();
}

// P1 0x02E44A..0x02E4EB, state
void CampaignActor::f_02E44A() {
    f_02E94E();
    if (bit(0x13U, 7U)) {
        sound(0x1022U);
        word(0x64U, 0x1001U);
        word(0x1EU, 0x1001U);
        set(0x2E398U);
    }
    byte(0x12U) = r8(a + 0x17U + (r8(((u8(r16(0x10000EU)) >> 1) & 3U) + 0x2F0BCU) & 3U));
    tick();
    if (u16(u32(strike(0x2EFECU).hit_class)) != 0U) set(0x2E398U);
    hurt();
    byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        word(0x64U, 0x1001U);
        word(0x1EU, 0x1001U);
        set(0x2E398U);
    }
    if (!offscreen(0x2F01CU, false)) return;
    set(0x2DDCAU);
}

// P1 0x02E4EC..0x02E4F7, state
void CampaignActor::f_02E4EC() {
    f_02E518(u8(0x12U), u8(0x1EU));
}

// P1 0x02E4F8..0x02E503, state
void CampaignActor::f_02E4F8() {
    f_02E518(u8(0x15U), u8(0x1BU));
}

// P1 0x02E504..0x02E50F, state
void CampaignActor::f_02E504() {
    f_02E518(u8(0x1BU), u8(0x15U));
}

// P1 0x02E510..0x02E517, state
void CampaignActor::f_02E510() {
    f_02E518(u8(0x1EU), u8(0x12U));
}

// P1 0x02E518..0x02E5B7, routine
void CampaignActor::f_02E518(u8 d0, u8 d1) {
    byte(0x8AU) = u8((!bit(0x13U, 0U) ? d0 : d1) & 0x1FU);
    byte(0x8BU) = r8((r8(lng(0xCU) + 0x8BU) & 3U) + 0x2F0A8U);
    const auto v = u32(r8(r32(lng(0xCU) + 0xCU) + 0x8EU));
    word(0x86U, u16(v) != 0U ? v : 0x7FFFU);
    word(0x80U, 0U);
    byte(0x88U) = 0U;
    word(0x4EU, 5U);
    word(0x60U, 0x200U);
    sound(0x10A4U);
    byte(0x13U) &= 0xFEU;
    byte(0x13U) |= 0x20U;
    palette(0x246U, 0U);
    anim(0x2F89EU, 0x100U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    set(0x2E5B8U);
    f_02E5B8();
}

// P1 0x02E5B8..0x02E653, state
void CampaignActor::f_02E5B8() {
    word(0x86U, word(0x86U) - 1U);
    if (sword(0x86U) > 0) {
        f_02EB62();
        f_02EC38();
        f_02EC02();
        f_02ECB6();
    }
    collide_surface();
    if (bit(0x13U, 7U)) {
        sound(0x1022U);
        set(0x2E398U);
    }
    byte(0x89U) = byte(0x8AU);
    tick();
    if (u16(u32(strike(0x2EFDCU).hit_class)) != 0U) set(0x2E398U);
    hurt();
    byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        sound(0x1022U);
        set(0x2E398U);
    }
    if (!offscreen(0x2F01CU, false)) return;
    set(0x2DDCAU);
}

// P1 0x02E654..0x02E667, state
void CampaignActor::f_02E654() {
    anim(0x2FB5CU, 0x100U);
    f_02E6A0();
}

// P1 0x02E668..0x02E67B, state
void CampaignActor::f_02E668() {
    anim(0x2FBAEU, 0x100U);
    f_02E6A0();
}

// P1 0x02E67C..0x02E68F, state
void CampaignActor::f_02E67C() {
    anim(0x2FC00U, 0x100U);
    f_02E6A0();
}

// P1 0x02E690..0x02E69F, state
void CampaignActor::f_02E690() {
    anim(0x2FC52U, 0x100U);
    f_02E6A0();
}

// P1 0x02E6A0..0x02E6BF, routine
void CampaignActor::f_02E6A0() {
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    palette(0x204U, 0U);
    set(0x2E6C0U);
    f_02E6C0();
}

// P1 0x02E6C0..0x02E6D7, state
void CampaignActor::f_02E6C0() {
    refresh();
    if (!tick()) return;
    set(0x2DDCAU);
}

// P1 0x02E6D8..0x02E703, state
void CampaignActor::f_02E6D8() {
    palette(0x204U, 0U);
    lng(0x34U, 0x2000U);
    anim(0x6C82U, 0x100U);
    set(0x2E704U);
    f_02E704();
}

// P1 0x02E704..0x02E72F, state
void CampaignActor::f_02E704() {
    collide_surface();
    if (tick()) set(0x2DDCAU);
    if (!offscreen(0x2F01CU, false)) return;
    set(0x2DDCAU);
}

// P1 0x02E730..0x02E7AB, state
void CampaignActor::f_02E730() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x245U, 0U);
    byte(0x8DU) = 4U;
    if ((u8(rng()) & 7U) == 0U) {
        f_02E85E();
        return;
    }
    const auto d0 = u8(rng());
    const u32 d0_2 = (d0 & 3U) * 0xCU;
    const auto d1 = r32(d0_2 + 0x2F100U);
    lng(0x6CU, r32(d0_2 + 0x2F104U));
    const auto d0_3 = r32(d0_2 + 0x2F108U);
    lng(0x30U, bit(0x13U, 0U) ? d0_3 : 0U - d0_3);
    lng(0x34U, d1);
    lng(0x74U, d1);
    const auto d0_4 = u8(rng());
    word(0x80U, (d0_4 & 0x1FU) + 0x18U);
    anim(0x2F85AU, 0x100U);
    set(0x2E7FAU);
    f_02E7FA();
}

// P1 0x02E7AC..0x02E7D7, state
void CampaignActor::f_02E7AC() {
    const auto d0 = lng(0x30U);
    lng(0x34U, 0x2AAAAU);
    lng(0x6CU, 0xFFFF1C72U);
    lng(0x30U, 0U);
    lng(0x30U, d0);
    anim(0x2F85AU, 0x100U);
    set(0x2E7FAU);
    f_02E7FA();
}

// P1 0x02E7D8..0x02E7F9, state
void CampaignActor::f_02E7D8() {
    lng(0x34U, 0U - (s32(lng(0x74U)) >> 1));
    anim(0x2F85AU, 0x100U);
    set(0x2E7FAU);
    f_02E7FA();
}

// P1 0x02E7FA..0x02E821, state
void CampaignActor::f_02E7FA() {
    lng(0x74U, lng(0x34U));
    f_02E94E();
    if (bit(0x13U, 6U)) set(0x2E822U);
    tick();
    f_02ED04();
    f_02E8E6();
}

// P1 0x02E822..0x02E83F, state
void CampaignActor::f_02E822() {
    const auto v = byte(0x8DU);
    byte(0x8DU) = u8(v - 1U);
    if (s8(v) < 1) {
        f_02E85E();
        return;
    }
    anim(0x2F874U, 0x100U);
    set(0x2E840U);
    f_02E840();
}

// P1 0x02E840..0x02E85D, state
void CampaignActor::f_02E840() {
    stand();
    if (!tick()) {
        f_02ED04();
        f_02E8E6();
        return;
    }
    set(0x2E7D8U);
    f_02ED04();
    f_02E8E6();
}

// P1 0x02E85E..0x02E8B1, routine
void CampaignActor::f_02E85E() {
    const auto d0 = lng(0x30U);
    stop();
    lng(0x60U, s32(d0) >= 0x20000 || s32(d0) <= -0x20000 ? d0 : (s32(d0) >= 0 ? 0x20000U : 0xFFFE0000U));
    anim(0x2F85AU, 0x100U);
    set(0x2E8B2U);
    f_02E8B2();
}

// P1 0x02E8B2..0x02E8E5, state
void CampaignActor::f_02E8B2() {
    slide_surface();
    tick();
    f_02ED04();
    if ((u8(rng()) & 0xFU) == 0U) set(0x2E7ACU);
    if (!bit(0x13U, 6U)) {
        f_02E8E6();
        return;
    }
    set(0x2E7ACU);
    f_02E8E6();
}

// P1 0x02E8E6..0x02E91B, routine
void CampaignActor::f_02E8E6() {
    if (sword(0x80U) <= 0) set(0x2DDCAU);
    if (sword(0x3CU) <= -0x30) set(0x2DDCAU);
    if (!offscreen(0x2F01CU, false)) return;
    set(0x2DDCAU);
}

// P1 0x02E91C..0x02E921, routine
void CampaignActor::f_02E91C() {
    word(0x7EU, word(0x72U));
    f_02E922();
}

// P1 0x02E922..0x02E94D, routine
void CampaignActor::f_02E922() {
    byte(0x8FU) = 0U;
    word(0x84U, word(0x6CU));
    word(0x7CU, word(0x6EU));
    byte(0x8EU) = u8(word(0x70U));
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    word(0x72U, 0U);
}

// P1 0x02E94E..0x02E971, routine
bool CampaignActor::f_02E94E() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x6CU));
    if (!bit(0x13U, 6U)) return false;
    return true;
}

// P1 0x02E972..0x02E97D, animation callback
void CampaignActor::f_02E972() {
    lng(0x70U, u32(s32(lng(0x74U)) >> 5));
}

// P1 0x02E97E..0x02E9B9, routine
void CampaignActor::f_02E97E() {
    lng(0x60U, lng(0x60U) + lng(0x70U));
    const auto d0 = lng(0x74U);
    if (bit(0x13U, 0U)) {
        if (s32(d0) > s32(lng(0x60U))) return;
        lng(0x60U, d0);
        lng(0x70U, 0U);
        return;
    }
    if (s32(d0) < s32(lng(0x60U))) return;
    lng(0x60U, d0);
    lng(0x70U, 0U);
}

// P1 0x02E9BA..0x02E9C7, routine
void CampaignActor::f_02E9BA() {
    stop();
    collide_surface();
}

// P1 0x02E9C8..0x02E9DF, routine
u16 CampaignActor::f_02E9C8(u16 d0) {
    if (!bit(0x13U, 0U)) return d0;
    return u16(0U - d0);
}

// P1 0x02E9E0..0x02EA0D, routine
bool CampaignActor::f_02E9E0() {
    const auto v = word(0x7CU);
    if (!bit(0x13U, 0U)) {
        if (s16(v) < sword(0x3CU)) return false;
        return true;
    }
    if (s16(v) > sword(0x3CU)) return false;
    return true;
}

// P1 0x02EA0E..0x02EA67, routine
u16 CampaignActor::f_02EA0E() {
    refresh();
    const auto a0 = lng(0xCU);
    w8(a0 + 0x5FU, byte(0x5FU));
    byte(0x8FU) = r8(a0 + 0x8FU);
    word(0x1EU, r16(a0 + 0x1EU));
    const auto v = r8(a0 + 0x5EU);
    const u32 v_2 = v & 0xFU;
    u16 d0{};
    if (u16(v_2) == 0xFU) {
        d0 = u16(v_2);
    } else {
        w8(a0 + 0x5EU, 0xFU);
        byte(0x5EU) = u8(v_2);
        const auto v_3 = u16(v & 0xFU);
        const auto v_4 = u16(v_3 + v_3);
        anim(r32(s16(v_4 + v_4) + 0x2F034U), 0x100U);
        d0 = u16(byte(0x5EU) & 0xFU);
    }
    return d0;
}

// P1 0x02EA68..0x02EA9D, routine
void CampaignActor::f_02EA68() {
    refresh();
    const auto a0 = lng(0xCU);
    w8(a0 + 0x5FU, byte(0x5FU));
    byte(0x8FU) = r8(a0 + 0x8FU);
    const u32 v = r8(a0 + 0x5EU) & 0xFU;
    if (u16(v) == 0xFU) return;
    w8(a0 + 0x5EU, 0xFU);
    byte(0x5EU) = u8(v);
}

// P1 0x02EA9E..0x02EB1F, routine
bool CampaignActor::f_02EA9E() {
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) {
        byte(0x8AU) = u8(byte(0x8AU) & 7U);
        return false;
    }
    const u16 d0 = f_003594(a0);
    const auto v = u32(r8((bit(0x13U, 0U) ? 0x2F096U : 0x2F084U) + (u16((s16(d0) >= 0x80 ? d0 : 0x100U - d0) - 0x80U) >> 3)));
    const auto v_2 = u32(byte(0x8AU));
    if (u8(v) == u8(v_2)) {
        byte(0x8AU) = u8(byte(0x8AU) & 7U);
        return true;
    }
    if ((r16(0x10000EU) & 1U) != 0U) {
        byte(0x8AU) = u8(byte(0x8AU) & 7U);
        return false;
    }
    byte(0x8AU) = u8(byte(0x8AU) + (s8(v) >= s8(v_2) ? 1U : 0xFFU));
    byte(0x8AU) = u8(byte(0x8AU) & 7U);
    return false;
}

// P1 0x02EB20..0x02EB61, routine
bool CampaignActor::f_02EB20() {
    if (sword(0x3CU) < 0x20 || sword(0x3CU) > 0x120) return false;
    const auto v = u32(word(0x82U));
    word(0x82U, v - 1U);
    if (u16(v) < 1U) word(0x82U, 0U);
    if (!bit(0x8FU, 7U) || sword(0x82U) > 0) return false;
    return true;
}

// P1 0x02EB62..0x02EC01, routine
void CampaignActor::f_02EB62() {
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) return;
    word(0x80U, (u8(rng()) & 0x1FU) + 0x30U);
    byte(0x88U) = u8(byte(0x88U) + 1U);
    if (s8(byte(0x88U)) > 1) {
        const u32 a0 = f_003400().a0;
        word(0x78U, r16(a0 + 0x3CU));
        word(0x7AU, r16(a0 + 0x40U));
        word(0x60U, 0x300U);
        if (s8(byte(0x88U)) > 3) return;
    } else {
        const auto d0 = u8(rng());
        const auto v = u16((d0 & 0xFU) << 2);
        word(0x78U, r16(s16(v) + 0x2F0C0U));
        word(0x7AU, r16(s16(v) + 0x2F0C2U));
        word(0x60U, (u16(rng()) & 0x1F0U) + 0x100U);
    }
    const auto d0_2 = u8(rng());
    word(0x78U, word(0x78U) + (d0_2 & 0x1FU));
    const auto d0_3 = u8(rng());
    word(0x7AU, word(0x7AU) + (d0_3 & 0x1FU));
}

// P1 0x02EC02..0x02EC37, routine
void CampaignActor::f_02EC02() {
    const auto v = u16(word(0x3CU) - word(0x78U));
    const auto v_2 = u16(word(0x40U) - word(0x7AU));
    if (s16(v) < -0x10 || s16(v) > 0x10 || s16(v_2) < -0x10 || s16(v_2) > 0x10) return;
    word(0x80U, 0U);
}

// P1 0x02EC38..0x02ECB5, routine
void CampaignActor::f_02EC38() {
    if ((r16(0x10000EU) & 3U) == 0U) {
        const auto d0 = u8(heading(u16(word(0x78U) - word(0x3CU)), u16(word(0x7AU) - word(0x40U))));
        const auto v = u32(d0 >> 3);
        const auto v_2 = u32(byte(0x8AU));
        if (u8(v) != u8(v_2)) {
            byte(0x8AU) = u8(byte(0x8AU) + (byte(0x8BU) == 0U ? (s8(v) <= s8(v_2) ? 0xFFU : 1U) : byte(0x8BU)));
            byte(0x8AU) = u8(byte(0x8AU) & 0x1FU);
            return;
        }
        word(0x80U, sword(0x80U) >> 1);
    }
    if ((u8(rng()) & 0x1FU) != 0U) return;
    byte(0x8BU) = u8(0U - byte(0x8BU));
}

// P1 0x02ECB6..0x02ECE5, routine
void CampaignActor::f_02ECB6() {
    const auto v = u16((byte(0x8AU) & 0x1FU) << 4);
    const auto v_2 = r16(s16(v) + 0x2E0106U);
    const auto v_3 = word(0x60U);
    lng(0x34U, u32(s16(r16(s16(v) + 0x2E0086U)) * s16(v_3)));
    lng(0x30U, u32(s16(v_2) * s16(v_3)));
}

// P1 0x02ECE6..0x02ED03, routine
void CampaignActor::f_02ECE6() {
    terrain_slot(bit(0x8FU, 2U) ? 0x2F130U : 0x2F13EU);
}

// P1 0x02ED04..0x02ED19, routine
void CampaignActor::f_02ED04() {
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0xF) return;
    byte(0x14U) |= 8U;
}

// P1 0x02ED1A..0x02ED41, animation callback
void CampaignActor::f_02ED1A() {
    const auto got = spawn(0x2E3B4U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 8U, 0x20U);
}

// P1 0x02ED42..0x02EDB5, animation callback
void CampaignActor::f_02ED42() {
    const auto got = spawn(0x2E654U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFFEU, 0x16U);
    const auto got_2 = spawn(0x2E668U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0x18U, 0x26U);
    const auto got_3 = spawn(0x2E4ECU, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (!carry_3) return;
    inherit(a0_3, 0xFFFEU, 0x16U);
}

// P1 0x02EDB6..0x02EE29, animation callback
void CampaignActor::f_02EDB6() {
    const auto got = spawn(0x2E67CU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 4U, 0x10U);
    const auto got_2 = spawn(0x2E690U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0x14U, 0x28U);
    const auto got_3 = spawn(0x2E4F8U, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (!carry_3) return;
    inherit(a0_3, 4U, 0x10U);
}

// P1 0x02EE2A..0x02EEA9, animation callback
void CampaignActor::f_02EE2A() {
    const auto got = spawn(0x2E67CU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0x16U, 0x10U);
    w8(a0 + 0x13U, r8(a0 + 0x13U) ^ 1U);
    const auto got_2 = spawn(0x2E690U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 5U, 0x28U);
    w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) ^ 1U);
    const auto got_3 = spawn(0x2E504U, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (!carry_3) return;
    inherit(a0_3, 4U, 0x10U);
}

// P1 0x02EEAA..0x02EF29, animation callback
void CampaignActor::f_02EEAA() {
    const auto got = spawn(0x2E654U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0x22U, 0x16U);
    w8(a0 + 0x13U, r8(a0 + 0x13U) ^ 1U);
    const auto got_2 = spawn(0x2E668U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 6U, 0x24U);
    w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) ^ 1U);
    const auto got_3 = spawn(0x2E510U, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (!carry_3) return;
    inherit(a0_3, 0x22U, 0x16U);
}

// P1 0x02EF2A..0x02EF97, animation callback
void CampaignActor::f_02EF2A() {
    const auto got = spawn(0x5096U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto got_2 = spawn(0x2E730U, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    const auto got_3 = spawn(0x2E730U, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (!carry_3) {
        w8(a0_3 + 0x13U, r8(a0_3 + 0x13U) ^ 1U);
        return;
    }
    inherit(a0_3, 0U, 0U);
    w8(a0_3 + 0x13U, r8(a0_3 + 0x13U) ^ 1U);
}

// P1 0x02EF98..0x02EF99, animation callback
void CampaignActor::f_02EF98() {
}

// P1 0x03ACC2..0x03ACC5, state
void CampaignActor::f_03ACC2() {
    f_03BB6A();
    f_03ACC6();
}

// P1 0x070A66..0x070A85, state
void CampaignActor::f_070A66() {
    if (!bit(0x72U, 1U)) {
        f_070A86();
        return;
    }
    anim(0x70FA8U, 0x100U);
    set(0x70A86U);
    f_070A86();
}

// P1 0x070A86..0x070AA3, state
void CampaignActor::f_070A86() {
    refresh();
    tick();
    if (sword(0x3CU) > -0x60) return;
    leave_with_children();
}

// P1 0x070AA4..0x070AB7, state
void CampaignActor::f_070AA4() {
    word(0x4EU, 1U);
    lng(0x50U, 0x7111EU);
    set(0x70AB8U);
    f_070AB8();
}

// P1 0x070AB8..0x070ADF, state
void CampaignActor::f_070AB8() {
    refresh();
    if (!hurt()) {
        f_070B32();
        return;
    }
    if (bit(0x14U, 7U)) set(0x70AE0U);
    byte(0x58U) = 0U;
    f_070B32();
}

// P1 0x070AE0..0x070B21, state
void CampaignActor::f_070AE0() {
    palette(0x4ABU, 0U);
    byte(0x13U) &= 0xFEU;
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 1U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x70FB4U), 0x100U);
    f_070B44();
    set(0x70B22U);
    f_070B22();
}

// P1 0x070B22..0x070B31, state
void CampaignActor::f_070B22() {
    refresh();
    tick();
    f_070B32();
}

// P1 0x070B32..0x070B43, routine
void CampaignActor::f_070B32() {
    if (sword(0x3CU) > -0x30) return;
    leave();
}

// P1 0x070B44..0x070B89, routine
void CampaignActor::f_070B44() {
    const auto got = spawn(0x70B8AU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto got_2 = spawn(0x70B8AU, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) return;
    inherit(a0_2, 0U, 0U);
}

// P1 0x070B8A..0x070C15, state
void CampaignActor::f_070B8A() {
    refresh();
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 3U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x71162U), 0x100U);
    palette(0x20AU, 0U);
    f_0065A2();
    byte(0x13U) |= 0x20U;
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    const auto d0_2 = u16(random(0x60U));
    const auto d0_3 = u16(random(0x1EU));
    const auto got = f_073068(u16(d0_2 - 0x30U), u16(0U), 0xFFFFB000U, u16(d0_3 + 0x1EU));
    const u32 d0_4 = got.d0;
    const u32 d1 = got.d1;
    lng(0x30U, d0_4);
    lng(0x34U, d1);
    set(0x70C16U);
    f_070C16();
}

// P1 0x070C16..0x070C49, state
void CampaignActor::f_070C16() {
    fall_surface();
    tick();
    if (bit(0x13U, 6U)) {
        leave();
        return;
    }
    if (!offscreen(0x71142U, false)) return;
    leave();
}

// P1 0x070C4A..0x070C91, state
void CampaignActor::f_070C4A() {
    f_070EDC();
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    anim(0x70FD4U, 0x100U);
    palette(0x4ADU, 0U);
    byte(0x13U) &= 0xFEU;
    lng(0x50U, 0x71136U);
    word(0x4EU, 1U);
    set(0x70C92U);
    f_070C92();
}

// P1 0x070C92..0x070CBF, state
void CampaignActor::f_070C92() {
    refresh();
    tick();
    if (!hurt()) {
        f_070DD0();
        return;
    }
    if (byte(0x58U) == 0x13U) set(0x70CC0U);
    byte(0x58U) = 0U;
    f_070DD0();
}

// P1 0x070CC0..0x070CD5, state
void CampaignActor::f_070CC0() {
    anim(0x71030U, 0x100U);
    set(0x70CD6U);
    f_070CD6();
}

// P1 0x070CD6..0x070CF5, state
void CampaignActor::f_070CD6() {
    advance();
    tick();
    lng(0x30U, lng(0x30U) - 0x5000U);
    lng(0x34U, lng(0x34U) - 0xA00U);
    f_070DD0();
}

// P1 0x070CF6..0x070DCF, animation callback
void CampaignActor::f_070CF6() {
    const auto got = spawn(0xD606EU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFD8U, 0x50U);
    w32(a0 + 0x30U, 0xFFFE8000U);
    w32(a0 + 0x34U, 0x18000U);
    const auto got_2 = spawn(0xD606EU, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0x28U, 0x50U);
    w32(a0_2 + 0x30U, 0x18000U);
    w32(a0_2 + 0x34U, 0x18000U);
    const auto got_3 = spawn(0xD606EU, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 0xFFD8U, 0x18U);
    w32(a0_3 + 0x30U, 0xFFFE8000U);
    w32(a0_3 + 0x34U, 0xFFFE8000U);
    const auto got_4 = spawn(0xD606EU, 0x1DU);
    const auto a0_4 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_4, 0x28U, 0x18U);
    w32(a0_4 + 0x30U, 0x18000U);
    w32(a0_4 + 0x34U, 0xFFFE8000U);
}

// P1 0x070DD0..0x070DE1, routine
void CampaignActor::f_070DD0() {
    if (sword(0x3CU) > -0x60) return;
    leave();
}

// P1 0x070DE2..0x070DE9, state
void CampaignActor::f_070DE2() {
    word(0x6CU, 0U);
    f_070DF0();
}

// P1 0x070DEA..0x070DEF, state
void CampaignActor::f_070DEA() {
    word(0x6CU, 1U);
    f_070DF0();
}

// P1 0x070DF0..0x070E3B, routine
void CampaignActor::f_070DF0() {
    f_070EDC();
    word(0x64U, 0x8834U);
    word(0x1EU, 0x8834U);
    palette(0x4BFU, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0x710DEU, 0x100U);
    word(0x26U, 0U);
    word(0x4EU, 1U);
    lng(0x50U, 0x7112AU);
    set(0x70E3CU);
    f_070E3C();
}

// P1 0x070E3C..0x070E65, state
void CampaignActor::f_070E3C() {
    refresh();
    tick();
    if (s16(word(0x3CU) - 0x148U) >= 0) {
        f_070ECA();
        return;
    }
    if (!hurt()) {
        f_070ECA();
        return;
    }
    set(0x70E66U);
    f_070ECA();
}

// P1 0x070E66..0x070E7B, state
void CampaignActor::f_070E66() {
    sound(0x1069U);
    word(0x26U, 0x100U);
    set(0x70E7CU);
    f_070E7C();
}

// P1 0x070E7C..0x070E95, state
void CampaignActor::f_070E7C() {
    refresh();
    if (!tick()) {
        f_070ECA();
        return;
    }
    set(0x70E96U);
    f_070ECA();
}

// P1 0x070E96..0x070EB9, state
void CampaignActor::f_070E96() {
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    spawn(r32(s16(v_2 + v_2) + 0x7115AU), 0x1DU);
    set(0x70EBAU);
    f_070EBA();
}

// P1 0x070EBA..0x070EC9, state
void CampaignActor::f_070EBA() {
    refresh();
    tick();
    f_070ECA();
}

// P1 0x070ECA..0x070EDB, routine
void CampaignActor::f_070ECA() {
    if (sword(0x3CU) > -0x40) return;
    leave();
}

// P1 0x070EDC..0x070EEF, routine
void CampaignActor::f_070EDC() {
    f_002EA6(word(0x28U), word(0x2CU), 0x10C538U);
}

// P1 0x0AEE76..0x0AEF33, state
void CampaignActor::f_0AEE76() {
    f_0D7A80(u16(0x28U));
    release_palettes();
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    spawn(0xAFCF6U, 0xEU);
    spawn(0xAFA2EU, 0xEU);
    spawn(0xAFB8AU, 0xEU);
    byte(0x9BU) = 3U;
    byte(0x9CU) = 0U;
    byte(0x9FU) = 0U;
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    word(0x96U, 0U);
    byte(0xA2U) = 0U;
    byte(0x5EU) |= 1U;
    byte(0x14U) |= 0x40U;
    refresh();
    anim(0xB3230U, 0x100U);
    word(0x4EU, u16(difficulty(0xF0F56U)));
    word(0x88U, 0x100U);
    lng(0x60U, 0x8000U);
    f_006410(u16(0x78U));
    set(0xAEF34U);
}

// P1 0x0AEF34..0x0AEFA3, state
void CampaignActor::f_0AEF34() {
    if (bit(0x9EU, 6U)) {
        byte(0x9BU) = 7U;
        byte(0x9CU) = 0xFFU;
    }
    byte(0x9EU) = 0U;
    word(0x88U, 0x100U);
    const auto d0 = lng(0x60U);
    lng(0x30U, sword(0x3CU) >= sword(0x88U) ? d0 : 0U - d0);
    if (byte(0xA2U) != 0U) {
        const auto d0_2 = u16(difficulty(0xF101CU));
        word(0x7EU, d0_2);
    } else {
        const auto d0_3 = u16(difficulty(0xF0FDAU));
        word(0x7EU, d0_3);
    }
    word(0x82U, word(0x7EU));
    set(0xAEFA4U);
    f_0AEFA4();
}

// P1 0x0AEFA4..0x0AF03B, state
void CampaignActor::f_0AEFA4() {
    f_0B1C48();
    f_0B1BC4();
    f_0B255E();
    advance();
    tick();
    f_0B25A4();
    if (bit(0x5EU, 0U)) {
        if (sword(0x3CU) <= 0x100) {
            byte(0x5EU) &= 0xFEU;
            flash_palette(0x148U);
            byte(0x14U) &= 0xBFU;
        }
    } else {
        if (f_0B1F8E()) {
            if (byte(0x9BU) == 8U) set(0xAF03CU);
            if (byte(0x9BU) == 4U) {
                byte(0x9EU) |= 8U;
                set(0xAF21CU);
            }
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) return;
    set(0xAF588U);
}

// P1 0x0AF03C..0x0AF075, state
void CampaignActor::f_0AF03C() {
    if (s16(word(0x3CU) - 0x30U) > 0x30) {
        word(0x88U, word(0x28U) - 0x30U);
        lng(0x30U, 0x30000U);
        if (sword(0x88U) >= sword(0x28U)) {
            set(0xAF076U);
            f_0AF076();
            return;
        }
        lng(0x30U, 0U - lng(0x30U));
        set(0xAF076U);
        f_0AF076();
        return;
    }
    word(0x88U, word(0x28U));
    if ((u8(rng()) & 1U) == 0U) byte(0x9EU) |= 2U;
    byte(0x9EU) |= 4U;
    if (byte(0xA2U) != 0U) {
        word(0x86U, u16(difficulty(0xF132EU)));
    } else {
        word(0x86U, u16(difficulty(0xF131CU)));
    }
    const auto d0 = lng(0x60U);
    lng(0x30U, sword(0x28U) >= sword(0x88U) ? d0 : 0U - d0);
    set(0xAF130U);
    f_0AF130();
}

// P1 0x0AF076..0x0AF0C5, state
void CampaignActor::f_0AF076() {
    f_0B255E();
    advance();
    tick();
    f_0B25A4();
    const auto v = u16(word(0x28U) - word(0x88U));
    if (s16(s16(v) >= 0 ? v : 0U - v) <= 3) set(0xAF21CU);
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) return;
    set(0xAF588U);
}

// P1 0x0AF130..0x0AF191, state
void CampaignActor::f_0AF130() {
    f_0B1C0C();
    f_0B255E();
    advance();
    tick();
    f_0B25A4();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        if (bit(0x9EU, 1U)) {
            set(0xAF192U);
        } else {
            set(0xAF500U);
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) return;
    set(0xAF588U);
}

// P1 0x0AF192..0x0AF1CB, state
void CampaignActor::f_0AF192() {
    if (s16(word(0x3CU) + 0x30U) >= 0x100) {
        f_0AF500();
        return;
    }
    word(0x88U, word(0x28U) + 0x30U);
    lng(0x30U, 0x30000U);
    if (sword(0x88U) >= sword(0x28U)) {
        set(0xAF1CCU);
        f_0AF1CC();
        return;
    }
    lng(0x30U, 0U - lng(0x30U));
    set(0xAF1CCU);
    f_0AF1CC();
}

// P1 0x0AF1CC..0x0AF21B, state
void CampaignActor::f_0AF1CC() {
    f_0B255E();
    advance();
    tick();
    f_0B25A4();
    const auto v = u16(word(0x28U) - word(0x88U));
    if (s16(s16(v) >= 0 ? v : 0U - v) <= 3) set(0xAF21CU);
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) return;
    set(0xAF588U);
}

// P1 0x0AF21C..0x0AF2FD, state
void CampaignActor::f_0AF21C() {
    word(0x88U, word(0x28U));
    if (!bit(0x9EU, 3U)) {
        if (byte(0xA2U) != 0U) {
            word(0x86U, u16(difficulty(0xF1376U)));
            word(0x80U, u16(difficulty(0xF139AU)));
        } else {
            word(0x86U, u16(difficulty(0xF1364U)));
            word(0x80U, u16(difficulty(0xF1388U)));
        }
    } else {
        if (byte(0xA2U) != 0U) {
            word(0x86U, u16(difficulty(0xF132EU)));
            word(0x80U, u16(difficulty(0xF1352U)));
        } else {
            word(0x86U, u16(difficulty(0xF131CU)));
            word(0x80U, u16(difficulty(0xF1340U)));
        }
    }
    const auto d0 = lng(0x60U);
    lng(0x30U, sword(0x28U) >= sword(0x88U) ? d0 : 0U - d0);
    byte(0x5EU) &= 0xFDU;
    byte(0x5EU) |= 4U;
    byte(0x5EU) |= 0x10U;
    f_0AF996();
    set(0xAF2FEU);
    f_0AF2FE();
}

// P1 0x0AF2FE..0x0AF343, state
void CampaignActor::f_0AF2FE() {
    if (bit(0x5EU, 2U)) {
        f_0AF41A();
        return;
    }
    if (bit(0x5EU, 4U)) {
        f_0AF41A();
        return;
    }
    if (word(0x80U) != 0U) {
        word(0x80U, word(0x80U) - 1U);
        f_0AF41A();
        return;
    }
    if (!bit(0x5EU, 1U)) {
        if (bit(0x5EU, 6U)) {
            byte(0x5EU) |= 8U;
            byte(0x5EU) |= 0x20U;
            byte(0x5EU) |= 2U;
        }
        f_0AF41A();
        return;
    }
    if (bit(0x5EU, 3U) || bit(0x5EU, 5U)) {
        f_0AF41A();
        return;
    }
    byte(0x9BU) = 4U;
    byte(0x9FU) = 1U;
    byte(0x9CU) = 0xFFU;
    set(0xAF380U);
    f_0AF41A();
}

// P1 0x0AF380..0x0AF419, state
void CampaignActor::f_0AF380() {
    if (byte(0x9CU) != 0U) {
        f_0AF41A();
        return;
    }
    if (f_0AF9C4()) byte(0xA3U) |= 0x80U;
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
        f_0AF41A();
        return;
    }
    if (bit(0xA3U, 7U)) {
        byte(0x9EU) |= 0x20U;
        byte(0x9EU) &= 0x7FU;
        byte(0x9EU) |= 8U;
        set(0xAF452U);
        f_0AF41A();
        return;
    }
    if (bit(0x9EU, 7U)) {
        byte(0x9EU) &= 0x7FU;
        byte(0x9EU) |= 0x20U;
        f_0B21B2();
        f_0AF41A();
        return;
    }
    if (bit(0x9EU, 5U)) {
        set(0xAF452U);
    } else {
        byte(0x9EU) |= 0x20U;
        if (u16(u32(difficulty(0xF105EU))) != 0U) f_0B21B2();
    }
    f_0AF41A();
}

// P1 0x0AF41A..0x0AF451, routine
void CampaignActor::f_0AF41A() {
    f_0B1C0C();
    f_0B255E();
    advance();
    tick();
    f_0B25A4();
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) return;
    set(0xAF588U);
}

// P1 0x0AF452..0x0AF47D, state
void CampaignActor::f_0AF452() {
    byte(0x9BU) = 3U;
    byte(0x9FU) = 0U;
    byte(0x9CU) = 0xFFU;
    const auto d0 = lng(0x60U);
    lng(0x30U, sword(0x28U) >= sword(0x88U) ? d0 : 0U - d0);
    set(0xAF47EU);
    f_0AF47E();
}

// P1 0x0AF47E..0x0AF4FF, state
void CampaignActor::f_0AF47E() {
    f_0B1C0C();
    f_0B255E();
    advance();
    tick();
    f_0B25A4();
    if (byte(0x9CU) == 0U) {
        if (!bit(0x9EU, 3U)) {
            if (bit(0x9EU, 2U)) {
                if (!bit(0x9EU, 1U)) {
                    set(0xAF500U);
                } else {
                    set(0xAF192U);
                }
            } else {
                set(0xAF03CU);
            }
        } else {
            set(0xAF500U);
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) return;
    set(0xAF588U);
}

// P1 0x0AF500..0x0AF527, state
void CampaignActor::f_0AF500() {
    word(0x86U, 0U);
    lng(0x30U, 0x30000U);
    word(0x88U, 0x100U);
    if (sword(0x88U) >= sword(0x3CU)) {
        set(0xAF528U);
        f_0AF528();
        return;
    }
    lng(0x30U, 0U - lng(0x30U));
    set(0xAF528U);
    f_0AF528();
}

// P1 0x0AF528..0x0AF587, state
void CampaignActor::f_0AF528() {
    f_0B255E();
    advance();
    tick();
    f_0B25A4();
    if (s16(word(0x88U) - word(0x3CU)) >= 0) {
        if (s32(lng(0x30U)) < 0) set(0xAEF34U);
    } else {
        if (s32(lng(0x30U)) >= 0) set(0xAEF34U);
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) return;
    set(0xAF588U);
}

// P1 0x0AF588..0x0AF5ED, state
void CampaignActor::f_0AF588() {
    sound(0x1026U);
    mission_complete();
    free_terrain_slot();
    byte(0x5FU) = 0xFFU;
    word(0x86U, 0x80U);
    const auto a0 = u32(spawn(0x5096U, 0x2CU).a0);
    place(a0, 0U, 0x96U);
    emitter(0xB2E2AU);
    lng(0x50U, 0U);
    byte(0x5EU) |= 8U;
    byte(0x5EU) |= 0x20U;
    set(0xAF5EEU);
    f_0AF5EE();
}

// P1 0x0AF5EE..0x0AF661, state
void CampaignActor::f_0AF5EE() {
    refresh();
    tick();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
        if (word(0x86U) == 0x40U) emitter(0xB2DD0U);
        if (word(0x86U) == 0x28U) emitter(0xB2DE2U);
        if (word(0x86U) == 0x10U) emitter(0xB2DF4U);
    } else {
        set(0xAF662U);
    }
    if (!hurt()) return;
    byte(0x58U) = 0U;
}

// P1 0x0AF662..0x0AF691, state
void CampaignActor::f_0AF662() {
    byte(0x9CU) = 0U;
    if (byte(0x9FU) == 0U) {
        word(0x86U, 0x10U);
        set(0xAF692U);
        f_0AF692();
        return;
    }
    byte(0x9CU) = 0xFFU;
    byte(0x9BU) = 3U;
    byte(0x9FU) = 0U;
    word(0x86U, 0U);
    set(0xAF692U);
    f_0AF692();
}

// P1 0x0AF692..0x0AF6C3, state
void CampaignActor::f_0AF692() {
    refresh();
    tick();
    if (byte(0x9CU) != 0U) return;
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
        return;
    }
    byte(0x9BU) = 0x7FU;
    set(0xAF6C4U);
}

// P1 0x0AF6C4..0x0AF6D5, state
void CampaignActor::f_0AF6C4() {
    word(0x84U, 0U);
    byte(0x5EU) &= 0x7FU;
    lng(0x78U, 0x20000U);
    f_0AF6D6();
}

// P1 0x0AF6D6..0x0AF735, state
void CampaignActor::f_0AF6D6() {
    emitter(0xB2E06U);
    emitter(0xB2E3CU);
    f_09B132();
    sound(0x1032U);
    const auto v = word(0x84U);
    const auto v_2 = u32(r16(s16(v + v) + 0xAF838U));
    if (u16(v_2) != 0xFFFFU) {
        word(0x8AU, word(0x3CU));
        word(0x8AU, word(0x8AU) - v_2);
    } else {
        word(0x8AU, 0x7FFFU);
    }
    word(0x84U, word(0x84U) + 1U);
    lng(0x30U, 0U);
    set(0xAF736U);
    f_0AF736();
}

// P1 0x0AF736..0x0AF7F7, state
void CampaignActor::f_0AF736() {
    if (!bit(0x5EU, 7U) && sword(0x3CU) <= 0x10) {
        byte(0x5EU) |= 0x80U;
        emitter(0xB2E18U);
        const auto kept = lng(0x3CU);
        const auto kept_2 = lng(0x40U);
        lng(0x3CU, lng(0x3CU) + 0x200000U);
        lng(0x40U, lng(0x40U) + 0x800000U);
        f_006274();
        lng(0x40U, kept_2);
        lng(0x3CU, kept);
        f_09B132();
        sound(0x1033U);
    }
    if (word(0x8AU) != 0x7FFFU) {
        lng(0x30U, 0xFFFE0000U);
        if (sword(0x8AU) >= sword(0x3CU)) set(0xAF7F8U);
    } else {
        lng(0x30U, lng(0x30U) - 0x2000U);
    }
    lng(0x78U, 0U - lng(0x78U));
    lng(0x34U, lng(0x78U));
    advance();
    tick();
    if (!offscreen(0xB3010U)) return;
    f_08FB18();
    leave();
}

// P1 0x0AF7F8..0x0AF807, state
void CampaignActor::f_0AF7F8() {
    word(0x82U, 0x10U);
    lng(0x30U, 0U);
    set(0xAF808U);
    f_0AF808();
}

// P1 0x0AF808..0x0AF837, state
void CampaignActor::f_0AF808() {
    lng(0x78U, 0U - lng(0x78U));
    lng(0x34U, lng(0x78U));
    advance();
    tick();
    if (word(0x82U) != 0U) {
        word(0x82U, word(0x82U) - 1U);
        return;
    }
    set(0xAF6D6U);
}

// P1 0x0AF83E..0x0AF8BF, state
void CampaignActor::f_0AF83E() {
    release_palettes();
    word(0x64U, 0xE0E4U);
    word(0x1EU, 0xE0E4U);
    palette(0xF0U, 0U);
    anim(0xB4B26U, 0x100U);
    if ((u8(rng()) & 1U) == 0U) byte(0x13U) |= 1U;
    const auto d0 = u8(rng());
    const auto got = polar(0xA0000U, u8((d0 & 0x3FU) + 0x60U));
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    byte(0x1CU) = 0xFU;
    byte(0x1DU) = 0xFU;
    word(0x26U, 0x200U);
    set(0xAF948U);
}

// P1 0x0AF8C0..0x0AF947, state
void CampaignActor::f_0AF8C0() {
    release_palettes();
    word(0x64U, 0x87D0U);
    word(0x1EU, 0x87D0U);
    palette(0xF0U, 0U);
    anim(0xB4B26U, 0x100U);
    byte(0x13U) |= 4U;
    if ((u8(rng()) & 1U) == 0U) byte(0x13U) |= 1U;
    const auto d0 = u8(rng());
    const auto got = polar(0xA0000U, u8((d0 & 0x3FU) + 0x60U));
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    byte(0x1CU) = 0xFU;
    byte(0x1DU) = 0xFU;
    word(0x26U, 0x200U);
    set(0xAF948U);
}

// P1 0x0AF948..0x0AF995, state
void CampaignActor::f_0AF948() {
    if (byte(0x1CU) != 0xFFU) {
        byte(0x1CU) = u8(byte(0x1CU) + 0x30U);
        const auto v = byte(0x1DU);
        byte(0x1DU) = u8(v + 0x30U);
        if (carries<8>(v, 0x30U)) {
            byte(0x1CU) = 0xFFU;
            byte(0x1DU) = 0xFFU;
        }
    }
    lng(0x34U, lng(0x34U) + (s32(0U - lng(0x34U)) >> 4));
    advance();
    if (tick()) {
        leave();
        return;
    }
    f_0B25D0();
    if (gone) return;
}

// P1 0x0AF996..0x0AF9C3, routine
void CampaignActor::f_0AF996() {
    byte(0xA3U) = 0U;
    if (f_0032A8(u8(0U)).carry) byte(0xA3U) |= 1U;
    if (!f_0032A8(u8(1U)).carry) return;
    byte(0xA3U) |= 2U;
}

// P1 0x0AF9C4..0x0AFA2D, routine
bool CampaignActor::f_0AF9C4() {
    if (!f_0032A8(u8(0U)).carry) {
        if (bit(0xA3U, 0U)) return true;
    } else if (!bit(0xA3U, 0U)) return true;
    if (!f_0032A8(u8(1U)).carry) {
        if (!bit(0xA3U, 1U)) return false;
        return true;
    }
    if (bit(0xA3U, 1U)) return false;
    return true;
}

// P1 0x0AFA2E..0x0AFA9D, state
void CampaignActor::f_0AFA2E() {
    release_palettes();
    palette(0xBAU, 0U);
    palette(0x157U, 0U);
    byte(0x12U) = byte(0x17U);
    word(0x64U, 0xE0DCU);
    word(0x1EU, 0xE0DCU);
    flash_palette(0x148U);
    f_003076(u16(0U), u16(0U));
    anim(0xB323CU, 0x100U);
    byte(0x9FU) = 1U;
    byte(0x9BU) = 3U;
    set(0xAFAFAU);
}

// P1 0x0AFA9E..0x0AFAD5, state
void CampaignActor::f_0AFA9E() {
    anim(0xB38AEU, 0x100U);
    if (r8(lng(0xCU) + 0xA2U) != 1U) {
        word(0x26U, 0x100U);
        set(0xAFAFAU);
        f_0AFAFA();
        return;
    }
    word(0x26U, 0x200U);
    set(0xAFAFAU);
    f_0AFAFA();
}

// P1 0x0AFAD6..0x0AFAF9, state
void CampaignActor::f_0AFAD6() {
    anim(0xB36F0U, 0x100U);
    word(0x26U, r16(lng(0xCU) + 0x26U));
    set(0xAFAFAU);
    f_0AFAFA();
}

// P1 0x0AFAFA..0x0AFB49, state
void CampaignActor::f_0AFAFA() {
    refresh();
    f_002DD6();
    tick();
    if (f_0B232A()) {
        if (byte(0x9BU) == 3U) set(0xAFA9EU);
        if (byte(0x9BU) == 4U) set(0xAFAD6U);
    }
    if (r8(lng(0xCU) + 0x9BU) != 0x7FU) return;
    set(0xAFB4AU);
}

// P1 0x0AFB4A..0x0AFB5F, state
void CampaignActor::f_0AFB4A() {
    anim(0xB3A24U, 0x100U);
    set(0xAFB60U);
    f_0AFB60();
}

// P1 0x0AFB60..0x0AFB89, state
void CampaignActor::f_0AFB60() {
    refresh();
    f_002DD6();
    tick();
    if (!offscreen(0xB3010U)) return;
    leave();
}

// P1 0x0AFB8A..0x0AFBFF, state
void CampaignActor::f_0AFB8A() {
    release_palettes();
    palette(0xBAU, 0U);
    palette(0x157U, 0U);
    byte(0x12U) = byte(0x17U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    flash_palette(0x148U);
    f_003076(u16(0U), u16(0U));
    anim(0xB32E8U, 0x100U);
    byte(0x13U) |= 4U;
    byte(0x9FU) = 2U;
    byte(0x9BU) = 3U;
    set(0xAFC5CU);
}

// P1 0x0AFC00..0x0AFC37, state
void CampaignActor::f_0AFC00() {
    anim(0xB391CU, 0x100U);
    if (r8(lng(0xCU) + 0xA2U) != 1U) {
        word(0x26U, 0x100U);
        set(0xAFC5CU);
        f_0AFC5C();
        return;
    }
    word(0x26U, 0x200U);
    set(0xAFC5CU);
    f_0AFC5C();
}

// P1 0x0AFC38..0x0AFC5B, state
void CampaignActor::f_0AFC38() {
    anim(0xB3772U, 0x100U);
    word(0x26U, r16(lng(0xCU) + 0x26U));
    set(0xAFC5CU);
    f_0AFC5C();
}

// P1 0x0AFC5C..0x0AFCAB, state
void CampaignActor::f_0AFC5C() {
    refresh();
    f_002DD6();
    tick();
    if (f_0B232A()) {
        if (byte(0x9BU) == 3U) set(0xAFC00U);
        if (byte(0x9BU) == 4U) set(0xAFC38U);
    }
    if (r8(lng(0xCU) + 0x9BU) != 0x7FU) return;
    set(0xAFCACU);
}

// P1 0x0AFCAC..0x0AFCC1, state
void CampaignActor::f_0AFCAC() {
    anim(0xB3A30U, 0x100U);
    set(0xAFCC2U);
    f_0AFCC2();
}

// P1 0x0AFCC2..0x0AFCF5, state
void CampaignActor::f_0AFCC2() {
    refresh();
    f_002DD6();
    tick();
    w16(lng(0xCU) + 0x96U, word(0x96U));
    if (!offscreen(0xB3010U)) return;
    leave_with_children();
}

// P1 0x0AFCF6..0x0AFD99, state
void CampaignActor::f_0AFCF6() {
    release_palettes();
    palette(0xBAU, 0U);
    word(0x64U, 0x9100U);
    word(0x1EU, 0x9100U);
    flash_palette(0x148U);
    f_003076(u16(0U), u16(0U));
    spawn(0xAFE60U, 0xEU);
    spawn(0xB02B4U, 0xEU);
    spawn(0xB0D1EU, 0xEU);
    spawn(0xB15AAU, 0xEU);
    anim(0xB3394U, 0x100U);
    byte(0x9FU) = 0U;
    byte(0x9BU) = 3U;
    byte(0x9CU) = 0U;
    byte(0x9DU) = 0U;
    set(0xAFDF6U);
}

// P1 0x0AFD9A..0x0AFDD1, state
void CampaignActor::f_0AFD9A() {
    anim(0xB398AU, 0x100U);
    if (r8(lng(0xCU) + 0xA2U) != 1U) {
        word(0x26U, 0x100U);
        set(0xAFDF6U);
        f_0AFDF6();
        return;
    }
    word(0x26U, 0x200U);
    set(0xAFDF6U);
    f_0AFDF6();
}

// P1 0x0AFDD2..0x0AFDF5, state
void CampaignActor::f_0AFDD2() {
    anim(0xB37F4U, 0x100U);
    word(0x26U, r16(lng(0xCU) + 0x26U));
    set(0xAFDF6U);
    f_0AFDF6();
}

// P1 0x0AFDF6..0x0AFE5F, state
void CampaignActor::f_0AFDF6() {
    refresh();
    f_002DD6();
    tick();
    if (byte(0x9CU) != 0U) {
        w8(lng(0xCU) + 0x9CU, 0U);
        byte(0x9CU) = 0U;
    }
    if (f_0B232A()) {
        if (byte(0x9BU) == 4U) set(0xAFDD2U);
        if (byte(0x9BU) == 3U) set(0xAFD9AU);
    }
    const auto a0 = lng(0xCU);
    w16(a0 + 0x96U, word(0x96U));
    if (r8(a0 + 0x9BU) != 0x7FU) return;
    leave();
}

// P1 0x0AFE60..0x0AFEAF, state
void CampaignActor::f_0AFE60() {
    release_palettes();
    palette(0xBAU, 0U);
    word(0x64U, 0x9110U);
    word(0x1EU, 0x9110U);
    flash_palette(0x148U);
    f_003076(u16(0xFFF2U), u16(0x33U));
    byte(0x9FU) = 3U;
    byte(0x9BU) = 3U;
    byte(0x5FU) = 0U;
    set(0xAFEB0U);
}

// P1 0x0AFEB0..0x0AFEC9, state
void CampaignActor::f_0AFEB0() {
    byte(0x98U) = 0U;
    anim(0xB3A48U, 0x100U);
    set(0xAFECAU);
    f_0AFECA();
}

// P1 0x0AFECA..0x0AFF47, state
void CampaignActor::f_0AFECA() {
    refresh();
    const auto a0 = lng(0xCU);
    if (r8(a0 + 0x9DU) == 0U) {
        if (s16(r16(a0 + 0x96U)) >= 0x25) {
            anim(0xB3A3CU, 0x100U);
            f_0B1F34();
        } else {
            anim(0xB3A48U, 0x100U);
            f_0B1F34();
        }
    }
    if (f_0B2458()) set(0xAFF48U);
    if (f_0B1CA0()) byte(0x5FU) = 0xFFU;
    if (r8(r32(lng(0xCU) + 0xCU) + 0x9BU) != 0x7FU) return;
    leave();
}

// P1 0x0AFF48..0x0AFFA9, state
void CampaignActor::f_0AFF48() {
    if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) != 0U) {
        byte(0xA2U) = 1U;
        word(0x7EU, u16(difficulty(0xF1AC2U)));
        word(0x80U, u16(difficulty(0xF1B16U)));
        f_0AFFAA();
        return;
    }
    byte(0xA2U) = 0U;
    word(0x7EU, u16(difficulty(0xF1AB0U)));
    word(0x80U, u16(difficulty(0xF1AD4U)));
    f_0AFFAA();
}

// P1 0x0AFFAA..0x0AFFD7, state
void CampaignActor::f_0AFFAA() {
    if (word(0x80U) == 0U) {
        f_0B014E();
        return;
    }
    anim(0xB3A48U, 0x100U);
    word(0x86U, 3U);
    word(0x82U, word(0x7EU));
    f_0B1CEE();
    set(0xAFFD8U);
    f_0AFFD8();
}

// P1 0x0AFFD8..0x0B0073, state
void CampaignActor::f_0AFFD8() {
    refresh();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        word(0x86U, 3U);
        if (f_0B1CBE()) {
            if (word(0x82U) == 0U) {
                set(0xB0074U);
            } else {
                f_0B1CEE();
            }
        }
    }
    if (word(0x82U) != 0U) word(0x82U, word(0x82U) - 1U);
    const auto a0 = lng(0xCU);
    word(0x96U, r16(a0 + 0x96U));
    if (s16(r16(a0 + 0x96U)) >= 0x25) {
        anim(0xB3A3CU, 0x100U);
        f_0B1F34();
    } else {
        anim(0xB3A48U, 0x100U);
        f_0B1F34();
    }
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    set(0xB014EU);
}

// P1 0x0B0074..0x0B009B, state
void CampaignActor::f_0B0074() {
    byte(0x5EU) = 0U;
    byte(0x5FU) = 0U;
    if (spawn(0xB01B8U, 0xEU).made) {
        set(0xB009CU);
        f_0B009C();
        return;
    }
    byte(0x5EU) = 0xFFU;
    set(0xB009CU);
    f_0B009C();
}

// P1 0x0B009C..0x0B00C9, state
void CampaignActor::f_0B009C() {
    refresh();
    f_0B1F34();
    if (byte(0x5EU) != 0U) set(0xB00CAU);
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    set(0xB014EU);
}

// P1 0x0B00CA..0x0B00E3, state
void CampaignActor::f_0B00CA() {
    anim(0xB3A9CU, 0x100U);
    word(0x84U, 0U);
    set(0xB00E4U);
    f_0B00E4();
}

// P1 0x0B00E4..0x0B014D, state
void CampaignActor::f_0B00E4() {
    refresh();
    if (f_0B1F34()) {
        word(0x84U, word(0x84U) + 1U);
        if (sword(0x84U) <= 3) {
            anim(0xB3A9CU, 0x100U);
        } else {
            byte(0x5FU) |= 1U;
            if (!f_0034B0().carry) {
                word(0x80U, word(0x80U) - 1U);
                set(0xAFFAAU);
            } else {
                set(0xB014EU);
            }
        }
    }
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    set(0xB014EU);
}

// P1 0x0B014E..0x0B016D, state
void CampaignActor::f_0B014E() {
    word(0x86U, 4U);
    byte(0x9AU) = 0U;
    anim(0xB3A48U, 0x100U);
    set(0xB016EU);
    f_0B016E();
}

// P1 0x0B016E..0x0B01B7, state
void CampaignActor::f_0B016E() {
    refresh();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        word(0x86U, 4U);
        if (f_0B1CBE()) {
            w8(r32(lng(0xCU) + 0xCU) + 0x9CU, 0U);
            set(0xAFEB0U);
        }
    }
    f_0B1F34();
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B01B8..0x0B0207, state
void CampaignActor::f_0B01B8() {
    release_palettes();
    palette(0xBBU, 0U);
    word(0x64U, 0xE06FU);
    word(0x1EU, 0xE06FU);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    byte(0x9DU) = 0U;
    f_003076(u16(0U), u16(0U));
    anim(0xB3BF4U, 0x100U);
    set(0xB0208U);
    f_0B0208();
}

// P1 0x0B0208..0x0B0299, state
void CampaignActor::f_0B0208() {
    byte(0x98U) = r8(lng(0xCU) + 0x98U);
    refresh();
    f_0B1F3A();
    if (byte(0x5FU) == 0U && byte(0x5EU) != 0U) {
        w8(lng(0xCU) + 0x5EU, 0xFFU);
        byte(0x5FU) = 0xFFU;
    }
    if (byte(0x9DU) != 0U) {
        const auto a0 = u32(spawn(0xB029AU, 0x1DU).a0);
        const auto v = r16(lng(0xCU) + 0x96U);
        word(0x96U, v);
        const auto v_2 = u16(v << 2);
        const auto d2 = u16((0U & 0xFF00U) | byte(0x98U));
        place(a0, u16(r16(s16(v_2) + 0xB3128U) - 0x10U), u16(r16(s16(v_2) + 0xB312AU) - d2 - d2));
    }
    if ((r8(lng(0xCU) + 0x5FU) & 1U) == 0U) return;
    leave();
}

// P1 0x0B029A..0x0B02B1, state
void CampaignActor::f_0B029A() {
    refresh();
    strike(0xB30D8U);
    leave();
}

// P1 0x0B02B4..0x0B0311, state
void CampaignActor::f_0B02B4() {
    release_palettes();
    palette(0xBAU, 0U);
    palette(0xBCU, 0U);
    word(0x64U, 0x9100U);
    word(0x1EU, 0x9100U);
    flash_palette(0x148U);
    f_003076(u16(0xFFF2U), u16(0x1BU));
    byte(0x9FU) = 4U;
    byte(0x9BU) = 3U;
    byte(0x5FU) = 0U;
    set(0xB0312U);
}

// P1 0x0B0312..0x0B032D, state
void CampaignActor::f_0B0312() {
    anim(0xB3DDAU, 0x100U);
    byte(0x12U) = byte(0x17U);
    set(0xB032EU);
    f_0B032E();
}

// P1 0x0B032E..0x0B03A9, state
void CampaignActor::f_0B032E() {
    refresh();
    const auto a0 = lng(0xCU);
    word(0x96U, r16(a0 + 0x96U));
    if (s16(r16(a0 + 0x96U)) >= 0x25) {
        anim(0xB3A3CU, 0x100U);
        f_0B1F34();
    } else {
        anim(0xB3DDAU, 0x100U);
        f_0B1F34();
    }
    if (f_0B2458()) set(0xB03AAU);
    if (f_0B1CA0()) byte(0x5FU) = 0xFFU;
    if (r8(r32(lng(0xCU) + 0xCU) + 0x9BU) != 0x7FU) return;
    leave();
}

// P1 0x0B03AA..0x0B03EF, state
void CampaignActor::f_0B03AA() {
    anim(0xB412CU, 0x100U);
    sound(0x1075U);
    byte(0x9CU) = 0U;
    if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) != 1U) {
        word(0x26U, 0x200U);
        set(0xB03F0U);
        f_0B03F0();
        return;
    }
    word(0x26U, 0x400U);
    set(0xB03F0U);
    f_0B03F0();
}

// P1 0x0B03F0..0x0B0427, state
void CampaignActor::f_0B03F0() {
    refresh();
    if (f_0B1F34()) {
        if (byte(0x9BU) != 6U) {
            set(0xB0880U);
        } else {
            set(0xB0428U);
        }
    }
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B0428..0x0B04BF, state
void CampaignActor::f_0B0428() {
    word(0x26U, 0x100U);
    anim(0xB3DE6U, 0x100U);
    if (byte(0x9CU) != 0U) {
        byte(0x9AU) = 2U;
    } else {
        byte(0x98U) = 2U;
        const auto kept = lng(0x3CU);
        const auto kept_2 = lng(0x40U);
        const auto v = r16(lng(0xCU) + 0x96U);
        word(0x96U, v);
        const auto v_2 = u16(v << 2);
        word(0x3CU, word(0x3CU) + r16(s16(v_2) + 0xB3128U));
        word(0x40U, word(0x40U) + r16(s16(v_2) + 0xB312AU));
        const u32 a0 = f_0034B0().a0;
        if (s16(f_003594(a0)) <= 0x80) {
            byte(0x9AU) = 8U;
        } else {
            byte(0x9AU) = 0U;
        }
        lng(0x3CU, kept_2);
        lng(0x40U, kept);
    }
    byte(0x12U) = byte(0x18U);
    word(0x86U, 0U);
    set(0xB04C0U);
    f_0B04C0();
}

// P1 0x0B04C0..0x0B051B, state
void CampaignActor::f_0B04C0() {
    refresh();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        word(0x86U, 0U);
        if (f_0B1CBE()) {
            if (byte(0x9CU) != 0U) {
                set(0xB0808U);
            } else {
                set(0xB051CU);
            }
        }
    }
    f_0B1F34();
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    byte(0x9CU) = 0xFFU;
    byte(0x9AU) = 2U;
}

// P1 0x0B051C..0x0B053D, state
void CampaignActor::f_0B051C() {
    anim(0xB3F50U, 0x100U);
    word(0x26U, 1U);
    word(0x86U, 0U);
    set(0xB053EU);
    f_0B053E();
}

// P1 0x0B053E..0x0B058F, state
void CampaignActor::f_0B053E() {
    refresh();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        if (word(0x26U) != 0x100U) {
            word(0x86U, 0U);
            word(0x26U, word(0x26U) << 1);
        } else {
            sound(0x10A1U);
            set(0xB0590U);
        }
    }
    f_0B1F34();
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B0590..0x0B05FB, state
void CampaignActor::f_0B0590() {
    if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) != 0U) {
        byte(0xA2U) = 1U;
        word(0x7EU, u16(difficulty(0xF1BC2U)));
        word(0x80U, u16(difficulty(0xF1C7EU)));
    } else {
        byte(0xA2U) = 0U;
        word(0x7EU, u16(difficulty(0xF1BA0U)));
        word(0x80U, u16(difficulty(0xF1C6CU)));
    }
    word(0x82U, 0U);
    set(0xB05FCU);
    f_0B05FC();
}

// P1 0x0B05FC..0x0B0635, state
void CampaignActor::f_0B05FC() {
    refresh();
    if (sword(0x82U) < sword(0x7EU)) {
        word(0x82U, word(0x82U) + 1U);
    } else {
        set(0xB0636U);
    }
    f_0B1F34();
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    set(0xB0798U);
}

// P1 0x0B0636..0x0B0665, state
void CampaignActor::f_0B0636() {
    word(0x82U, 0U);
    const auto d0 = u16(random(8U));
    lng(0x90U, r32((byte(0xA2U) != 0U ? 0xF1DACU : 0xF1D8CU) + s16(d0 << 2)));
    f_0B0666();
}

// P1 0x0B0666..0x0B06C5, state
void CampaignActor::f_0B0666() {
    const auto v = word(0x82U);
    byte(0x99U) = r8(lng(0x90U) + s16(v + v));
    if (byte(0x99U) != byte(0x98U)) {
        anim(0xB3E3AU, 0x100U);
    } else {
        anim(0xB4040U, 0x100U);
    }
    if (byte(0x9AU) != 0U) {
        byte(0x9AU) = 0U;
    } else {
        byte(0x9AU) = 8U;
    }
    byte(0x9DU) = 0U;
    set(0xB06C6U);
    f_0B06C6();
}

// P1 0x0B06C6..0x0B0797, state
void CampaignActor::f_0B06C6() {
    refresh();
    if (f_0B1F34()) {
        if (bit(0x9DU, 0U)) {
            byte(0x9DU) &= 0xFEU;
        } else {
            byte(0x9DU) |= 1U;
        }
        if (f_0B1CBE()) {
            if (bit(0x9DU, 1U)) {
                word(0x82U, word(0x82U) + 1U);
                if (sword(0x82U) < sword(0x80U)) {
                    set(0xB0666U);
                } else {
                    set(0xB08FAU);
                }
            } else {
                byte(0x9DU) |= 2U;
                if (byte(0x9AU) != 0U) {
                    byte(0x9AU) = 0U;
                } else {
                    byte(0x9AU) = 8U;
                }
                const auto v = word(0x82U);
                byte(0x99U) = r8(lng(0x90U) + 1U + s16(v + v));
            }
        }
        if (byte(0x99U) != byte(0x98U)) {
            anim(0xB3E3AU, 0x100U);
        } else {
            anim(0xB4040U, 0x100U);
        }
    }
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    set(0xB0798U);
}

// P1 0x0B0798..0x0B07B9, state
void CampaignActor::f_0B0798() {
    anim(0xB3F50U, 0x100U);
    word(0x26U, 0x100U);
    word(0x86U, 0U);
    set(0xB07BAU);
    f_0B07BA();
}

// P1 0x0B07BA..0x0B0807, state
void CampaignActor::f_0B07BA() {
    refresh();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        if (word(0x26U) != 1U) {
            word(0x86U, 0U);
            word(0x26U, word(0x26U) >> 1);
        } else {
            byte(0x9CU) = 0xFFU;
            set(0xB0428U);
        }
    }
    f_0B1F34();
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B0808..0x0B084F, state
void CampaignActor::f_0B0808() {
    anim(0xB41F6U, 0x100U);
    byte(0x12U) = byte(0x17U);
    sound(0x1075U);
    if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) != 1U) {
        word(0x26U, 0x200U);
        set(0xB0850U);
        f_0B0850();
        return;
    }
    word(0x26U, 0x400U);
    set(0xB0850U);
    f_0B0850();
}

// P1 0x0B0850..0x0B087F, state
void CampaignActor::f_0B0850() {
    refresh();
    if (f_0B1F34()) {
        w8(r32(lng(0xCU) + 0xCU) + 0x9CU, 0U);
        set(0xB0312U);
    }
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B0880..0x0B08A7, state
void CampaignActor::f_0B0880() {
    anim(0xB3F50U, 0x100U);
    byte(0x12U) = byte(0x18U);
    word(0x26U, 1U);
    word(0x86U, 2U);
    set(0xB08A8U);
    f_0B08A8();
}

// P1 0x0B08A8..0x0B08F9, state
void CampaignActor::f_0B08A8() {
    refresh();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        if (word(0x26U) != 0x100U) {
            word(0x86U, 2U);
            word(0x26U, word(0x26U) << 1);
        } else {
            sound(0x10A1U);
            set(0xB0914U);
        }
    }
    f_0B1F34();
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B08FA..0x0B0913, state
void CampaignActor::f_0B08FA() {
    word(0x86U, 4U);
    word(0x7EU, 0x10U);
    word(0x80U, 1U);
    word(0x84U, 0U);
    f_0B09F4();
}

// P1 0x0B0914..0x0B09F3, state
void CampaignActor::f_0B0914() {
    word(0x86U, 4U);
    if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) == 0U) {
        byte(0xA2U) = 0U;
        word(0x7EU, u16(difficulty(0xF1BE4U)));
        if (f_0D4320(u8(lng(0x6CU) != 0x101494U ? 1U : 0U)).d0 != 0U) {
            word(0x80U, u16(difficulty(0xF1CC0U)));
        } else {
            word(0x80U, u16(difficulty(0xF1D44U)));
        }
        word(0x84U, 0U);
        f_0B09F4();
        return;
    }
    byte(0xA2U) = 1U;
    word(0x7EU, u16(difficulty(0xF1C06U)));
    if (f_0D4320(u8(lng(0x6CU) != 0x101494U ? 1U : 0U)).d0 != 0U) {
        word(0x80U, u16(difficulty(0xF1D02U)));
        word(0x84U, 0U);
        f_0B09F4();
        return;
    }
    word(0x80U, u16(difficulty(0xF1D56U)));
    word(0x84U, 0U);
    f_0B09F4();
}

// P1 0x0B09F4..0x0B0A0D, state
void CampaignActor::f_0B09F4() {
    anim(0xB3F50U, 0x100U);
    word(0x82U, 0U);
    set(0xB0A0EU);
    f_0B0A0E();
}

// P1 0x0B0A0E..0x0B0A65, state
void CampaignActor::f_0B0A0E() {
    refresh();
    f_0B1EA0();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        f_0B1CBE();
        word(0x86U, 4U);
    }
    if (sword(0x82U) < sword(0x7EU)) {
        word(0x82U, word(0x82U) + 1U);
    } else {
        set(0xB0A66U);
    }
    f_0B1F34();
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    set(0xB0798U);
}

// P1 0x0B0A66..0x0B0A81, state
void CampaignActor::f_0B0A66() {
    anim(0xB3E46U, 0x100U);
    word(0x82U, 2U);
    set(0xB0A82U);
    f_0B0A82();
}

// P1 0x0B0A82..0x0B0B27, state
void CampaignActor::f_0B0A82() {
    refresh();
    if (f_0B1F34()) {
        if (word(0x82U) != 0U) {
            anim(0xB3E46U, 0x100U);
            word(0x82U, word(0x82U) - 1U);
        } else {
            word(0x84U, word(0x84U) + 1U);
            if (sword(0x84U) < sword(0x80U)) {
                if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) != 0U) {
                    byte(0xA2U) = 1U;
                    word(0x7EU, u16(difficulty(0xF1C4AU)));
                } else {
                    byte(0xA2U) = 0U;
                    word(0x7EU, u16(difficulty(0xF1C28U)));
                }
                set(0xB09F4U);
            } else {
                set(0xB0798U);
            }
        }
    }
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    set(0xB0798U);
}

// P1 0x0B0B28..0x0B0BB3, state
void CampaignActor::f_0B0B28() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    release_palettes();
    palette(0xBBU, 0U);
    anim(0xB488EU, 0x100U);
    u16 d0_2{};
    if (r8(lng(0xCU) + 0xA2U) != 0U) {
        const auto d0 = u16(difficulty(0xF1B8EU));
        d0_2 = d0;
    } else {
        const auto d0_3 = u16(difficulty(0xF1B7CU));
        d0_2 = d0_3;
    }
    const auto got = polar(u32(s16(d0_2)) << 8, u8(byte(0xA0U) - ((r16(lng(0xCU) + 0x82U) - 1U) << 2)));
    const auto d0_4 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_4);
    lng(0x34U, d1);
    set(0xB0C2CU);
}

// P1 0x0B0BB4..0x0B0C2B, state
void CampaignActor::f_0B0BB4() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    release_palettes();
    palette(0x202U, 0U);
    anim(0xB47E8U, 0x100U);
    u16 d0_2{};
    if (r8(lng(0xCU) + 0xA2U) != 0U) {
        const auto d0 = u16(difficulty(0xF1B6AU));
        d0_2 = d0;
    } else {
        const auto d0_3 = u16(difficulty(0xF1B58U));
        d0_2 = d0_3;
    }
    const auto got = polar(u32(s16(d0_2)) << 8, byte(0xA0U));
    const auto d0_4 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_4);
    lng(0x34U, d1);
    set(0xB0C2CU);
}

// P1 0x0B0C2C..0x0B0C89, state
void CampaignActor::f_0B0C2C() {
    advance();
    tick();
    if (u16(u32(strike(0xB3118U).hit_class)) != 0U) {
        free_children();
        set(0x5066U);
        sound(0x109FU);
    }
    if (r8(lng(0xCU) + 0x5FU) != 0U) {
        free_children();
        set(0x5066U);
    }
    if (!f_0B25E8()) return;
    leave_with_children();
}

// P1 0x0B0C8A..0x0B0C9D, state
void CampaignActor::f_0B0C8A() {
    anim(0xB4934U, 0x100U);
    f_0B0CC2();
}

// P1 0x0B0C9E..0x0B0CB1, state
void CampaignActor::f_0B0C9E() {
    anim(0xB49DAU, 0x100U);
    f_0B0CC2();
}

// P1 0x0B0CC2..0x0B0CED, routine
void CampaignActor::f_0B0CC2() {
    release_palettes();
    palette(0x202U, 0U);
    const auto a0 = lng(0xCU);
    lng(0x30U, r32(a0 + 0x30U));
    lng(0x34U, r32(a0 + 0x34U));
    set(0xB0CEEU);
}

// P1 0x0B0CEE..0x0B0D0B, state
void CampaignActor::f_0B0CEE() {
    refresh();
    if (word(0x82U) != 0U) {
        word(0x82U, word(0x82U) - 1U);
        return;
    }
    set(0xB0D0CU);
}

// P1 0x0B0D0C..0x0B0D1D, state
void CampaignActor::f_0B0D0C() {
    advance();
    tick();
    f_0B25D0();
    if (gone) return;
}

// P1 0x0B0D1E..0x0B0D7D, state
void CampaignActor::f_0B0D1E() {
    release_palettes();
    palette(0xBCU, 0U);
    word(0x64U, 0x90F0U);
    word(0x1EU, 0x90F0U);
    flash_palette(0x148U);
    f_003076(u16(0U), u16(0U));
    byte(0x9FU) = 5U;
    byte(0x9BU) = 3U;
    byte(0x5FU) = 0U;
    spawn(0xB0FAAU, 0x1DU);
    set(0xB0D7EU);
}

// P1 0x0B0D7E..0x0B0DA5, state
void CampaignActor::f_0B0D7E() {
    byte(0xA1U) = 0U;
    w8(r32(lng(0xCU) + 0xCU) + 0xA1U, byte(0xA1U));
    anim(0xB3A3CU, 0x100U);
    set(0xB0DA6U);
    f_0B0DA6();
}

// P1 0x0B0DA6..0x0B0DDD, state
void CampaignActor::f_0B0DA6() {
    refresh();
    f_0B1F34();
    if (f_0B2458()) set(0xB0DDEU);
    if (r8(r32(lng(0xCU) + 0xCU) + 0x9BU) != 0x7FU) return;
    byte(0x9BU) = 0x7FU;
    leave();
}

// P1 0x0B0DDE..0x0B0DF3, state
void CampaignActor::f_0B0DDE() {
    anim(0xB42B6U, 0x100U);
    set(0xB0DF4U);
    f_0B0DF4();
}

// P1 0x0B0DF4..0x0B0E25, state
void CampaignActor::f_0B0DF4() {
    refresh();
    if (f_0B1F34()) set(0xB0E26U);
    w8(r32(lng(0xCU) + 0xCU) + 0xA1U, byte(0xA1U));
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B0E26..0x0B0E71, state
void CampaignActor::f_0B0E26() {
    if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) != 0U) {
        word(0x82U, u16(difficulty(0xF1D7AU)));
    } else {
        word(0x82U, u16(difficulty(0xF1D68U)));
    }
    anim(0xB443EU, 0x100U);
    set(0xB0E72U);
    f_0B0E72();
}

// P1 0x0B0E72..0x0B0ED5, state
void CampaignActor::f_0B0E72() {
    word(0x84U, 0xE06FU);
    refresh();
    if (f_0B1F34()) {
        const auto v = u32(word(0x82U));
        word(0x82U, v - 1U);
        if (u16(v) != 1U) {
            anim(0xB4442U, 0x100U);
        } else {
            set(0xB0ED6U);
        }
    }
    if (!f_0B1CA0()) {
        w8(r32(lng(0xCU) + 0xCU) + 0xA1U, byte(0xA1U));
        return;
    }
    stop_sound(0x10EFU);
    set(0xB0F56U);
    byte(0x5FU) = 0xFFU;
    w8(r32(lng(0xCU) + 0xCU) + 0xA1U, byte(0xA1U));
}

// P1 0x0B0ED6..0x0B0EF1, state
void CampaignActor::f_0B0ED6() {
    anim(0xB44D4U, 0x100U);
    word(0x82U, 0x10U);
    set(0xB0EF2U);
    f_0B0EF2();
}

// P1 0x0B0EF2..0x0B0F55, state
void CampaignActor::f_0B0EF2() {
    word(0x84U, 0xE06FU);
    refresh();
    if (f_0B1F34()) {
        const auto v = u32(word(0x82U));
        word(0x82U, v - 1U);
        if (u16(v) != 1U) {
            anim(0xB44D8U, 0x100U);
        } else {
            set(0xB0F56U);
        }
    }
    if (!f_0B1CA0()) {
        w8(r32(lng(0xCU) + 0xCU) + 0xA1U, byte(0xA1U));
        return;
    }
    stop_sound(0x10EFU);
    set(0xB0F56U);
    byte(0x5FU) = 0xFFU;
    w8(r32(lng(0xCU) + 0xCU) + 0xA1U, byte(0xA1U));
}

// P1 0x0B0F56..0x0B0F6B, state
void CampaignActor::f_0B0F56() {
    anim(0xB437AU, 0x100U);
    set(0xB0F6CU);
    f_0B0F6C();
}

// P1 0x0B0F6C..0x0B0FA9, state
void CampaignActor::f_0B0F6C() {
    refresh();
    if (f_0B1F34()) {
        w8(r32(lng(0xCU) + 0xCU) + 0x9CU, 0U);
        set(0xB0D7EU);
    }
    w8(r32(lng(0xCU) + 0xCU) + 0xA1U, byte(0xA1U));
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
}

// P1 0x0B0FAA..0x0B0FCD, state
void CampaignActor::f_0B0FAA() {
    f_003076(u16(0U), u16(0U));
    anim(0xB3230U, 0x100U);
    set(0xB0FCEU);
    f_0B0FCE();
}

// P1 0x0B0FCE..0x0B1039, state
void CampaignActor::f_0B0FCE() {
    refresh();
    if (r8(r32(r32(lng(0xCU) + 0xCU) + 0xCU) + 0x9BU) != 7U) {
        free_terrain_slot();
    } else {
        const auto a0 = lng(0xCU);
        if (r8(a0 + 0x5FU) != 0U) {
            free_terrain_slot();
            leave();
            return;
        }
        terrain_slot(0xB2FC4U, 0U, u16(s8(r8(a0 + 0x9DU))));
    }
    if (r8(lng(0xCU) + 0x9BU) != 0x7FU) return;
    leave();
}

// P1 0x0B103A..0x0B1085, state
void CampaignActor::f_0B103A() {
    release_palettes();
    palette(0xBDU, 0U);
    word(0x64U, 0xE06FU);
    word(0x1EU, 0xE06FU);
    anim(0xB46E8U, 0x100U);
    lng(0x30U, 0xFFFF2000U);
    lng(0x34U, 0U);
    byte(0x9DU) = 0U;
    set(0xB1086U);
}

// P1 0x0B1086..0x0B10C3, state
void CampaignActor::f_0B1086() {
    const auto a0 = lng(0xCU);
    word(0x1EU, r16(a0 + 0x84U));
    w16(a0 + 0x84U, r16(a0 + 0x84U) - 1U);
    advance();
    if (tick()) {
        leave();
        return;
    }
    if (byte(0x9DU) != 0U) {
        f_0B25D0();
        if (gone) return;
        return;
    }
    strike(0xB30F8U);
    f_0B25D0();
    if (gone) return;
}

// P1 0x0B10C4..0x0B110F, state
void CampaignActor::f_0B10C4() {
    release_palettes();
    palette(0xBDU, 0U);
    word(0x64U, 0xE06FU);
    word(0x1EU, 0xE06FU);
    anim(0xB462EU, 0x100U);
    lng(0x30U, 0xFFF60000U);
    lng(0x34U, 0U);
    byte(0x9DU) = 0U;
    set(0xB1110U);
}

// P1 0x0B1110..0x0B114D, state
void CampaignActor::f_0B1110() {
    const auto a0 = lng(0xCU);
    word(0x1EU, r16(a0 + 0x84U));
    w16(a0 + 0x84U, r16(a0 + 0x84U) - 1U);
    advance();
    if (tick()) {
        leave();
        return;
    }
    if (byte(0x9DU) != 0U) {
        f_0B25D0();
        if (gone) return;
        return;
    }
    strike(0xB30E8U);
    f_0B25D0();
    if (gone) return;
}

// P1 0x0B11E0..0x0B1291, state
void CampaignActor::f_0B11E0() {
    word(0x86U, word(0x1EU));
    advance();
    const auto kept = lng(0x3CU);
    const auto kept_2 = lng(0x40U);
    f_0B1494();
    tick();
    word(0x82U, word(0x82U) + word(0x94U));
    if (sword(0x82U) >= 0x1200) {
        word(0x82U, word(0x82U) - 0x1200U);
        const auto a0 = u32(spawn(0xB1438U, 0x2CU).a0);
        place(a0, 0U, 0U);
    }
    if (word(0x84U) != 0U) {
        word(0x84U, word(0x84U) - 1U);
    } else {
        if (u16(u32(strike(0xB30E8U).hit_class)) != 0U) {
            set(0x507EU);
            sound(0x1021U);
        }
    }
    if ((r8(lng(0xCU) + 0x5FU) & 2U) != 0U) set(0x507EU);
    if (!f_0B25E8()) {
        lng(0x40U, kept_2);
        lng(0x3CU, kept);
        return;
    }
    lng(0x40U, kept_2);
    lng(0x3CU, kept);
    leave();
}

// P1 0x0B12A0..0x0B135F, state
void CampaignActor::f_0B12A0() {
    release_palettes();
    palette(0xBDU, 0U);
    anim(0xB56AAU, 0x100U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    const u32 d0 = f_0B14DA(word(0x70U), word(0x72U), 0x1000000U);
    u16 d0_3{};
    if (r8(lng(0xCU) + 0xA2U) != 0U) {
        const auto d0_2 = u16(difficulty(0xF1A6EU));
        d0_3 = d0_2;
    } else {
        const auto d0_4 = u16(difficulty(0xF1A2CU));
        d0_3 = d0_4;
    }
    const u32 d0_5 = f_0B2A16(d0, u32(s16(d0_3)) << 8);
    const auto got = f_0730A4(u16(word(0x70U) - word(0x3CU)), u16(0x120U - word(0x40U)), d0_5, byte(0xA0U));
    const u32 d0_6 = got.d0;
    const u32 d1 = got.d1;
    const u32 d2 = got.d2;
    const u32 d3 = got.d3;
    lng(0x30U, d0_6);
    lng(0x34U, d1);
    lng(0x74U, d2);
    lng(0x78U, d3);
    word(0x94U, 0U);
    word(0x82U, 0U);
    set(0xB1360U);
}

// P1 0x0B1360..0x0B1381, state
void CampaignActor::f_0B1360() {
    if (s32(lng(0x30U)) < 0) {
        lng(0x30U, lng(0x30U) + lng(0x74U));
        f_0B1382();
        return;
    }
    lng(0x30U, 0U);
    lng(0x74U, 0U);
    set(0xB1382U);
    f_0B1382();
}

// P1 0x0B1382..0x0B1437, state
void CampaignActor::f_0B1382() {
    word(0x86U, word(0x1EU));
    lng(0x34U, lng(0x34U) + lng(0x78U));
    const u16 d0 = f_2E05A0(u16(s32(lng(0x30U)) >> 8), u16(s32(lng(0x34U)) >> 8));
    word(0x94U, word(0x94U) + d0);
    advance();
    tick();
    if (sword(0x94U) >= 0x1200) {
        word(0x94U, word(0x94U) - 0x1200U);
        const auto a0 = u32(spawn(0xB1438U, 0x2CU).a0);
        place(a0, 0U, 0U);
    }
    if (word(0x84U) != 0U) {
        word(0x84U, word(0x84U) - 1U);
    } else {
        if (u16(u32(strike(0xB30E8U).hit_class)) != 0U) {
            set(0x507EU);
            sound(0x1021U);
        }
    }
    if ((r8(lng(0xCU) + 0x5FU) & 2U) != 0U) set(0x507EU);
    if (!f_0B25E8()) return;
    leave();
}

// P1 0x0B1438..0x0B1469, state
void CampaignActor::f_0B1438() {
    release_palettes();
    palette(0xBDU, 0U);
    anim(0xB56CEU, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    set(0xB146AU);
    f_0B146A();
}

// P1 0x0B146A..0x0B1493, state
void CampaignActor::f_0B146A() {
    const auto a0 = lng(0xCU);
    w16(a0 + 0x86U, r16(a0 + 0x86U) - 1U);
    word(0x1EU, r16(a0 + 0x86U));
    refresh();
    if (tick()) {
        leave();
        return;
    }
    f_0B25D0();
    if (gone) return;
}

// P1 0x0B1494..0x0B14D9, routine
void CampaignActor::f_0B1494() {
    lng(0x8CU, lng(0x8CU) + lng(0x30U));
    const auto d0 = lng(0x8CU);
    const u32 d0_2 = f_0B2A8E(s32(d0) >= 0 ? d0 : 0U - d0, u32(s32(u32(word(0x8AU)) << 16) >> 1));
    const u32 d1 = 0x10000U - d0_2;
    const u32 d0_3 = f_0B2A16(d1, d1);
    const u32 d0_4 = f_0B2A16(0x200000U, 0x10000U - d0_3);
    lng(0x40U, lng(0x40U) + d0_4);
}

// P1 0x0B14DA..0x0B14F5, routine
u32 CampaignActor::f_0B14DA(u16 d0, u16 d1, u32 d2) {
    const u16 d0_2 = f_2E05A0(u16(d0 - word(0x3CU)), u16(d1 - word(0x40U)));
    return f_0B2DA8(u32(d0_2) << 16, d2);
}

// P1 0x0B14F6..0x0B1515, animation callback
void CampaignActor::f_0B14F6() {
    const auto a0 = u32(spawn(0xB103AU, 0x1DU).a0);
    place(a0, 0xFFC8U, 0xFFBCU);
}

// P1 0x0B1516..0x0B1535, animation callback
void CampaignActor::f_0B1516() {
    const auto a0 = u32(spawn(0xB10C4U, 0x1DU).a0);
    place(a0, 0xFFCCU, 0xFFBCU);
}

// P1 0x0B1536..0x0B1595, animation callback
void CampaignActor::f_0B1536() {
    if (word(0x84U) != 0U) return;
    sound(0x1065U);
    const auto a0 = u32(spawn(0xB12A0U, 0x1DU).a0);
    w16(a0 + 0x8AU, word(0x8AU));
    w8(a0 + 0xA0U, byte(0xA0U));
    w32(a0 + 0x6CU, lng(0x6CU));
    w16(a0 + 0x70U, word(0x70U));
    w16(a0 + 0x72U, word(0x72U));
    const auto v = u16((byte(0x98U) >> 1) << 2);
    place(a0, r16(s16(v) + 0xB1596U), r16(s16(v) + 0xB1598U));
}

// P1 0x0B15AA..0x0B15D3, state
void CampaignActor::f_0B15AA() {
    f_003076(u16(0U), u16(0xFFD0U));
    byte(0x9FU) = 6U;
    byte(0x9BU) = 3U;
    byte(0x5FU) = 0U;
    word(0x84U, 0U);
    set(0xB15D4U);
}

// P1 0x0B15D4..0x0B15D9, state
void CampaignActor::f_0B15D4() {
    set(0xB15DAU);
    f_0B15DA();
}

// P1 0x0B15DA..0x0B160F, state
void CampaignActor::f_0B15DA() {
    refresh();
    if (f_0B2458()) set(0xB1610U);
    if (word(0x84U) == 0U) byte(0x9DU) = 0U;
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    leave();
}

// P1 0x0B1610..0x0B175D, state
void CampaignActor::f_0B1610() {
    byte(0xA2U) = r8(r32(lng(0xCU) + 0xCU) + 0xA2U);
    u16 d0_2{};
    if (byte(0xA2U) != 0U) {
        if (!f_0B22DC()) {
            word(0x86U, u16(difficulty(0xF16ECU)));
            word(0x80U, u16(difficulty(0xF1720U)));
            const auto d0 = u16(difficulty(0xF17A6U));
            d0_2 = d0;
        } else {
            word(0x86U, u16(difficulty(0xF13BEU)));
            word(0x80U, u16(difficulty(0xF13F2U)));
            const auto d0_3 = u16(difficulty(0xF1478U));
            d0_2 = d0_3;
        }
    } else {
        u16 d0_5{};
        if (!f_0B22DC()) {
            word(0x86U, u16(difficulty(0xF16DAU)));
            word(0x80U, u16(difficulty(0xF16FEU)));
            const auto d0_4 = u16(difficulty(0xF1784U));
            d0_5 = d0_4;
        } else {
            word(0x86U, u16(difficulty(0xF13ACU)));
            word(0x80U, u16(difficulty(0xF13D0U)));
            const auto d0_6 = u16(difficulty(0xF1456U));
            d0_5 = d0_6;
        }
        d0_2 = d0_5;
    }
    u16 d7 = d0_2;
    auto d6 = u16(0U);
    while (ok) {
        if (sword(0x84U) >= sword(0x80U)) break;
        const auto got = spawn(0xB17D0U, 0x1DU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) {
            const auto v = r16(lng(0xCU) + 0x96U);
            word(0x96U, v);
            const auto v_2 = u16(v << 2);
            place(a0, r16(s16(v_2) + 0xB3128U), r16(s16(v_2) + 0xB312AU));
            w16(a0 + 0x84U, d6);
            word(0x84U, word(0x84U) + 1U);
        }
        if (s16(d7 - 1U) < 0) break;
        d7 = u16(d7 - 1U);
        d6 = u16(d6 + 1U);
    }
    set(0xB175EU);
    f_0B175E();
}

// P1 0x0B175E..0x0B17A7, state
void CampaignActor::f_0B175E() {
    refresh();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        w8(r32(lng(0xCU) + 0xCU) + 0x9CU, 0U);
        set(0xB15D4U);
    }
    if (word(0x84U) == 0U) byte(0x9DU) = 0U;
    if (!f_0B1CA0()) return;
    byte(0x5FU) = 0xFFU;
    leave();
}

// P1 0x0B17D0..0x0B1861, state
void CampaignActor::f_0B17D0() {
    release_palettes();
    palette(0xBBU, 0U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0xB450EU, 0x100U);
    const auto v = u16(word(0x84U) << 3);
    lng(0x30U, r32(s16(v) + 0xB17A8U));
    lng(0x34U, 0U);
    lng(0x28U, lng(0x28U) + r32(s16(v) + 0xB17ACU));
    if (!f_0B22DC()) {
        word(0x4EU, u16(difficulty(0xF1742U)));
    } else {
        word(0x4EU, u16(difficulty(0xF1414U)));
    }
    lng(0x50U, 0xB30CCU);
    byte(0x14U) |= 0x40U;
    set(0xB1862U);
}

// P1 0x0B1862..0x0B18AB, state
void CampaignActor::f_0B1862() {
    lng(0x34U, lng(0x34U) + 0x4000U);
    lng(0x30U, lng(0x30U) - (s32(lng(0x30U)) >> 8));
    advance();
    tick();
    if (sword(0x40U) >= 0x1E0) set(0xB18ACU);
    f_0B1B5E();
    if (!f_0B25E8()) return;
    const auto a0 = lng(0xCU);
    w16(a0 + 0x84U, r16(a0 + 0x84U) - 1U);
    leave();
}

// P1 0x0B18AC..0x0B196D, state
void CampaignActor::f_0B18AC() {
    if (r8(lng(0xCU) + 0xA2U) != 0U) {
        if (!f_0B22DC()) {
            word(0x86U, u16(difficulty(0xF18E2U)));
            word(0x82U, u16(difficulty(0xF17DAU)));
        } else {
            word(0x86U, u16(difficulty(0xF15B4U)));
            word(0x82U, u16(difficulty(0xF14ACU)));
        }
    } else {
        if (!f_0B22DC()) {
            word(0x86U, u16(difficulty(0xF1880U)));
            word(0x82U, u16(difficulty(0xF17C8U)));
        } else {
            word(0x86U, u16(difficulty(0xF1552U)));
            word(0x82U, u16(difficulty(0xF149AU)));
        }
    }
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    byte(0x5EU) = 0U;
    byte(0x14U) &= 0xBFU;
    set(0xB196EU);
    f_0B196E();
}

// P1 0x0B196E..0x0B1B5D, state
void CampaignActor::f_0B196E() {
    advance();
    if (word(0x82U) != 0U) {
        if (word(0x86U) != 0U) {
            word(0x86U, word(0x86U) - 1U);
            if (byte(0x5EU) != 0U && (lng(0x30U) != 0U || lng(0x34U) != 0U) && (sword(0x3CU) <= 0x10 || sword(0x3CU) >= 0x120 || sword(0x40U) <= 0x138 || sword(0x40U) >= 0x1E8)) {
                word(0x86U, 0xFFFFU);
            }
        } else {
            byte(0x5EU) = u8(byte(0x5EU) + 1U);
            const u32 v = byte(0x5EU) & 1U;
            byte(0x5EU) = u8(v);
            if (u8(v) != 0U) {
                if (r8(lng(0xCU) + 0xA2U) != 0U) {
                    if (!f_0B22DC()) {
                        word(0x86U, u16(difficulty(0xF19A6U)));
                        word(0x8CU, u16(difficulty(0xF1836U)));
                    } else {
                        word(0x86U, u16(difficulty(0xF1678U)));
                        word(0x8CU, u16(difficulty(0xF1508U)));
                    }
                } else {
                    if (!f_0B22DC()) {
                        word(0x86U, u16(difficulty(0xF1944U)));
                        word(0x8CU, u16(difficulty(0xF17ECU)));
                    } else {
                        word(0x86U, u16(difficulty(0xF1616U)));
                        word(0x8CU, u16(difficulty(0xF14BEU)));
                    }
                }
                const u32 a0 = f_0034B0().a0;
                const auto kept = r32(a0 + 0x40U);
                w16(a0 + 0x40U, r16(a0 + 0x40U) + 0x10U);
                const auto d0 = u8(f_003594(a0));
                w32(a0 + 0x40U, kept);
                const auto got = polar(u32(sword(0x8CU)) << 8, d0);
                const auto d0_2 = u32(got.x);
                const auto d1 = u32(got.y);
                lng(0x30U, d0_2);
                lng(0x34U, d1);
                word(0x82U, word(0x82U) - 1U);
            } else {
                if (r8(lng(0xCU) + 0xA2U) != 0U) {
                    if (!f_0B22DC()) {
                        word(0x86U, u16(difficulty(0xF18E2U)));
                    } else {
                        word(0x86U, u16(difficulty(0xF15B4U)));
                    }
                } else {
                    if (!f_0B22DC()) {
                        word(0x86U, u16(difficulty(0xF1880U)));
                    } else {
                        word(0x86U, u16(difficulty(0xF1552U)));
                    }
                }
                lng(0x30U, 0U);
                lng(0x34U, 0U);
            }
        }
    }
    tick();
    f_0B1B5E();
    if (!f_0B25E8()) return;
    const auto a0_2 = lng(0xCU);
    w16(a0_2 + 0x84U, r16(a0_2 + 0x84U) - 1U);
    leave();
}

// P1 0x0B1B5E..0x0B1BC3, routine
void CampaignActor::f_0B1B5E() {
    const auto d0 = u32(strike(0xB3108U).hit_class);
    const auto a0 = lng(0xCU);
    if (u16(d0) != 0U || r8(a0 + 0x5FU) != 0U || r8(a0 + 0x9DU) != 0U) {
        w8(lng(0xCU) + 0x9DU, 0xFFU);
    } else {
        if (!hurt()) return;
        if (!bit(0x14U, 7U)) {
            byte(0x58U) = 0U;
            return;
        }
    }
    const auto a0_2 = lng(0xCU);
    w16(a0_2 + 0x84U, r16(a0_2 + 0x84U) - 1U);
    sound(0x1022U);
    set(0x5066U);
}

// P1 0x0B1BC4..0x0B1C0B, routine
void CampaignActor::f_0B1BC4() {
    const auto d0 = lng(0x60U);
    const u32 d0_2 = !bit(0x5EU, 0U) ? d0 : d0 + d0;
    const u32 d1 = d0_2 >> 3;
    if (sword(0x3CU) <= sword(0x88U)) {
        lng(0x30U, lng(0x30U) + d1);
        if (s32(d0_2) >= s32(lng(0x30U))) return;
        lng(0x30U, d0_2);
        return;
    }
    const u32 d0_3 = 0U - d0_2;
    lng(0x30U, lng(0x30U) - d1);
    if (s32(d0_3) > s32(lng(0x30U))) lng(0x30U, d0_3);
}

// P1 0x0B1C0C..0x0B1C47, routine
void CampaignActor::f_0B1C0C() {
    const auto d0 = lng(0x60U);
    const u32 d1 = d0 >> 3;
    if (sword(0x28U) <= sword(0x88U)) {
        lng(0x30U, lng(0x30U) + d1);
        if (s32(d0) >= s32(lng(0x30U))) return;
        lng(0x30U, d0);
        return;
    }
    const u32 d0_2 = 0U - d0;
    lng(0x30U, lng(0x30U) - d1);
    if (s32(d0_2) > s32(lng(0x30U))) lng(0x30U, d0_2);
}

// P1 0x0B1C48..0x0B1C6D, routine
void CampaignActor::f_0B1C48() {
    const auto d0 = u16(difficulty(0xF0F98U));
    if (s16(d0) >= sword(0x4EU)) {
        byte(0xA2U) = 1U;
        return;
    }
    byte(0xA2U) = 0U;
}

// P1 0x0B1C6E..0x0B1C9F, routine
bool CampaignActor::f_0B1C6E() {
    bool carry{};
    if (r8(r32(lng(0xCU) + 0xCU) + 0xA2U) != 0U) {
        byte(0xA2U) = 1U;
        carry = true;
    } else {
        byte(0xA2U) = 0U;
        carry = false;
    }
    return carry;
}

// P1 0x0B1CA0..0x0B1CBD, routine
bool CampaignActor::f_0B1CA0() {
    return r8(r32(lng(0xCU) + 0xCU) + 0x5FU) != 0U ? true : false;
}

// P1 0x0B1CBE..0x0B1CCF, routine
bool CampaignActor::f_0B1CBE() {
    const auto v = u32(byte(0x98U));
    if (u8(v) == byte(0x9AU)) return true;
    if (s8(v) >= s8(byte(0x9AU))) {
        byte(0x98U) = u8(byte(0x98U) - 1U);
        return false;
    }
    byte(0x98U) = u8(byte(0x98U) + 1U);
    return false;
}

// P1 0x0B1CEE..0x0B1D41, routine
void CampaignActor::f_0B1CEE() {
    u32 kept{};
    u32 kept_2{};
    u16 v{};
    u16 v_2{};
    u32 a0{};
    u16 v_3{};
    bool minus{};
    u16 d0{};
    u16 d0_2{};
    u16 v_4{};
    bool carry{};
    u32 a1{};
    u16 d1{};
    u32 kept_3{};
    u32 kept_4{};
    u8 d0_3{};
    u8 v_5{};
    u16 d1_2{};
    u16 v_6{};
    kept = lng(0x3CU);
    kept_2 = lng(0x40U);
    v = r16(lng(0xCU) + 0x96U);
    word(0x96U, v);
    v_2 = u16(v << 2);
    word(0x3CU, word(0x3CU) + r16(s16(v_2) + 0xB3128U));
    word(0x40U, word(0x40U) + r16(s16(v_2) + 0xB312AU));
    a0 = lng(0x6CU);
    if (byte(0x9BU) != 0U) {
        v_3 = u16(word(0x3CU) - r16(a0 + 0x3CU));
        minus = s16(v_3) < 0;
        d0 = v_3;
    } else {
        d0_2 = u16(random(0xA0U));
        v_4 = u16(word(0x3CU) - (d0_2 + 0x10U));
        minus = s16(v_4) < 0;
        d0 = v_4;
    }
    carry = f_0B1C6E();
    a1 = !carry ? 0xB1E70U : 0xB1E80U;
    d1 = u16(0U);
    while (ok) {
        if (s16(!minus ? d0 : 0U - d0) > s16(r16(a1 + s16(d1)))) {
            if (r16(a1 + s16(d1)) == 0xFFU) break;
            d1 = u16(d1 + 4U);
            continue;
        }
        word(0x70U, r16(a1 + 2U + s16(d1)));
    at_0B1D94:
        word(0x70U, word(0x3CU) - word(0x70U));
        word(0x72U, 0x120U);
        kept_3 = r32(a0 + 0x40U);
        kept_4 = r32(a0 + 0x3CU);
        w32(a0 + 0x3CU, (u32(word(0x70U)) << 16) & 0xFFFF0000U);
        w32(a0 + 0x40U, 0x1200000U);
        d0_3 = u8(f_003594(a0));
        w32(a0 + 0x3CU, kept_4);
        w32(a0 + 0x40U, kept_3);
        v_5 = u8(0U - d0_3);
        byte(0xA0U) = v_5;
        d1_2 = u16(0U);
        while (ok) {
            if (v_5 <= s16(r16(0xB1E1CU + s16(d1_2)))) break;
            d1_2 = u16(d1_2 + 4U);
        }
        byte(0x9AU) = u8(r16(0xB1E1CU + 2U + s16(d1_2)));
        v_6 = u16(word(0x3CU) - word(0x70U));
        word(0x8AU, s16(v_6) >= 0 ? v_6 : 0U - v_6);
        lng(0x40U, kept_2);
        lng(0x3CU, kept);
        return;
    }
    word(0x70U, r16(a1 + 2U + s16(d1)));
    goto at_0B1D94;
}

// P1 0x0B1EA0..0x0B1F0F, routine
void CampaignActor::f_0B1EA0() {
    const auto kept = lng(0x3CU);
    const auto kept_2 = lng(0x40U);
    const auto v = r16(lng(0xCU) + 0x96U);
    word(0x96U, v);
    const auto v_2 = u16(v << 2);
    word(0x3CU, word(0x3CU) + r16(s16(v_2) + 0xB3128U));
    word(0x40U, word(0x40U) + r16(s16(v_2) + 0xB312AU));
    const auto a0 = lng(0x6CU);
    const auto kept_3 = r32(a0 + 0x40U);
    w16(a0 + 0x40U, r16(a0 + 0x40U) + 0x18U);
    const u16 d0 = f_003594(a0);
    w32(a0 + 0x40U, kept_3);
    auto d1 = u16(0U);
    while (ok) {
        if (s16(d0) <= s16(r16(0xB1F10U + s16(d1)))) break;
        d1 = u16(d1 + 4U);
    }
    byte(0x9AU) = u8(r16(0xB1F10U + 2U + s16(d1)));
    lng(0x40U, kept_2);
    lng(0x3CU, kept);
}

// P1 0x0B1F34..0x0B1F39, routine
bool CampaignActor::f_0B1F34() {
    f_002DD6();
    return f_0B1F3A();
}

// P1 0x0B1F3A..0x0B1F8D, routine
bool CampaignActor::f_0B1F3A() {
    const auto kept = lng(0x3CU);
    const auto kept_2 = lng(0x40U);
    const auto v = r16(lng(0xCU) + 0x96U);
    word(0x96U, v);
    const auto v_2 = u16(v << 2);
    word(0x3CU, word(0x3CU) + r16(s16(v_2) + 0xB3128U));
    word(0x40U, word(0x40U) + r16(s16(v_2) + 0xB312AU));
    bool carry{};
    if (!tick()) {
        lng(0x40U, kept_2);
        lng(0x3CU, kept);
        carry = false;
    } else {
        lng(0x40U, kept_2);
        lng(0x3CU, kept);
        carry = true;
    }
    return carry;
}

// P1 0x0B1F8E..0x0B21A9, routine
bool CampaignActor::f_0B1F8E() {
    if (byte(0x9CU) != 0U) return false;
    if (f_0034B0().carry) return false;
    if (word(0x82U) != 0U) {
        word(0x82U, word(0x82U) - 1U);
        return false;
    }
    word(0x82U, word(0x7EU));
    if (byte(0x9FU) != 0U) {
        byte(0x9FU) = 0U;
        byte(0x9BU) = 3U;
        byte(0x9CU) = 0xFFU;
        return false;
    }
    const u32 a0 = f_0034B0().a0;
    lng(0x6CU, a0);
    u8 d0_13{};
    if (s16(word(0x3CU) - 0x40U) > s16(r16(a0 + 0x3CU))) {
        u16 d0_2{};
        if (a0 != 0x101494U) {
            if (f_0D4320(u8(1U)).d0 != 0U) {
                if (byte(0xA2U) != 0U) {
                    const auto d0 = u16(difficulty(0xF10F2U));
                    d0_2 = d0;
                } else {
                    const auto d0_3 = u16(difficulty(0xF10A8U));
                    d0_2 = d0_3;
                }
            } else {
                u16 d0_5{};
                if (byte(0xA2U) != 0U) {
                    const auto d0_4 = u16(difficulty(0xF1186U));
                    d0_5 = d0_4;
                } else {
                    const auto d0_6 = u16(difficulty(0xF113CU));
                    d0_5 = d0_6;
                }
                d0_2 = d0_5;
            }
        } else {
            u16 d0_8{};
            if (f_0D4320(u8(0U)).d0 != 0U) {
                if (byte(0xA2U) != 0U) {
                    const auto d0_7 = u16(difficulty(0xF10F2U));
                    d0_8 = d0_7;
                } else {
                    const auto d0_9 = u16(difficulty(0xF10A8U));
                    d0_8 = d0_9;
                }
            } else {
                u16 d0_11{};
                if (byte(0xA2U) != 0U) {
                    const auto d0_10 = u16(difficulty(0xF1186U));
                    d0_11 = d0_10;
                } else {
                    const auto d0_12 = u16(difficulty(0xF113CU));
                    d0_11 = d0_12;
                }
                d0_8 = d0_11;
            }
            d0_2 = d0_8;
        }
        const auto v = u32(r8(s16(s16(d0_2) < 8 ? d0_2 : 0U) + 0xB21AAU));
        if (u8(v) != 4U) {
            d0_13 = u8(v);
        } else {
            byte(0x9EU) |= 0x80U;
            byte(0x9EU) |= 0x10U;
            d0_13 = u8(v);
        }
    } else {
        d0_13 = u8(s16(word(0x40U) + 0x60U) > s16(r16(a0 + 0x40U)) ? 4U : 5U);
    }
    if (d0_13 == 7U) {
        if (f_0B22DC()) return false;
    }
    if (d0_13 == 4U) {
        byte(0x9FU) = 1U;
        if (byte(0xA2U) != 0U) {
            word(0x26U, u16(difficulty(0xF130AU)));
        } else {
            word(0x26U, u16(difficulty(0xF12F8U)));
        }
        word(0x7CU, word(0x26U));
    }
    byte(0x9BU) = d0_13;
    byte(0x9CU) = 0xFFU;
    if (d0_13 == 8U) {
        byte(0x9CU) = 0U;
        return true;
    }
    if (d0_13 != 4U) return false;
    byte(0x9EU) |= 0x10U;
    byte(0x9CU) = 0U;
    return true;
}

// P1 0x0B21B2..0x0B22DB, routine
void CampaignActor::f_0B21B2() {
    if (!bit(0x9EU, 3U)) return;
    if (f_0D4320(u8(lng(0x6CU) != 0x101494U ? 1U : 0U)).d0 != 0U) {
        u16 d0_2{};
        if (byte(0xA2U) != 0U) {
            const auto d0 = u16(difficulty(0xF121AU));
            d0_2 = d0;
        } else {
            const auto d0_3 = u16(difficulty(0xF11D0U));
            d0_2 = d0_3;
        }
        const auto v = u32(r8(s16(s16(d0_2) < 8 ? d0_2 : 0U) + 0xB21AAU));
        const auto d0_4 = u8(u8(v) != 4U ? u32(u8(v)) : 7U);
        const auto d0_5 = u8(d0_4 != 8U ? u32(d0_4) : 7U);
        if (d0_5 == 7U) {
            byte(0x9EU) |= 0x40U;
            return;
        }
        byte(0x9BU) = d0_5;
        byte(0x9CU) = 0xFFU;
        return;
    }
    u16 d0_7{};
    if (byte(0xA2U) != 0U) {
        const auto d0_6 = u16(difficulty(0xF12AEU));
        d0_7 = d0_6;
    } else {
        const auto d0_8 = u16(difficulty(0xF1264U));
        d0_7 = d0_8;
    }
    const auto v_2 = u32(r8(s16(s16(d0_7) < 8 ? d0_7 : 0U) + 0xB21AAU));
    const auto d0_9 = u8(u8(v_2) != 4U ? u32(u8(v_2)) : 7U);
    const auto d0_10 = u8(d0_9 != 8U ? u32(d0_9) : 7U);
    if (d0_10 != 7U) {
        byte(0x9BU) = d0_10;
        byte(0x9CU) = 0xFFU;
    } else {
        if (!f_0B22DC()) byte(0x9EU) |= 0x40U;
    }
}

// P1 0x0B22DC..0x0B2329, routine
bool CampaignActor::f_0B22DC() {
    if (f_0032A8(u8(0U)).carry) {
        if (f_0D4320(u8(0U)).d0 != 0U) return true;
    }
    if (!f_0032A8(u8(1U)).carry) return false;
    if (f_0D4320(u8(1U)).d0 == 0U) return false;
    return true;
}

// P1 0x0B232A..0x0B2371, routine
bool CampaignActor::f_0B232A() {
    const auto a0 = lng(0xCU);
    lng(0x6CU, r32(a0 + 0x6CU));
    if (r8(a0 + 0x9CU) != 0xFFU) return false;
    if (byte(0x9FU) != 0U) {
        if (byte(0x9FU) == 1U) {
            if (r8(a0 + 0x9BU) == 3U && byte(0x9BU) != 3U) {
                byte(0x9BU) = r8(a0 + 0x9BU);
                return true;
            }
            if (r8(a0 + 0x9BU) != 4U || byte(0x9BU) == 4U) return false;
            byte(0x9BU) = r8(a0 + 0x9BU);
            return true;
        }
        if (byte(0x9FU) != 2U) return false;
        if (r8(a0 + 0x9BU) == 3U && byte(0x9BU) != 3U) {
            byte(0x9BU) = r8(a0 + 0x9BU);
            return true;
        }
        if (r8(a0 + 0x9BU) != 4U || byte(0x9BU) == 4U) return false;
        byte(0x9BU) = r8(a0 + 0x9BU);
        return true;
    }
    if (r8(a0 + 0x9BU) == 3U) {
        if (byte(0x9BU) != 3U) {
            w8(a0 + 0x9CU, 0x7FU);
            byte(0x9CU) = 0U;
            byte(0x9BU) = r8(a0 + 0x9BU);
            return true;
        }
        w8(a0 + 0x9CU, 0U);
    }
    if (r8(a0 + 0x9BU) != 4U) return false;
    if (byte(0x9BU) == 4U) {
        w8(a0 + 0x9CU, 0U);
        return false;
    }
    w8(a0 + 0x9CU, 0x7FU);
    byte(0x9CU) = 0U;
    byte(0x9BU) = r8(a0 + 0x9BU);
    return true;
}

// P1 0x0B2458..0x0B255D, routine
bool CampaignActor::f_0B2458() {
    const auto a0 = r32(lng(0xCU) + 0xCU);
    lng(0x6CU, r32(a0 + 0x6CU));
    if (r8(a0 + 0x9CU) != 0xFFU) return false;
    if (byte(0x9FU) == 3U) {
        if (r8(a0 + 0x9BU) == 0U) {
            w8(a0 + 0x9CU, 0x7FU);
            byte(0x9BU) = r8(a0 + 0x9BU);
            return true;
        }
        if (r8(a0 + 0x9BU) != 1U) return false;
        w8(a0 + 0x9CU, 0x7FU);
        byte(0x9BU) = r8(a0 + 0x9BU);
        return true;
    }
    if (byte(0x9FU) == 4U) {
        if (r8(a0 + 0x9BU) == 6U) {
            w8(a0 + 0x9CU, 0x7FU);
            byte(0x9BU) = r8(a0 + 0x9BU);
            return true;
        }
        if (r8(a0 + 0x9BU) != 2U) return false;
        w8(a0 + 0x9CU, 0x7FU);
        byte(0x9BU) = r8(a0 + 0x9BU);
        return true;
    }
    if (byte(0x9FU) == 5U) {
        if (r8(a0 + 0x9BU) != 7U) return false;
        w8(a0 + 0x9CU, 0x7FU);
        byte(0x9BU) = r8(a0 + 0x9BU);
        return true;
    }
    if (byte(0x9FU) != 6U) return false;
    if (r8(a0 + 0x9BU) != 5U) return false;
    w8(a0 + 0x9CU, 0x7FU);
    byte(0x9BU) = r8(a0 + 0x9BU);
    return true;
}

// P1 0x0B255E..0x0B25A3, routine
void CampaignActor::f_0B255E() {
    const auto v = word(0x96U);
    auto d0 = u16(0U);
    while (ok) {
        if (s16(v) <= s16(r16(0xB3218U + s16(d0)))) break;
        d0 = u16(d0 + 4U);
    }
    const auto d0_2 = r32(s16(r16(0xB3218U + 2U + s16(d0)) << 2) + 0xB31C8U);
    lng(0x50U, d0_2 != 0xB3018U ? d0_2 : r32(d0_2 + s16(byte(0xA1U) << 2)));
}

// P1 0x0B25A4..0x0B25CF, routine
void CampaignActor::f_0B25A4() {
    const auto v = word(0x96U);
    auto d0 = u16(0U);
    while (ok) {
        if (s16(v) <= s16(r16(0xB31D8U + s16(d0)))) break;
        d0 = u16(d0 + 4U);
    }
    terrain_slot(0xB2E8EU, 0U, r16(0xB31D8U + 2U + s16(d0)));
}

// P1 0x0B25D0..0x0B25E7, routine
void CampaignActor::f_0B25D0() {
    if (!offscreen(0xB3000U)) return;
    leave();
}

// P1 0x0B25E8..0x0B25F5, routine
bool CampaignActor::f_0B25E8() {
    return offscreen(0xB3000U);
}

// P1 0x0B260E..0x0B2621, animation callback
void CampaignActor::f_0B260E() {
    const auto a0 = u32(spawn(0xB0BB4U, 0x1DU).a0);
    f_0B2632(a0);
}

// P1 0x0B2622..0x0B2631, animation callback
void CampaignActor::f_0B2622() {
    const auto a0 = u32(spawn(0xB0B28U, 0x1DU).a0);
    f_0B2632(a0);
}

// P1 0x0B2632..0x0B266B, routine
void CampaignActor::f_0B2632(u32 a0) {
    w8(a0 + 0x98U, byte(0x98U));
    const auto v = u16(byte(0x98U) << 3);
    w8(a0 + 0xA0U, r16(s16(v) + 0xB2670U));
    place(a0, r16(s16(v) + 0xB266CU), r16(s16(v) + 0xB266EU));
    byte(0x9CU) = 0xFFU;
    sound(0x1062U);
}

// P1 0x0B274C..0x0B2757, animation callback
void CampaignActor::f_0B274C() {
    w8(lng(0xCU) + 0x5EU, r8(lng(0xCU) + 0x5EU) | 0x40U);
}

// P1 0x0B2758..0x0B2763, animation callback
void CampaignActor::f_0B2758() {
    w8(lng(0xCU) + 0x5EU, r8(lng(0xCU) + 0x5EU) & 0xBFU);
}

// P1 0x0B2764..0x0B278D, animation callback
void CampaignActor::f_0B2764() {
    if ((r8(lng(0xCU) + 0x5EU) & 4U) == 0U) return;
    spawn(0xB27B8U, 0xEU);
    w8(lng(0xCU) + 0x5EU, r8(lng(0xCU) + 0x5EU) & 0xFBU);
}

// P1 0x0B278E..0x0B27B7, animation callback
void CampaignActor::f_0B278E() {
    if ((r8(lng(0xCU) + 0x5EU) & 0x10U) == 0U) return;
    spawn(0xB288CU, 0xEU);
    w8(lng(0xCU) + 0x5EU, r8(lng(0xCU) + 0x5EU) & 0xEFU);
}

// P1 0x0B27B8..0x0B2843, state
void CampaignActor::f_0B27B8() {
    release_palettes();
    palette(0x130U, 0U);
    word(0x64U, 0xE0E4U);
    word(0x1EU, 0xE0E4U);
    f_003076(u16(0U), u16(0U));
    const auto a0 = r32(lng(0xCU) + 0xCU);
    if ((r8(a0 + 0x9EU) & 8U) == 0U) {
        anim(0xB4F06U, 0x100U);
    } else {
        if ((r8(a0 + 0x9EU) & 0x10U) != 0U) {
            anim(0xB5088U, 0x100U);
        } else {
            anim(0xB4BA0U, 0x100U);
        }
    }
    byte(0x9CU) = 0U;
    set(0xB2844U);
    f_0B2844();
}

// P1 0x0B788E..0x0B7957, state
void CampaignActor::f_0B788E() {
    release_palettes();
    word(0x64U, 0x8801U);
    word(0x1EU, 0x8801U);
    palette(0xA6U, 0U);
    flash_palette(0xAAU);
    lng(0x50U, 0xB8736U);
    anim(0xB87CCU, 0x100U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    byte(0x8AU) = 0U;
    byte(0x8BU) = 0U;
    word(0x80U, u16(random(0x30U)) + 0xB0U);
    word(0x84U, 0U);
    word(0x4EU, u16(difficulty(0xF94C6U)));
    word(0x70U, u16(difficulty(0xF954AU)));
    spawn(0xB7CAEU, 0x1DU);
    spawn(0xB7C3EU, 0x1DU);
    spawn(0xB7EF2U, 0x1DU);
    sound(0x105EU);
    set(0xB7958U);
}

// P1 0x0B7958..0x0B7A01, state
void CampaignActor::f_0B7958() {
    f_0B853A();
    collide_surface();
    tick();
    if (byte(0x5FU) == 0U) {
        if (!f_003400().carry) {
            const auto v = u32(word(0x70U));
            word(0x70U, v - 1U);
            if (u16(v) == 1U) {
                word(0x70U, u16(difficulty(0xF954AU)));
                spawn(0xB7F6EU, 0x1DU);
                const auto a0 = u32(spawn(0xB7FF2U, 0x1DU).a0);
                place(a0, 0x23U, 0x16U);
                const auto a0_2 = u32(spawn(0xB7FDCU, 0x1DU).a0);
                place(a0_2, 0x1DU, 7U);
            }
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_0B8354();
        if (gone) return;
        return;
    }
    set(0xB7A02U);
    f_0B8354();
    if (gone) return;
}

// P1 0x0B7A02..0x0B7A19, state
void CampaignActor::f_0B7A02() {
    lng(0x50U, 0U);
    byte(0x5FU) = 0xFFU;
    word(0x70U, 0U);
    set(0xB7A1AU);
    f_0B7A1A();
}

// P1 0x0B7A1A..0x0B7A93, state
void CampaignActor::f_0B7A1A() {
    if (word(0x70U) != 0U) {
        word(0x70U, word(0x70U) - 1U);
    } else {
        word(0x70U, 4U);
        const auto got = spawn(0x507EU, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) {
            const auto d0 = u8(rng());
            const auto d0_2 = u8(rng());
            const auto self = std::exchange(a, a0);
            f_003076(u16((d0 & 0x3FU) - 0x20U), u16(d0_2 & 0x1FU));
            a = self;
        }
    }
    f_0B853A();
    collide_surface();
    tick();
    if (sword(0x3CU) < 0xB0) {
        f_0B8354();
        if (gone) return;
        return;
    }
    set(0xB7A94U);
    f_0B8354();
    if (gone) return;
}

// P1 0x0B7A94..0x0B7A9F, state
void CampaignActor::f_0B7A94() {
    word(0x70U, 0x10U);
    set(0xB7AA0U);
    f_0B7AA0();
}

// P1 0x0B7AA0..0x0B7ACB, state
void CampaignActor::f_0B7AA0() {
    f_0B853A();
    collide_surface();
    tick();
    if (word(0x70U) != 0U) {
        word(0x70U, word(0x70U) - 1U);
        f_0B8354();
        if (gone) return;
        return;
    }
    set(0xB7ACCU);
    f_0B8354();
    if (gone) return;
}

// P1 0x0B7ACC..0x0B7B25, state
void CampaignActor::f_0B7ACC() {
    auto d7 = u16(5U);
    while (ok) {
        w16(u32(spawn(0xB7B3AU, 0x2CU).a0) + 0x86U, d7);
        const auto v = u16(d7 - 1U);
        if (v == 0xFFFFU) break;
        d7 = v;
    }
    const auto got = spawn(0x5096U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) {
        const auto self = std::exchange(a, a0);
        f_003076(u16(0U), u16(0xFFF8U));
        a = self;
    }
    byte(0x8BU) = 0xFFU;
    sound(0x1021U);
    set(0xB7B26U);
    f_0B7B26();
}

// P1 0x0B7B26..0x0B7B39, state
void CampaignActor::f_0B7B26() {
    lng(0x30U, lng(0x30U) - 0x10000U);
    collide_surface();
    f_0B8372();
    if (gone) return;
}

// P1 0x0B7B3A..0x0B7C19, state
void CampaignActor::f_0B7B3A() {
    release_palettes();
    f_003076(u16(0U), u16(0xFFF8U));
    if (r8(sword(0x86U) + 0xB8716U) != 0U) {
        palette(0x20BU, 0U);
    } else {
        palette(0x20AU, 0U);
    }
    const auto v = word(0x86U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xB86FAU), 0x100U);
    f_0065A2();
    lng(0x34U, 0x80000U);
    lng(0x7CU, 0xFFFFBBBCU);
    lng(0x30U, 0x20000U);
    const auto d0 = u16(rng());
    const u32 d0_2 = ((u32(d0) << 16) >> 1) & 0x38000U;
    lng(0x30U, (d0 & 1U) != 0U ? d0_2 : 0U - d0_2);
    const auto d0_3 = u16(rng());
    lng(0x34U, lng(0x34U) - (((u32(d0_3) << 16) >> 1) & 0x78000U));
    if (sword(0x34U) > 0xFB) word(0x34U, 0xFBU);
    if (s32(lng(0x7CU)) > -0x1000) lng(0x7CU, 0xFFFFF000U);
    byte(0x13U) |= 0x20U;
    set(0xB7C1AU);
    f_0B7C1A();
}

// P1 0x0B7C1A..0x0B7C3D, state
void CampaignActor::f_0B7C1A() {
    advance();
    lng(0x34U, lng(0x34U) + lng(0x7CU));
    if (tick()) {
        leave();
        return;
    }
    f_0B8354();
    if (gone) return;
}

// P1 0x0B7C3E..0x0B7C87, state
void CampaignActor::f_0B7C3E() {
    release_palettes();
    word(0x64U, 0x8801U);
    word(0x1EU, 0x8801U);
    palette(0xA6U, 0U);
    flash_palette(0xAAU);
    anim(0xB885EU, 0x100U);
    f_003076(u16(0U), u16(0U));
    set(0xB7C88U);
    f_0B7C88();
}

// P1 0x0B7C88..0x0B7CAD, state
void CampaignActor::f_0B7C88() {
    refresh();
    f_002DD6();
    tick();
    if (f_0B83BC()) {
        leave();
        return;
    }
    f_0B83A8();
    if (gone) return;
}

// P1 0x0B7CAE..0x0B7D29, state
void CampaignActor::f_0B7CAE() {
    release_palettes();
    word(0x64U, 0x8801U);
    word(0x1EU, 0x8801U);
    lng(0x50U, 0xB8742U);
    if (f_00373E()) {
        palette(0xB9U, 0U);
    } else {
        palette(0xA7U, 0U);
    }
    anim(0xB88F0U, 0x100U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    word(0x4EU, 1U);
    f_003076(u16(0U), u16(0U));
    set(0xB7D2AU);
}

// P1 0x0B7D2A..0x0B7D71, state
void CampaignActor::f_0B7D2A() {
    byte(0x88U) = r8(lng(0xCU) + 0x88U);
    refresh();
    tick();
    if (hurt()) byte(0x58U) = 0U;
    if (f_0B83BC()) {
        leave();
        return;
    }
    if (!bit(0x14U, 7U)) {
        f_0B83A8();
        if (gone) return;
        return;
    }
    set(0xB7D72U);
    f_0B83A8();
    if (gone) return;
}

// P1 0x0B7D72..0x0B7DA3, state
void CampaignActor::f_0B7D72() {
    anim(0xB89A8U, 0x100U);
    w8(lng(0xCU) + 0x8AU, 0xFFU);
    lng(0x50U, 0U);
    sound(0x103FU);
    set(0xB7DA4U);
    f_0B7DA4();
}

// P1 0x0B7DA4..0x0B7DEF, state
void CampaignActor::f_0B7DA4() {
    const auto d0 = u16(r8(lng(0xCU) + 0x88U));
    const auto kept = lng(0x2CU);
    word(0x2CU, word(0x2CU) + r16(s16(d0 + d0) + 0xB8776U));
    refresh();
    if (tick()) set(0xB7DF0U);
    lng(0x2CU, kept);
    if (f_0B83BC()) {
        leave();
        return;
    }
    f_0B83A8();
    if (gone) return;
}

// P1 0x0B7DF0..0x0B7E1D, state
void CampaignActor::f_0B7DF0() {
    anim(0xB894CU, 0x100U);
    byte(0x58U) = 0U;
    byte(0x14U) &= 0x7FU;
    word(0x4EU, 1U);
    lng(0x50U, 0xB874EU);
    set(0xB7E1EU);
    f_0B7E1E();
}

// P1 0x0B7E1E..0x0B7E65, state
void CampaignActor::f_0B7E1E() {
    byte(0x88U) = r8(lng(0xCU) + 0x88U);
    refresh();
    tick();
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) set(0xB7E66U);
    if (f_0B83BC()) {
        leave();
        return;
    }
    f_0B83A8();
    if (gone) return;
}

// P1 0x0B7E66..0x0B7E8B, state
void CampaignActor::f_0B7E66() {
    anim(0xB8A22U, 0x100U);
    byte(0x58U) = 0U;
    byte(0x14U) &= 0x7FU;
    word(0x4EU, 1U);
    set(0xB7E8CU);
    f_0B7E8C();
}

// P1 0x0B7E8C..0x0B7EF1, state
void CampaignActor::f_0B7E8C() {
    const auto d0 = u16(r8(lng(0xCU) + 0x88U));
    const auto kept = lng(0x2CU);
    word(0x2CU, word(0x2CU) + r16(s16(d0 + d0) + 0xB8776U));
    refresh();
    if (tick()) set(0xB7DF0U);
    if (hurt()) {
        byte(0x58U) = 0U;
        byte(0x14U) &= 0x7FU;
        set(0xB7E66U);
    }
    lng(0x2CU, kept);
    if (f_0B83BC()) {
        leave();
        return;
    }
    f_0B83A8();
    if (gone) return;
}

// P1 0x0B7EF2..0x0B7F43, state
void CampaignActor::f_0B7EF2() {
    release_palettes();
    word(0x64U, 0x8801U);
    word(0x1EU, 0x8801U);
    palette(0xABU, 0U);
    anim(0xB8A60U, 0x100U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    f_003076(u16(0U), u16(0U));
    set(0xB7F44U);
}

// P1 0x0B7F44..0x0B7F6D, state
void CampaignActor::f_0B7F44() {
    byte(0x88U) = r8(lng(0xCU) + 0x88U);
    refresh();
    tick();
    if (f_0B83BC()) {
        leave();
        return;
    }
    f_0B83A8();
    if (gone) return;
}

// P1 0x0B7F6E..0x0B7FBF, state
void CampaignActor::f_0B7F6E() {
    release_palettes();
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    palette(0xA8U, 0U);
    anim(0xB8B12U, 0x100U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    f_003076(u16(0U), u16(4U));
    set(0xB7FC0U);
}

// P1 0x0B7FC0..0x0B7FDB, state
void CampaignActor::f_0B7FC0() {
    f_0B86D2();
    collide_surface();
    if (!tick()) return;
    leave();
}

// P1 0x0B7FDC..0x0B7FF1, state
void CampaignActor::f_0B7FDC() {
    word(0x64U, 0x8802U);
    word(0x1EU, 0x8802U);
    word(0x86U, 0U);
    f_0B800E();
}

// P1 0x0B7FF2..0x0B800D, state
void CampaignActor::f_0B7FF2() {
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    word(0x86U, 1U);
    sound(0x1067U);
    f_0B800E();
}

// P1 0x0B800E..0x0B8091, routine
void CampaignActor::f_0B800E() {
    release_palettes();
    palette(0xA9U, 0U);
    anim(0xB8CECU, 0x100U);
    lng(0x50U, 0xB875AU);
    flash_palette(0x78U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    word(0xA0U, 0x300U);
    word(0x72U, 0xCU);
    word(0x4EU, u16(difficulty(0xF9508U)));
    f_00305A();
    lng(0x98U, 0xB878AU);
    word(0x9CU, 0U);
    byte(0x9EU) = 0U;
    lng(0x74U, f_0034B0().a0);
    set(0xB8092U);
}

// P1 0x0B8092..0x0B8153, state
void CampaignActor::f_0B8092() {
    if (f_010DEC()) {
        word(0x64U, 0x8802U);
        word(0x1EU, 0x8802U);
        byte(0x5EU) = 0xFFU;
        byte(0x13U) &= 0xBFU;
        byte(0x13U) &= 0x7FU;
        set(0xB818EU);
    }
    if (byte(0x5FU) == 0U) word(0xA0U, word(0xA0U) - 8U);
    tick();
    if (bit(0x14U, 0U)) {
        byte(0x5AU) = 0xFFU;
        sound(0x1022U);
        set(0x507EU);
        f_0B8390();
        if (gone) return;
        return;
    }
    if (u16(u32(strike(0xB8766U).hit_class)) != 0U) {
        byte(0x5AU) = 0xFFU;
        sound(0x1022U);
        set(0x507EU);
        f_0B8390();
        if (gone) return;
        return;
    }
    if (hurt()) {
        if (bit(0x14U, 7U)) {
            byte(0x5AU) = 0xFFU;
            sound(0x1022U);
            set(0x507EU);
            f_0B8390();
            if (gone) return;
            return;
        }
        byte(0x58U) = 0U;
    }
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) == 0U) {
        f_0B84EA();
        f_0B8390();
        if (gone) return;
        return;
    }
    byte(0x5AU) = 0xFFU;
    sound(0x1022U);
    set(0x507EU);
    f_0B8390();
    if (gone) return;
}

// P1 0x0B818E..0x0B81C5, state
void CampaignActor::f_0B818E() {
    anim(0xB8DB2U, 0x100U);
    word(0x82U, 0U);
    byte(0x89U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x70U, u16(difficulty(0xF95CEU)));
    set(0xB81C6U);
    f_0B81C6();
}

// P1 0x0B81C6..0x0B8255, state
void CampaignActor::f_0B81C6() {
    f_0B8456();
    collide_surface();
    tick();
    if (bit(0x14U, 0U)) {
        byte(0x5AU) = 0xFFU;
        sound(0x1022U);
        set(0x507EU);
        f_0B8390();
        if (gone) return;
        return;
    }
    if (u16(u32(strike(0xB8766U).hit_class)) != 0U) {
        byte(0x5AU) = 0xFFU;
        sound(0x1022U);
        set(0x507EU);
        f_0B8390();
        if (gone) return;
        return;
    }
    if (hurt()) {
        if (bit(0x14U, 7U)) {
            byte(0x5AU) = 0xFFU;
            sound(0x1022U);
            set(0x507EU);
            f_0B8390();
            if (gone) return;
            return;
        }
        byte(0x58U) = 0U;
    }
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U) {
        byte(0x5AU) = 0xFFU;
        sound(0x1022U);
        set(0x507EU);
    }
    f_0B84EA();
    f_0B8390();
    if (gone) return;
}

// P1 0x0B828C..0x0B82FF, state
void CampaignActor::f_0B828C() {
    release_palettes();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x37CU, 0U);
    anim(0xB8E44U, 0x100U);
    if ((u8(rng()) & 1U) == 0U) byte(0x13U) |= 1U;
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    lng(0x30U, u32(s32(lng(0x30U)) >> 1) - 0xA0000U);
    lng(0x34U, 0U);
    lng(0x78U, 0xFFFFA000U);
    set(0xB8300U);
}

// P1 0x0B8300..0x0B8353, state
void CampaignActor::f_0B8300() {
    if (byte(0x5FU) == 0U) {
        const auto a0 = lng(0xCU);
        if (r8(a0 + 0x5EU) != 0U) {
            byte(0x5FU) = 0xFFU;
            word(0x64U, 0x1001U);
            word(0x1EU, 0x1001U);
        } else {
            word(0x1EU, r16(a0 + 0x1EU));
        }
    }
    lng(0x30U, lng(0x30U) + lng(0x78U));
    advance();
    if (tick()) {
        leave();
        return;
    }
    f_0B8354();
    if (gone) return;
}

// P1 0x0B8354..0x0B8371, routine
void CampaignActor::f_0B8354() {
    if (!offscreen(0xB871EU)) return;
    byte(0x5EU) = 0xFFU;
    leave();
}

// P1 0x0B8372..0x0B838F, routine
void CampaignActor::f_0B8372() {
    if (!offscreen(0xB872EU)) return;
    byte(0x5EU) = 0xFFU;
    leave();
}

// P1 0x0B8390..0x0B83A7, routine
void CampaignActor::f_0B8390() {
    if (!offscreen(0xB8726U)) return;
    leave();
}

// P1 0x0B83A8..0x0B83BB, routine
void CampaignActor::f_0B83A8() {
    if (r8(lng(0xCU) + 0x5EU) == 0U) return;
    leave();
}

// P1 0x0B83BC..0x0B83D5, routine
bool CampaignActor::f_0B83BC() {
    return r8(lng(0xCU) + 0x8BU) == 0U ? false : true;
}

// P1 0x0B8456..0x0B84E9, routine
void CampaignActor::f_0B8456() {
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (!carry && word(0x70U) != 0U) {
        word(0x70U, word(0x70U) - 1U);
        const auto kept = r32(a0 + 0x40U);
        w16(a0 + 0x40U, r16(a0 + 0x40U) + 0x10U);
        const u16 d0 = f_003594(a0);
        w32(a0 + 0x40U, kept);
        const auto v = u16(d0 - word(0x82U));
        if (s16(v) >= 0) {
            if (v != 0U) {
                if (s16(v) < 0x80) {
                    word(0x82U, word(0x82U) + 5U);
                } else {
                    word(0x82U, word(0x82U) - 5U);
                }
            }
        } else {
            if (s16(0U - v) < 0x80) {
                word(0x82U, word(0x82U) - 5U);
            } else {
                word(0x82U, word(0x82U) + 5U);
            }
        }
        word(0x82U, u8(word(0x82U)));
    }
    const auto d0_2 = u16(difficulty(0xF958CU));
    const auto got_2 = polar(u32(s16(d0_2)) << 8, u8(word(0x82U)));
    const auto d0_3 = u32(got_2.x);
    const auto d1 = u32(got_2.y);
    lng(0x30U, d0_3);
    lng(0x34U, d1);
}

// P1 0x0B84EA..0x0B851D, routine
void CampaignActor::f_0B84EA() {
    const auto v = u32(word(0x72U));
    word(0x72U, v - 1U);
    if (u16(v) != 1U) return;
    const auto a0 = u32(spawn(0xB828CU, 0x2CU).a0);
    place(a0, 0xFFF0U, 0U);
    w32(a0 + 0x30U, lng(0x30U));
    word(0x72U, 4U);
}

// P1 0x0B853A..0x0B86D1, routine
void CampaignActor::f_0B853A() {
    if (byte(0x5FU) != 0U) {
        if (sword(0x3CU) >= 0x90) {
            if (s32(lng(0x30U)) <= 0x30000) {
                lng(0x30U, lng(0x30U) + 0x2000U);
                return;
            }
            lng(0x30U, lng(0x30U) - 0x4000U);
            return;
        }
        lng(0x30U, lng(0x30U) + 0x2000U);
        if (s32(lng(0x30U)) > 0x60000) lng(0x30U, 0x60000U);
        return;
    }
    u16 d0_2{};
    if (byte(0x8AU) != 0U) {
        word(0x6CU, 0x20U);
        word(0x6EU, 0xC0U);
        if (word(0x84U) != 0U) {
            word(0x84U, word(0x84U) - 1U);
        } else {
            const auto v = u16(word(0x80U) - word(0x3CU));
            if (s16(s16(v) >= 0 ? v : 0U - v) <= 5) {
                const auto d0 = u16(random(0x30U));
                const auto v_2 = u16(d0 + 0x10U);
                word(0x80U, (sword(0x80U) < 0xA0 ? v_2 : 0U - v_2) + 0xA0U);
                word(0x84U, 0x10U);
            }
        }
        d0_2 = word(0x80U);
    } else {
        const auto got = f_003400();
        const u32 a0 = got.a0;
        const auto carry = got.carry;
        const u16 v_3 = peek16(a0 + 0x3CU);
        const u16 v_4 = peek16(a0 + 0x3CU);
        const auto d0_3 = u8(rng());
        d0_2 = u16((d0_3 & 7U) - 4U + (carry ? 0xA0U : (s16(v_3) > 0xC0 ? 0xC0U : v_4)));
    }
    if (s16(d0_2) >= sword(0x3CU)) {
        if (sword(0x6EU) >= sword(0x3CU)) {
            lng(0x30U, lng(0x30U) + 0x2000U);
            if (s32(lng(0x30U)) >= 0x30000) lng(0x30U, 0x30000U);
        } else {
            lng(0x30U, lng(0x30U) - 0x2000U);
            if (s32(lng(0x30U)) <= 0) lng(0x30U, 0U);
        }
        return;
    }
    if (sword(0x6CU) <= sword(0x3CU)) {
        lng(0x30U, lng(0x30U) - 0x2000U);
        if (s32(lng(0x30U)) > -0x30000) return;
        lng(0x30U, 0xFFFD0000U);
        return;
    }
    lng(0x30U, lng(0x30U) + 0x2000U);
    if (s32(lng(0x30U)) >= 0) lng(0x30U, 0U);
}

// P1 0x0B86D2..0x0B86F9, routine
void CampaignActor::f_0B86D2() {
    if (byte(0x5EU) == 0U) return;
    lng(0x30U, lng(0x30U) - 0x12000U);
    if (s32(lng(0x30U)) >= -0xA0000) return;
    lng(0x30U, 0xA0000U);
}

// P1 0x0C3AB2..0x0C3ADD, state
void CampaignActor::f_0C3AB2() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    if (f_0C36CC()) {
        f_0C3CB6();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3CB6U);
    f_0C3330();
}

// P1 0x0C3ADE..0x0C3B13, state
void CampaignActor::f_0C3ADE() {
    if (!f_0C3560()) {
        anim(0xC2A0CU, 0x100U);
    } else {
        anim(0xC2AFCU, 0x100U);
    }
    f_0C3380(0U, 0U);
    set(0xC3B14U);
    f_0C3B14();
}

// P1 0x0C3B14..0x0C3B37, state
void CampaignActor::f_0C3B14() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3C48U);
    f_0C3330();
}

// P1 0x0C3B4E..0x0C3B71, state
void CampaignActor::f_0C3B4E() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3DE4U);
    f_0C3330();
}

// P1 0x0C3B72..0x0C3B87, state
void CampaignActor::f_0C3B72() {
    anim(0xC2F86U, 0x100U);
    set(0xC3B88U);
    f_0C3B88();
}

// P1 0x0C3B88..0x0C3BAB, state
void CampaignActor::f_0C3B88() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3CB6U);
    f_0C3330();
}

// P1 0x0C3BC6..0x0C3C0D, state
void CampaignActor::f_0C3BC6() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    refresh();
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3DE4U);
    const auto got = f_0C34E6();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    const auto v = u16(peek16(a0 + 0x3CU) - word(0x3CU));
    if (carry || (s16(v) >= 0 ? v : u16(0U - v)) < 0x60U) {
        f_0C3330();
        return;
    }
    set(0xC3B72U);
    f_0C3330();
}

// P1 0x0C3C24..0x0C3C47, state
void CampaignActor::f_0C3C24() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3DE4U);
    f_0C3330();
}

// P1 0x0C3C48..0x0C3C81, state
void CampaignActor::f_0C3C48() {
    word(0x88U, u16(difficulty(0xF7960U)));
    anim(0xC3036U, 0x100U);
    spawn(0xC44B2U, 0x1DU);
    byte(0x5EU) = 0U;
    set(0xC3C82U);
    f_0C3C82();
}

// P1 0x0C3C82..0x0C3CB5, state
void CampaignActor::f_0C3C82() {
    if (!f_0C34E6().carry) {
        anim(0xC2E10U, 0x100U);
        set(0xC3C24U);
        f_0C3C24();
        return;
    }
    if (f_0C3632()) {
        if (byte(0x5EU) == 0U) {
            anim(0xC2F1CU, 0x100U);
            set(0xC3AB2U);
            f_0C3AB2();
            return;
        }
        word(0x88U, 0U);
    }
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    tick();
    f_0C3330();
}

// P1 0x0C3CB6..0x0C3CCB, state
void CampaignActor::f_0C3CB6() {
    anim(0xC30B4U, 0x100U);
    set(0xC3CCCU);
    f_0C3CCC();
}

// P1 0x0C3CCC..0x0C3D05, state
void CampaignActor::f_0C3CCC() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    if (byte(0x97U) == 0U) {
        set(0xC3C48U);
        f_0C3330();
        return;
    }
    byte(0x97U) = 0U;
    set(0xC3ADEU);
    f_0C3330();
}

// P1 0x0C3D06..0x0C3D1F, state
void CampaignActor::f_0C3D06() {
    anim(0xC26A0U, 0x100U);
    f_0C34C6();
    set(0xC3D20U);
    f_0C3D20();
}

// P1 0x0C3D20..0x0C3D4B, state
void CampaignActor::f_0C3D20() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    collide_surface();
    lng(0x34U, lng(0x34U) - 0x8000U);
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3DE4U);
    f_0C3330();
}

// P1 0x0C3D66..0x0C3DA9, state
void CampaignActor::f_0C3D66() {
    if (byte(0x96U) != 0U) {
        const auto v = u32(byte(0x96U));
        byte(0x96U) = u8(v - 1U);
        if (u8(v) == 1U) {
            f_0C3DE4();
            return;
        }
    }
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    byte(0x96U) = 0x28U;
    anim(0xC2630U, 0x100U);
    f_0C3330();
}

// P1 0x0C3DC0..0x0C3DE3, state
void CampaignActor::f_0C3DC0() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    stand();
    if (!tick()) {
        f_0C3330();
        return;
    }
    set(0xC3DE4U);
    f_0C3330();
}

// P1 0x0C3DE4..0x0C3DF9, state
void CampaignActor::f_0C3DE4() {
    anim(0xC255CU, 0x100U);
    set(0xC3DFAU);
    f_0C3DFA();
}

// P1 0x0C3DFA..0x0C3E53, state
void CampaignActor::f_0C3DFA() {
    if (hurt()) {
        f_0C41EC();
        return;
    }
    slide_surface();
    const auto d2 = u32(was_x);
    const auto d3 = u32(was_y);
    if (!bit(0x13U, 6U)) set(0xC3D06U);
    if (f_0C368C(d2, d3) == 1U) {
        if (f_0C34E6().carry) {
            f_0C365E();
            f_0C3CB6();
            return;
        }
        f_0C365E();
        anim(0xC3116U, 0x100U);
        set(0xC3BC6U);
        f_0C3BC6();
        return;
    }
    if (f_0C36CC()) {
        anim(0xC2ED2U, 0x100U);
        byte(0x96U) = 0U;
        set(0xC3D66U);
        f_0C3D66();
        return;
    }
    if (f_0C3628(0U, 0U).carry) {
        tick();
        f_0C3330();
        return;
    }
    anim(0xC31BCU, 0x100U);
    set(0xC3DC0U);
    f_0C3DC0();
}

// P1 0x0C4194..0x0C41A9, state
void CampaignActor::f_0C4194() {
    f_0C40E6(u8(1U));
    f_0C41D2(word(0x6CU));
    set(0xC3DE4U);
}

// P1 0x0C43D0..0x0C43F3, state
void CampaignActor::f_0C43D0() {
    palette(0xA2U, 0U);
    anim(0xC326CU, 0x100U);
    set(0xC43F4U);
    f_0C43F4();
}

// P1 0x0C43F4..0x0C440B, state
void CampaignActor::f_0C43F4() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0C440C..0x0C44B1, animation callback
void CampaignActor::f_0C440C() {
    if (byte(0x90U) != 0U) {
        const auto got = spawn(0xC43D0U, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0xFFE3U, 0x12U);
        const auto got_2 = spawn(0xC42C4U, 0x2CU);
        const auto a0_2 = u32(got_2.a0);
        const auto carry_2 = got_2.made;
        if (!carry_2) return;
        inherit(a0_2, 0xFFE3U, 0x12U);
        return;
    }
    const auto got_3 = spawn(0xC43D0U, 0x2CU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 0xFFE1U, 0x1FU);
    const auto got_4 = spawn(0xC42C4U, 0x2CU);
    const auto a0_4 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_4, 0xFFE1U, 0x1FU);
}

// P1 0x0C44B2..0x0C44C9, state
void CampaignActor::f_0C44B2() {
    lng(0x50U, 0xC2476U);
    f_003076(u16(0U), u16(0U));
    set(0xC44CAU);
    f_0C44CA();
}

// P1 0x0C44CA..0x0C450D, state
void CampaignActor::f_0C44CA() {
    if (r32(lng(0xCU)) != 0xC3C82U) {
        leave();
        return;
    }
    if (hurt()) {
        byte(0x58U) = 0U;
        byte(0x96U) = 0x1EU;
    }
    if (byte(0x96U) == 0U) {
        refresh();
        return;
    }
    const auto a0 = lng(0xCU);
    const auto v = u32(byte(0x96U));
    byte(0x96U) = u8(v - 1U);
    w8(a0 + 0x5EU, u8(v) != 1U ? 0xFFU : 0U);
    refresh();
}

// P1 0x0C8876..0x0C887F, stage hook
void CampaignActor::f_0C8876() {
    w8(0x10E82AU, 2U);
}

// P1 0x0C8880..0x0C888B, stage hook
void CampaignActor::f_0C8880() {
    sound(0x1079U);
}

// P1 0x0C888C..0x0C8897, stage hook
void CampaignActor::f_0C888C() {
    sound(0x107AU);
}

// P1 0x0C8898..0x0C88A3, stage hook
void CampaignActor::f_0C8898() {
    sound(0x107BU);
}

// P1 0x0C88D4..0x0C89A7, state
void CampaignActor::f_0C88D4() {
    const auto d0 = r32(0x10E772U);
    const auto d1 = r32(0x10E826U);
    u32 d3{};
    u32 d1_2{};
    u32 d0_2{};
    if (r8(0x10E82AU) != 1U) {
        if (r8(0x10E82AU) != 2U) {
            d3 = 0U;
            d1_2 = 0U;
            d0_2 = d0;
        } else {
            const auto d0_3 = u32(s32(d0) >> 2);
            d3 = 0xFFF40000U;
            d1_2 = d1 - 0x2000U;
            d0_2 = d0_3 + d0_3 + d0_3;
        }
    } else {
        d3 = 0xFFFE0000U;
        d1_2 = d1 - 0x1000U;
        d0_2 = d0;
    }
    u32 d1_3{};
    if (s32(d1_2) <= s32(d3)) {
        d1_3 = r32(0x10E826U);
    } else {
        w32(0x10E826U, d1_2);
        d1_3 = d1_2;
    }
    w32(0x10E750U, d0_2 + d1_3);
    if (r16(0x10E814U) == 0U) return;
    const u16 d4 = f_096AD2(r16(s16(r16(0x10E812U)) + 0xC89A8U), 0x10D5BEU);
    const auto v = u16((r16(0x10D5F2U) << 4) + 0x1F0U - (d4 << 4));
    if (s16(v) < 0) return;
    f_096AAA(u16(s16(v + 0x200U) >> 4), u16(0U), 0x10D5BEU);
    if (r16(0x10E814U) == 0xFFFFU) return;
    w16(0x10E814U, r16(0x10E814U) - 1U);
}

// P1 0x0C89CC..0x0C89DD, routine
void CampaignActor::f_0C89CC(u16 d0) {
    if (r16(s16(d0) + 0xC89A8U) == 0xFFFFU) {
        fail("trap");
        return;
    }
    const auto v = r16(s16(d0) + 0xC89AAU);
    w16(0x10E812U, d0);
    w16(0x10E814U, v);
}

// P1 0x0C8A02..0x0C8A07, stage hook
void CampaignActor::f_0C8A02() {
    f_0C89CC(u16(0U));
}

// P1 0x0C8A08..0x0C8A0F, stage hook
void CampaignActor::f_0C8A08() {
    f_0C89CC(u16(1U << 2));
}

// P1 0x0C8A18..0x0C8A1F, stage hook
void CampaignActor::f_0C8A18() {
    f_0C89CC(u16(3U << 2));
}

// P1 0x0C8A20..0x0C8A27, stage hook
void CampaignActor::f_0C8A20() {
    f_0C89CC(u16(4U << 2));
}

// P1 0x0C8A28..0x0C8A2F, stage hook
void CampaignActor::f_0C8A28() {
    f_0C89CC(u16(5U << 2));
}

// P1 0x0C8A40..0x0C8A4B, stage hook
void CampaignActor::f_0C8A40() {
    w32(0x10E762U, 0x80000U);
}

// P1 0x0C8A4C..0x0C8A57, stage hook
void CampaignActor::f_0C8A4C() {
    w32(0x10E762U, 0xFFF80000U);
}

// P1 0x0C8A58..0x0C8A63, routine
void CampaignActor::f_0C8A58() {
    w32(0x10E762U, 0xFFFE0000U);
}

// P1 0x0C8A64..0x0C8A6F, stage hook
void CampaignActor::f_0C8A64() {
    w32(0x10E762U, 0U);
}

// P1 0x0C8A70..0x0C8A7B, state
void CampaignActor::f_0C8A70() {
    word(0x6CU, 0U);
    set(0xC8A7CU);
    f_0C8A7C();
}

// P1 0x0C8A7C..0x0C8AA1, state
void CampaignActor::f_0C8A7C() {
    const auto v = u32(r16(sword(0x6CU) + 0xC8AFAU));
    if (u16(v) == 0xFFFFU) {
        leave();
        return;
    }
    const u16 d4 = f_096AD2(u16(v), 0x10D5BEU);
    if (s16((r16(0x10D5F2U) << 4) + 0x1F0U - (d4 << 4)) < 0) return;
    const auto a0 = r32(s16(word(0x6CU) << 1) + 0xC8B08U);
    if (a0 == 0xFFFFFFFFU) {
        fail("trap");
        return;
    }
    f_FC8AF2(a0);
    word(0x6CU, word(0x6CU) + 2U);
}

// P1 0x0C8B24..0x0C8B31, routine
void CampaignActor::f_0C8B24() {
    f_085E56(0xC84FCU);
    f_0C8B32(0xC82DCU);
}

// P1 0x0C8B32..0x0C8B57, routine
void CampaignActor::f_0C8B32(u32 a1) {
    f_096C62(u16(0U), u16(0U), u16(0x20U), u16(0x14U), u8(0U), u8(0x13U), 0x10E644U, a1);
}

// P1 0x0C8B58..0x0C8B67, routine
void CampaignActor::f_0C8B58() {
    f_085E56(0xC8504U);
    f_0C8B32(0xC82E8U);
}

// P1 0x0C8B68..0x0C8B77, routine
void CampaignActor::f_0C8B68() {
    f_085E56(0xC850CU);
    f_0C8B32(0xC82F4U);
}

// P1 0x0C8B78..0x0C8B87, routine
void CampaignActor::f_0C8B78() {
    f_085E56(0xC8514U);
    f_0C8B32(0xC8300U);
}

// P1 0x0C8B88..0x0C8BBD, state
void CampaignActor::f_0C8B88() {
    const auto v = word(0x7EU);
    if (s16(v) > 1) {
        word(0x7EU, v - 1U);
        return;
    }
    const auto a2 = lng(0x6CU);
    const auto v_2 = word(0x74U);
    const auto v_3 = u16(v_2 + r8(a2 + 1U + s16(v_2)));
    const auto v_4 = u32(r8(a2 + s16(v_3)));
    if (u8(v_4) == 0xFFU) {
        leave();
        return;
    }
    if (u8(v_4) != 1U) {
        if (u8(v_4) != 1U) return;
        fail("trap");
        return;
    }
    word(0x74U, v_3);
    word(0x7EU, r16(a2 + 2U + s16(v_3)));
    layer_rect(0x10C538U, lng(0x70U), r16(a2 + 4U + s16(v_3)), r16(a2 + 6U + s16(v_3)), word(0x7AU), word(0x7CU), word(0x76U), word(0x78U));
}

// P1 0x0C8C9C..0x0C8CA5, state
void CampaignActor::f_0C8C9C() {
    word(0x76U, 0x95U);
    f_0C8CA6(0xC8C20U);
}

// P1 0x0C8CA6..0x0C8CBB, routine
void CampaignActor::f_0C8CA6(u32 a0) {
    word(0x78U, 8U);
    word(0x7AU, 4U);
    word(0x7CU, 4U);
    f_0C8CBC(a0, 0xC830CU);
}

// P1 0x0C8CBC..0x0C8CD9, routine
void CampaignActor::f_0C8CBC(u32 a0, u32 a1) {
    lng(0x70U, a1);
    lng(0x6CU, a0);
    word(0x7EU, 1U);
    word(0x74U, 0U);
    set(0xC8B88U);
    f_0C8B88();
}

// P1 0x0C8CDA..0x0C8CE5, state
void CampaignActor::f_0C8CDA() {
    word(0x76U, 0x9EU);
    f_0C8CA6(0xC8C44U);
}

// P1 0x0C8CE6..0x0C8CF1, state
void CampaignActor::f_0C8CE6() {
    word(0x76U, 0xA3U);
    f_0C8CA6(0xC8C20U);
}

// P1 0x0C8CF2..0x0C8CFD, state
void CampaignActor::f_0C8CF2() {
    word(0x76U, 0xACU);
    f_0C8CA6(0xC8C44U);
}

// P1 0x0C8CFE..0x0C8D03, state
void CampaignActor::f_0C8CFE() {
    word(0x76U, 0x74U);
    f_0C8D04();
}

// P1 0x0C8D04..0x0C8D1F, routine
void CampaignActor::f_0C8D04() {
    word(0x78U, 0xBU);
    word(0x7AU, 4U);
    word(0x7CU, 4U);
    f_0C8CBC(0xC8C70U, 0xC830CU);
}

// P1 0x0C8D20..0x0C8D27, state
void CampaignActor::f_0C8D20() {
    word(0x76U, 0x84U);
    f_0C8D04();
}

// P1 0x0C8D28..0x0C8D49, stage hook
void CampaignActor::f_0C8D28() {
    const auto a0 = u32(spawn(0x708BEU, 0x1DU).a0);
    w32(a0 + 0x28U, 0x9D00000U);
    w32(a0 + 0x2CU, 0x480000U);
}

// P1 0x0C8D4A..0x0C8D6B, stage hook
void CampaignActor::f_0C8D4A() {
    const auto a0 = u32(spawn(0x708C6U, 0x1DU).a0);
    w32(a0 + 0x28U, 0xAB00000U);
    w32(a0 + 0x2CU, 0x480000U);
}

// P1 0x0C8D6C..0x0C8D8D, stage hook
void CampaignActor::f_0C8D6C() {
    const auto a0 = u32(spawn(0x70DE2U, 0x1DU).a0);
    w32(a0 + 0x28U, 0x7700000U);
    w32(a0 + 0x2CU, 0x400000U);
}

// P1 0x0C8D8E..0x0C8DAF, stage hook
void CampaignActor::f_0C8D8E() {
    const auto a0 = u32(spawn(0x70DEAU, 0x1DU).a0);
    w32(a0 + 0x28U, 0x8700000U);
    w32(a0 + 0x2CU, 0x400000U);
}

// P1 0x0C8DB0..0x0C8DD9, stage hook
void CampaignActor::f_0C8DB0() {
    const auto a0 = u32(spawn(0xC8DDAU, 0x1DU).a0);
    w32(a0 + 0x28U, 0xE000000U);
    w32(a0 + 0x2CU, 0x400000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0C8DDA..0x0C8E15, state
void CampaignActor::f_0C8DDA() {
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    palette(0x4B4U, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0xC8E3CU, 0x100U);
    set(0xC8E16U);
    f_0C8E16();
}

// P1 0x0C8E16..0x0C8E3B, state
void CampaignActor::f_0C8E16() {
    refresh();
    tick();
    if (r16(0x10E7A0U) < 0xF80U) return;
    leave();
}

// P1 0x0C8E4C..0x0C8E75, stage hook
void CampaignActor::f_0C8E4C() {
    const auto a0 = u32(spawn(0xC8E76U, 0x1DU).a0);
    w32(a0 + 0x28U, 0xFA00000U);
    w32(a0 + 0x2CU, 0x300000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0C8E76..0x0C8EF1, state
void CampaignActor::f_0C8E76() {
    spawn(0x551FEU, 0x1DU);
    const auto a0 = u32(spawn(0xC8F9AU, 0x1DU).a0);
    w32(a0 + 0x28U, 0x10600000U);
    w32(a0 + 0x2CU, 0x300000U);
    w32(a0 + 0x38U, 0x10E76AU);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x4B7U, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0xC9028U, 0x100U);
    lng(0x30U, 0xFFFF0000U);
    w8(0x10E82BU, 0U);
    set(0xC8EF2U);
    f_0C8EF2();
}

// P1 0x0C8EF2..0x0C8F67, state
void CampaignActor::f_0C8EF2() {
    advance();
    if (r16(0x10E7A0U) >= 0xF10U) lng(0x30U, 0x10000U);
    const auto d0 = lng(0x28U);
    if (s32(d0) < 0xF600000) lng(0x30U, 0x10000U);
    if (s32(d0) < 0xFA00000) {
        terrain_slot(0xC8FEEU);
        f_0C8F68();
        return;
    }
    if (r16(0x10E7A0U) < 0xF10U) {
        lng(0x30U, 0xFFFF0000U);
        terrain_slot(0xC8FEEU);
        f_0C8F68();
        return;
    }
    lng(0x28U, 0xFA00000U);
    set(0xC8F82U);
    w8(0x10E82BU, 1U);
    terrain_slot(0xC8FEEU);
    f_0C8F68();
}

// P1 0x0C8F68..0x0C8F81, routine
void CampaignActor::f_0C8F68() {
    tick();
    if (r16(0x10E7A0U) < 0x10F0U) return;
    leave();
}

// P1 0x0C8F82..0x0C8F99, state
void CampaignActor::f_0C8F82() {
    refresh();
    terrain_slot(0xC8FEEU);
    f_0C8F68();
}

// P1 0x0C8F9A..0x0C8FD5, state
void CampaignActor::f_0C8F9A() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x4B7U, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0xC907EU, 0x100U);
    set(0xC8FD6U);
    f_0C8FD6();
}

// P1 0x0C8FD6..0x0C8FE5, state
void CampaignActor::f_0C8FD6() {
    f_003076(u16(0xC0U), u16(0U));
    f_0C8F68();
}

// P1 0x0C90D4..0x0C90EB, state
void CampaignActor::f_0C90D4() {
    if (r8(0x10E82BU) == 0U) return;
    leave();
}

// P1 0x0C9164..0x0C9193, state
void CampaignActor::f_0C9164() {
    anim(0xCB95AU, 0x100U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0xE0U, 0U);
    set(0xC9194U);
    f_0C9194();
}

// P1 0x0C9194..0x0C91C3, state
void CampaignActor::f_0C9194() {
    stand();
    tick();
    if (!offscreen(0xCB698U)) {
        terrain_slot(0xCB6E8U);
        return;
    }
    leave();
}

// P1 0x0C91C4..0x0C91F3, state
void CampaignActor::f_0C91C4() {
    anim(0xCB99CU, 0x100U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    palette(0x532U, 0U);
    set(0xC91F4U);
    f_0C91F4();
}

// P1 0x0C91F4..0x0C9211, state
void CampaignActor::f_0C91F4() {
    refresh();
    tick();
    if (r16(0x10E7A0U) <= 0x720U) return;
    leave();
}

// P1 0x0C9212..0x0C9241, state
void CampaignActor::f_0C9212() {
    anim(0xCB9A8U, 0x100U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x54EU, 0U);
    set(0xC9242U);
    f_0C9242();
}

// P1 0x0C9242..0x0C9259, state
void CampaignActor::f_0C9242() {
    if (r16(0x10E84CU) == 0U) {
        refresh();
        f_0C92C8();
        return;
    }
    set(0xC925AU);
    refresh();
    f_0C92C8();
}

// P1 0x0C925A..0x0C9267, state
void CampaignActor::f_0C925A() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    set(0xC9268U);
    f_0C9268();
}

// P1 0x0C9268..0x0C928F, state
void CampaignActor::f_0C9268() {
    lng(0x34U, lng(0x34U) - 0x5000U);
    collide_surface();
    if (!bit(0x13U, 6U)) {
        tick();
        f_0C92C8();
        return;
    }
    set(0xC9290U);
    tick();
    f_0C92C8();
}

// P1 0x0C9290..0x0C92A1, state
void CampaignActor::f_0C9290() {
    word(0x34U, 2U);
    byte(0x1DU) = 0xC0U;
    set(0xC92A2U);
    f_0C92A2();
}

// P1 0x0C92A2..0x0C92C7, state
void CampaignActor::f_0C92A2() {
    refresh();
    const auto v = u32(word(0x34U));
    word(0x34U, v - 1U);
    if (u16(v) != 1U) {
        tick();
        f_0C92C8();
        return;
    }
    f_0062AA();
    tick();
    leave();
}

// P1 0x0C92C8..0x0C92DF, routine
void CampaignActor::f_0C92C8() {
    if (!offscreen(0xCB6A0U)) return;
    leave();
}

// P1 0x0C92E0..0x0C92F3, state
void CampaignActor::f_0C92E0() {
    w16(0x10E84EU, 0U);
    w16(0x10E850U, 1U);
    byte(0x6CU) = 0U;
    set(0xC92F4U);
    f_0C92F4();
}

// P1 0x0C92F4..0x0C9335, state
void CampaignActor::f_0C92F4() {
    refresh();
    if (bit(0x6CU, 0U)) {
        f_0C9336(0x10E84EU);
        w16(0x10E850U, r16(0x10E84EU));
        w16(0x10E850U, r16(0x10E850U) + 4U);
        f_0C9336(0x10E850U);
    }
    byte(0x6CU) = u8(byte(0x6CU) + 1U);
    if (!offscreen(0xCB6B0U)) return;
    leave();
}

// P1 0x0C9336..0x0C9365, routine
void CampaignActor::f_0C9336(u32 a4) {
    w16(a4, r16(a4) + 1U);
    if (r16(a4) > 0x1AU) w16(a4, 0U);
    auto d7 = r16(a4);
    auto d6 = u16(0x1AU);
    u16 d7_2{};
    while (ok) {
        if (r8(0x10E852U + s16(d7)) == 0U) {
            d7_2 = d7;
            break;
        }
        const auto d7_3 = u16(u16(d7 + 1U) <= 0x1AU ? u32(u16(d7 + 1U)) : 0U);
        if (d6 == 1U) {
            d7_2 = d7_3;
            break;
        }
        d7 = d7_3;
        d6 = u16(d6 - 1U);
    }
    w16(a4, d7_2);
}

// P1 0x0C9366..0x0C93BB, state
void CampaignActor::f_0C9366() {
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xCB9B4U), 0x100U);
    const auto v_3 = word(0x6CU);
    const auto v_4 = u16(v_3 + v_3);
    lng(0x50U, r32(s16(v_4 + v_4) + 0xCB6B8U));
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x575U, 0U);
    word(0x4EU, 0U);
    set(0xC93BCU);
    f_0C93BC();
}

// P1 0x0C93BC..0x0C942D, state
void CampaignActor::f_0C93BC() {
    const auto v = u32(word(0x6EU));
    if (u8((u16(v) == r16(0x10E850U) ? 0xFFU : 0U) | (u16(v) == r16(0x10E84EU) ? 0xFFU : 0U)) != 0U) {
        if (hurt()) {
            byte(0x58U) = 0U;
            const auto v_2 = word(0x6CU);
            const auto v_3 = u16(v_2 + v_2);
            anim(r32(s16(v_3 + v_3) + 0xCB9C0U), 0x100U);
            w8(sword(0x6EU) + 0x10E852U, 0xFFU);
            refresh();
            debris_shower(0U, 0U, 10U, 0x0AU, 7U, 3U, 7U, 3U, 1U);
            sound(0x102EU);
            set(0xC9482U);
            f_0C9482();
            return;
        }
    } else {
        byte(0x14U) &= 0x7FU;
        word(0x4EU, 0U);
    }
    refresh();
    const auto v_4 = word(0x6EU);
    w8(s16(v_4) + 0x10E852U, 0xFFU);
    const auto v_5 = word(0x3CU);
    if (s16(v_5) > 0x10) w8(s16(v_4) + 0x10E852U, s16(v_5) > 0x130 ? 0xFFU : 0U);
    tick();
    if (!offscreen(0xCB6A8U)) return;
    leave();
}

// P1 0x0C9482..0x0C94A5, state
void CampaignActor::f_0C9482() {
    refresh();
    tick();
    if (!offscreen(0xCB6A8U)) return;
    leave();
}

// P1 0x0C94A6..0x0C9525, state
void CampaignActor::f_0C94A6() {
    const auto v = u32(s16(word(0x6CU) * 0x22U));
    lng(0x6EU, v + 0xCA7FCU);
    lng(0x50U, r32(v + 0xCA7FEU));
    word(0x72U, r16(v + 0xCA802U));
    word(0x74U, r16(v + 0xCA804U));
    const auto a3 = lng(0x50U);
    word(0x76U, r16(a3 + 2U));
    word(0x78U, r16(a3 + 4U));
    word(0x7AU, r16(a3 + 6U));
    word(0x7CU, r16(a3 + 8U));
    word(0x76U, word(0x76U) - 0x10U);
    word(0x78U, word(0x78U) - 0x10U);
    word(0x7AU, word(0x7AU) + 0x20U);
    word(0x7CU, word(0x7CU) + 0x20U);
    word(0x7EU, 1U);
    word(0x80U, 1U);
    word(0x82U, 1U);
    word(0x84U, 0xFFFFU);
    word(0x4EU, r16(lng(0x6EU)));
    set(0xC9526U);
    f_0C9526();
}

// P1 0x0C9526..0x0C9655, state
void CampaignActor::f_0C9526() {
    refresh();
    if (r8(sword(0x6CU) + 0x10E82CU) < 2U) {
        if (hurt()) {
            byte(0x58U) = 0U;
            if (bit(0x14U, 7U) && sword(0x4EU) <= 0) {
                strike(a + 0x76U);
                sound(r16(lng(0x6EU) + 0x20U));
                f_FC9582(r32(lng(0x6EU) + 0xEU));
                const auto a0 = u32(emitter(r32(lng(0x6EU) + 0xAU)));
                w16(a0 + 0x64U, 0x1001U);
                w16(a0 + 0x1EU, 0x1001U);
                const auto a0_2 = r32(lng(0x6EU) + 0x12U);
                if (a0_2 != 0U) f_FC95B0(a0_2);
                if (sword(0x6CU) <= 5) {
                    const auto d0 = u8(rng());
                    f_0CA5BA(r32(s16((word(0x6CU) << 3) + ((d0 & 1U) != 0U ? 0U : 4U)) + 0xF9D06U));
                }
                if (r16(lng(0x6EU) + 0x16U) == 0U) {
                    leave();
                    return;
                }
            }
        }
    }
    if (!offscreen(r32(lng(0x6EU) + 0x18U))) return;
    word(0x72U, word(0x72U) + 0x20U);
    const auto a0_3 = r32(lng(0x6EU) + 0x1CU);
    if (a0_3 == 0U) {
        leave();
        return;
    }
    f_FC9626(a0_3);
    if (word(0x6CU) == 0x1DU) {
        set(0xC967CU);
        f_0C967C();
        return;
    }
    word(0x28U, word(0x28U) + 0x200U);
    byte(0x58U) = 0U;
    byte(0x14U) &= 0x7FU;
    w8(sword(0x6CU) + 0x10E82CU, 0U);
    set(0xC9656U);
    f_0C9656();
}

// P1 0x0C9656..0x0C9673, state
void CampaignActor::f_0C9656() {
    refresh();
    if (offscreen(r32(lng(0x6EU) + 0x18U))) return;
    word(0x4EU, r16(lng(0x6EU)));
    set(0xC9526U);
    f_0C9526();
}

// P1 0x0C967C..0x0C96B7, state
void CampaignActor::f_0C967C() {
    refresh();
    if (!offscreen(0xC96D4U)) return;
    f_0C96DC();
    word(0x28U, word(0x28U) + 0x200U);
    byte(0x58U) = 0U;
    byte(0x14U) &= 0x7FU;
    w8(sword(0x6CU) + 0x10E82CU, 0U);
    set(0xC96B8U);
    f_0C96B8();
}

// P1 0x0C96B8..0x0C96D1, state
void CampaignActor::f_0C96B8() {
    refresh();
    if (offscreen(0xC96D4U)) return;
    word(0x4EU, r16(lng(0x6EU)));
    set(0xC9526U);
    f_0C9526();
}

// P1 0x0C96DC..0x0C96E9, routine
void CampaignActor::f_0C96DC() {
    layer_rect(0x10C538U, 0xCAC82U, 0x78U, 0x1EU, 0x10U, 5U, word(0x72U), word(0x74U));
}

// P1 0x0C96EA..0x0C9703, routine
void CampaignActor::f_0C96EA() {
    const auto v = u32(s16(word(0x6CU) << 3));
    debris_shower(r16(v + 0xCB85AU), r16(v + 0xCB85CU), u16(r16(v + 0xCB85EU) + 1U), r16(v + 0xCB860U), 15U, 1U, 7U, 0U, 3U);
}

// P1 0x0C9704..0x0C9727, routine
void CampaignActor::f_0C9704() {
    layer_rect(0x10C538U, 0xCAC82U, 0x70U, 0x1EU, 7U, 5U, word(0x72U), word(0x74U));
}

// P1 0x0C9728..0x0C9733, routine
void CampaignActor::f_0C9728() {
    layer_rect(0x10C538U, 0xCAC82U, 0x78U, 0x1EU, 4U, 5U, word(0x72U), word(0x74U));
}

// P1 0x0C9734..0x0C973F, routine
void CampaignActor::f_0C9734() {
    layer_rect(0x10C538U, 0xCAC82U, 0x88U, 0x1AU, 4U, 9U, word(0x72U), word(0x74U));
}

// P1 0x0C9740..0x0C974B, routine
void CampaignActor::f_0C9740() {
    layer_rect(0x10C538U, 0xCAC82U, 0x8CU, 0x1FU, 4U, 4U, word(0x72U), word(0x74U));
}

// P1 0x0C974C..0x0C9791, routine
void CampaignActor::f_0C974C() {
    w8(0x10E82CU, 0xFFU);
    f_0C9D0C(u16(3U), u16(8U), u16(0x2AU), u16(0xBU), r8(0x10E82DU) != 0U ? 0xCACCAU : 0xCACB2U);
    f_0C9D0C(u16(6U), u16(8U), u16(0x24U), u16(0xBU), 0xCACA6U);
}

// P1 0x0C9792..0x0C9805, routine
void CampaignActor::f_0C9792() {
    w8(0x10E82DU, 0xFFU);
    f_0C9D0C(u16(3U), u16(8U), u16(0x2AU), u16(0xBU), r8(0x10E82CU) != 0U ? 0xCACCAU : 0xCACBEU);
    f_0C9D0C(u16(2U), u16(8U), u16(0x31U), u16(0xBU), r8(0x10E82EU) != 0U ? 0xCACFAU : 0xCACE2U);
    f_0C9D0C(u16(4U), u16(8U), u16(0x2DU), u16(0xBU), 0xCACD6U);
}

// P1 0x0C9806..0x0C987B, routine
void CampaignActor::f_0C9806() {
    w8(0x10E82EU, 0xFFU);
    f_0C9D0C(u16(2U), u16(8U), u16(0x31U), u16(0xBU), r8(0x10E82DU) != 0U ? 0xCACFAU : 0xCACEEU);
    f_0C9D0C(u16(3U), u16(8U), u16(0x35U), u16(0xBU), r8(0x10E82FU) != 0U ? 0xCAD2AU : 0xCAD12U);
    f_0C9D0C(u16(2U), u16(8U), u16(0x33U), u16(0xBU), 0xCAD06U);
}

// P1 0x0C987C..0x0C98F1, routine
void CampaignActor::f_0C987C() {
    w8(0x10E82FU, 0xFFU);
    f_0C9D0C(u16(3U), u16(8U), u16(0x35U), u16(0xBU), r8(0x10E82EU) != 0U ? 0xCAD2AU : 0xCAD1EU);
    f_0C9D0C(u16(3U), u16(0xCU), u16(0x3FU), u16(0xFU), r8(0x10E830U) != 0U ? 0xCAD5AU : 0xCAD42U);
    f_0C9D0C(u16(7U), u16(8U), u16(0x38U), u16(0xBU), 0xCAD36U);
}

// P1 0x0C98F2..0x0C9967, routine
void CampaignActor::f_0C98F2() {
    w8(0x10E830U, 0xFFU);
    f_0C9D0C(u16(3U), u16(0xCU), u16(0x3FU), u16(0xFU), r8(0x10E82FU) != 0U ? 0xCAD5AU : 0xCAD4EU);
    f_0C9D0C(u16(3U), u16(0xCU), u16(0x4AU), u16(0xFU), r8(0x10E831U) != 0U ? 0xCAD8AU : 0xCAD72U);
    f_0C9D0C(u16(8U), u16(0xCU), u16(0x42U), u16(0xFU), 0xCAD66U);
}

// P1 0x0C9968..0x0C99B5, routine
void CampaignActor::f_0C9968() {
    w16(0x10E84CU, 0xFFFFU);
    w8(0x10E831U, 0xFFU);
    f_0C9D0C(u16(3U), u16(0xCU), u16(0x4AU), u16(0xFU), r8(0x10E830U) != 0U ? 0xCAD8AU : 0xCAD7EU);
    f_0C9D0C(u16(7U), u16(0xCU), u16(0x4DU), u16(0xFU), 0xCAD96U);
}

// P1 0x0C99B6..0x0C99CD, routine
void CampaignActor::f_0C99B6() {
    w8(0x10E832U, 0xFFU);
    f_0C9D04(u16(8U), u16(6U), 0xCADA2U);
}

// P1 0x0C99CE..0x0C99E5, routine
void CampaignActor::f_0C99CE() {
    w8(0x10E833U, 0xFFU);
    f_0C9D04(u16(7U), u16(7U), 0xCADAEU);
}

// P1 0x0C99E6..0x0C99FD, routine
void CampaignActor::f_0C99E6() {
    w8(0x10E834U, 0xFFU);
    f_0C9D04(u16(6U), u16(6U), 0xCADBAU);
}

// P1 0x0C99FE..0x0C9A15, routine
void CampaignActor::f_0C99FE() {
    w8(0x10E835U, 0xFFU);
    f_0C9D04(u16(5U), u16(5U), 0xCADC6U);
}

// P1 0x0C9A16..0x0C9A2D, routine
void CampaignActor::f_0C9A16() {
    w8(0x10E836U, 0xFFU);
    f_0C9D04(u16(7U), u16(7U), 0xCADD2U);
}

// P1 0x0C9A2E..0x0C9A45, routine
void CampaignActor::f_0C9A2E() {
    w8(0x10E837U, 0xFFU);
    f_0C9D04(u16(7U), u16(4U), 0xCAE1AU);
}

// P1 0x0C9A46..0x0C9A5D, routine
void CampaignActor::f_0C9A46() {
    w8(0x10E838U, 0xFFU);
    f_0C9D04(u16(7U), u16(5U), 0xCAE26U);
}

// P1 0x0C9A5E..0x0C9A75, routine
void CampaignActor::f_0C9A5E() {
    w8(0x10E839U, 0xFFU);
    f_0C9D04(u16(6U), u16(6U), 0xCAE32U);
}

// P1 0x0C9A76..0x0C9A8D, routine
void CampaignActor::f_0C9A76() {
    w8(0x10E83AU, 0xFFU);
    f_0C9D04(u16(6U), u16(6U), 0xCADBAU);
}

// P1 0x0C9A8E..0x0C9AA5, routine
void CampaignActor::f_0C9A8E() {
    w8(0x10E83BU, 0xFFU);
    f_0C9D04(u16(5U), u16(5U), 0xCADC6U);
}

// P1 0x0C9AA6..0x0C9ABD, routine
void CampaignActor::f_0C9AA6() {
    w8(0x10E83CU, 0xFFU);
    f_0C9D04(u16(7U), u16(4U), 0xCAE3EU);
}

// P1 0x0C9ABE..0x0C9AD5, routine
void CampaignActor::f_0C9ABE() {
    w8(0x10E83DU, 0xFFU);
    f_0C9D04(u16(7U), u16(5U), 0xCAE26U);
}

// P1 0x0C9AD6..0x0C9AED, routine
void CampaignActor::f_0C9AD6() {
    w8(0x10E83EU, 0xFFU);
    f_0C9D04(u16(6U), u16(6U), 0xCAE4AU);
}

// P1 0x0C9AEE..0x0C9B05, routine
void CampaignActor::f_0C9AEE() {
    w8(0x10E83FU, 0xFFU);
    f_0C9D04(u16(7U), u16(7U), 0xCADDEU);
}

// P1 0x0C9B06..0x0C9B1D, routine
void CampaignActor::f_0C9B06() {
    w8(0x10E840U, 0xFFU);
    f_0C9D04(u16(6U), u16(6U), 0xCADBAU);
}

// P1 0x0C9B1E..0x0C9B35, routine
void CampaignActor::f_0C9B1E() {
    w8(0x10E841U, 0xFFU);
    f_0C9D04(u16(5U), u16(5U), 0xCADC6U);
}

// P1 0x0C9B36..0x0C9B4D, routine
void CampaignActor::f_0C9B36() {
    w8(0x10E842U, 0xFFU);
    f_0C9D04(u16(7U), u16(4U), 0xCAE56U);
}

// P1 0x0C9B4E..0x0C9B65, routine
void CampaignActor::f_0C9B4E() {
    w8(0x10E843U, 0xFFU);
    f_0C9D04(u16(7U), u16(5U), 0xCAE62U);
}

// P1 0x0C9B66..0x0C9B7D, routine
void CampaignActor::f_0C9B66() {
    w8(0x10E844U, 0xFFU);
    f_0C9D04(u16(7U), u16(6U), 0xCAE6EU);
}

// P1 0x0C9B7E..0x0C9B95, routine
void CampaignActor::f_0C9B7E() {
    w8(0x10E845U, 0xFFU);
    f_0C9D04(u16(8U), u16(7U), 0xCAE7AU);
}

// P1 0x0C9B96..0x0C9BAD, routine
void CampaignActor::f_0C9B96() {
    w8(0x10E846U, 0xFFU);
    f_0C9D04(u16(7U), u16(4U), 0xCADEAU);
}

// P1 0x0C9BAE..0x0C9BDF, routine
void CampaignActor::f_0C9BAE() {
    if (r8(0x10E847U) != 0U) {
        if (r8(0x10E847U) != 1U) return;
        w8(0x10E847U, r8(0x10E847U) + 1U);
        f_0C9D04(u16(8U), u16(5U), 0xCAE86U);
        return;
    }
    w8(0x10E847U, r8(0x10E847U) + 1U);
    word(0x4EU, r16(lng(0x6EU)));
    byte(0x58U) = 0U;
    byte(0x14U) &= 0x7FU;
    f_0C9D04(u16(7U), u16(5U), 0xCADF6U);
}

// P1 0x0D1FC4..0x0D2063, state
void CampaignActor::f_0D1FC4() {
    lng(0x50U, 0xD0658U);
    snap_to_floor();
    word(0x4EU, 0x30U);
    lng(0x76U, 0xD0852U);
    word(0x7CU, 0x280U);
    word(0x7EU, 0x280U);
    byte(0x93U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    byte(0x9DU) = 0U;
    word(0x74U, 0xAU);
    byte(0x96U) = 1U;
    byte(0x97U) = 0U;
    flash_palette(0xCEU);
    const auto a0 = u32(spawn(0x738F8U, 0xEU).a0);
    w32(a0 + 0x6CU, a + 0x80U);
    w8(a0 + 0x70U, 1U);
    palette(0xDU, 0U);
    palette(0xCEU, 0U);
    byte(0x14U) &= 0x7FU;
    word(0x7AU, 0U);
    set(0xD2064U);
}

// P1 0x0D2064..0x0D20C1, state
void CampaignActor::f_0D2064() {
    if (word(0x7AU) == 6U) {
        if (f_08F14C()) {
            f_0D20FC();
            return;
        }
    }
    byte(0x12U) = byte(0x18U);
    byte(0x92U) = 0xFFU;
    byte(0x14U) &= 0x7FU;
    byte(0x58U) = 0U;
    f_0D3674(u16(0U));
    f_06BBBA(u16(0x10U), u16(0x30U));
    free_terrain_slot();
    word(0x64U, 0x8810U);
    word(0x1EU, 0x8810U);
    word(0x8AU, 0U);
    word(0x8CU, 0U);
    byte(0x14U) &= 0xBFU;
    set(0xD20C2U);
    f_0D20C2();
}

// P1 0x0D20C2..0x0D20FB, state
void CampaignActor::f_0D20C2() {
    if (bit(0x13U, 6U)) {
        lng(0x60U, 0U);
        slide_surface();
    } else {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        collide_surface();
    }
    tick();
    if (bit(0x14U, 7U)) {
        f_0D20FC();
        return;
    }
    if (offscreen(0xD0664U)) {
        leave();
        return;
    }
    const auto got = boarding_player(0xD066CU);
    const auto d0 = u16(u16(got));
    const auto carry = got >= 0;
    if (!carry) return;
    word(0x6CU, d0);
    const auto got_2 = f_0D4070(u8(d0), u16(0xCU), u16(0U));
    const u16 d0_2 = got_2.d0;
    const auto carry_2 = got_2.carry;
    if (!carry_2) return;
    word(0x6EU, d0_2);
    f_0D3C38();
    set(0xD21E2U);
    sound(0x1090U);
    word(0x8AU, 0x1EU);
    byte(0x14U) |= 0x40U;
}

// P1 0x0D20FC..0x0D2187, routine
void CampaignActor::f_0D20FC() {
    byte(0x14U) |= 0x80U;
    sound(0x1034U);
    f_0D3650(u16(1U), u8(0U));
    const u32 a0 = f_0D2F2A();
    w32(a0 + 0x30U, 0xFFF30000U);
    w32(a0 + 0x34U, 0x180000U);
    w16(a0 + 0x4EU, 0xAU);
    const u32 a0_2 = f_0D2F2A();
    w32(a0_2 + 0x30U, 0xB0000U);
    w32(a0_2 + 0x34U, 0x150000U);
    w16(a0_2 + 0x4EU, 7U);
    const u32 a0_3 = f_0D2F2A();
    w32(a0_3 + 0x30U, 0x80000U);
    w32(a0_3 + 0x34U, 0xFFFC0000U);
    w16(a0_3 + 0x4EU, 5U);
    const auto a0_4 = u32(spawn(0xD2DE6U, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 0U, 0U);
    leave();
}

// P1 0x0D21E2..0x0D224B, state
void CampaignActor::f_0D21E2() {
    byte(0x9BU) = 0U;
    byte(0x98U) = 0U;
    byte(0x92U) = 0U;
    lng(0x70U, 0U);
    const auto a0 = u32(spawn(0xD2A18U, 0xEU).a0);
    w16(a0 + 0x6EU, word(0x6EU));
    byte(0x95U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x94U) = 0U;
    byte(0x99U) = 0U;
    if (u8(f_0921DE(u8(word(0x6CU)))) != 0U) {
        f_0D3674(u16(2U));
        set(0xD224CU);
        f_0D224C();
        return;
    }
    f_0D3674(u16(1U));
    set(0xD224CU);
    f_0D224C();
}

// P1 0x0D224C..0x0D228F, state
void CampaignActor::f_0D224C() {
    if (bit(0x13U, 6U)) {
        lng(0x60U, 0U);
        ground_move_surface();
    } else {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        air_move_surface();
    }
    f_003094();
    if (!tick()) {
        f_0D2936();
        return;
    }
    set(0xD2290U);
    f_0D2936();
}

// P1 0x0D2290..0x0D2303, state
void CampaignActor::f_0D2290() {
    spawn(0xD32D4U, 0x1DU);
    const auto a0 = u32(spawn(0xD2D9AU, 0x2CU, 0x1013ECU).a0);
    place(a0, 0xFFF8U, 0U);
    byte(0x95U) = 0xFFU;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    byte(0x94U) = 0U;
    f_0D3674(u16(4U));
    byte(0x93U) = 0x12U;
    word(0x7CU, 0x280U);
    word(0x7EU, 0x280U);
    lng(0x84U, 0x100000U);
    byte(0x9AU) = 0U;
    sound(0x108BU);
    set(0xD2304U);
    f_0D2304();
}

// P1 0x0D2304..0x0D2371, state
void CampaignActor::f_0D2304() {
    air_move_surface();
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = r16(a0);
    f_0D36F8(u8(v));
    const auto got = f_0D3690(v, u8(v));
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        if (d0 == 0U) {
            f_0D25BA();
            return;
        }
        if (d0 == 2U) {
            f_0D2724();
            return;
        }
        f_0D2626();
        return;
    }
    const auto d7 = lng(0x84U);
    const u32 d7_2 = u32(s32(d7) >> 1) + (s32(d7) >> 2);
    lng(0x34U, lng(0x34U) + d7_2);
    lng(0x84U, d7_2);
    if (s32(d7_2) < 0x1000) set(0xD2378U);
    f_0D39E0();
    f_0D3C50();
    f_003094();
    tick();
    f_0D2936();
}

// P1 0x0D2372..0x0D2377, state
void CampaignActor::f_0D2372() {
    f_0D3674(u16(4U));
    f_0D2378();
}

// P1 0x0D2378..0x0D2389, state
void CampaignActor::f_0D2378() {
    byte(0x95U) = 0U;
    byte(0x9AU) = 0U;
    lng(0x70U, 0U);
    set(0xD238AU);
    f_0D238A();
}

// P1 0x0D238A..0x0D242F, state
void CampaignActor::f_0D238A() {
    air_move_surface();
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = r16(a0);
    f_0D36F8(u8(v));
    if ((v & 0x80U) != 0U) {
        f_0D278C();
        return;
    }
    const auto got = f_0D3690(v, u8(v));
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        if (d0 == 0U) {
            f_0D25BA();
            return;
        }
        if (d0 == 2U) {
            f_0D2724();
            return;
        }
        f_0D2626();
        return;
    }
    if (word(0x7CU) != 0x280U || word(0x7EU) != 0x280U) {
        lng(0x70U, 0U);
        byte(0x9AU) = 0U;
    } else {
        const auto d7 = u16(byte(0x9AU));
        byte(0x9AU) = u8((d7 + 1U) & 0x3FU);
        const auto d7_2 = u32(s16(r16(s16(d7 + d7) + 0xD06FEU)));
        lng(0x34U, lng(0x34U) + d7_2);
        lng(0x70U, lng(0x70U) - d7_2);
    }
    if (f_0D3B2E(u8(d0))) set(0xD24ECU);
    f_0D39E0();
    f_0D3C50();
    f_003094();
    tick();
    f_0D2936();
}

// P1 0x0D2430..0x0D2449, state
void CampaignActor::f_0D2430() {
    byte(0x95U) = 0U;
    lng(0x34U, 0x20000U);
    byte(0x99U) = 0U;
    lng(0x70U, 0U);
    set(0xD244AU);
    f_0D244A();
}

// P1 0x0D244A..0x0D24EB, state
void CampaignActor::f_0D244A() {
    air_move_surface();
    if (bit(0x13U, 6U)) {
        f_0D3BF2();
    } else {
        f_0D3C1A();
    }
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = r16(a0);
    const auto kept = word(0x7CU);
    f_0D3942(u8(v));
    word(0x7CU, kept);
    if ((v & 0x80U) != 0U) {
        f_0D278C();
        return;
    }
    const auto got = f_0D3690(v, u8(v));
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        if (d0 == 0U) {
            f_0D25BA();
            return;
        }
        if (d0 == 2U) {
            f_0D2724();
            return;
        }
        f_0D2626();
        return;
    }
    if (f_0D3B2E(u8(d0))) set(0xD2502U);
    const auto v_2 = u32(word(0x7CU));
    word(0x7CU, v_2 - 0xE0U);
    if (u16(v_2) < 0xE0U) {
        spawn(0xD2ABEU, 0x1DU);
        word(0x7CU, 0U);
        set(0xD2372U);
    }
    f_0D39C6();
    f_0D3C50();
    f_003094();
    tick();
    f_0D2936();
}

// P1 0x0D24EC..0x0D2501, state
void CampaignActor::f_0D24EC() {
    lng(0x70U, 0U);
    word(0x7CU, 0U);
    f_0D3674(u16(5U));
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    f_0D2502();
}

// P1 0x0D2502..0x0D250B, state
void CampaignActor::f_0D2502() {
    byte(0x99U) = 0xFFU;
    set(0xD250CU);
    f_0D250C();
}

// P1 0x0D250C..0x0D25B9, state
void CampaignActor::f_0D250C() {
    air_move_surface();
    if (bit(0x13U, 6U)) {
        f_0D3BF2();
    } else {
        f_0D3C1A();
    }
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = r16(a0);
    const auto kept = u32(word(0x7CU));
    f_0D3942(u8(v));
    if ((v & 0x80U) != 0U) {
        f_0D278C();
        return;
    }
    u16 d0{};
    if (word(0x7CU) != 0U || u16(kept) == 0U) {
        d0 = v;
    } else {
        spawn(0xD2ABEU, 0x1DU);
        d0 = v;
    }
    const auto got = f_0D3690(d0, u8(d0));
    const u16 d0_2 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        if (d0_2 == 0U) {
            f_0D25BA();
            return;
        }
        if (d0_2 == 2U) {
            f_0D2724();
            return;
        }
        f_0D2626();
        return;
    }
    if (!bit(0x13U, 6U)) set(0xD2430U);
    if ((d0_2 & 2U) == 0U) set(0xD2430U);
    f_0D39C6();
    f_0D3C50();
    f_003094();
    tick();
    f_0D2936();
}

// P1 0x0D25BA..0x0D25D9, routine
void CampaignActor::f_0D25BA() {
    lng(0x70U, 0U);
    byte(0x99U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    f_0D3674(u16(0U));
    set(0xD25DAU);
    f_0D25DA();
}

// P1 0x0D25DA..0x0D2625, state
void CampaignActor::f_0D25DA() {
    if (bit(0x13U, 6U)) {
        lng(0x60U, 0U);
        ground_move_surface();
    } else {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        air_move_surface();
    }
    f_003094();
    tick();
    f_0D3B4A(u16(0xCU), u16(0x18U), u8(1U));
    set(0xD2064U);
    f_0D2936();
}

// P1 0x0D2626..0x0D2661, routine
void CampaignActor::f_0D2626() {
    sound(0x10E9U);
    lng(0x70U, 0U);
    f_06BBD8(u16(0x10U), u16(0x2CU));
    byte(0x99U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    f_0D3674(u16(6U));
    word(0x82U, 0U);
    byte(0x9DU) = 0xFFU;
    set(0xD2662U);
    f_0D2662();
}

// P1 0x0D2662..0x0D2723, state
void CampaignActor::f_0D2662() {
    if (bit(0x13U, 6U)) {
        lng(0x60U, 0U);
        collide_surface();
    } else {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        collide_surface();
    }
    if (bit(0x13U, 6U)) {
        f_0D3BF2();
    } else {
        f_0D3C1A();
    }
    if (f_0D3B72(u16(1U))) {
        f_0D2724();
        return;
    }
    if (byte(0x94U) == 0U) {
        const u32 a0 = f_09F192(u8(word(0x6CU)));
        if ((r16(a0) & 0x20U) != 0U) {
            byte(0x94U) = 0xFFU;
            f_0D3674(u16(7U));
            f_0D3B4A(u16(0xCU), u16(0x18U), u8(4U));
            const auto a0_2 = u32(spawn(0xD2C28U, 0x2CU, 0x1013ECU).a0);
            place(a0_2, 0x12U, 0x12U);
            spawn(0xD2CB0U, 0x1DU);
            free_terrain_slot();
        }
    }
    f_003094();
    tick();
    f_0D2936();
}

// P1 0x0D2724..0x0D2785, routine
void CampaignActor::f_0D2724() {
    if (byte(0x94U) == 0U) f_0D3B4A(u16(0xCU), u16(0x18U), u8(0U));
    const auto a0 = u32(spawn(0x5096U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
    byte(0x94U) = 0xFFU;
    sound(0x1034U);
    set(0xD2786U);
    f_003094();
    tick();
    strike(0xD05E8U);
    f_0D2936();
}

// P1 0x0D2786..0x0D278B, state
void CampaignActor::f_0D2786() {
    leave_with_children();
}

// P1 0x0D278C..0x0D27FF, routine
void CampaignActor::f_0D278C() {
    sound(0x10E9U);
    lng(0x70U, 0U);
    word(0x82U, 0x1EU);
    byte(0x94U) = 0xFFU;
    f_0D3B4A(u16(0xCU), u16(0x18U), u8(4U));
    const auto a0 = u32(spawn(0xD2C28U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0x12U, 0x12U);
    spawn(0xD2CB0U, 0x1DU);
    f_0D3674(u16(8U));
    lng(0x34U, 0U);
    byte(0x14U) |= 0x80U;
    lng(0x30U, 0U);
    free_terrain_slot();
    set(0xD2800U);
    f_0D2800();
}

// P1 0x0D2800..0x0D2935, state
void CampaignActor::f_0D2800() {
    if ((u8(rng()) & 3U) == 0U) f_0CE5D4(u16(0xFFD8U), u16(0x18U));
    if (!floor_below(0xFFF2U).hit) {
        lng(0x34U, lng(0x34U) - 0x800U);
    } else {
        lng(0x34U, lng(0x34U) + 0x800U);
    }
    const auto d7 = lng(0x30U);
    lng(0x30U, s32(d7 + 0x12000U) <= 0x180000 ? d7 + 0x12000U : 0x180000U);
    air_move_surface();
    f_0D3B72(u16(8U));
    const auto d0 = u32(strike(0xD05C8U).hit_class);
    if (u16(d0) == 0U && sword(0x3CU) <= 0x110 && !bit(0x14U, 0U)) {
        f_003094();
        tick();
        f_0D2936();
        return;
    }
    sound(0x1034U);
    f_0D3650(u16(1U), u8(0U));
    const u32 a0 = f_0D2F2A();
    w32(a0 + 0x30U, 0xFFF30000U);
    w32(a0 + 0x34U, 0x180000U);
    w16(a0 + 0x4EU, 0xAU);
    const u32 a0_2 = f_0D2F2A();
    w32(a0_2 + 0x30U, 0xB0000U);
    w32(a0_2 + 0x34U, 0x150000U);
    w16(a0_2 + 0x4EU, 7U);
    const u32 a0_3 = f_0D2F2A();
    w32(a0_3 + 0x30U, 0x80000U);
    w32(a0_3 + 0x34U, 0xFFFC0000U);
    w16(a0_3 + 0x4EU, 5U);
    const auto a0_4 = u32(spawn(0xD2DE6U, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 0U, 0U);
    set(0xD2786U);
    f_003094();
    tick();
    strike(0xD05D8U);
    f_0D2936();
}

// P1 0x0D2936..0x0D2A17, routine
void CampaignActor::f_0D2936() {
    if (byte(0x94U) == 0U) {
        if (word(0x8AU) != 0U) {
            f_0D3CA8();
            byte(0x14U) &= 0x7FU;
            byte(0x58U) = 0U;
            if (word(0x8CU) != 0U) {
                word(0x8CU, word(0x8CU) - 1U);
            } else {
                const auto v = u32(word(0x8AU));
                word(0x8AU, v - 1U);
                if (u16(v) == 1U) byte(0x14U) &= 0xBFU;
                if ((word(0x8AU) & 2U) != 0U) {
                    byte(0x12U) = byte(0x17U);
                } else {
                    byte(0x12U) = byte(0x18U);
                }
            }
        } else {
            if (f_0D3CA8()) {
                word(0x8AU, 0x3CU);
                word(0x8CU, 2U);
                byte(0x14U) |= 0x40U;
                sound(0x1089U);
            }
            byte(0x58U) = 0U;
        }
        if (!bit(0x14U, 7U)) {
            const u32 a0 = f_09F192(u8(word(0x6CU)));
            const auto v_2 = u8(r16(a0));
            if (byte(0x9DU) == 0U) f_0D3A36(v_2);
            f_0D3D18();
        }
        if (!f_0D4070(u8(word(0x6CU)), u16(0xCU), word(0x70U)).carry) set(0xD2064U);
        terrain_slot(0xD0648U);
    }
    const auto v_3 = u32(byte(0x98U));
    byte(0x98U) = u8(v_3 - 1U);
    if (u8(v_3) >= 1U) return;
    byte(0x98U) = 0U;
    byte(0x97U) = 0U;
}

// P1 0x0D2A18..0x0D2A5F, state
void CampaignActor::f_0D2A18() {
    f_003076(u16(0U), u16(0U));
    const auto v = word(0x6EU);
    const auto v_2 = u16(v + v);
    lng(0x76U, r32(s16(v_2 + v_2) + 0xD0CC4U));
    const auto v_3 = word(0x6EU);
    palette(r16(s16(v_3 + v_3) + 0x69BC4U), 0U);
    f_0D3674(r16(lng(0xCU) + 0x7AU));
    set(0xD2A60U);
    f_0D2A60();
}

// P1 0x0D2A60..0x0D2ABD, state
void CampaignActor::f_0D2A60() {
    refresh();
    const auto a4 = lng(0xCU);
    if (r8(a4 + 0x92U) != 0U) {
        leave();
        return;
    }
    if (!f_0022C2().carry) {
        leave();
        return;
    }
    word(0x1EU, r16(a4 + 0x1EU));
    byte(0x93U) = r8(a4 + 0x93U);
    word(0x3CU, word(0x3CU) + r8(a4 + 0x80U));
    word(0x40U, word(0x40U) + r8(a4 + 0x81U));
    const auto v = u32(r16(a4 + 0x7AU));
    if (u16(v) == word(0x7AU)) {
        tick();
        return;
    }
    f_0D3674(u16(v));
    tick();
}

// P1 0x0D2ABE..0x0D2AF5, state
void CampaignActor::f_0D2ABE() {
    f_003076(u16(0U), u16(0U));
    palette(0xFU, 0U);
    anim(0xD1ABCU, 0x100U);
    sound(0x1090U);
    set(0xD2AF6U);
    f_0D2AF6();
}

// P1 0x0D2AF6..0x0D2B2D, state
void CampaignActor::f_0D2AF6() {
    refresh();
    const auto a4 = lng(0xCU);
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) + 2U);
    word(0x3CU, word(0x3CU) + r8(a4 + 0x80U));
    word(0x40U, word(0x40U) + r8(a4 + 0x81U));
    if (!tick()) return;
    leave();
}

// P1 0x0D2B2E..0x0D2B67, state
void CampaignActor::f_0D2B2E() {
    const auto d0 = u8(rng());
    f_003076(u16(0U), u16((d0 & 3U) - 1U));
    palette(0xFU, 0U);
    anim(0xD1EBAU, 0x100U);
    set(0xD2B68U);
    f_0D2B68();
}

// P1 0x0D2B68..0x0D2B8D, state
void CampaignActor::f_0D2B68() {
    refresh();
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) + 4U);
    if (!tick()) return;
    leave();
}

// P1 0x0D2BE0..0x0D2C0F, state
void CampaignActor::f_0D2BE0() {
    palette(0xFU, 0U);
    anim(0xD2B8EU, 0x100U);
    byte(0x13U) |= 2U;
    byte(0x13U) |= 1U;
    set(0xD2C10U);
    f_0D2C10();
}

// P1 0x0D2C10..0x0D2C27, state
void CampaignActor::f_0D2C10() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0D2C28..0x0D2C5B, state
void CampaignActor::f_0D2C28() {
    palette(0xFU, 0U);
    anim(0xD1F0CU, 0x100U);
    lng(0x30U, 0xFFFD8000U);
    lng(0x34U, 0x40000U);
    set(0xD2C5CU);
    f_0D2C5C();
}

// P1 0x0D2C5C..0x0D2CAF, state
void CampaignActor::f_0D2C5C() {
    collide_surface();
    if (bit(0x13U, 6U)) {
        const auto a0 = u32(spawn(0xD2BE0U, 0x2CU, 0x1013ECU).a0);
        place(a0, 2U, 0xCU);
        leave();
        return;
    }
    lng(0x34U, lng(0x34U) - 0x5000U);
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) + 3U);
    tick();
}

// P1 0x0D2CB0..0x0D2CDD, state
void CampaignActor::f_0D2CB0() {
    f_003076(u16(0U), u16(0U));
    palette(0xFU, 0U);
    anim(0xD1F5EU, 0x100U);
    set(0xD2CDEU);
    f_0D2CDE();
}

// P1 0x0D2CDE..0x0D2D03, state
void CampaignActor::f_0D2CDE() {
    refresh();
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) - 1U);
    if (!tick()) return;
    leave();
}

// P1 0x0D2D42..0x0D2D79, state
void CampaignActor::f_0D2D42() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x2DU, 0U);
    anim(0xD2D04U, 0x100U);
    const auto a4 = lng(0xCU);
    w8(a4 + 0x9BU, r8(a4 + 0x9BU) + 1U);
    set(0xD2D7AU);
    f_0D2D7A();
}

// P1 0x0D2D7A..0x0D2D99, state
void CampaignActor::f_0D2D7A() {
    refresh();
    if (!tick()) return;
    const auto a4 = lng(0xCU);
    w8(a4 + 0x9BU, r8(a4 + 0x9BU) - 1U);
    leave();
}

// P1 0x0D2D9A..0x0D2DCD, state
void CampaignActor::f_0D2D9A() {
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    palette(0x204U, 0U);
    anim(0x6CFCU, 0x100U);
    set(0xD2DCEU);
    f_0D2DCE();
}

// P1 0x0D2F5A..0x0D2FB7, state
void CampaignActor::f_0D2F5A() {
    const auto a4 = lng(0xCU);
    w8(a4 + 0x96U, r8(a4 + 0x96U) - 1U);
    palette(0xEU, 0U);
    palette(0xFU, 0U);
    byte(0x12U) = byte(0x17U);
    anim(0xD1C88U, 0x100U);
    byte(0x13U) |= 0x20U;
    sound(0x10F5U);
    byte(0x9CU) = 0U;
    lng(0x8EU, 0U);
    refresh();
    set(0xD2FB8U);
    f_0D2FB8();
}

// P1 0x0D2FB8..0x0D313B, state
void CampaignActor::f_0D2FB8() {
    if (byte(0x9CU) != 0U) {
        const auto got = strike(0xD2F4AU);
        const auto d0 = u32(got.hit_class);
        const auto a0 = u32(got.target);
        if (a0 != 0U && u16(d0) != 0U) {
            const auto v = u16(word(0x40U) + 4U);
            const auto a1 = r32(a0 + 0x50U);
            const auto v_2 = u16(r16(a1 + 4U) - (r16(a1 + 8U) >> 1) + r16(a0 + 0x40U));
            if (s16(v) <= s16(v_2)) {
                if (s16(v - 8U) >= s16(v_2)) {
                    lng(0x8EU, 0U);
                } else {
                    lng(0x8EU, lng(0x8EU) + 0x3000U);
                }
            } else {
                lng(0x8EU, lng(0x8EU) - 0x3000U);
            }
        }
    }
    const auto kept = lng(0x34U);
    lng(0x34U, lng(0x34U) + lng(0x8EU));
    collide_surface();
    lng(0x34U, kept);
    if (offscreen(0xD0664U)) {
        f_0D313C();
        leave();
        return;
    }
    const auto v_3 = u32(word(0x30U) >> 4);
    const auto d7 = u16(u16(v_3) <= 3U ? u32(u16(v_3)) : 3U);
    const auto v_4 = u16(d7 + d7);
    const auto d0_2 = u32(strike(r32(s16(v_4 + v_4) + 0xD05F8U)).hit_class);
    if (u16(d0_2) != 0U || bit(0x14U, 0U)) {
        const u32 a0_2 = f_0D2F2A();
        w32(a0_2 + 0x30U, 0x200000U);
        w32(a0_2 + 0x34U, 0x180000U);
        w16(a0_2 + 0x4EU, 7U);
        const u32 a0_3 = f_0D2F2A();
        w32(a0_3 + 0x30U, 0x1A0000U);
        w32(a0_3 + 0x34U, 0x30000U);
        w16(a0_3 + 0x4EU, 6U);
        const auto a0_4 = u32(spawn(0xD2DE6U, 0x2CU, 0x1013ECU).a0);
        place(a0_4, 0U, 0U);
    } else {
        if (!bit(0x13U, 6U)) {
            word(0x1EU, r16(lng(0xCU) + 0x1EU));
            word(0x1EU, word(0x1EU) + 3U);
            tick();
            const auto a0_6 = u32(spawn(0xD31E8U, 0x1DU).a0);
            w16(a0_6 + 0x6CU, 0xFFECU);
            w16(a0_6 + 0x6EU, 4U);
            return;
        }
        const u32 a0_5 = f_0D2F2A();
        w32(a0_5 + 0x30U, 0U);
        w32(a0_5 + 0x34U, 0U);
        w16(a0_5 + 0x4EU, 0U);
    }
    sound(0x1025U);
    f_0D313C();
    release_palettes();
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    f_00507E();
}

// P1 0x0D313C..0x0D3145, routine
void CampaignActor::f_0D313C() {
    const auto a4 = lng(0xCU);
    w8(a4 + 0x96U, r8(a4 + 0x96U) + 1U);
}

// P1 0x0D31E8..0x0D322D, state
void CampaignActor::f_0D31E8() {
    f_003076(word(0x6CU), word(0x6EU));
    anim(0xD3146U, 0x100U);
    palette(0x37CU, 0U);
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        set(0xD322EU);
        f_0D322E();
        return;
    }
    byte(0x13U) |= 1U;
    set(0xD322EU);
    f_0D322E();
}

// P1 0x0D322E..0x0D3277, state
void CampaignActor::f_0D322E() {
    const auto a4 = lng(0xCU);
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) - 1U);
    lng(0x30U, 0U - (r32(a4 + 0x30U) + 0x70000U));
    advance();
    if (tick()) {
        leave();
        return;
    }
    if (!offscreen(0xD0664U)) return;
    leave();
}

// P1 0x0D32C6..0x0D32D3, routine
auto CampaignActor::f_0D32C6() -> R0D32C6 {
    const auto v = u32(r16(lng(0xCU) + 0x7AU));
    return {u16(v), u16(v) == word(0x7AU)};
}

// P1 0x0D32D4..0x0D3305, state
void CampaignActor::f_0D32D4() {
    f_003076(u16(0U), u16(0U));
    palette(0xFU, 0U);
    anim(0xD1AE6U, 0x100U);
    word(0x7AU, 0U);
    set(0xD3306U);
    f_0D3306();
}

// P1 0x0D3306..0x0D333D, state
void CampaignActor::f_0D3306() {
    refresh();
    const auto a4 = lng(0xCU);
    word(0x3CU, word(0x3CU) + r8(a4 + 0x80U));
    word(0x40U, word(0x40U) + r8(a4 + 0x81U));
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) + 2U);
    if (!tick()) return;
    const auto got = f_0D32C6();
    const u16 d0 = got.d0;
    const auto zero = got.zero;
    if (zero) return;
    f_0D333E(d0);
}

// P1 0x0D333E..0x0D334F, routine
void CampaignActor::f_0D333E(u16 d0) {
    word(0x7AU, d0);
    const auto v = u16(d0 + d0);
    switch (r32(s16(v + v) + 0xD329AU)) {
    case 0xD3432U: {
        byte(0x7EU) = r8(lng(0xCU) + 0x7EU);
        const auto d0_2 = u16(byte(0x7EU));
        const auto v_2 = u16(d0_2 + d0_2);
        anim(r32(s16(v_2 + v_2) + 0xD353AU), 0x100U);
        set(0xD345EU);
        f_0D345E();
        return;
    }
    case 0xD33A0U: {
        word(0x88U, 2U);
        lng(0x30U, r32(lng(0xCU) + 0x30U));
        const auto v_3 = lng(0x30U);
        const auto d0_3 = u16(v_3 != 0U ? (s32(v_3) >= 0 ? 4U : 0U) : 2U);
        const auto v_4 = u16(d0_3 + d0_3);
        anim(r32(s16(v_4 + v_4) + 0xD353AU), 0x100U);
        set(0xD33E6U);
        f_0D33E6();
        return;
    }
    case 0xD3352U: {
        anim(0xD1B30U, 0x100U);
        set(0xD3368U);
        f_0D3368();
        return;
    }
    default: fail();
    }
}

// P1 0x0D3368..0x0D339F, state
void CampaignActor::f_0D3368() {
    refresh();
    const auto a4 = lng(0xCU);
    word(0x3CU, word(0x3CU) + r8(a4 + 0x80U));
    word(0x40U, word(0x40U) + r8(a4 + 0x81U));
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) + 2U);
    if (!tick()) return;
    leave();
}

// P1 0x0D33E6..0x0D3431, state
void CampaignActor::f_0D33E6() {
    const auto got = f_0D32C6();
    const u16 d0 = got.d0;
    const auto zero = got.zero;
    if (!zero) {
        f_0D333E(d0);
        return;
    }
    const auto d7 = r32(lng(0xCU) + 0x30U);
    if (d7 == lng(0x30U)) {
        f_0D34A2();
        return;
    }
    lng(0x30U, d7);
    const auto d0_2 = u16(d7 != 0U ? (s32(d7) >= 0 ? 4U : 0U) : 2U);
    const auto v = u16(d0_2 + d0_2);
    anim(r32(s16(v + v) + 0xD353AU), 0x100U);
    f_0D34A2();
}

// P1 0x0D345E..0x0D34A1, state
void CampaignActor::f_0D345E() {
    const auto got = f_0D32C6();
    const u16 d0 = got.d0;
    const auto zero = got.zero;
    if (!zero) {
        f_0D333E(d0);
        return;
    }
    const auto v = u32(r8(lng(0xCU) + 0x7EU));
    if (u8(v) == byte(0x7EU)) {
        word(0x88U, r8(lng(0xCU) + 0x7CU));
        f_0D34A2();
        return;
    }
    byte(0x7EU) = u8(v);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xD353AU), 0x100U);
    word(0x88U, r8(lng(0xCU) + 0x7CU));
    f_0D34A2();
}

// P1 0x0D34A2..0x0D3539, routine
void CampaignActor::f_0D34A2() {
    if (r8(lng(0xCU) + 0x92U) != 0U) {
        anim(0xD1B30U, 0x100U);
        set(0xD3368U);
        f_0D3368();
        return;
    }
    refresh();
    const auto a4 = lng(0xCU);
    word(0x3CU, word(0x3CU) + r8(a4 + 0x80U));
    word(0x40U, word(0x40U) + r8(a4 + 0x81U));
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) + 2U);
    const auto d7 = u32(u16(word(0x88U) << 3));
    word(0x3CU, word(0x3CU) + r16(d7 + 0xD354EU));
    word(0x40U, word(0x40U) + r16(d7 + 0xD3550U));
    const auto kept = lng(0x20U);
    const auto kept_2 = word(0x24U);
    tick();
    refresh();
    const auto a4_2 = lng(0xCU);
    word(0x3CU, word(0x3CU) + r8(a4_2 + 0x80U));
    word(0x40U, word(0x40U) + r8(a4_2 + 0x81U));
    word(0x24U, kept_2);
    lng(0x20U, kept);
    word(0x3CU, word(0x3CU) + r16(d7 + 0xD3552U));
    word(0x40U, word(0x40U) + r16(d7 + 0xD3554U));
    word(0x1EU, word(0x1EU) - 3U);
    tick();
}

// P1 0x0D3576..0x0D35BB, state
void CampaignActor::f_0D3576() {
    f_003076(u16(0xAU), u16(0x1BU));
    const auto v = word(0x6EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x6A0F4U), 0x100U);
    const auto v_3 = word(0x6EU);
    palette(r16(s16(v_3 + v_3) + 0x69BC4U), 0U);
    set(0xD35BCU);
    f_0D35BC();
}

// P1 0x0D35BC..0x0D360B, state
void CampaignActor::f_0D35BC() {
    refresh();
    const auto a4 = lng(0xCU);
    if (r8(a4 + 0x92U) != 0U) {
        leave();
        return;
    }
    if ((r8(a4 + 0x13U) & 0x40U) == 0U) {
        leave();
        return;
    }
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) - 1U);
    if (!tick()) return;
    const auto a4_2 = lng(0xCU);
    w8(a4_2 + 0x97U, 0U);
    w8(a4_2 + 0x98U, 0U);
    leave();
}

// P1 0x0D3674..0x0D368F, routine
void CampaignActor::f_0D3674(u16 d0) {
    word(0x7AU, d0);
    const auto v = u16(d0 + d0);
    anim(r32(lng(0x76U) + s16(v + v)), 0x100U);
}

// P1 0x0D3690..0x0D36F7, routine
auto CampaignActor::f_0D3690(u16 d0, u8 d1) -> R0D3690 {
    if (f_08F13E()) return {u16(0U), true};
    if ((r8(0x10F000U) & 0x80U) != 0U) {
        byte(0x14U) &= 0x7FU;
    } else if (bit(0x14U, 7U)) return {u16(1U), true};
    if (byte(0x99U) == 0U || (d1 & 0x22U) != 0x22U) return {d0, false};
    return {u16(0U), true};
}

// P1 0x0D36F8..0x0D3811, routine
void CampaignActor::f_0D36F8(u8 d0) {
    if (word(0x8CU) != 0U) {
        f_0D3912();
        return;
    }
    if ((d0 & 8U) == 0U) {
        if ((d0 & 4U) == 0U) {
            const auto v = u32(word(0x7EU));
            const auto v_2 = u16(v + 0x40U);
            const auto v_3 = u16(v - 0x40U);
            word(0x7EU, u16(v) <= 0x280U ? (u16(v) >= 0x280U ? v : (v_2 <= 0x280U ? v_2 : 0x280U)) : (v_3 >= 0x280U ? v_3 : 0x280U));
            lng(0x30U, 0U);
        } else {
            const auto v_4 = u32(word(0x7EU));
            word(0x7EU, v_4 - 0x80U);
            if (u16(v_4) < 0x80U) word(0x7EU, 0U);
            lng(0x30U, 0xFFFC0000U);
        }
    } else {
        word(0x7EU, word(0x7EU) + 0x80U);
        if (word(0x7EU) >= 0x500U) word(0x7EU, 0x480U);
        lng(0x30U, 0x40000U);
    }
    if ((d0 & 1U) != 0U) {
        word(0x7CU, word(0x7CU) + 0x80U);
        if (word(0x7CU) >= 0x500U) word(0x7CU, 0x480U);
        lng(0x34U, 0x40000U);
        return;
    }
    if ((d0 & 2U) == 0U) {
        const auto v_5 = u32(word(0x7CU));
        const auto v_6 = u16(v_5 + 0x40U);
        const auto v_7 = u16(v_5 - 0x40U);
        word(0x7CU, u16(v_5) <= 0x280U ? (u16(v_5) >= 0x280U ? v_5 : (v_6 <= 0x280U ? v_6 : 0x280U)) : (v_7 >= 0x280U ? v_7 : 0x280U));
        lng(0x34U, 0U);
        return;
    }
    const auto v_8 = u32(word(0x7CU));
    word(0x7CU, v_8 - 0x80U);
    if (u16(v_8) < 0x80U) word(0x7CU, 0U);
    lng(0x34U, 0xFFFC0000U);
}

// P1 0x0D3912..0x0D3941, routine
void CampaignActor::f_0D3912() {
    const auto v = u16((byte(0x59U) & 0x1FU) << 3);
    const u32 a4 = bit(0x8DU, 0U) ? 0xD3812U : 0xD3892U;
    lng(0x30U, r32(a4 + s16(v)));
    lng(0x34U, r32(a4 + 4U + s16(v)));
}

// P1 0x0D3942..0x0D39C5, routine
void CampaignActor::f_0D3942(u8 d0) {
    if (word(0x8CU) != 0U) {
        f_0D3912();
        return;
    }
    if ((d0 & 8U) == 0U) {
        if ((d0 & 4U) == 0U) {
            lng(0x30U, 0U);
        } else {
            lng(0x30U, 0xFFFC0000U);
        }
    } else {
        lng(0x30U, 0x40000U);
    }
    if ((d0 & 1U) != 0U) {
        lng(0x34U, 0x40000U);
        return;
    }
    if ((d0 & 2U) != 0U) {
        word(0x7CU, word(0x7CU) + 0xE0U);
        if (word(0x7CU) >= 0x900U) word(0x7CU, 0x820U);
        lng(0x34U, 0xFFFC0000U);
        return;
    }
    const auto v = u32(word(0x7CU));
    word(0x7CU, v - 0xE0U);
    if (u16(v) < 0xE0U) word(0x7CU, 0U);
    lng(0x34U, 0U);
}

// P1 0x0D39C6..0x0D39DF, routine
void CampaignActor::f_0D39C6() {
    byte(0x93U) = byte(0x7CU);
    const auto d1 = u16(byte(0x93U));
    word(0x80U, r16(s16(d1 + d1) + 0xD06C4U));
}

// P1 0x0D39E0..0x0D3A35, routine
void CampaignActor::f_0D39E0() {
    const auto v = u8((byte(0x7CU) << 3) + byte(0x7EU));
    if (v != byte(0x93U)) {
        if (v != 0x12U) {
            if (byte(0x93U) == 0x12U) f_0D3674(u16(3U));
        } else {
            f_0D3674(u16(4U));
        }
        byte(0x93U) = v;
    }
    const auto d1 = u32(byte(0x93U));
    if (u8(d1) == 0x12U) return;
    word(0x80U, r16(s16(d1 + d1) + 0xD0674U));
}

// P1 0x0D3A36..0x0D3B2D, routine
void CampaignActor::f_0D3A36(u8 d0) {
    u8 d0_2{};
    u16 d7{};
    u32 a0{};
    u8 d0_3{};
    bool carry{};
    u32 a0_2{};
    if (bit(0x13U, 6U)) {
        f_0D3BF2();
    } else {
        f_0D3C1A();
    }
    if (byte(0x94U) != 0U || (d0 & 0x40U) == 0U || byte(0x97U) != 0U || byte(0x96U) == 0U) return;
    if (bit(0x13U, 6U)) {
        const auto got = f_0923B0(u8(word(0x6CU)));
        d0_2 = u8(got.d0);
        d7 = got.d7;
        if (d0_2 != 0U) {
            if (!f_0923C8(d7)) goto at_0D3B2A;
            f_0923D8(u8(word(0x6CU)), u16(0xEU), u16(0x1FU));
            f_0D3BF2();
        }
        byte(0x98U) = 0x20U;
        byte(0x97U) = 0xFFU;
        a0 = u32(spawn(0xD3576U, 0x1DU).a0);
        w16(a0 + 0x6EU, word(0x6EU));
    } else {
        const auto got_2 = f_0D4256(u8(word(0x6CU)));
        d0_3 = got_2.d0;
        carry = got_2.carry;
        if (carry) {
            word(0x74U, d0_3);
            byte(0x98U) = 0x20U;
            byte(0x97U) = 0xFFU;
            spawn(0xD2B2EU, 0x1DU);
            a0_2 = u32(spawn(0xD2F5AU, 0xEU, 0x1013ECU).a0);
            place(a0_2, 0U, 0U);
            w8(a0_2 + 0x5BU, byte(0x5BU));
        }
    }
at_0D3B2A:;
}

// P1 0x0D3B2E..0x0D3B49, routine
bool CampaignActor::f_0D3B2E(u8 d0) {
    if ((d0 & 2U) == 0U || !bit(0x13U, 6U)) return false;
    return true;
}

// P1 0x0D3B4A..0x0D3B71, routine
void CampaignActor::f_0D3B4A(u16 d0, u16 d1, u8 d2) {
    byte(0x94U) = 0xFFU;
    byte(0x92U) = 0xFFU;
    f_0D4070(u8(word(0x6CU)), d0, d1);
    f_0D410C(u8(word(0x6CU)), d2);
}

// P1 0x0D3B72..0x0D3B7D, routine
bool CampaignActor::f_0D3B72(u16 d0) {
    if (word(0x82U) >= 0x88U) {
        fail("trap");
        return {};
    }
    if (word(0x82U) < 0x1EU) {
        word(0x82U, word(0x82U) + d0);
        return false;
    }
    const auto v = u16(word(0x82U) - 0x1EU);
    if (r16(s16(v + v) + 0xD077EU) == 0U) return true;
    release_palettes();
    const auto v_2 = u16(word(0x82U) - 0x1EU);
    palette(r16(s16(v_2 + v_2) + 0xD077EU), 0U);
    word(0x82U, word(0x82U) + d0);
    return false;
}

// P1 0x0D3BF2..0x0D3C19, routine
void CampaignActor::f_0D3BF2() {
    f_0D3CD0();
    const auto d0 = u8(f_0923B0(u8(word(0x6CU))).d0);
    f_0D414A(u8(word(0x6CU)), u8(4U), d0, u8(1U), u16(0x30U));
}

// P1 0x0D3C1A..0x0D3C37, routine
void CampaignActor::f_0D3C1A() {
    f_0D3CD0();
    const auto got = f_0D4320(u8(word(0x6CU)));
    const u8 d1 = got.d1;
    const u8 d2 = got.d2;
    if (d2 != 5U) {
        f_0D3C38();
        return;
    }
    word(0x74U, d1);
    f_0D3C38();
}

// P1 0x0D3C38..0x0D3C4F, routine
void CampaignActor::f_0D3C38() {
    f_0D414A(u8(word(0x6CU)), u8(4U), u8(word(0x74U)), u8(5U), u16(0x30U));
}

// P1 0x0D3C50..0x0D3C95, routine
void CampaignActor::f_0D3C50() {
    if (bit(0x13U, 6U) || byte(0x9BU) != 0U) return;
    const auto got = floor_below(0xFFE0U);
    const auto d0 = u16(got.d0);
    const auto d7 = u32(got.d7);
    const auto carry = got.hit;
    if (!carry || u16(d7 >> 16) == 1U) return;
    const auto a0 = u32(spawn(0xD2D42U, 0x1DU).a0);
    place(a0, 0xFFF8U, d0);
}

// P1 0x0D3C96..0x0D3CA7, animation callback
void CampaignActor::f_0D3C96() {
    spawn(0xD2ABEU, 0x1DU);
}

// P1 0x0D3CA8..0x0D3CCF, routine
bool CampaignActor::f_0D3CA8() {
    if (!f_0D4294(u8(word(0x6CU)))) return false;
    if (word(0x4EU) != 0U) return true;
    byte(0x14U) |= 0x80U;
    return true;
}

// P1 0x0D3CD0..0x0D3CE7, routine
void CampaignActor::f_0D3CD0() {
    const auto kept = lng(0x50U);
    lng(0x50U, 0U);
    f_0D4294(u8(word(0x6CU)));
    lng(0x50U, kept);
}

// P1 0x0D3D18..0x0D3D67, routine
void CampaignActor::f_0D3D18() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto d0 = u8(r16(a0));
    u8 d0_2{};
    if ((d0 & 2U) == 0U) {
        d0_2 = d0;
    } else {
        strike(0xD3CE8U);
        d0_2 = d0;
    }
    u8 d0_3{};
    if ((d0_2 & 4U) == 0U) {
        d0_3 = d0_2;
    } else {
        strike(0xD3CF8U);
        d0_3 = d0_2;
    }
    if ((d0_3 & 8U) == 0U) return;
    strike(0xD3D08U);
}

// P1 0x0D3D68..0x0D3DD7, routine
bool CampaignActor::f_0D3D68() {
    const auto flag = word(0x6EU) != 0U;
    const u32 a4 = flag ? 0x10E8A6U : 0x10E882U;
    if (r16(a4) == 0U) {
        w8(a4 + 0x1CU, r8(a4 + 0x1CU) >> 1);
        w32(flag ? 0x10C318U : 0x10C314U, 0x8ED2CU);
        return false;
    }
    if (r8(a4 + 0x1CU) != 0U && r16(a4 + 0x12U) == r16(0x10000EU)) {
        if (!f_08F13E()) {
            w8(a4 + 0x1CU, 0U);
            return true;
        }
    }
    w16(a4, 0U);
    w8(a4 + 0x1CU, 1U);
    w32(flag ? 0x10C318U : 0x10C314U, 0x8ED2CU);
    return false;
}

// P1 0x0D3DD8..0x0D3E05, routine
void CampaignActor::f_0D3DD8() {
    const auto flag = word(0x6EU) != 0U;
    const u32 a4 = flag ? 0x10E8A6U : 0x10E882U;
    w16(a4, 0U);
    w8(a4 + 0x1CU, 2U);
    w32(flag ? 0x10C318U : 0x10C314U, 0x8ED2CU);
}

// P1 0x0D3E06..0x0D3E1B, routine
void CampaignActor::f_0D3E06() {
    f_0D3E30(0x10E882U);
    f_0D3E30(0x10E8A6U);
}

// P1 0x0D651A..0x0D6535, state
void CampaignActor::f_0D651A() {
    byte(0x90U) = 0xFFU;
    sound(0x10BAU);
    f_0D6874();
    set(0xD6536U);
}

// P1 0x0D6536..0x0D653B, state
void CampaignActor::f_0D6536() {
    set(0xD653CU);
    f_0D653C();
}

// P1 0x0D653C..0x0D6559, state
void CampaignActor::f_0D653C() {
    f_0D69AE();
    f_0D6B2E();
    f_0D69F2();
    if (word(0x78U) != 0U) {
        f_0D6A14();
        return;
    }
    set(0xD655AU);
    f_0D6A14();
}

// P1 0x0D655A..0x0D658D, state
void CampaignActor::f_0D655A() {
    const auto d0 = lng(0x30U);
    lng(0x30U, d0 + d0);
    f_0D7298();
    word(0x6CU, 0x100U);
    if (sword(0x3CU) > 0xA0) word(0x6CU, 0U - word(0x6CU));
    word(0x6EU, 0x20U);
    byte(0x8EU) = 4U;
    set(0xD658EU);
    f_0D658E();
}

// P1 0x0D658E..0x0D6591, state
void CampaignActor::f_0D658E() {
    f_0D6A14();
}

// P1 0x0D6592..0x0D65AF, state
void CampaignActor::f_0D6592() {
    if (s16(u16(rng())) < 0) {
        word(0x70U, 0x1000U);
        byte(0x8EU) = 0U;
        set(0xD65B0U);
        f_0D65B0();
        return;
    }
    sound(0x1023U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    const auto got = spawn(0x5096U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    emitter(0xD79E2U);
    const auto got_2 = spawn(0xD731EU, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    const auto got_3 = spawn(0xD7332U, 0x2CU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 0U, 0U);
    const auto got_4 = spawn(0xD7346U, 0x2CU);
    const auto a0_4 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_4, 0U, 0U);
    const auto got_5 = spawn(0xD731EU, 0x2CU);
    const auto a0_5 = u32(got_5.a0);
    const auto carry_5 = got_5.made;
    if (!carry_5) {
        w8(a0_5 + 0x13U, r8(a0_5 + 0x13U) ^ 1U);
        f_0D681C();
        return;
    }
    inherit(a0_5, 0U, 0U);
    w8(a0_5 + 0x13U, r8(a0_5 + 0x13U) ^ 1U);
    f_0D681C();
}

// P1 0x0D65B0..0x0D65DB, state
void CampaignActor::f_0D65B0() {
    word(0x6CU, 0x12CU - word(0x3CU));
    word(0x6EU, 0x100U - word(0x40U));
    if (sword(0x40U) >= 0x120) {
        f_0D6AA4();
        return;
    }
    set(0xD65DCU);
    f_0D6AA4();
}

// P1 0x0D65DC..0x0D6623, state
void CampaignActor::f_0D65DC() {
    sound(0x1023U);
    byte(0x8AU) |= 2U;
    f_0D662E();
    stop();
    word(0x70U, 0x200U);
    word(0x6CU, 0xFF00U);
    word(0x6EU, 0U);
    byte(0x8EU) = 0U;
    anim(0U, 0x100U);
    set(0xD6624U);
    f_0D6624();
}

// P1 0x0D6624..0x0D662D, state
void CampaignActor::f_0D6624() {
    word(0x70U, word(0x70U) + 0x200U);
    f_0D6AA4();
}

// P1 0x0D662E..0x0D665D, routine
void CampaignActor::f_0D662E() {
    const u32 a0 = f_0D665E(0x5096U);
    w16(a0 + 0x64U, 0xE0EDU);
    w16(a0 + 0x1EU, 0xE0EDU);
    f_0D665E(0xD6678U);
    f_0D665E(0xD6678U);
    f_0D665E(0xD6678U);
}

// P1 0x0D665E..0x0D6677, routine
u32 CampaignActor::f_0D665E(u32 a1) {
    const auto got = spawn(a1, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return a0;
    f_0D6738(u16(0U), u16(0U), a0);
    return a0;
}

// P1 0x0D6678..0x0D670B, state
void CampaignActor::f_0D6678() {
    const auto d0 = u16(random(7U));
    const auto v = u16(d0 + d0);
    anim(r32(s16(v + v) + 0xD7A34U), 0x100U);
    if (r8(s16(d0) + 0xD7A50U) != 0U) {
        palette(0x20BU, 0U);
    } else {
        palette(0x20AU, 0U);
    }
    f_0065A2();
    const auto d0_2 = u8(rng());
    const auto d0_3 = u8(rng());
    const auto got = polar(((d0_3 & 3U) + 1U) << 16, u8((d0_2 & 0x7FU) + 0x3FU));
    const auto d0_4 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_4);
    lng(0x34U, d1);
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    set(0xD670CU);
    f_0D670C();
}

// P1 0x0D670C..0x0D6737, state
void CampaignActor::f_0D670C() {
    advance();
    if (tick()) {
        leave();
        return;
    }
    if (!offscreen(0xD79D2U, false)) return;
    leave();
}

// P1 0x0D6738..0x0D674B, routine
void CampaignActor::f_0D6738(u16 d0, u16 d1, u32 a0) {
    f_002EAA(d0, d1, a0 + 0x28U, a + 0x28U);
}

// P1 0x0D681C..0x0D6827, state
void CampaignActor::f_0D681C() {
    byte(0x8AU) |= 2U;
    leave();
}

// P1 0x0D682A..0x0D683B, state
void CampaignActor::f_0D682A() {
    byte(0x90U) = 0U;
    f_0D6874();
    set(0xD683CU);
}

// P1 0x0D683C..0x0D6841, state
void CampaignActor::f_0D683C() {
    set(0xD6842U);
    f_0D6842();
}

// P1 0x0D6842..0x0D6873, state
void CampaignActor::f_0D6842() {
    if ((r8(lng(0xCU) + 0x8AU) & 2U) != 0U) {
        word(0x76U, 0U);
        set(0xD655AU);
    }
    f_0D6FAA();
    f_0D69F2();
    if (word(0x78U) != 0U) {
        f_0D6A14();
        return;
    }
    set(0xD655AU);
    f_0D6A14();
}

// P1 0x0D6874..0x0D69AD, routine
void CampaignActor::f_0D6874() {
    if (byte(0x90U) != 0U) f_0D6F2A(word(0x76U));
    const auto v = word(0x6EU);
    const auto v_2 = word(0x70U);
    const auto v_3 = word(0x72U);
    const auto v_4 = word(0x74U);
    word(0x76U, word(0x6CU));
    word(0x78U, v);
    word(0x72U, v_2);
    word(0x7CU, v_3);
    word(0x7AU, v_4);
    const auto got = spawn(0xD7004U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto d0 = u16(difficulty(0xF860CU));
    word(0x4EU, d0);
    const auto d0_2 = u16(difficulty(0xF8690U));
    word(0x70U, d0_2);
    const auto d0_3 = u32(difficulty(0xF86D2U));
    word(0x74U, d0_3 >> 1);
    byte(0x8AU) &= 0xFEU;
    byte(0x8AU) &= 0xFDU;
    f_0D6DAC();
    palette(0x23BU, 0U);
    flash_palette(0x30CU);
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    byte(0x13U) |= 1U;
    lng(0x50U, 0xD79A6U);
    byte(0x88U) = 0U;
    byte(0x89U) = 0U;
    byte(0x8DU) = 0U;
    byte(0x8CU) = 0U;
    byte(0x8EU) = 0U;
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    stop();
    word(0x80U, word(0x4EU) >> 1);
    f_0D6AE8();
    f_0063CE(u16(0xFFF0U));
    if (byte(0x90U) == 0U) return;
    const auto got_2 = spawn(0xD742CU, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) return;
    inherit(a0_2, 0U, 0U);
}

// P1 0x0D69AE..0x0D69F1, routine
void CampaignActor::f_0D69AE() {
    if (byte(0x8DU) != 0U) byte(0x8DU) = u8(byte(0x8DU) - 1U);
    byte(0x8CU) = 0U;
    if (f_0D4320(u8(0U)).d0 != 0U) byte(0x8CU) |= 1U;
    if (f_0D4320(u8(1U)).d0 == 0U) return;
    byte(0x8CU) |= 2U;
}

// P1 0x0D69F2..0x0D6A13, routine
void CampaignActor::f_0D69F2() {
    if (word(0x76U) != 0U || bit(0x8AU, 0U)) return;
    byte(0x8AU) |= 1U;
    f_0D6AF8();
    f_0D6DAC();
}

// P1 0x0D6A14..0x0D6AA3, routine
void CampaignActor::f_0D6A14() {
    f_0D6DDC();
    if (word(0x76U) != 0U) word(0x76U, word(0x76U) - 1U);
    if (word(0x78U) != 0U) word(0x78U, word(0x78U) - 1U);
    if ((u8(rng()) & 0x3FU) == 0U) f_0D6AE8();
    if (hurt()) {
        byte(0x58U) = 0U;
        f_0D6AE8();
    }
    if (bit(0x14U, 7U)) set(0xD6592U);
    advance();
    f_003094();
    f_0D6EEA(u16(s32(lng(0x3CU) - lng(0x44U)) >> 8), u16(s32(lng(0x40U) - lng(0x48U)) >> 8));
    if (!offscreen(0xD79CAU)) {
        tick();
        return;
    }
    set(0xD681CU);
    tick();
}

// P1 0x0D6AA4..0x0D6AE7, routine
void CampaignActor::f_0D6AA4() {
    f_0D6DDC();
    advance();
    f_003094();
    f_0D6EEA(u16(s32(lng(0x3CU) - lng(0x44U)) >> 8), u16(s32(lng(0x40U) - lng(0x48U)) >> 8));
    if (!offscreen(0xD79CAU)) {
        tick();
        return;
    }
    set(0xD681CU);
    tick();
}

// P1 0x0D6AE8..0x0D6AF7, routine
void CampaignActor::f_0D6AE8() {
    byte(0x8FU) = u8(u8(rng()) & 0xFU);
}

// P1 0x0D6AF8..0x0D6B2D, routine
void CampaignActor::f_0D6AF8() {
    const auto got = spawn(0xD7088U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w16(a0 + 0x7AU, word(0x7AU));
    w16(a0 + 0x7CU, word(0x7CU));
    w16(a0 + 0x70U, word(0x72U));
}

// P1 0x0D6B2E..0x0D6B6B, routine
void CampaignActor::f_0D6B2E() {
    const u8 d0 = f_0D6B6C();
    const auto got = f_0D6D8E(d0);
    const u16 d0_2 = got.d0;
    const u16 d1 = got.d1;
    const auto v = word(0x40U);
    word(0x6CU, d0_2 - word(0x3CU));
    word(0x6EU, d1 - v);
    byte(0x8EU) = 0U;
    if (byte(0x8DU) != 0U) byte(0x8EU) = 2U;
    if (word(0x4EU) > word(0x80U)) return;
    byte(0x8EU) = 4U;
}

// P1 0x0D6B6C..0x0D6BB7, routine
u8 CampaignActor::f_0D6B6C() {
    byte(0x93U) = u8(f_003360().d0);
    byte(0x91U) = f_0D6BB8(u8(0U));
    byte(0x92U) = f_0D6BB8(u8(1U));
    auto d2 = u16(0xF000U);
    auto d1 = u8(0U);
    auto d0 = u16(0U);
    u8 d1_2{};
    while (ok) {
        const u16 d3 = f_0D6BE2(d0);
        const auto v = u16(d0 + 1U);
        const auto flag = s16(d3) <= s16(d2);
        d1_2 = flag ? d1 : u8(d0);
        if (v >= 0x10U) break;
        d2 = flag ? d2 : d3;
        d1 = d1_2;
        d0 = v;
    }
    return d1_2;
}

// P1 0x0D6BB8..0x0D6BE1, routine
u8 CampaignActor::f_0D6BB8(u8 d0) {
    const u32 a0 = d0 != 0U ? 0x10153CU : 0x101494U;
    const auto v = u16(r16(a0 + 0x3CU) - 0x20U);
    const auto d0_2 = u16(s16(v) >= 0 ? u32(v) : 0U);
    const auto v_2 = u16(r16(a0 + 0x40U) + 0x10U - 0x140U);
    const auto d1 = u16(s16(v_2) >= 0 ? u32(v_2) : 0U);
    const auto d0_3 = u16(divu(s16(d0_2) < 0xE0 ? u32(d0_2) : 0xDFU, 0x38U));
    const auto v_3 = u16(d0_3 + d0_3);
    const auto v_4 = u16(v_3 + v_3 + divu(s16(d1) < 0x80 ? u32(d1) : 0x7FU, 0x20U));
    u8 d0_4{};
    if (v_4 < 0x10U) {
        d0_4 = u8(v_4);
    } else {
        d0_4 = u8(0U);
    }
    return d0_4;
}

// P1 0x0D6BE2..0x0D6BFF, routine
u16 CampaignActor::f_0D6BE2(u16 d0) {
    word(0x7EU, 0U);
    f_0D6C00(d0);
    f_0D6C74(u8(d0));
    f_0D6CD0(d0);
    return word(0x7EU);
}

// P1 0x0D6C00..0x0D6C55, routine
void CampaignActor::f_0D6C00(u16 d0) {
    if ((byte(0x93U) & 3U) == 0U) return;
    const u16 d0_2 = f_0D6C56(d0, byte(0x92U), u8(1U));
    const u16 d0_3 = f_0D6C56(d0, byte(0x91U), u8(0U));
    const auto v = byte(0x93U);
    const u16 d0_4 = (v & 1U) != 0U ? d0_3 : d0_2;
    word(0x7EU, word(0x7EU) + (u16(d0_4 + ((v & 2U) != 0U ? d0_2 : d0_4)) >> 1));
}

// P1 0x0D6C56..0x0D6C73, routine
u16 CampaignActor::f_0D6C56(u16 d0, u8 d1, u8 d2) {
    const u8 d0_2 = f_0D6CEA(d0, d1);
    const auto d0_3 = u16((d0_2 & 0xFF00U) | r8(d0_2 + 0xD7A57U));
    return (shr(byte(0x8CU), d2 & 7U) & 1U) == 0U ? d0_3 : u16(d0_3 + d0_3);
}

// P1 0x0D6C74..0x0D6CCF, routine
void CampaignActor::f_0D6C74(u8 d0) {
    const auto got = f_0D6D70(d0);
    const u16 d0_2 = got.d0;
    const u16 d1 = got.d1;
    const auto v = u32(byte(0x8CU));
    if (u8(v) == 0U) return;
    const u32 a0 = (v & 1U) == 0U ? 0x10153CU : 0x101494U;
    if (s16(d0_2 - r16(a0 + 0x3CU) + 0x30U) < 0) return;
    const auto v_2 = u16(d1 - r16(a0 + 0x40U) + 0x10U);
    if ((s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) > word(0x74U)) return;
    word(0x7EU, sword(0x7EU) >> 1);
}

// P1 0x0D6CD0..0x0D6CE9, routine
void CampaignActor::f_0D6CD0(u16 d0) {
    const u8 d0_2 = f_0D6CEA(d0, byte(0x8FU));
    word(0x7EU, word(0x7EU) + ((d0_2 & 0xFF00U) | r8(d0_2 + 0xD7A5EU)));
}

// P1 0x0D6CEA..0x0D6D17, routine
u8 CampaignActor::f_0D6CEA(u16 d0, u8 d1) {
    const auto v = u8((u8(d0) >> 2) - (d1 >> 2));
    const u16 d0_2 = s8(v) >= 0 ? u16((d0 & 0xFF00U) | v) : u16((d0 & 0xFF00U) | u8(0U - v));
    const auto v_2 = u8((d0 & 3U) - (d1 & 3U));
    const auto v_3 = u8(d0_2 + (s8(v_2) >= 0 ? v_2 : 0U - v_2));
    if (u16((d0_2 & 0xFF00U) | v_3) <= 6U) return v_3;
    fail("trap");
    return {};
}

// P1 0x0D6D70..0x0D6D8D, routine
auto CampaignActor::f_0D6D70(u8 d0) -> R0D6D70 {
    return {u16((d0 >> 2) * 0x38U + 0x3CU), u16((d0 & 3U) * 0x20U + 0x150U)};
}

// P1 0x0D6D8E..0x0D6DAB, routine
auto CampaignActor::f_0D6D8E(u8 d0) -> R0D6D8E {
    return {u16((d0 >> 2) * 0x40U + 0x40U), u16((d0 & 3U) * 0x20U + 0x150U)};
}

// P1 0x0D6DAC..0x0D6DDB, routine
void CampaignActor::f_0D6DAC() {
    if (bit(0x8AU, 0U)) {
        anim(0xD75D8U, 0x100U);
        return;
    }
    anim(0xD74CCU, 0x100U);
}

// P1 0x0D6DDC..0x0D6ECD, routine
void CampaignActor::f_0D6DDC() {
    const auto d0 = u32(word(0x6CU));
    const auto d1 = u32(word(0x6EU));
    u32 d0_5{};
    u32 d1_3{};
    if (u16(d1) != 0U || u16(d0) != 0U) {
        const u8 d0_2 = f_0D748A(u16(d0), u16(d1));
        const u16 d0_3 = f_0D6ECE(word(0x70U));
        const auto v = u32(r8(byte(0x8EU) + 0xD7A66U));
        const auto got = polar(u32(s16(u8(v) == 0U ? d0_3 : (u8(v) == 1U ? d0_3 + (d0_3 >> 2) : (u8(v) == 2U ? u32(d0_3 + (d0_3 >> 1)) : u32(d0_3))))) << 8, d0_2);
        const auto d0_4 = u32(got.x);
        const auto d1_2 = u32(got.y);
        d0_5 = d0_4;
        d1_3 = d1_2;
    } else {
        d0_5 = d0;
        d1_3 = d1;
    }
    const auto v_2 = lng(0x34U);
    const auto v_3 = r8(byte(0x8EU) + 0xD7A67U);
    lng(0x30U, lng(0x30U) + sar(s32(d0_5 - lng(0x30U)), v_3 & 0x3FU));
    lng(0x34U, lng(0x34U) + sar(s32(d1_3 - v_2), v_3 & 0x3FU));
    const auto d0_6 = lng(0x30U);
    const u32 d0_7 = s32(d0_6) >= 0 ? d0_6 : (d0_6 & 0xFFFF0000U) | u16(0U - d0_6);
    if (d0_7 < 0x8000U) {
        if (s32(d0_7 ^ ((u32(word(0x6CU)) << 16) - d0_7)) <= 0) lng(0x30U, u32(s32(lng(0x30U)) >> 1));
    }
    const auto d0_8 = lng(0x34U);
    const u32 d0_9 = s32(d0_8) >= 0 ? d0_8 : (d0_8 & 0xFFFF0000U) | u16(0U - d0_8);
    if (d0_9 >= 0x8000U || s32(d0_9 ^ ((u32(word(0x6EU)) << 16) - d0_9)) > 0) return;
    lng(0x34U, u32(s32(lng(0x34U)) >> 1));
}

// P1 0x0D6ECE..0x0D6EE9, routine
u16 CampaignActor::f_0D6ECE(u16 d0) {
    const auto v = word(0x6CU);
    const u16 d1 = s16(v) >= 0 ? v : u16(0U - v);
    if (d1 > 0x80U) return u16(divu(u32(d0) * d1, 0x80U));
    return d0;
}

// P1 0x0D6EEA..0x0D6F29, routine
void CampaignActor::f_0D6EEA(u16 d0, u16 d1) {
    const auto d0_2 = u16((s16(d0) >= 0 ? d0 : u16(0U - d0)) >= 0x200U ? u32(d0) : 0U);
    const auto d1_2 = u16((s16(d1) >= 0 ? d1 : u16(0U - d1)) >= 0x200U ? u32(d1) : 0U);
    u8 d0_3{};
    if (u16(d0_2 | d1_2) == 0U) {
        d0_3 = u8(d0_2);
    } else {
        const auto d0_4 = u8(heading(d0_2, d1_2));
        d0_3 = u8(u8(d0_4 - 4U) >> 3);
    }
    byte(0x88U) = d0_3;
}

// P1 0x0D6F2A..0x0D6FA9, routine
void CampaignActor::f_0D6F2A(u16 d0) {
    const auto d0_2 = u16(d0 <= 5U ? u32(d0) : 5U);
    if (d0_2 == 0U) return;
    auto d1 = word(0x6CU);
    u16 d0_3 = d0_2;
    while (ok) {
        if (d0_3 == 1U) break;
        const auto a0 = u32(spawn(0xD682AU, 0xEU).a0);
        inherit(a0, 0U, 0U);
        const auto v = u16(d0_3 - 1U + (d0_3 - 1U));
        const auto v_2 = u16(v + v);
        w16(a0 + 0x84U, r16(s16(v_2) + 0xD7A6CU));
        w16(a0 + 0x86U, r16(s16(v_2) + 0xD7A6EU));
        w16(a0 + 0x6CU, d1 + 0xAU);
        w16(a0 + 0x6EU, word(0x6EU));
        w16(a0 + 0x70U, word(0x70U));
        w16(a0 + 0x72U, word(0x72U));
        w16(a0 + 0x74U, word(0x74U));
        w16(a0 + 0x76U, 0U);
        d1 = u16(d1 + 0xAU);
        d0_3 = u16(d0_3 - 1U);
    }
}

// P1 0x0D6FAA..0x0D7003, routine
void CampaignActor::f_0D6FAA() {
    const auto a0 = lng(0xCU);
    const auto v = u16(r16(a0 + 0x3CU) + word(0x84U));
    const auto d0 = u16(s16(v) >= 0 ? u32(v) : 0U);
    const auto v_2 = u16(r16(a0 + 0x40U) + word(0x86U));
    const auto d1 = u16(s16(v_2) >= 0x100 ? u32(v_2) : 0x100U);
    const auto v_3 = word(0x40U);
    word(0x6CU, (s16(d0) <= 0x140 ? d0 : 0x140U) - word(0x3CU));
    word(0x6EU, (s16(d1) <= 0x200 ? d1 : 0x200U) - v_3);
    byte(0x8CU) = r8(a0 + 0x8CU);
}

// P1 0x0D7004..0x0D7059, state
void CampaignActor::f_0D7004() {
    f_003076(u16(0U), u16(0U));
    palette(0x23BU, 0U);
    flash_palette(0x30CU);
    anim(0xD76E4U, 0x100U);
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        byte(0x13U) &= 0xFEU;
        set(0xD705AU);
        f_0D705A();
        return;
    }
    byte(0x13U) |= 1U;
    set(0xD705AU);
    f_0D705A();
}

// P1 0x0D705A..0x0D7087, state
void CampaignActor::f_0D705A() {
    refresh();
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    const u32 a0 = f_002DD6().a0;
    if ((r8(a0 + 0x8AU) & 2U) == 0U) {
        tick();
        return;
    }
    set(0xD7318U);
    tick();
}

// P1 0x0D7088..0x0D713D, state
void CampaignActor::f_0D7088() {
    f_003076(u16(8U), u16(0xFFF0U));
    palette(0x23CU, 0U);
    flash_palette(0x30CU);
    byte(0x13U) |= 0x20U;
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        byte(0x13U) &= 0xFEU;
    } else {
        byte(0x13U) |= 1U;
    }
    word(0x4EU, u16(difficulty(0xF864EU)));
    stop();
    byte(0x8EU) = 0U;
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x82U, u16(random(word(0x7CU))));
    word(0x84U, u16(random(0x20U)) - 0x10U);
    word(0x86U, u16(random(0x20U)) - 0x10U);
    anim(0xD779AU, 0x100U);
    set(0xD713EU);
    f_0D713E();
}

// P1 0x0D713E..0x0D715B, state
void CampaignActor::f_0D713E() {
    refresh();
    f_0D72F6();
    if (!tick()) {
        f_0D71DC();
        return;
    }
    set(0xD715CU);
    f_0D71DC();
}

// P1 0x0D715C..0x0D7193, state
void CampaignActor::f_0D715C() {
    anim(0xD77C4U, 0x100U);
    f_00305A();
    f_0D7298();
    lng(0x50U, 0xD79B2U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    f_0D7258();
    set(0xD7194U);
    f_0D7194();
}

// P1 0x0D7194..0x0D71DB, state
void CampaignActor::f_0D7194() {
    if (word(0x7AU) == 0U) {
        const auto d1 = lng(0x34U);
        lng(0x30U, lng(0x30U) + (s32(lng(0x30U)) >> 4));
        lng(0x34U, lng(0x34U) + (s32(d1) >> 4));
    } else {
        word(0x7AU, word(0x7AU) - 1U);
        const auto v = word(0x82U);
        word(0x82U, v - 1U);
        if (s16(v - 1U) < 0) {
            word(0x82U, word(0x7CU));
            f_0D72AE();
        }
        f_0D6DDC();
    }
    advance();
    tick();
    f_0D71DC();
}

// P1 0x0D71DC..0x0D723F, routine
void CampaignActor::f_0D71DC() {
    const auto v = u32(byte(0x8BU));
    byte(0x8BU) = u8(v - 0x40U);
    if (u8(v) < 0x40U) f_0D7404();
    if (offscreen(0xD79D2U, false)) set(0xD7318U);
    if (hurt()) byte(0x58U) = 0U;
    if (u16(u32(strike(0xD7996U).hit_class)) != 0U) set(0xD7240U);
    if (!bit(0x14U, 7U)) return;
    sound(0x1022U);
    set(0xD7240U);
}

// P1 0x0D7240..0x0D7257, state
void CampaignActor::f_0D7240() {
    lng(0x50U, 0U);
    lng(0x60U, 0U);
    release_palettes();
    byte(0x5AU) = 0U;
    f_00507E();
}

// P1 0x0D7258..0x0D7297, routine
void CampaignActor::f_0D7258() {
    const auto d0 = u8(f_003360().d0);
    const auto v = u32(r8(lng(0xCU) + 0x8CU));
    const u32 v_2 = d0 & (u8(v) != 0U ? v : 3U);
    if (u8(v_2) == 0U || u8(v_2) == 3U) {
        byte(0x8CU) = u8((u8(rng()) & 1U) + 1U);
        return;
    }
    byte(0x8CU) = u8(v_2);
}

// P1 0x0D7298..0x0D72AD, routine
void CampaignActor::f_0D7298() {
    lng(0x34U, 0U - (((word(0x40U) - 0x100U) << 16) >> 5));
}

// P1 0x0D72AE..0x0D72F5, routine
void CampaignActor::f_0D72AE() {
    const auto got = f_0032A8(u8(byte(0x8CU) - 1U));
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (!carry) {
        word(0x6CU, 0xFF80U);
        word(0x6EU, 0U);
        return;
    }
    const auto v = r16(a0 + 0x40U);
    const auto v_2 = word(0x86U);
    const auto v_3 = word(0x40U);
    word(0x6CU, r16(a0 + 0x3CU) + word(0x84U) - word(0x3CU));
    word(0x6EU, v + 0x10U + v_2 - v_3);
}

// P1 0x0D72F6..0x0D7317, routine
void CampaignActor::f_0D72F6() {
    const auto a0 = lng(0xCU);
    const auto v = r16(a0 + 0x1EU);
    word(0x1EU, r8(a0 + 0x88U) <= 0xFU ? v + 1U : v - 1U);
}

// P1 0x0D7318..0x0D731D, state
void CampaignActor::f_0D7318() {
    leave();
}

// P1 0x0D731E..0x0D7331, state
void CampaignActor::f_0D731E() {
    anim(0xD77E8U, 0x100U);
    palette(0x23BU, 0U);
    f_005CA2();
}

// P1 0x0D7332..0x0D7345, state
void CampaignActor::f_0D7332() {
    anim(0xD783EU, 0x100U);
    palette(0x23BU, 0U);
    f_005CA2();
}

// P1 0x0D7346..0x0D7369, state
void CampaignActor::f_0D7346() {
    anim(0xD7894U, 0x100U);
    palette(0x23BU, 0U);
    f_005CA2();
}

// P1 0x0D736A..0x0D73CF, state
void CampaignActor::f_0D736A() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x37CU, 0U);
    anim(0xD78EAU, 0x100U);
    if ((u8(rng()) & 1U) == 0U) byte(0x13U) |= 1U;
    const u32 d0 = u32(s32(lng(0x30U)) >> 1) - 0xA0000U;
    lng(0x30U, s32(d0) < 0 ? d0 : 0U);
    lng(0x34U, 0U);
    set(0xD73D0U);
    f_0D73D0();
}

// P1 0x0D73D0..0x0D7403, state
void CampaignActor::f_0D73D0() {
    lng(0x30U, lng(0x30U) - 0x8000U);
    advance();
    if (tick()) {
        leave();
        return;
    }
    if (!offscreen(0xD79DAU)) return;
    leave();
}

// P1 0x0D7404..0x0D742B, routine
void CampaignActor::f_0D7404() {
    const auto got = spawn(0xD736AU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0x20U, 0U);
}

// P1 0x0D742C..0x0D7443, state
void CampaignActor::f_0D742C() {
    f_003076(u16(0U), u16(0U));
    lng(0x50U, 0xD79BEU);
    set(0xD7444U);
    f_0D7444();
}

// P1 0x0D7444..0x0D7489, state
void CampaignActor::f_0D7444() {
    if ((r8(lng(0xCU) + 0x8AU) & 2U) != 0U) set(0xD7318U);
    refresh();
    if (!hurt()) return;
    byte(0x58U) = 0U;
    if (((byte(0x59U) + 1U) & 7U) >= 3U) return;
    const auto a0 = lng(0xCU);
    w8(a0 + 0x8DU, r8(a0 + 0x8DU) | 0x10U);
}

// P1 0x0D748A..0x0D74CB, routine
u8 CampaignActor::f_0D748A(u16 d0, u16 d1) {
    u16 d2 = s16(d0) >= 0 ? d0 : u16(0U - d0);
    auto d4 = u16(0U);
    while (ok) {
        if (d2 <= 0x1F4U) break;
        d2 = u16(d2 >> 1);
        d4 = u16(d4 + 1U);
    }
    u16 d3 = s16(d1) >= 0 ? d1 : u16(0U - d1);
    auto d5 = u16(0U);
    while (ok) {
        if (d3 <= 0x1F4U) break;
        d3 = u16(d3 >> 1);
        d5 = u16(d5 + 1U);
    }
    const u8 d4_2 = d5 <= d4 ? u8(d4) : u8(d5);
    return u8(heading(u16(sar(s16(d0), d4_2 & 0x3FU)), u16(sar(s16(d1), d4_2 & 0x3FU))));
}

}  // namespace mslug2::recomp
