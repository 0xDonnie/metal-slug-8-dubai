// Generated from the original code by the drafting tool described in docs/reconstruction.md ("Later missions"), then
// compared with MAME state by state.
// Routines that belong to Mission 2.
#include "campaign_actor.h"

namespace mslug2::recomp {

// P1 0x002FC6..0x002FE3, routine
void CampaignActor::f_002FC6(u16 d0, u16 d1, u32 a0) {
    f_002EAA(u16(d0 + word(0x3CU)), u16(d1 + word(0x40U)), a0 + 0x28U, 0U);
}

// P1 0x0050F6..0x00510D, state
void CampaignActor::f_0050F6() {
    anim(0x6C18U, 0x100U);
    f_00518C(0x65C8U);
}

// P1 0x00510E..0x005125, state
void CampaignActor::f_00510E() {
    anim(0x7E16U, 0x100U);
    f_00518C(0x65F0U);
}

// P1 0x005126..0x005137, state
void CampaignActor::f_005126() {
    palette(0x26CU, 0U);
    f_005170();
}

// P1 0x005138..0x005161, state
void CampaignActor::f_005138() {
    anim(0x67F0U, 0x100U);
    lng(0x80U, 0x65B8U);
    palette(0x183U, 0U);
    f_0065A2();
    byte(0x13U) &= 0xFDU;
    lng(0x50U, 0U);
    set(0x535EU);
    f_00535E();
}

// P1 0x005162..0x00516F, state
void CampaignActor::f_005162() {
    palette(0x363U, 0U);
    f_005170();
}

// P1 0x005170..0x00518B, routine
void CampaignActor::f_005170() {
    anim(0x68B0U, 0x100U);
    lng(0x80U, 0x65C8U);
    f_0065A2();
    byte(0x13U) &= 0xFDU;
    lng(0x50U, 0U);
    set(0x535EU);
    f_00535E();
}

// P1 0x0148CC..0x0148D5, state
void CampaignActor::f_0148CC() {
    byte(0x7BU) = 0U;
    f_0148EE();
}

// P1 0x0148D6..0x0148ED, state
void CampaignActor::f_0148D6() {
    byte(0x7BU) = 1U;
    word(0x74U, word(0x72U));
    word(0x72U, word(0x70U));
    word(0x70U, word(0x6EU));
    f_0148EE();
}

// P1 0x0148EE..0x01497F, routine
void CampaignActor::f_0148EE() {
    release_palettes();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x1FU, 0U);
    byte(0x5FU) = 0U;
    if (word(0x6CU) != 0U) byte(0x13U) |= 1U;
    snap_to_floor();
    const auto d0 = u8(rng());
    const u32 v = d0 & 3U;
    if (u16(v) == 0U) {
        anim(0x14F36U, 0x100U);
        set(0x14996U);
        return;
    }
    if (u16(v) != 1U) {
        anim(0x14FB4U, 0x100U);
        set(0x14996U);
        return;
    }
    anim(0x14F78U, 0x100U);
    set(0x14996U);
}

// P1 0x014980..0x014995, state
void CampaignActor::f_014980() {
    anim(0x14F36U, 0x100U);
    set(0x14996U);
    f_014996();
}

// P1 0x014996..0x0149DF, state
void CampaignActor::f_014996() {
    stand();
    f_003094();
    tick();
    if (byte(0x7BU) == 1U) {
        if (f_014E56()) set(0x14C4CU);
        f_014E22();
        if (gone) return;
        return;
    }
    const auto v = u32(word(0x6EU));
    if (u16(v) == 0U || s16(v) > s16(r16(0x10E7A0U))) {
        f_014E22();
        if (gone) return;
        return;
    }
    set(0x14D3CU);
    f_014E22();
    if (gone) return;
}

// P1 0x0149E0..0x0149F5, state
void CampaignActor::f_0149E0() {
    lng(0x60U, u32(word(0x6EU)) << 8);
    word(0x78U, (0U & 0xFF00U) | byte(0x67U));
    f_0149F6();
}

// P1 0x0149F6..0x014A61, routine
void CampaignActor::f_0149F6() {
    release_palettes();
    lng(0x50U, 0x14F2AU);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x1FU, 0U);
    snap_to_floor();
    byte(0x5FU) = 0U;
    if (word(0x6CU) == 0U) {
        byte(0x13U) |= 1U;
        lng(0x60U, 0U - lng(0x60U));
    }
    anim(0x15330U, 0x100U);
    byte(0x7BU) = 2U;
    word(0x4EU, 1U);
    byte(0x7AU) = 0U;
    set(0x14A62U);
}

// P1 0x014A62..0x014AB9, state
void CampaignActor::f_014A62() {
    slide_surface();
    tick();
    if (byte(0x7AU) == 1U) set(0x14CC2U);
    if (!hurt()) {
        f_014E22();
        if (gone) return;
        return;
    }
    if (byte(0x58U) != 0x10U) {
        word(0x4EU, 1U);
    } else {
        byte(0x67U) = u8(word(0x78U));
        set(0x14ABAU);
    }
    byte(0x14U) &= 0x7FU;
    byte(0x58U) = 0U;
    f_014E22();
    if (gone) return;
}

// P1 0x014ABA..0x014AF7, state
void CampaignActor::f_014ABA() {
    lng(0x50U, 0U);
    word(0x4EU, 1U);
    byte(0x14U) &= 0x7FU;
    byte(0x58U) = 0U;
    const auto a0 = u32(spawn(0x14B66U, 0x1DU).a0);
    place(a0, 0U, 0U);
    byte(0x7AU) = 2U;
    set(0x14AF8U);
    f_014AF8();
}

// P1 0x014AF8..0x014B1F, state
void CampaignActor::f_014AF8() {
    stand();
    f_003094();
    tick();
    if (byte(0x7AU) != 3U) {
        f_014E22();
        if (gone) return;
        return;
    }
    set(0x14B20U);
    f_014E22();
    if (gone) return;
}

// P1 0x014B20..0x014B43, state
void CampaignActor::f_014B20() {
    palette(0x3FDU, 0U);
    anim(0x15372U, 0x100U);
    set(0x14B44U);
    f_014B44();
}

// P1 0x014B44..0x014B65, state
void CampaignActor::f_014B44() {
    stand();
    f_003094();
    if (!tick()) {
        f_014E22();
        if (gone) return;
        return;
    }
    f_0B6CA8();
    f_014E22();
    if (gone) return;
}

// P1 0x014B66..0x014B9D, state
void CampaignActor::f_014B66() {
    release_palettes();
    word(0x64U, 0xDFECU);
    word(0x1EU, 0xDFECU);
    palette(0xB0U, 0U);
    anim(0x1537EU, 0x100U);
    set(0x14B9EU);
}

// P1 0x014B9E..0x014BBF, state
void CampaignActor::f_014B9E() {
    refresh();
    f_003094();
    if (tick()) {
        leave();
        return;
    }
    f_014E22();
    if (gone) return;
}

// P1 0x014BC0..0x014BD5, state
void CampaignActor::f_014BC0() {
    anim(0x1527AU, 0x100U);
    set(0x14BD6U);
    f_014BD6();
}

// P1 0x014BD6..0x014C4B, state
void CampaignActor::f_014BD6() {
    stand();
    f_003094();
    if (byte(0x7BU) != 1U) {
        const auto v = u32(word(0x6EU));
        if (byte(0x7BU) == 0U && u16(v) != 0U && s16(v) <= s16(r16(0x10E7A0U))) set(0x14D3CU);
    } else {
        if (byte(0x5FU) == 0U) {
            if (f_014E56()) set(0x14C4CU);
        }
    }
    if (!tick()) {
        f_014E22();
        if (gone) return;
        return;
    }
    if (byte(0x5FU) != 0U) {
        set(0x14D3CU);
        f_014E22();
        if (gone) return;
        return;
    }
    set(0x14980U);
    f_014E22();
    if (gone) return;
}

// P1 0x014C4C..0x014C61, state
void CampaignActor::f_014C4C() {
    anim(0x1509AU, 0x100U);
    set(0x14C62U);
    f_014C62();
}

// P1 0x014C62..0x014C83, state
void CampaignActor::f_014C62() {
    stand();
    f_003094();
    if (!tick()) {
        f_014E22();
        if (gone) return;
        return;
    }
    set(0x14C84U);
    f_014E22();
    if (gone) return;
}

// P1 0x014C84..0x014C9F, state
void CampaignActor::f_014C84() {
    byte(0x5FU) = 0xFFU;
    anim(0x150D8U, 0x100U);
    set(0x14CA0U);
    f_014CA0();
}

// P1 0x014CA0..0x014CC1, state
void CampaignActor::f_014CA0() {
    stand();
    f_003094();
    if (!tick()) {
        f_014E22();
        if (gone) return;
        return;
    }
    set(0x14BC0U);
    f_014E22();
    if (gone) return;
}

// P1 0x014CC2..0x014CD7, state
void CampaignActor::f_014CC2() {
    anim(0x15000U, 0x100U);
    set(0x14CD8U);
    f_014CD8();
}

// P1 0x014CD8..0x014CF3, state
void CampaignActor::f_014CD8() {
    stand();
    if (!tick()) {
        f_014E22();
        if (gone) return;
        return;
    }
    set(0x14CF4U);
    f_014E22();
    if (gone) return;
}

// P1 0x014CF4..0x014D29, state
void CampaignActor::f_014CF4() {
    anim(0x15016U, 0x100U);
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    lng(0x60U, u32(sword(0x70U)) << 8);
    if (bit(0x13U, 0U)) {
        set(0x14D2AU);
        f_014D2A();
        return;
    }
    lng(0x60U, 0U - lng(0x60U));
    set(0x14D2AU);
    f_014D2A();
}

// P1 0x014D2A..0x014D3B, state
void CampaignActor::f_014D2A() {
    slide_surface();
    tick();
    f_014E22();
    if (gone) return;
}

// P1 0x014D3C..0x014D71, state
void CampaignActor::f_014D3C() {
    anim(0x15058U, 0x100U);
    const u32 d0 = u32(sword(0x70U)) << 8;
    lng(0x60U, d0);
    if (s32(d0) >= 0) {
        byte(0x13U) |= 1U;
        set(0x14D72U);
        f_014D72();
        return;
    }
    byte(0x13U) &= 0xFEU;
    set(0x14D72U);
    f_014D72();
}

// P1 0x014D72..0x014D83, state
void CampaignActor::f_014D72() {
    slide_surface();
    tick();
    f_014E22();
    if (gone) return;
}

// P1 0x014D84..0x014DB5, state
void CampaignActor::f_014D84() {
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x204U, 0U);
    anim(0x7E90U, 0x100U);
    set(0x14DB6U);
}

// P1 0x014DB6..0x014DD3, state
void CampaignActor::f_014DB6() {
    refresh();
    f_003094();
    if (!tick()) return;
    leave();
}

// P1 0x014DD4..0x014E03, state
void CampaignActor::f_014DD4() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0xADU, 0U);
    anim(0x78DEU, 0x100U);
    set(0x14E04U);
    f_014E04();
}

// P1 0x014E04..0x014E21, state
void CampaignActor::f_014E04() {
    refresh();
    f_003094();
    if (!tick()) return;
    leave();
}

// P1 0x014E22..0x014E3F, routine
void CampaignActor::f_014E22() {
    if (!offscreen(0x14F1AU)) return;
    byte(0x5EU) = 0xFFU;
    leave();
}

// P1 0x014E40..0x014E55, animation callback
void CampaignActor::f_014E40() {
    if ((u8(rng()) & 3U) != 0U) return;
    set(0x14BC0U);
}

// P1 0x014E56..0x014E73, routine
bool CampaignActor::f_014E56() {
    return !f_003462(0U, 0U, 0x14F22U).carry ? true : false;
}

// P1 0x014E74..0x014E9F, animation callback
void CampaignActor::f_014E74() {
    const auto a0 = u32(spawn(0x14D84U, 0x1DU).a0);
    place(a0, u16(bit(0x13U, 0U) ? 0x18U : 0xFFE8U), 0U);
}

// P1 0x014EA0..0x014F0D, animation callback
void CampaignActor::f_014EA0() {
    const u32 a0 = f_05E520(u16(bit(0x13U, 0U) ? 0x18U : 0xFFE8U), u16(0U), word(0x72U), word(0x74U), u8(0U));
    w8(a0 + 0x1CU, 4U);
    w8(a0 + 0x1DU, 4U);
    w32(a0 + 0x34U, 0x90000U);
    const auto a0_2 = u32(spawn(0x14DD4U, 0x1DU).a0);
    place(a0_2, u16(bit(0x13U, 0U) ? 0x18U : 0xFFE8U), 0U);
}

// P1 0x014F0E..0x014F19, animation callback
void CampaignActor::f_014F0E() {
    w8(lng(0xCU) + 0x7AU, 3U);
}

// P1 0x0208A8..0x020933, routine
u8 CampaignActor::f_0208A8() {
    u32 d0{};
    u32 v{};
    while (ok) {
        d0 = r32(0x105BD2U);
        if (d0 != 0U) {
            v = u32(r8(d0));
            if (u8(v) != 0xFFU) break;
        }
        const auto d0_2 = u8(rng());
        const auto v_2 = u32(r16(0x105BD6U));
        u32 a0{};
        if (u16(v_2) != 0U) {
            if (s16(v_2) < 0) w16(0x105BD6U, 1U);
            a0 = 0x224E6U;
        } else {
            a0 = 0x224F6U;
        }
        w32(0x105BD2U, r32(a0 + s16((d0_2 & 3U) << 2)));
    }
    w32(0x105BD2U, d0 + 1U);
    const auto v_3 = r16(0x105BD6U);
    if (s16(v_3) >= 1) {
        const auto v_4 = u16(v_3 + 1U);
        w16(0x105BD6U, s16(v_4) < 0x100 ? v_4 : 0x100U);
    }
    w8(0x105BD9U, v);
    w8(0x105BD8U, 1U);
    return u8(v);
}

// P1 0x020934..0x020947, routine
void CampaignActor::f_020934() {
    if (r16(0x105BD6U) != 0U) return;
    w16(0x105BD6U, 0xFFFFU);
}

// P1 0x020948..0x02094F, routine
void CampaignActor::f_020948() {
    w16(0x105BD6U, 0U);
}

// P1 0x020950..0x020957, routine
u16 CampaignActor::f_020950() {
    return r16(0x105BD6U);
}

// P1 0x020958..0x020A57, state
void CampaignActor::f_020958() {
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    f_0D7A80(u16(0x27U));
    f_02222E();
    snap_to_floor();
    stop();
    collide_surface();
    word(0x2CU, word(0x2CU) + (0x60U - word(0x40U)));
    refresh();
    byte(0x81U) = 0U;
    byte(0x82U) = 3U;
    lng(0x50U, 0x22264U);
    const auto d0 = u32(difficulty(0xF0A6EU));
    word(0x4EU, d0);
    word(0x7CU, d0 >> 1);
    palette(0x57U, 0U);
    palette(0x5BU, 0U);
    palette(0xB2U, 0U);
    byte(0x12U) = byte(0x17U);
    flash_palette(0x59U);
    lng(0x6CU, r32(0x224F6U));
    word(0x72U, 0x38U);
    word(0x74U, 0x140U);
    lng(0x34U, 0x80000U);
    f_02209A(0x2249CU);
    anim(0x226AAU, 0x100U);
    sound(0x1020U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    set(0x20A58U);
    f_020A58();
}

// P1 0x020A58..0x020AB9, state
void CampaignActor::f_020A58() {
    advance();
    if (sword(0x40U) < 0x60) {
        refresh();
        word(0x2CU, word(0x2CU) + (0x60U - word(0x40U)));
        refresh();
    }
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x20ABAU);
    if (sword(0x40U) >= sword(0x74U)) set(0x20ABAU);
    if (sword(0x40U) < 0x160) {
        f_02127E();
        return;
    }
    set(0x20ABAU);
    f_02127E();
}

// P1 0x020ABA..0x020AE3, state
void CampaignActor::f_020ABA() {
    lng(0x34U, 0U);
    stop();
    f_021EB0();
    word(0x72U, 6U);
    anim(0x2258EU, 0x100U);
    set(0x20AE4U);
    f_020AE4();
}

// P1 0x020AE4..0x020B03, state
void CampaignActor::f_020AE4() {
    word(0x72U, word(0x72U) - 1U);
    const auto carry = f_021EF8();
    if (!carry || sword(0x72U) > 0) {
        f_02127E();
        return;
    }
    set(0x20B04U);
    f_02127E();
}

// P1 0x020B04..0x020B45, state
void CampaignActor::f_020B04() {
    stop();
    f_021EB0();
    byte(0x8DU) |= 0x10U;
    anim(0x2258EU, 0x100U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    set(0x20B46U);
    f_020B46();
}

// P1 0x020B46..0x020B93, state
void CampaignActor::f_020B46() {
    refresh();
    if (sword(0x40U) <= 0xF0) {
        byte(0x8DU) &= 0xEFU;
        refresh();
        word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
        refresh();
    }
    const auto carry = f_021EC2();
    if (!carry || sword(0x40U) > 0xF0) {
        f_02127E();
        return;
    }
    set(0x20BBAU);
    f_02127E();
}

// P1 0x020BBA..0x020C0F, state
void CampaignActor::f_020BBA() {
    f_02209A(0x2249CU);
    u16 d0_2{};
    if (bit(0x8DU, 7U)) {
        const auto d0 = u16(difficulty(0xF0F00U));
        d0_2 = d0;
    } else {
        const auto d0_3 = u16(difficulty(0xF0EEEU));
        d0_2 = d0_3;
    }
    word(0x72U, d0_2);
    byte(0x8AU) = 0U;
    byte(0x12U) = byte(0x17U);
    f_021EB0();
    anim(0x2258EU, 0x100U);
    set(0x20C10U);
    f_020C10();
}

// P1 0x020C10..0x020C8F, state
void CampaignActor::f_020C10() {
    word(0x72U, word(0x72U) - 1U);
    const auto carry = f_021F2C();
    if (!carry || sword(0x72U) > 0) {
        refresh();
        word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
        refresh();
        strike(0x2228CU);
        f_02127E();
        return;
    }
    const u8 d0 = f_021F9E();
    switch (r32(s16((d0 & 3U) << 2) + 0x20BAAU)) {
    case 0x20BBAU: {
        f_020BBA();
        return;
    }
    case 0x210EEU: {
        f_021EB0();
        f_02209A(0x2249CU);
        word(0x72U, 0xFU);
        set(0x21106U);
        f_021106();
        return;
    }
    case 0x20C4CU: {
        f_02209A(0x2249CU);
        f_021EB0();
        word(0x72U, bit(0x8DU, 7U) ? 0xFU : 0x1EU);
        refresh();
        word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
        refresh();
        set(0x20C90U);
        f_020C90();
        return;
    }
    case 0x20EF6U: {
        f_02209A(0x224A4U);
        u16 d0_3{};
        if (bit(0x8DU, 7U)) {
            const auto d0_2 = u16(difficulty(0xF0AE2U));
            d0_3 = d0_2;
        } else {
            const auto d0_4 = u16(difficulty(0xF0AB0U));
            d0_3 = d0_4;
        }
        word(0x72U, d0_3);
        anim(0x225BAU, 0x100U);
        sound(0x1099U);
        set(0x20F48U);
        f_020F48();
        return;
    }
    default: fail();
    }
}

// P1 0x020C90..0x020CDD, state
void CampaignActor::f_020C90() {
    if ((u8(rng()) & 1U) == 0U) {
        if (sword(0x40U) >= 0xD0) {
            word(0x2CU, word(0x2CU) - 2U);
            word(0x40U, word(0x40U) - 2U);
        } else {
            word(0x2CU, word(0x2CU) + 2U);
            word(0x40U, word(0x40U) + 2U);
        }
    }
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        strike(0x2228CU);
        f_02127E();
        return;
    }
    set(0x20CDEU);
    strike(0x2228CU);
    f_02127E();
}

// P1 0x020CDE..0x020DAD, state
void CampaignActor::f_020CDE() {
    u16 d0_2{};
    if (bit(0x8DU, 5U)) {
        word(0x72U, u16(difficulty(0xF0B8AU)));
        word(0x74U, u16(difficulty(0xF0B16U)));
        const auto d0 = u16(difficulty(0xF0B58U));
        d0_2 = d0;
    } else {
        word(0x72U, u16(difficulty(0xF0C22U)));
        word(0x74U, u16(difficulty(0xF0BAEU)));
        const auto d0_3 = u16(difficulty(0xF0BF0U));
        d0_2 = d0_3;
    }
    lng(0x34U, u32(s16(d0_2)) << 8);
    f_02209A(0x2249CU);
    if (bit(0x8DU, 7U)) {
        anim(0x226AAU, 0x100U);
    } else {
        anim(0x2264AU, 0x100U);
    }
    sound(0x1020U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    set(0x20DAEU);
    f_020DAE();
}

// P1 0x020DAE..0x020E0F, state
void CampaignActor::f_020DAE() {
    advance();
    if (sword(0x40U) < 0xF0) {
        refresh();
        word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
        refresh();
    }
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x20E10U);
    if (sword(0x40U) >= sword(0x74U)) set(0x20E10U);
    if (sword(0x40U) < 0x160) {
        f_021274();
        return;
    }
    set(0x20E10U);
    f_021274();
}

// P1 0x020E10..0x020E39, state
void CampaignActor::f_020E10() {
    lng(0x34U, 0U);
    stop();
    f_021EB0();
    word(0x72U, 6U);
    anim(0x2258EU, 0x100U);
    set(0x20E3AU);
    f_020E3A();
}

// P1 0x020E3A..0x020E59, state
void CampaignActor::f_020E3A() {
    word(0x72U, word(0x72U) - 1U);
    const auto carry = f_021EF8();
    if (!carry || sword(0x72U) > 0) {
        f_021274();
        return;
    }
    set(0x20E5AU);
    f_021274();
}

// P1 0x020E5A..0x020EA3, state
void CampaignActor::f_020E5A() {
    stop();
    f_021EB0();
    byte(0x8DU) |= 0x10U;
    anim(0x2258EU, 0x100U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    lng(0x34U, 0xFFFC8000U);
    set(0x20EA4U);
    f_020EA4();
}

// P1 0x020EA4..0x020EF5, state
void CampaignActor::f_020EA4() {
    advance();
    if (sword(0x40U) <= 0xF0) {
        lng(0x34U, 0U);
        byte(0x8DU) &= 0xEFU;
        refresh();
        word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
        refresh();
    }
    const auto carry = f_021EC2();
    if (!carry || sword(0x40U) > 0xF0) {
        f_021274();
        return;
    }
    set(0x20BBAU);
    f_021274();
}

// P1 0x020F48..0x020F87, state
void CampaignActor::f_020F48() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x20F88U);
    f_021CA8();
    byte(0x14U) &= 0x7FU;
    byte(0x5AU) = 0U;
    f_021274();
}

// P1 0x020F88..0x020FA9, state
void CampaignActor::f_020F88() {
    f_085E4A(u8(1U));
    f_02209A(0x224B6U);
    word(0x72U, 2U);
    set(0x20FAAU);
    f_020FBA();
}

// P1 0x020FAA..0x020FB9, state
void CampaignActor::f_020FAA() {
    f_085E4A(u8(0U));
    set(0x20FBAU);
    f_020FBA();
}

// P1 0x020FBA..0x021003, state
void CampaignActor::f_020FBA() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x21004U);
    f_021CD4();
    strike(0x2229CU);
    byte(0x14U) &= 0x7FU;
    byte(0x5AU) = 0U;
    f_02127E();
}

// P1 0x021004..0x021045, state
void CampaignActor::f_021004() {
    sound(0x109CU);
    const auto got = spawn(0x21692U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0xFFE0U);
    f_09B132();
    word(0x72U, 0x1EU);
    set(0x21046U);
    f_021046();
}

// P1 0x021046..0x021085, state
void CampaignActor::f_021046() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x21086U);
    f_021CD4();
    byte(0x14U) &= 0x7FU;
    byte(0x5AU) = 0U;
    f_02127E();
}

// P1 0x021086..0x0210AD, state
void CampaignActor::f_021086() {
    f_02209A(0x224CEU);
    word(0x72U, bit(0x8DU, 7U) ? 0xFU : 0x1EU);
    set(0x210AEU);
    f_0210AE();
}

// P1 0x0210AE..0x0210ED, state
void CampaignActor::f_0210AE() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x20BBAU);
    f_021CA8();
    byte(0x14U) &= 0x7FU;
    byte(0x5AU) = 0U;
    f_021274();
}

// P1 0x021106..0x021139, state
void CampaignActor::f_021106() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_021F2C();
        f_021274();
        return;
    }
    set(0x2113AU);
    f_021F2C();
    f_021274();
}

// P1 0x02113A..0x021157, state
void CampaignActor::f_02113A() {
    if ((u8(rng()) & 1U) != 0U) {
        byte(0x81U) = u8(difficulty(0xF0E02U));
        f_0211CE();
        return;
    }
    byte(0x81U) = u8(difficulty(0xF0CB8U));
    f_021158();
}

// P1 0x021158..0x021175, state
void CampaignActor::f_021158() {
    word(0x72U, u16(difficulty(0xF0CFAU)));
    byte(0x81U) = u8(byte(0x81U) - 1U);
    f_02214E();
    set(0x21176U);
    f_021176();
}

// P1 0x021176..0x0211BD, state
void CampaignActor::f_021176() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_021F2C();
        f_021274();
        return;
    }
    if (s8(byte(0x81U)) <= 0) {
        set(0x21244U);
        f_021F2C();
        f_021274();
        return;
    }
    set(0x21158U);
    f_021F2C();
    f_021274();
}

// P1 0x0211CE..0x0211FB, state
void CampaignActor::f_0211CE() {
    word(0x72U, u16(difficulty(0xF0E44U)));
    byte(0x81U) = u8(byte(0x81U) - 2U);
    if (s8(byte(0x81U)) < 0) {
        f_0221E2();
        set(0x211FCU);
        f_0211FC();
        return;
    }
    f_02217C();
    set(0x211FCU);
    f_0211FC();
}

// P1 0x0211FC..0x021243, state
void CampaignActor::f_0211FC() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_021F2C();
        f_021274();
        return;
    }
    if (s8(byte(0x81U)) <= 0) {
        set(0x21244U);
        f_021F2C();
        f_021274();
        return;
    }
    set(0x211CEU);
    f_021F2C();
    f_021274();
}

// P1 0x021244..0x021249, state
void CampaignActor::f_021244() {
    set(0x2124AU);
    f_02124A();
}

// P1 0x02124A..0x021273, state
void CampaignActor::f_02124A() {
    refresh();
    word(0x2CU, word(0x2CU) + (0xF0U - word(0x40U)));
    refresh();
    if (!f_021F2C()) {
        f_021274();
        return;
    }
    set(0x20BBAU);
    f_021274();
}

// P1 0x021274..0x02127D, routine
void CampaignActor::f_021274() {
    strike(0x2227CU);
    f_02127E();
}

// P1 0x02127E..0x02132B, routine
void CampaignActor::f_02127E() {
    tick();
    if (sword(0x4EU) < sword(0x7CU)) byte(0x8DU) |= 0x80U;
    w16(0x10E7BCU, bit(0x8DU, 4U) ? 0x110U : 0x1A0U);
    f_08FE44(0xA0000U);
    if (r32(0x10E79CU) != 0U) {
        byte(0x8DU) |= 8U;
        byte(0x8BU) = u8(byte(0x8BU) + 1U);
    } else {
        byte(0x8DU) &= 0xF7U;
        byte(0x8BU) = 0U;
    }
    hurt();
    byte(0x58U) = 0U;
    if (s16(r16(0x10E7A0U)) > 0x7E00) byte(0x14U) |= 0x80U;
    if (bit(0x14U, 7U)) set(0x2132CU);
    f_02223C();
    byte(0x8CU) = byte(0x5BU);
    byte(0x5BU) = 0U;
}

// P1 0x02132C..0x0213AB, state
void CampaignActor::f_02132C() {
    sound(0x1033U);
    stop_sound(0x1099U);
    stop_sound(0x109CU);
    byte(0x8DU) &= 0xEFU;
    w16(0x10E7BCU, 0x1A0U);
    byte(0x5BU) = byte(0x8CU);
    mission_complete();
    lng(0x50U, 0U);
    f_02209A(0x224E2U);
    byte(0x8AU) = 0U;
    byte(0x12U) = byte(0x17U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    f_085E4A(u8(1U));
    word(0x72U, 2U);
    set(0x213ACU);
    f_0213AC();
}

// P1 0x0213AC..0x0213BD, state
void CampaignActor::f_0213AC() {
    const auto v = u32(word(0x72U));
    word(0x72U, v - 1U);
    if (u16(v) == 1U) set(0x213BEU);
    tick();
    f_02223C();
}

// P1 0x0213BE..0x0213ED, state
void CampaignActor::f_0213BE() {
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    f_085E4A(u8(0U));
    f_021EB0();
    set(0x213EEU);
    f_0213EE();
}

// P1 0x0213EE..0x0213FF, state
void CampaignActor::f_0213EE() {
    if (f_021EC2()) set(0x21400U);
    tick();
    f_02223C();
}

// P1 0x021400..0x02145D, state
void CampaignActor::f_021400() {
    f_085E4A(u8(0U));
    anim(0x2270AU, 0x100U);
    lng(0x34U, 0xFFFF0000U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    emitter(0x2257CU);
    emitter(0x2256AU);
    f_0062AA();
    set(0x2145EU);
    f_02145E();
}

// P1 0x02145E..0x021477, state
void CampaignActor::f_02145E() {
    advance();
    if (sword(0x40U) < 0xA0) set(0x21478U);
    tick();
    f_02223C();
}

// P1 0x021478..0x0214AB, state
void CampaignActor::f_021478() {
    sound(0x1020U);
    lng(0x34U, 0x80000U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    set(0x214ACU);
    f_0214AC();
}

// P1 0x0214AC..0x0214C5, state
void CampaignActor::f_0214AC() {
    advance();
    if (sword(0x40U) > 0x160) set(0x214C6U);
    tick();
    f_02223C();
}

// P1 0x0214C6..0x021503, state
void CampaignActor::f_0214C6() {
    sound(0x1032U);
    f_085E4A(u8(1U));
    lng(0x34U, 0U);
    const auto v = word(0x40U);
    refresh();
    word(0x2CU, word(0x2CU) + (v - word(0x40U)));
    refresh();
    set(0x21504U);
    f_021524();
}

// P1 0x021504..0x021523, state
void CampaignActor::f_021504() {
    f_085E4A(u8(0U));
    emitter(0x2256AU);
    f_0062AA();
    set(0x21524U);
    f_021524();
}

// P1 0x021524..0x021545, state
void CampaignActor::f_021524() {
    lng(0x34U, lng(0x34U) - 0x1000U);
    if (s32(lng(0x34U)) >= -0x20000) {
        f_021546();
        return;
    }
    lng(0x34U, 0xFFFE0000U);
    set(0x21546U);
    f_021546();
}

// P1 0x021546..0x021575, state
void CampaignActor::f_021546() {
    advance();
    if (sword(0x40U) < 0x60) {
        f_08FB18();
        byte(0x86U) = u8(byte(0x86U) + 1U);
        set(0x21576U);
    }
    tick();
    f_02223C();
}

// P1 0x021576..0x021597, state
void CampaignActor::f_021576() {
    anim(0x23108U, 0x100U);
    refresh();
    tick();
    leave();
}

// P1 0x0215E0..0x021641, state
void CampaignActor::f_0215E0() {
    const auto v = u16(byte(0x85U));
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x223DCU), 0x100U);
    f_F2161C(r32(s16((r8((byte(0x85U) & 0x1FU) + 0x2245CU) & 7U) << 2) + 0x2247CU));
    if (s8(byte(0x85U)) <= 1) {
        byte(0x85U) = 0U;
        byte(0x13U) |= 4U;
    }
    f_003076(u16(0U), u16(0U));
    set(0x21642U);
    f_021642();
}

// P1 0x021642..0x021689, state
void CampaignActor::f_021642() {
    if (r8(lng(0xCU) + 0x86U) != byte(0x86U)) {
        f_02168A();
        return;
    }
    f_021D00();
    if (byte(0x1CU) != 0xFFU) byte(0x1CU) = u8(byte(0x1CU) + 8U);
    if (byte(0x1DU) != 0xFFU) byte(0x1DU) = u8(byte(0x1DU) + 8U);
    refresh();
    if (!tick()) return;
    set(0x2168AU);
}

// P1 0x02168A..0x02168F, state
void CampaignActor::f_02168A() {
    leave_with_children();
}

// P1 0x021692..0x021785, state
void CampaignActor::f_021692() {
    word(0x2CU, word(0x2CU) + 0x28U);
    refresh();
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    const auto got = spawn(0x21786U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    if ((r16(0x10000EU) & 1U) != 0U) {
        const auto got_2 = spawn(0x21786U, 0x1DU);
        const auto a0_2 = u32(got_2.a0);
        const auto carry_2 = got_2.made;
        if (carry_2) inherit(a0_2, 0xFFE0U, 0U);
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        const auto got_3 = spawn(0x21786U, 0x1DU);
        const auto a0_3 = u32(got_3.a0);
        const auto carry_3 = got_3.made;
        if (carry_3) inherit(a0_3, 0xFFE0U, 0U);
    } else {
        const auto got_4 = spawn(0x21786U, 0x1DU);
        const auto a0_4 = u32(got_4.a0);
        const auto carry_4 = got_4.made;
        if (carry_4) inherit(a0_4, 0xFFD8U, 0U);
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        const auto got_5 = spawn(0x21786U, 0x1DU);
        const auto a0_5 = u32(got_5.a0);
        const auto carry_5 = got_5.made;
        if (carry_5) inherit(a0_5, 0xFFD8U, 0U);
    }
    if (sword(0x40U) <= 0x220) return;
    leave();
}

// P1 0x021786..0x0217B5, state
void CampaignActor::f_021786() {
    palette(0xB1U, 0U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    anim(0x68B0U, 0x100U);
    set(0x217B6U);
    f_0217B6();
}

// P1 0x0217B6..0x0217CD, state
void CampaignActor::f_0217B6() {
    refresh();
    if (!tick()) return;
    set(0x2168AU);
}

// P1 0x0217CE..0x021859, state
void CampaignActor::f_0217CE() {
    if (!f_02205A()) {
        refresh();
        const u32 a0_2 = f_0034B0().a0;
        u8 d0_5{};
        if (bit(0x8DU, 7U)) {
            const u8 d0_4 = f_0035B0(a0_2);
            d0_5 = d0_4;
        } else {
            const u8 d0_6 = f_003626(u16(0U), u16(0x10U), a0_2);
            d0_5 = d0_6;
        }
        byte(0x83U) = d0_5;
        palette(0x223U, 0U);
        word(0x64U, 0xE0EFU);
        word(0x1EU, 0xE0EFU);
        byte(0x13U) |= 0x20U;
        anim(0x22EF0U, 0x100U);
        word(0x60U, u16(difficulty(0xF0DC0U)));
        word(0x4EU, u16(difficulty(0xF0D7EU)));
        f_021986();
        return;
    }
    refresh();
    const u32 a0 = f_0034B0().a0;
    u8 d0_2{};
    if (bit(0x8DU, 7U)) {
        const u8 d0 = f_0035B0(a0);
        d0_2 = d0;
    } else {
        const u8 d0_3 = f_003626(u16(0U), u16(0x10U), a0);
        d0_2 = d0_3;
    }
    byte(0x83U) = d0_2;
    palette(0x11EU, 0U);
    palette(0x11FU, 0U);
    palette(0x120U, 0U);
    byte(0x12U) = byte(0x17U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    anim(0x22E9AU, 0x100U);
    word(0x60U, u16(difficulty(0xF0DC0U)));
    f_021BDE();
}

// P1 0x02185A..0x0218D3, state
void CampaignActor::f_02185A() {
    if (!f_02205A()) {
        word(0x72U, u16(difficulty(0xF0D3CU)));
        word(0x60U, u16(difficulty(0xF0C76U)));
        word(0x4EU, u16(difficulty(0xF0C34U)));
        palette(0x223U, 0U);
        word(0x64U, 0xE0EFU);
        word(0x1EU, 0xE0EFU);
        byte(0x13U) |= 0x20U;
        f_021E88(word(0x60U), byte(0x83U));
        anim(0x22EF0U, 0x100U);
        set(0x218D4U);
        f_0218D4();
        return;
    }
    word(0x72U, u16(difficulty(0xF0D3CU)));
    word(0x60U, u16(difficulty(0xF0C76U)));
    palette(0x11EU, 0U);
    palette(0x11FU, 0U);
    palette(0x120U, 0U);
    byte(0x12U) = byte(0x17U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    f_021E88(word(0x60U), byte(0x83U));
    anim(0x22E9AU, 0x100U);
    set(0x21B2CU);
    f_021B2C();
}

// P1 0x0218D4..0x0218EB, state
void CampaignActor::f_0218D4() {
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_021998();
        return;
    }
    set(0x218ECU);
    f_021998();
}

// P1 0x0218EC..0x02193F, state
void CampaignActor::f_0218EC() {
    const u32 a0 = f_0034B0().a0;
    u8 d0_2{};
    if (bit(0x8DU, 7U)) {
        const u8 d0 = f_0035B0(a0);
        d0_2 = d0;
    } else {
        const u8 d0_3 = f_003626(u16(0U), u16(0x10U), a0);
        d0_2 = d0_3;
    }
    const auto v = byte(0x83U);
    byte(0x84U) = u8(d0_2 & 0xF8U);
    byte(0x83U) = u8(v & 0xF8U);
    if (sword(0x30U) >= 0) byte(0x84U) = u8(byte(0x84U) | 1U);
    word(0x72U, 8U);
    set(0x21940U);
    f_021940();
}

// P1 0x021940..0x021985, state
void CampaignActor::f_021940() {
    const auto v = byte(0x84U);
    const auto zero = (v & 1U) == 0U;
    if ((zero ? u32(v) : v & 0xFEU) != byte(0x83U)) byte(0x83U) = u8(byte(0x83U) + (zero ? 0xF8U : 0U - 0xF8U));
    f_021E88(word(0x60U), byte(0x83U));
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_021998();
        return;
    }
    set(0x21986U);
    f_021998();
}

// P1 0x021986..0x021997, state
void CampaignActor::f_021986() {
    f_021E88(word(0x60U), byte(0x83U));
    set(0x21998U);
    f_021998();
}

// P1 0x021998..0x021A11, state
void CampaignActor::f_021998() {
    refresh();
    advance();
    byte(0x82U) = u8(u8(byte(0x83U) + 4U) >> 3);
    tick();
    if (hurt()) byte(0x58U) = 0U;
    if (u16(u32(strike(0x222ACU).hit_class)) != 0U) set(0x21C7EU);
    if (bit(0x14U, 7U)) set(0x21C7EU);
    if (f_08F14C()) set(0x21C7EU);
    if (!offscreen(0x222CCU)) return;
    set(0x21CA0U);
}

// P1 0x021B2C..0x021B43, state
void CampaignActor::f_021B2C() {
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_021BF0();
        return;
    }
    set(0x21B44U);
    f_021BF0();
}

// P1 0x021B44..0x021B97, state
void CampaignActor::f_021B44() {
    const u32 a0 = f_0034B0().a0;
    u8 d0_2{};
    if (bit(0x8DU, 7U)) {
        const u8 d0 = f_0035B0(a0);
        d0_2 = d0;
    } else {
        const u8 d0_3 = f_003626(u16(0U), u16(0x10U), a0);
        d0_2 = d0_3;
    }
    const auto v = byte(0x83U);
    byte(0x84U) = u8(d0_2 & 0xF8U);
    byte(0x83U) = u8(v & 0xF8U);
    if (sword(0x30U) >= 0) byte(0x84U) = u8(byte(0x84U) | 1U);
    word(0x72U, 8U);
    set(0x21B98U);
    f_021B98();
}

// P1 0x021B98..0x021BDD, state
void CampaignActor::f_021B98() {
    const auto v = byte(0x84U);
    const auto zero = (v & 1U) == 0U;
    if ((zero ? u32(v) : v & 0xFEU) != byte(0x83U)) byte(0x83U) = u8(byte(0x83U) + (zero ? 0xF8U : 0U - 0xF8U));
    f_021E88(word(0x60U), byte(0x83U));
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_021BF0();
        return;
    }
    set(0x21BDEU);
    f_021BF0();
}

// P1 0x021BDE..0x021BEF, state
void CampaignActor::f_021BDE() {
    f_021E88(word(0x60U), byte(0x83U));
    set(0x21BF0U);
    f_021BF0();
}

// P1 0x021BF0..0x021C7D, state
void CampaignActor::f_021BF0() {
    refresh();
    advance();
    byte(0x82U) = u8(u8(byte(0x83U) + 4U) >> 3);
    tick();
    byte(0x8AU) = u8(byte(0x8AU) + 1U);
    if (s8(byte(0x8AU)) >= 3) byte(0x8AU) = 0U;
    byte(0x12U) = r8(a + 0x17U + (byte(0x8AU) & 3U));
    if (u16(u32(strike(0x222ACU).hit_class)) != 0U) set(0x21C7EU);
    if (bit(0x14U, 7U)) set(0x21C7EU);
    if (f_08F14C()) set(0x21C7EU);
    if (!offscreen(0x222CCU)) return;
    set(0x21CA0U);
}

// P1 0x021C7E..0x021C9F, state
void CampaignActor::f_021C7E() {
    sound(0x1022U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    release_palettes();
    f_00507E();
}

// P1 0x021CA0..0x021CA5, state
void CampaignActor::f_021CA0() {
    leave_with_children();
}

// P1 0x021CA8..0x021CD3, routine
void CampaignActor::f_021CA8() {
    u8 d0{};
    if ((r16(0x10000EU) & 2U) != 0U) {
        byte(0x8AU) = 2U;
        d0 = byte(0x19U);
    } else {
        byte(0x8AU) = 1U;
        d0 = byte(0x18U);
    }
    byte(0x12U) = d0;
}

// P1 0x021CD4..0x021CFF, routine
void CampaignActor::f_021CD4() {
    u8 d0{};
    if ((r16(0x10000EU) & 1U) != 0U) {
        byte(0x8AU) = 2U;
        d0 = byte(0x19U);
    } else {
        byte(0x8AU) = 1U;
        d0 = byte(0x18U);
    }
    byte(0x12U) = d0;
}

// P1 0x021D00..0x021D9B, routine
void CampaignActor::f_021D00() {
    const auto a0 = lng(0xCU);
    word(0x1EU, s8(byte(0x89U)) + r16(a0 + 0x1EU));
    const auto v = u16(r8(a0 + 0x82U) & 3U);
    const auto v_2 = byte(0x88U);
    const auto v_3 = word(0x7AU);
    word(0x28U, u32(s8(byte(0x87U)) * s32(v)) + word(0x78U));
    word(0x2CU, u32(s8(v_2) * s32(v)) + v_3);
    if (bit(0x8AU, 0U)) byte(0x12U) = r8(a + 0x17U + (r8(a0 + 0x8AU) & 3U));
    if (bit(0x8AU, 1U)) {
        if ((r16(0x10000EU) & 2U) != 0U) {
            byte(0x12U) = byte(0x18U);
        } else {
            byte(0x12U) = byte(0x17U);
        }
    }
    if (byte(0x85U) != 0U) return;
    f_002DD6();
    word(0x64U, 0U);
    word(0x1EU, 0U);
}

// P1 0x021D9C..0x021DB7, animation callback
void CampaignActor::f_021D9C() {
    const auto d0 = u16(rng());
    const auto v = u16(d0 & 0x1E0U);
    word(0x26U, s16(v) >= 0x40 ? v : 0x40U);
}

// P1 0x021DB8..0x021DF3, routine
void CampaignActor::f_021DB8() {
    palette(0x58U, 0U);
    palette(0x5CU, 0U);
    palette(0xB3U, 0U);
    byte(0x12U) = byte(0x17U);
    flash_palette(0x5AU);
}

// P1 0x021DF4..0x021E2F, routine
void CampaignActor::f_021DF4() {
    palette(0xB3U, 0U);
    palette(0x5CU, 0U);
    palette(0xB3U, 0U);
    byte(0x12U) = byte(0x17U);
    flash_palette(0x5AU);
}

// P1 0x021E30..0x021E3F, routine
void CampaignActor::f_021E30() {
    palette(0x5FU, 0U);
}

// P1 0x021E40..0x021E63, routine
void CampaignActor::f_021E40() {
    palette(0x5DU, 0U);
    palette(0x5EU, 0U);
    byte(0x12U) = byte(0x17U);
}

// P1 0x021E64..0x021E87, routine
void CampaignActor::f_021E64() {
    palette(0x61U, 0U);
    palette(0x60U, 0U);
    byte(0x12U) = byte(0x17U);
}

// P1 0x021E88..0x021EAF, routine
void CampaignActor::f_021E88(u16 d0, u8 d1) {
    const auto v = u16(d1 + d1);
    const auto v_2 = r16(s16(v) + 0x2E0086U);
    lng(0x30U, u32(s16(r16(s16(v) + 0x2E0106U)) * s16(d0)));
    lng(0x34U, u32(s16(v_2) * s16(d0)));
}

// P1 0x021EB0..0x021EC1, routine
void CampaignActor::f_021EB0() {
    byte(0x7EU) = 1U;
    byte(0x7FU) = 1U;
    byte(0x80U) = 0U;
}

// P1 0x021EC2..0x021EF7, routine
bool CampaignActor::f_021EC2() {
    byte(0x7EU) = u8(byte(0x7EU) - 1U);
    if (s8(byte(0x7EU)) > 0) return false;
    byte(0x7EU) = byte(0x7FU);
    byte(0x82U) = u8(byte(0x82U) + 1U);
    if (s8(byte(0x82U)) < 4) return false;
    byte(0x82U) = 3U;
    return true;
}

// P1 0x021EF8..0x021F2B, routine
bool CampaignActor::f_021EF8() {
    byte(0x7EU) = u8(byte(0x7EU) - 1U);
    if (s8(byte(0x7EU)) > 0) return false;
    byte(0x7EU) = byte(0x7FU);
    byte(0x82U) = u8(byte(0x82U) - 1U);
    if (s8(byte(0x82U)) > 0) return false;
    byte(0x82U) = 0U;
    return true;
}

// P1 0x021F2C..0x021F79, routine
bool CampaignActor::f_021F2C() {
    if (byte(0x80U) == 0U) byte(0x80U) = 1U;
    byte(0x7EU) = u8(byte(0x7EU) - 1U);
    if (s8(byte(0x7EU)) > 0) return false;
    byte(0x7EU) = byte(0x7FU);
    u32 v_2{};
    while (ok) {
        const auto v = byte(0x80U);
        byte(0x80U) = u8(byte(0x80U) + 1U);
        v_2 = u32(r8((v & 0x1FU) + 0x21F8EU));
        if (s8(v_2) >= 0) break;
        if (u8(v_2) == 0xFFU) {
            byte(0x80U) = 0U;
            return true;
        }
        f_022216();
    }
    byte(0x82U) = u8(v_2);
    return false;
}

// P1 0x021F9E..0x021FD9, routine
u8 CampaignActor::f_021F9E() {
    u8 d0{};
    u8 d0_2{};
    u8 d0_3{};
    u32 v{};
    u8 d0_4{};
    u16 d0_5{};
    u16 d0_6{};
    u16 d0_7{};
    if (!bit(0x8DU, 6U)) {
        if (s8(byte(0x8BU)) < 0x3C) {
            if (bit(0x8DU, 7U)) {
                d0 = u8(difficulty(0xF0EBAU));
                d0_2 = d0;
            } else {
                d0_3 = u8(difficulty(0xF0E86U));
                d0_2 = d0_3;
            }
            byte(0x8DU) |= 0x20U;
            v = d0_2 & 3U;
            if (u16(v) != 3U) {
                d0_4 = u8(v);
                goto at_022022;
            }
            f_020934();
            byte(0x8DU) |= 0x40U;
            d0_4 = u8(0U);
            goto at_022022;
        }
        byte(0x8BU) = 0x3CU;
    } else if (s16(f_020950()) > 6) {
        byte(0x8DU) &= 0xBFU;
        f_020948();
        d0_4 = u8(3U);
        goto at_022022;
    }
    if (bit(0x8DU, 7U)) {
        d0_5 = u16(difficulty(0xF0ED4U));
        d0_6 = d0_5;
    } else {
        d0_7 = u16(difficulty(0xF0EA0U));
        d0_6 = d0_7;
    }
    if (d0_6 != 2U) return u8(d0_6);
    byte(0x8DU) &= 0xDFU;
    return u8(d0_6);
at_022022:
    return d0_4;
}

// P1 0x02205A..0x022099, routine
bool CampaignActor::f_02205A() {
    const auto got = f_0032A8(u8(0U));
    const u8 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        if (f_0D4320(d0).d0 != 0U) return true;
    }
    const auto got_2 = f_0032A8(u8(1U));
    const u8 d0_2 = got_2.d0;
    const auto carry_2 = got_2.carry;
    if (!carry_2) return false;
    if (f_0D4320(d0_2).d0 != 0U) return true;
    return false;
}

// P1 0x02209A..0x0220B3, routine
void CampaignActor::f_02209A(u32 a0) {
    byte(0x86U) = u8(byte(0x86U) + 1U);
    u32 a0_2 = a0;
    while (ok) {
        const auto v = u32(r8(a0_2));
        if (u8(v) == 0xFFU) break;
        f_0220B4(u8(v));
        a0_2 = a0_2 + 1U;
    }
}

// P1 0x0220B4..0x02214D, routine
void CampaignActor::f_0220B4(u8 d0) {
    u32 a0_2{};
    if (r8(s16(d0 << 3) + 0x222E3U) != 0U) {
        const auto got = spawn(0x215E0U, 0xEU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (!carry) {
            a0_2 = a0;
        } else {
            inherit(a0, 0U, 0U);
            a0_2 = a0;
        }
    } else {
        const auto got_2 = spawn(0x215E0U, 0x1DU);
        const auto a0_3 = u32(got_2.a0);
        const auto carry_2 = got_2.made;
        if (carry_2) inherit(a0_3, 0U, 0U);
        a0_2 = a0_3;
    }
    w8(a0_2 + 0x85U, d0);
    w8(a0_2 + 0x86U, byte(0x86U));
    const auto v = u16(d0 << 3);
    const auto v_2 = r16(s16(v) + 0x222DCU);
    const auto v_3 = r16(s16(v) + 0x222DEU);
    const auto v_4 = r8(s16(v) + 0x222E0U);
    const auto v_5 = r8(s16(v) + 0x222E1U);
    w8(a0_2 + 0x89U, r8(s16(v) + 0x222E2U));
    w16(a0_2 + 0x78U, v_2);
    w16(a0_2 + 0x7AU, v_3);
    w8(a0_2 + 0x87U, v_4);
    w8(a0_2 + 0x88U, v_5);
}

// P1 0x02214E..0x02217B, routine
void CampaignActor::f_02214E() {
    const auto got = spawn(0x217CEU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        w8(a0 + 0x8DU, byte(0x8DU));
        return;
    }
    inherit(a0, 0U, 0x10U);
    w8(a0 + 0x8DU, byte(0x8DU));
}

// P1 0x02217C..0x0221E1, routine
void CampaignActor::f_02217C() {
    const auto got = spawn(0x2185AU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFC0U, 0x10U);
    w8(a0 + 0x8DU, byte(0x8DU));
    w8(a0 + 0x83U, 0x60U);
    const auto got_2 = spawn(0x2185AU, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0x28U, 0x10U);
    w8(a0_2 + 0x8DU, byte(0x8DU));
    w8(a0_2 + 0x83U, 0x20U);
}

// P1 0x0221E2..0x022215, routine
void CampaignActor::f_0221E2() {
    const auto got = spawn(0x2185AU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0x30U, 0x10U);
    w8(a0 + 0x8DU, byte(0x8DU));
    w8(a0 + 0x83U, 0x20U);
}

// P1 0x022216..0x022221, routine
void CampaignActor::f_022216() {
    emitter(0x22506U);
}

// P1 0x022222..0x02222D, animation callback
void CampaignActor::f_022222() {
    emitter(0x22518U);
}

// P1 0x02222E..0x02223B, routine
void CampaignActor::f_02222E() {
    word(0x76U, r16(0x10E7A0U));
}

// P1 0x02223C..0x022263, routine
void CampaignActor::f_02223C() {
    if (s16(r16(0x10E7A0U) - word(0x76U)) <= 0x30) return;
    sound(0x103CU);
    word(0x76U, word(0x76U) + 0x30U);
}

// P1 0x048172..0x0481C3, state
void CampaignActor::f_048172() {
    snap_to_floor();
    if (word(0x6EU) == 0U) byte(0x13U) |= 1U;
    lng(0x50U, 0x48336U);
    word(0x4EU, word(0x70U));
    palette(0x104U, 0U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    anim(0x4835AU, 0x100U);
    set(0x481C4U);
    f_0481C4();
}

// P1 0x0481C4..0x0481CF, state
void CampaignActor::f_0481C4() {
    refresh();
    tick();
    f_0481D0();
}

// P1 0x0481D0..0x0481F3, routine
void CampaignActor::f_0481D0() {
    if (hurt()) set(0x4820AU);
    byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_0481F4();
        return;
    }
    set(0x4826AU);
    f_0481F4();
}

// P1 0x0481F4..0x048209, routine
void CampaignActor::f_0481F4() {
    if (!offscreen(0x48326U)) return;
    set(0x482B4U);
}

// P1 0x04820A..0x04821F, state
void CampaignActor::f_04820A() {
    anim(0x48366U, 0x100U);
    set(0x48220U);
    f_048220();
}

// P1 0x048220..0x048237, state
void CampaignActor::f_048220() {
    refresh();
    if (!tick()) {
        f_0481D0();
        return;
    }
    set(0x48238U);
    f_0481D0();
}

// P1 0x048238..0x04824D, state
void CampaignActor::f_048238() {
    anim(0x483B8U, 0x100U);
    set(0x4824EU);
    f_04824E();
}

// P1 0x04824E..0x048269, state
void CampaignActor::f_04824E() {
    refresh();
    tick();
    if (!f_0482BC()) {
        f_0481F4();
        return;
    }
    set(0x4826AU);
    f_0481F4();
}

// P1 0x04826A..0x04827F, state
void CampaignActor::f_04826A() {
    anim(0x483E2U, 0x100U);
    set(0x48280U);
    f_048280();
}

// P1 0x048280..0x0482B3, state
void CampaignActor::f_048280() {
    refresh();
    if (!tick()) {
        f_0481F4();
        return;
    }
    strike(0x48342U);
    release_palettes();
    sound(0x1022U);
    f_005126();
}

// P1 0x0482B4..0x0482B9, state
void CampaignActor::f_0482B4() {
    leave();
}

// P1 0x0482BC..0x048325, routine
bool CampaignActor::f_0482BC() {
    word(0x72U, 1U);
    const auto got = f_0032A8(u8(1U));
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) {
        if (!f_0033A2(0U, 0U, a0, 0x4832EU).carry) {
            f_05E63A(word(0x72U), u8(0U), word(0x6CU) != 0U ? 0x48356U : 0x48352U);
            return true;
        }
    }
    word(0x72U, 0U);
    const auto got_2 = f_0032A8(u8(0U));
    const u32 a0_2 = got_2.a0;
    const auto carry_2 = got_2.carry;
    if (!carry_2) return false;
    if (f_0033A2(0U, 0U, a0_2, 0x4832EU).carry) return false;
    f_05E63A(word(0x72U), u8(0U), word(0x6CU) != 0U ? 0x48356U : 0x48352U);
    return true;
}

// P1 0x0498FA..0x049907, state
void CampaignActor::f_0498FA() {
    f_04A55C();
    byte(0x82U) |= 1U;
    anim(0x4A720U, 0x100U);
    set(0x49936U);
    f_049936();
}

// P1 0x054782..0x0547C5, routine
void CampaignActor::f_054782() {
    f_0547C6();
    f_0547F2();
    f_0548B8();
    const auto a0 = u32(spawn(0x54850U, 0x1DU).a0);
    w32(a0 + 0x38U, 0x10E76AU);
    w32(a0 + 0x28U, 0x2800000U);
    w32(a0 + 0x2CU, 0x380000U);
    w32(a0 + 0x6CU, 0x54848U);
    w16(a0 + 0x70U, 0x2A0U);
}

// P1 0x0547C6..0x0547F1, routine
void CampaignActor::f_0547C6() {
    layer_rect(0x10C538U, 0x54598U, 0U, 0U, 7U, 7U, 0x21U, 0xAU);
}

// P1 0x0547F2..0x054847, routine
void CampaignActor::f_0547F2() {
    layer_rect(0x10C538U, 0x545A4U, 0U, 0U, 7U, 4U, 0x21U, 3U);
    layer_rect(0x10E644U, 0x545B0U, 0U, 0U, 7U, 4U, 0x21U, 3U);
}

// P1 0x0548B8..0x0548E1, routine
void CampaignActor::f_0548B8() {
    const auto a0 = u32(spawn(0x548E2U, 0x1DU).a0);
    w32(a0 + 0x28U, 0x2600000U);
    w32(a0 + 0x2CU, 0x800000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0548E2..0x054923, state
void CampaignActor::f_0548E2() {
    anim(0x5494CU, 0x100U);
    palette(0x461U, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    byte(0x13U) &= 0xFEU;
    front_layer();
    word(0x6CU, 0x200U);
    set(0x54924U);
    f_054924();
}

// P1 0x054924..0x05494B, state
void CampaignActor::f_054924() {
    refresh();
    tick();
    if (r16(0x10E7A0U) < word(0x6CU)) return;
    leave();
}

// P1 0x054C90..0x054CFB, routine
void CampaignActor::f_054C90() {
    layer_rect(0x10C538U, 0x549C6U, 0U, 0U, 8U, 0xAU, 0xA2U, 0x2FU);
    sound(0x103BU);
    const auto a0 = u32(spawn(0x54850U, 0x1DU).a0);
    w32(a0 + 0x38U, 0x10E76AU);
    w32(a0 + 0x28U, 0xAA00000U);
    w32(a0 + 0x2CU, 0x2800000U);
    w32(a0 + 0x6CU, 0x54C88U);
    w16(a0 + 0x70U, 0xAC0U);
}

// P1 0x054D28..0x054D4D, state
void CampaignActor::f_054D28() {
    snap_to_floor();
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x474U, 0U);
    set(0x54D4EU);
    f_054D4E();
}

// P1 0x054D4E..0x054D93, state
void CampaignActor::f_054D4E() {
    const auto v = u16(word(0x6CU) & 3U);
    const auto d0 = u16(s16(v) < 4 ? u32(v) : 0U);
    word(0x6CU, d0);
    f_09B664(r32(s16(d0 << 2) + 0x54EBAU));
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x54F12U), 0x100U);
    set(0x54D94U);
    f_054D94();
}

// P1 0x054D94..0x054DB5, state
void CampaignActor::f_054D94() {
    refresh();
    tick();
    if (!offscreen(0x54EAAU)) return;
    set(0x54EA2U);
}

// P1 0x054DB6..0x054DFF, state
void CampaignActor::f_054DB6() {
    if (word(0x6EU) != 0U) {
        palette(0x4C3U, 0U);
    } else {
        palette(0x4B8U, 0U);
    }
    word(0x64U, 0U);
    word(0x1EU, 0U);
    const auto v = u16(word(0x6CU) & 0xFU);
    word(0x6CU, s16(v) < 9 ? v : 0U);
    f_054E00();
}

// P1 0x054E00..0x054E1F, state
void CampaignActor::f_054E00() {
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x54F22U), 0x100U);
    set(0x54E20U);
    f_054E20();
}

// P1 0x054E20..0x054E55, state
void CampaignActor::f_054E20() {
    refresh();
    tick();
    if (!f_003462(0U, 0U, 0x54EB2U).carry) set(0x54E56U);
    if (!offscreen(0x54EAAU)) return;
    set(0x54EA2U);
}

// P1 0x054E56..0x054E75, state
void CampaignActor::f_054E56() {
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x54F46U), 0x100U);
    set(0x54E76U);
    f_054E76();
}

// P1 0x054E76..0x054EA1, state
void CampaignActor::f_054E76() {
    refresh();
    if (tick()) set(0x54E00U);
    if (!offscreen(0x54EAAU)) return;
    set(0x54EA2U);
}

// P1 0x054EA2..0x054EA7, state
void CampaignActor::f_054EA2() {
    leave_with_children();
}

// P1 0x0551FE..0x055235, state
void CampaignActor::f_0551FE() {
    byte(0x13U) &= 0xFEU;
    byte(0x13U) &= 0xFBU;
    word(0x64U, 0xFFFFU);
    word(0x1EU, 0xFFFFU);
    byte(0x76U) = 0U;
    byte(0x77U) = 0U;
    byte(0x78U) = 0U;
    f_003076(u16(0xFFB0U), u16(0x28U));
    set(0x55236U);
    f_055236();
}

// P1 0x055236..0x055293, state
void CampaignActor::f_055236() {
    refresh();
    const u16 d0 = f_003084(u16(0xF40U), 0U).d0;
    if (s16(d0) <= sword(0x3CU)) {
        byte(0x79U) = 1U;
    } else {
        byte(0x79U) = 0U;
    }
    f_055296();
    f_055326(u16(0U));
    f_055326(u16(1U));
    if (sword(0x3CU) < 0 || byte(0x78U) != 0U) {
        leave();
        return;
    }
    if (f_0022C2().carry) return;
    leave();
}

// P1 0x055296..0x0552A3, routine
void CampaignActor::f_055296() {
    f_0552A4(u16(0U));
    f_0552A4(u16(1U));
}

// P1 0x0552A4..0x055325, routine
void CampaignActor::f_0552A4(u16 d0) {
    word(0x7AU, d0);
    if (d0 != 0U ? byte(0x77U) == 0U : byte(0x76U) == 0U) {
        const auto got = f_0032A8(u8(word(0x7AU)));
        const u32 a0 = got.a0;
        const auto carry = got.carry;
        if (carry) {
            if ((r8(a0 + 0x13U) & 0x40U) == 0U || s16(r16(a0 + 0x3CU) - word(0x3CU)) >= -0x24 || s16(r16(a0 + 0x40U) - word(0x40U)) <= -8) {
                return;
            }
            if (word(0x7AU) != 0U) {
                byte(0x75U) = 1U;
                return;
            }
            byte(0x74U) = 1U;
            return;
        }
    }
    if (word(0x7AU) != 0U) {
        byte(0x75U) = 0U;
        return;
    }
    byte(0x74U) = 0U;
}

// P1 0x055326..0x0553C5, routine
void CampaignActor::f_055326(u16 d0) {
    u32 a0{};
    bool carry{};
    u32 a0_2{};
    u32 v{};
    if (byte(0x78U) != 0U) return;
    word(0x7AU, d0);
    if (!(d0 != 0U ? byte(0x77U) == 0U : byte(0x76U) == 0U)) return;
    if (!f_0032A8(u8(d0)).carry) return;
    const auto got = f_003282(u8(word(0x7AU)));
    a0 = got.a0;
    carry = got.carry;
    if (carry) return;
    if (s16(r16(a0 + 0x3CU) - word(0x3CU)) <= 4) {
        if (f_0033A2(0U, 0U, a0, 0x553F2U).carry) return;
        if (byte(0x74U) != 0U && byte(0x79U) != 0U) {
            byte(0x78U) = 1U;
            a0_2 = 0x553FAU;
            goto at_0553A4;
        }
    }
    a0_2 = 0x553FEU;
at_0553A4:
    v = u32(word(0x7AU));
    if (u16(v) != 0U) {
        byte(0x77U) = 1U;
        f_0553C6(u16(v), u8(1U), a0_2);
        return;
    }
    byte(0x76U) = 1U;
    f_0553C6(u16(v), u8(1U), a0_2);
}

// P1 0x0553C6..0x0553E5, routine
void CampaignActor::f_0553C6(u16 d0, u8 d1, u32 a0) {
    word(0x28U, word(0x28U) - 0x10U);
    word(0x3CU, word(0x3CU) - 0x10U);
    f_05E63A(d0, d1, a0);
    word(0x28U, word(0x28U) + 0x10U);
    word(0x3CU, word(0x3CU) + 0x10U);
}

// P1 0x05D974..0x05DA45, routine
void CampaignActor::f_05D974() {
    w32(0x105C6AU, r32(0x105C6AU) + 1U);
    if (r8(0x105C98U) != 0U) {
        w16(0x105C92U, r16(0x105C92U) + 1U);
        if (r16(0x105C92U) > 0x258U) w8(0x105C98U, 0U);
    }
    if (r8(0x105C99U) != 0U) {
        w16(0x105C94U, r16(0x105C94U) + 1U);
        if (r16(0x105C94U) > 0x258U) w8(0x105C99U, 0U);
    }
    const auto carry = f_0032BC(0x101494U).carry;
    if (!carry || (r8(0x1014A8U) & 0x80U) != 0U) {
        w32(0x105CC6U, 0x80008000U);
        w32(0x105CCAU, 0U);
    } else {
        const u16 d0 = f_05E9A6(u16(0U));
        const auto v = u16(d0 + d0);
        const auto a3 = r32(s16(v + v) + 0x5EE68U);
        w32(0x105CC6U, r32(a3));
        w32(0x105CCAU, r32(a3 + 4U));
    }
    const auto carry_2 = f_0032BC(0x10153CU).carry;
    if (!carry_2 || (r8(0x101550U) & 0x80U) != 0U) {
        w32(0x105CCEU, 0x80008000U);
        w32(0x105CD2U, 0U);
        return;
    }
    const u16 d0_2 = f_05E9A6(u16(1U));
    const auto v_2 = u16(d0_2 + d0_2);
    const auto a3_2 = r32(s16(v_2 + v_2) + 0x5EE68U);
    w32(0x105CCEU, r32(a3_2));
    w32(0x105CD2U, r32(a3_2 + 4U));
}

// P1 0x05DA60..0x05DA69, routine
u16 CampaignActor::f_05DA60() {
    return f_05DA84(0x5EFF6U);
}

// P1 0x05DAFC..0x05DB05, state
void CampaignActor::f_05DAFC() {
    word(0x88U, 3U);
    f_05DB1E();
}

// P1 0x05DB06..0x05DB0F, state
void CampaignActor::f_05DB06() {
    word(0x88U, 2U);
    f_05DB1E();
}

// P1 0x05DB10..0x05DB19, state
void CampaignActor::f_05DB10() {
    word(0x88U, 1U);
    f_05DB1E();
}

// P1 0x05DB1A..0x05DB1D, state
void CampaignActor::f_05DB1A() {
    word(0x88U, 0U);
    f_05DB1E();
}

// P1 0x05DB1E..0x05DB99, routine
void CampaignActor::f_05DB1E() {
    const auto v = word(0x88U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x5F1BAU), 0x100U);
    const auto v_3 = word(0x88U);
    palette(r16(s16(v_3 + v_3) + 0x5EF90U), 0U);
    word(0x4EU, 0xAU);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    lng(0x50U, 0x5F00EU);
    if (sword(0x88U) < 2) snap_to_floor();
    word(0x86U, 0x22U);
    terrain_slot(0x5F01AU);
    lng(0x60U, 0U);
    set(0x5DB9AU);
    f_05DB9A();
}

// P1 0x05DB9A..0x05DC3D, state
void CampaignActor::f_05DB9A() {
    hurt();
    byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        if (sword(0x88U) < 2) {
            f_05E442();
        } else {
            stand();
            f_003094();
        }
        tick();
        terrain_slot(0x5F01AU);
        if (!offscreen(0x5F006U)) return;
        leave();
        return;
    }
    const auto v = word(0x88U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x5F1CAU), 0x100U);
    free_terrain_slot();
    if (word(0x88U) == 1U) f_090670();
    if (word(0x88U) != 3U) {
        set(0x5DC3EU);
        f_05DC3E();
        return;
    }
    f_090670();
    set(0x5DC3EU);
    f_05DC3E();
}

// P1 0x05DC3E..0x05DC6D, state
void CampaignActor::f_05DC3E() {
    if (sword(0x88U) < 2) {
        f_05E442();
    } else {
        f_003094();
        stand();
    }
    if (!tick()) return;
    leave();
}

// P1 0x05E5B0..0x05E61D, routine
void CampaignActor::f_05E5B0(u16 d0, u32 a0) {
    sound(0x1121U);
    const auto d0_2 = u16(d0 != 3U ? u32(d0) : 0U);
    const auto v = u16(d0_2 + d0_2);
    w32(s16(v + v) + 0x105C7AU, r32(a0));
    const auto a0_2 = u32(spawn(0x5EA52U, 0xEU, 0x1013ECU).a0);
    w8(a0_2 + 0x70U, d0_2);
    const auto v_2 = u16(d0_2 + d0_2);
    w32(a0_2 + 0x6CU, r32(s16(v_2 + v_2) + 0x105C7AU));
    place(a0_2, 0U, 0U);
    f_05D3BC(d0_2);
}

// P1 0x05E61E..0x05E639, routine
bool CampaignActor::f_05E61E(u32 a0, u32 a1) {
    return f_000DE6(r16(a0 + 0x3CU), r16(a0 + 0x40U), word(0x3CU), word(0x40U), 0x5EFF6U, a1);
}

// P1 0x05E63A..0x05E6B9, routine
void CampaignActor::f_05E63A(u16 d0, u8 d1, u32 a0) {
    sound(0x1121U);
    u8 d0_2{};
    if (d0 != 3U) {
        d0_2 = u8(d0 + 1U);
    } else {
        f_0CBA62(u8(1U), a0);
        d0_2 = u8(2U);
    }
    f_0CBA62(d0_2, a0);
    const auto a0_2 = u32(spawn(0x5EA52U, 0xEU, 0x1013ECU).a0);
    w8(a0_2 + 0x70U, d0 != 3U ? d0 : 0U);
    w32(a0_2 + 0x6CU, r32(a0));
    if (d1 != 0U) {
        f_002FC6(u16(0U), u16(0U), a0_2);
        return;
    }
    place(a0_2, 0U, 0U);
}

// P1 0x05E6BA..0x05E6CF, routine
bool CampaignActor::f_05E6BA() {
    if (r16(0x10C31EU) == 0U) return true;
    return false;
}

// P1 0x05E6D0..0x05E6E5, routine
bool CampaignActor::f_05E6D0() {
    if (r16(0x10C31EU) == 1U) return true;
    return false;
}

// P1 0x05E6E6..0x05E719, state
void CampaignActor::f_05E6E6() {
    anim(0x62F6CU, 0x100U);
    palette(0x124U, 0U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    set(0x5E71AU);
    f_05E71A();
}

// P1 0x05E71A..0x05E77D, state
void CampaignActor::f_05E71A() {
    lng(0x34U, lng(0x34U) - 0x6AAU);
    advance();
    tick();
    word(0x6CU, word(0x6CU) + 1U);
    if (word(0x6CU) > 0xFU) {
        word(0x6CU, 0xFU);
        byte(0x14U) |= 8U;
    }
    if (bit(0x14U, 3U)) {
        word(0x6EU, word(0x6EU) + 1U);
        if (word(0x6EU) > 0xFU) {
            leave();
            return;
        }
    }
    if (!offscreen(0x5EFFEU)) return;
    leave();
}

// P1 0x05EA34..0x05EA3D, routine
void CampaignActor::f_05EA34(u16 d0) {
    lng(0x80U, f_05E9FC(d0));
}

// P1 0x05EA3E..0x05EA51, routine
u16 CampaignActor::f_05EA3E() {
    const auto v = r16(0x105CC4U);
    w16(0x105CC4U, r16(0x105CC4U) + 1U);
    w16(0x105CC4U, r16(0x105CC4U) + 1U);
    w16(0x105CC4U, r16(0x105CC4U) & 7U);
    return v;
}

// P1 0x05EA52..0x05EC19, state
void CampaignActor::f_05EA52() {
    const auto d7 = u16(byte(0x70U));
    const auto v = u16(d7 + d7);
    const u32 v_2 = s16(v) + 0x105C8CU;
    w16(v_2, r16(v_2) + 1U);
    word(0x88U, r16(s16(v) + 0x105C8CU));
    word(0x64U, 0xFFFFU);
    word(0x1EU, 0xFFFFU);
    const auto d7_2 = u16(byte(0x70U));
    const auto v_3 = u16(d7_2 + d7_2);
    const auto a0 = r32(s16(v_3 + v_3) + 0x5EF78U);
    palette(r16(a0 + s16(0U + 0U)), 0U);
    palette(r16(a0 + s16(1U + 1U)), 0U);
    byte(0x12U) = byte(0x17U);
    f_05E6BA();
    auto d5 = u16(0U);
    auto d6 = u16(0U);
    auto d7_3 = u16(0U);
    u16 d7_4{};
    while (ok) {
        const u32 v_4 = shr(lng(0x6CU), ((7U - d5) << 2) & 0x3FU) & 0xFU;
        const u16 d6_2 = d6 != 0U ? d6 : u16((d6 & 0xFF00U) | (u16(v_4) != 0U ? 0xFFU : 0U));
        if (d6_2 == 0U) {
            w8(a + 0x8BU + s16(d7_3), 0xFFU);
            d7_4 = d7_3;
        } else {
            w8(a + 0x8BU + s16(d7_3), v_4);
            d7_4 = u16(d7_3 + 1U);
        }
        if (u16(d5 + 1U) == 8U) break;
        d5 = u16(d5 + 1U);
        d6 = d6_2;
        d7_3 = d7_4;
    }
    u16 d7_5{};
    if (d7_4 != 0U) {
        d7_5 = d7_4;
    } else {
        byte(0x8BU) = 0U;
        d7_5 = u16(d7_4 + 1U);
    }
    word(0x72U, d7_5);
    byte(0x90U) = 0U;
    byte(0x91U) = 1U;
    byte(0x92U) = 2U;
    byte(0x93U) = 3U;
    byte(0x94U) = 4U;
    const auto v_5 = u8(((word(0x88U) + 2U) & 7U) + 6U);
    byte(0x95U) = v_5;
    byte(0x96U) = v_5;
    byte(0x97U) = v_5;
    byte(0x98U) = v_5;
    byte(0x99U) = v_5;
    byte(0x9AU) = 0U;
    byte(0x9BU) = 0U;
    byte(0x9CU) = 0U;
    byte(0x9DU) = 0U;
    byte(0x9EU) = 0U;
    lng(0x74U, 0U);
    lng(0x78U, 0U);
    lng(0x7CU, 0U);
    lng(0x80U, 0U);
    lng(0x84U, 0U);
    byte(0x9FU) = 0U;
    byte(0xA0U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    refresh();
    const auto d7_6 = lng(0x2CU);
    lng(0x74U, d7_6);
    lng(0x78U, d7_6);
    lng(0x7CU, d7_6);
    lng(0x80U, d7_6);
    lng(0x84U, d7_6);
    refresh();
    if (byte(0x70U) != 0U) {
        if (byte(0x70U) == 1U) word(0x28U, word(0x28U) + (r16(0x101578U) - word(0x3CU)));
    } else {
        word(0x28U, word(0x28U) + (r16(0x1014D0U) - word(0x3CU)));
    }
    refresh();
    if (sword(0x3CU) <= 0x100) {
        set(0x5EC1AU);
        f_05EC1A();
        return;
    }
    word(0x28U, word(0x28U) - 0x20U);
    set(0x5EC1AU);
    f_05EC1A();
}

// P1 0x05EC1A..0x05ECE1, state
void CampaignActor::f_05EC1A() {
    if (f_05EE40()) {
        leave();
        return;
    }
    refresh();
    if (!bit(0x9FU, 0U)) {
        byte(0x12U) = byte(0x18U);
    } else {
        byte(0x12U) = byte(0x17U);
    }
    byte(0x9FU) = u8(byte(0x9FU) + 1U);
    const auto kept = lng(0x28U);
    auto d0 = u16(0U);
    while (ok) {
        u16 d0_2{};
        if (r8(a + 0x90U + s16(d0)) != 0U) {
            const u32 v = a + 0x90U + s16(d0);
            w8(v, r8(v) - 1U);
            d0_2 = d0;
        } else {
            if (r8(a + 0x95U + s16(d0)) != 0U) {
                lng(0x34U, 0x50000U);
                const u32 v_2 = a + 0x95U + s16(d0);
                w8(v_2, r8(v_2) - 1U);
            } else {
                const auto d7 = u16(r8(a + 0x9AU + s16(d0)));
                const auto v_3 = u16(d7 + d7);
                const auto d7_2 = r32(s16(v_3 + v_3) + 0x5EFC6U);
                lng(0x34U, d7_2);
                if (d7_2 != 0x80000000U) {
                    const u32 v_4 = a + 0x9AU + s16(d0);
                    w8(v_4, r8(v_4) + 1U);
                } else {
                    if (u16(d0 + 1U) == word(0x72U)) set(0x5ECE2U);
                }
            }
            const u16 d0_3 = f_05EE20(d0);
            const u16 d0_4 = f_05EDE0(d0_3);
            d0_2 = d0_4;
        }
        word(0x28U, word(0x28U) + 8U);
        if (u16(d0_2 + 1U) == word(0x72U)) break;
        d0 = u16(d0_2 + 1U);
    }
    lng(0x28U, kept);
}

// P1 0x05ECE2..0x05ECF1, state
void CampaignActor::f_05ECE2() {
    lng(0x34U, 0U);
    byte(0x8AU) = 0xFU;
    set(0x5ECF2U);
    f_05ECF2();
}

// P1 0x05ECF2..0x05ED55, state
void CampaignActor::f_05ECF2() {
    if (f_05EE40()) {
        leave();
        return;
    }
    refresh();
    const auto v = u32(byte(0x8AU));
    byte(0x8AU) = u8(v - 1U);
    if (u8(v) == 1U) {
        lng(0x34U, 0U);
        set(0x5ED56U);
        f_05ED56();
        return;
    }
    if (!bit(0x9FU, 0U)) {
        byte(0x12U) = byte(0x18U);
    } else {
        byte(0x12U) = byte(0x17U);
    }
    byte(0x9FU) = u8(byte(0x9FU) + 1U);
    const auto kept = lng(0x28U);
    auto d0 = u16(0U);
    while (ok) {
        const u16 d0_2 = f_05EE20(d0);
        const u16 d0_3 = f_05EDE0(d0_2);
        word(0x28U, word(0x28U) + 8U);
        if (u16(d0_3 + 1U) == word(0x72U)) break;
        d0 = u16(d0_3 + 1U);
    }
    lng(0x28U, kept);
}

// P1 0x05ED56..0x05EDDF, state
void CampaignActor::f_05ED56() {
    if (f_05EE40()) {
        leave();
        return;
    }
    refresh();
    lng(0x34U, lng(0x34U) + 0x3000U);
    const auto d7 = u32(byte(0xA0U));
    byte(0xA0U) = u8(byte(0xA0U) + 1U);
    const auto v = u32(r8(d7 + 0x5EFA4U));
    if (u8(v) == 0xFFU) {
        leave();
        return;
    }
    if (u8(v) == 0U) {
        byte(0x12U) = byte(0x18U);
    } else {
        byte(0x12U) = byte(0x17U);
    }
    const auto kept = lng(0x28U);
    auto d6 = u8(v);
    auto d0 = u16(0U);
    while (ok) {
        const u16 d0_2 = f_05EE20(d0);
        u16 d0_3{};
        u8 d6_2{};
        if (d6 == 2U) {
            d0_3 = d0_2;
            d6_2 = d6;
        } else {
            const u16 d0_4 = f_05EDE0(d0_2);
            d0_3 = d0_4;
            d6_2 = d6;
        }
        word(0x28U, word(0x28U) + 8U);
        if (u16(d0_3 + 1U) == word(0x72U)) break;
        d6 = d6_2;
        d0 = u16(d0_3 + 1U);
    }
    lng(0x28U, kept);
}

// P1 0x05EDE0..0x05EE1F, routine
u16 CampaignActor::f_05EDE0(u16 d0) {
    const auto carry = f_05E6BA();
    const auto d4 = u16(r8(a + 0x8BU + s16(d0)));
    const auto v = u16(d4 + d4);
    anim(r32((!carry ? 0x5F034U : 0x5F0C8U) + s16(v + v)), 0x100U);
    tick();
    return d0;
}

// P1 0x05EE20..0x05EE3F, routine
u16 CampaignActor::f_05EE20(u16 d0) {
    const auto v = u16(d0 + d0);
    const auto v_2 = u16(v + v);
    const u32 d7 = r32(a + 0x74U + s16(v_2)) + lng(0x34U);
    w32(a + 0x74U + s16(v_2), d7);
    lng(0x2CU, d7);
    refresh();
    return d0;
}

// P1 0x05EE40..0x05EE67, routine
bool CampaignActor::f_05EE40() {
    const auto d7 = u16(byte(0x70U));
    if (u16(word(0x88U) + 4U) >= r16(s16(d7 + d7) + 0x105C8CU)) return false;
    return true;
}

// P1 0x0601F6..0x060227, animation callback
void CampaignActor::f_0601F6() {
    const auto a0 = u32(spawn(0x5DC6EU, 0x1DU, 0x1013ECU).a0);
    w16(a0 + 0x6CU, word(0x6CU));
    w16(a0 + 0x6EU, word(0x6EU));
    w16(a0 + 0x70U, word(0x70U));
    place(a0, 0U, 0U);
}

// P1 0x06033A..0x06037D, animation callback
void CampaignActor::f_06033A() {
    if (bit(0x71U, 2U)) {
        byte(0x13U) |= 1U;
        f_06037E();
        return;
    }
    if (bit(0x71U, 3U)) {
        byte(0x13U) &= 0xFEU;
        f_06037E();
        return;
    }
    refresh();
    byte(0x13U) &= 0xFEU;
    if (sword(0x3CU) >= 0xA0) {
        f_06037E();
        return;
    }
    byte(0x13U) |= 1U;
    f_06037E();
}

// P1 0x06037E..0x060395, animation callback
void CampaignActor::f_06037E() {
    lng(0x60U, 0xC000U);
    if (bit(0x13U, 0U)) return;
    lng(0x60U, 0U - lng(0x60U));
}

// P1 0x060396..0x0603A5, animation callback
void CampaignActor::f_060396() {
    byte(0x7BU) = u8((u8(rng()) & 3U) == 0U ? 0xFFU : 0U);
}

// P1 0x060884..0x060897, animation callback
void CampaignActor::f_060884() {
    word(0x26U, (u8(rng()) & 0x3FU) + 0xC0U);
}

// P1 0x061028..0x061035, animation callback
void CampaignActor::f_061028() {
    if (lng(0x34U) != 0U) return;
    word(0x26U, 0U);
}

// P1 0x0613F2..0x06141B, animation callback
void CampaignActor::f_0613F2() {
    byte(0x14U) |= 8U;
    byte(0x7EU) = 0xFFU;
    const auto a0 = u32(spawn(0x647CEU, 0x1DU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
}

// P1 0x06162C..0x061637, animation callback
void CampaignActor::f_06162C() {
    byte(0x7BU) = u8(bit(0x13U, 6U) ? 0xFFU : 0U);
}

// P1 0x061638..0x06163F, animation callback
void CampaignActor::f_061638() {
    byte(0x14U) |= 8U;
}

// P1 0x061AA6..0x061AC1, animation callback
void CampaignActor::f_061AA6() {
    if (!bit(0x13U, 6U) || lng(0x30U) != 0U) return;
    byte(0x7BU) = u8(lng(0x34U) == 0U ? 0xFFU : 0U);
}

// P1 0x061AC2..0x061B75, animation callback
void CampaignActor::f_061AC2() {
    const u32 a0 = f_05E4C6(u16(0U), u16(0U), u16(0x36U), u16(0U), u8(0U), u16(0U));
    w16(a0 + 0x30U, (u8(rng()) & 1U) + 1U);
    w16(a0 + 0x34U, (u8(rng()) & 1U) + 3U);
    const u32 a0_2 = f_05E4C6(u16(0U), u16(0U), u16(0x36U), u16(0U), u8(0U), u16(0U));
    w16(a0_2 + 0x30U, u8(rng()) & 1U);
    w16(a0_2 + 0x32U, 0x8000U);
    w16(a0_2 + 0x34U, (u8(rng()) & 1U) + 4U);
    const u32 a0_3 = f_05E4C6(u16(0U), u16(0U), u16(0x36U), u16(0U), u8(0U), u16(1U));
    w16(a0_3 + 0x30U, 0U - ((u8(rng()) & 1U) + 1U));
    w16(a0_3 + 0x34U, (u8(rng()) & 1U) + 3U);
}

// P1 0x061D20..0x061D2F, animation callback
void CampaignActor::f_061D20() {
    byte(0x7CU) = u8(u8(rng()) & 0xFU);
}

// P1 0x061D30..0x061D43, animation callback
void CampaignActor::f_061D30() {
    word(0x26U, u8(rng()) + 0x100U);
}

// P1 0x061D44..0x061D4D, animation callback
void CampaignActor::f_061D44() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
}

// P1 0x061D4E..0x061D81, animation callback
void CampaignActor::f_061D4E() {
    word(0x6CU, 0x28U);
    f_05EA34(u16(0x28U));
    word(0x74U, 0U);
    word(0x72U, 0U);
    lng(0x60U, 0U);
}

// P1 0x061FEE..0x062001, animation callback
void CampaignActor::f_061FEE() {
    byte(0x7CU) = u8(byte(0x7CU) + 1U);
    if (byte(0x7CU) < 0x1EU) return;
    byte(0x7CU) = 0U;
}

// P1 0x062002..0x062029, animation callback
void CampaignActor::f_062002() {
    byte(0x7BU) = 0U;
    if (!bit(0x13U, 6U) || byte(0x7CU) != 0U || lng(0x30U) != 0U) return;
    byte(0x7BU) = u8(lng(0x34U) == 0U ? 0xFFU : 0U);
}

// P1 0x06202A..0x062039, animation callback
void CampaignActor::f_06202A() {
    byte(0x7BU) = u8((u8(rng()) & 1U) == 0U ? 0xFFU : 0U);
}

// P1 0x06231E..0x062359, animation callback
void CampaignActor::f_06231E() {
    byte(0x7BU) = 0U;
    if (lng(0x30U) != 0U || lng(0x34U) != 0U) {
        byte(0x7CU) = u8(u32(heading(u16(s32(lng(0x30U)) >> 12), u16(s32(lng(0x34U)) >> 12))) >> 2);
        return;
    }
    byte(0x7CU) = 0x30U;
    byte(0x7BU) = 0xFFU;
}

// P1 0x062412..0x062425, animation callback
void CampaignActor::f_062412() {
    byte(0x7CU) = u8(byte(0x7CU) + 1U);
    if (byte(0x7CU) < 0x10U) return;
    byte(0x7CU) = 0U;
}

// P1 0x062456..0x062485, animation callback
void CampaignActor::f_062456() {
    byte(0x7BU) = 0U;
    if (!bit(0x13U, 6U) || lng(0x30U) != 0U || lng(0x34U) != 0U || byte(0x7CU) != 0xCU) return;
    byte(0x7BU) = 0xFFU;
}

// P1 0x062654..0x062683, animation callback
void CampaignActor::f_062654() {
    byte(0x7BU) = 0U;
    if (!bit(0x13U, 6U) || lng(0x30U) != 0U || lng(0x34U) != 0U || byte(0x7CU) != 3U) return;
    byte(0x7BU) = 0xFFU;
}

// P1 0x0628B6..0x0628D5, animation callback
void CampaignActor::f_0628B6() {
    byte(0x7BU) = 0U;
    if (!bit(0x13U, 6U) || lng(0x30U) != 0U) return;
    byte(0x7BU) = u8(lng(0x34U) == 0U ? 0xFFU : 0U);
}

// P1 0x0628D6..0x0628E9, animation callback
void CampaignActor::f_0628D6() {
    byte(0x7CU) = u8(byte(0x7CU) + 1U);
    if (byte(0x7CU) < 0x11U) return;
    byte(0x7CU) = 0U;
}

// P1 0x062D90..0x062DA5, animation callback
void CampaignActor::f_062D90() {
    if (!bit(0x14U, 0U)) return;
    lng(0x60U, 0U - lng(0x60U));
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
}

// P1 0x062DA6..0x062DB9, animation callback
void CampaignActor::f_062DA6() {
    byte(0x7CU) = u8(byte(0x7CU) + 1U);
    if (byte(0x7CU) < 6U) return;
    byte(0x7CU) = 0U;
}

// P1 0x062DBA..0x062DD7, animation callback
void CampaignActor::f_062DBA() {
    byte(0x7CU) = u8(byte(0x7CU) + 1U);
    if (byte(0x7CU) < 0xDU) {
        byte(0x7BU) = u8(byte(0x7CU) == 0xCU ? 0xFFU : 0U);
        return;
    }
    byte(0x7CU) = 0U;
    byte(0x7BU) = u8(byte(0x7CU) == 0xCU ? 0xFFU : 0U);
}

// P1 0x062DD8..0x062DEF, animation callback
void CampaignActor::f_062DD8() {
    lng(0x60U, 0xFFFEC000U);
    if (!bit(0x13U, 0U)) return;
    lng(0x60U, 0U - lng(0x60U));
}

// P1 0x062DF0..0x062E09, animation callback
void CampaignActor::f_062DF0() {
    if ((u8(rng()) & 3U) != 0U) return;
    const auto a0 = u32(spawn(0x5E6E6U, 0x1DU, 0x1013ECU).a0);
    place(a0, u16(!bit(0x13U, 0U) ? 8U : 0xFFF8U), 8U);
}

// P1 0x062E0A..0x062E19, animation callback
void CampaignActor::f_062E0A() {
    byte(0x7BU) = u8((u8(rng()) & 1U) == 0U ? 0xFFU : 0U);
}

// P1 0x062E1A..0x062E29, animation callback
void CampaignActor::f_062E1A() {
    byte(0x7BU) = u8((u8(rng()) & 3U) == 0U ? 0xFFU : 0U);
}

// P1 0x062E2A..0x062E39, animation callback
void CampaignActor::f_062E2A() {
    byte(0x7BU) = u8((u8(rng()) & 3U) == 0U ? 0xFFU : 0U);
}

// P1 0x062E40..0x062E4D, animation callback
void CampaignActor::f_062E40() {
    const auto got = f_062E78();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x18000U);
}

// P1 0x062E4E..0x062E5B, animation callback
void CampaignActor::f_062E4E() {
    const auto got = f_062E78();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x13800U);
}

// P1 0x062E5C..0x062E69, animation callback
void CampaignActor::f_062E5C() {
    const auto got = f_062E78();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0xE000U);
}

// P1 0x062E6A..0x062E77, animation callback
void CampaignActor::f_062E6A() {
    const auto got = f_062E78();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x7000U);
}

// P1 0x062E78..0x062E8D, routine
auto CampaignActor::f_062E78() -> R062E78 {
    const auto d0 = u8(rng());
    return {u16((d0 & 1U) != 0U ? 0x3DU : 0x3FU), u16(0U)};
}

// P1 0x062E8E..0x062E9B, animation callback
void CampaignActor::f_062E8E() {
    const auto got = f_062EC6();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x18000U);
}

// P1 0x062E9C..0x062EA9, animation callback
void CampaignActor::f_062E9C() {
    const auto got = f_062EC6();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x13800U);
}

// P1 0x062EAA..0x062EB7, animation callback
void CampaignActor::f_062EAA() {
    const auto got = f_062EC6();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0xE000U);
}

// P1 0x062EB8..0x062EC5, animation callback
void CampaignActor::f_062EB8() {
    const auto got = f_062EC6();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x7000U);
}

// P1 0x062EC6..0x062EDB, routine
auto CampaignActor::f_062EC6() -> R062EC6 {
    const auto d0 = u8(rng());
    return {u16((d0 & 1U) != 0U ? 0x3DU : 0x3FU), u16(1U)};
}

// P1 0x062EDC..0x062EE9, animation callback
void CampaignActor::f_062EDC() {
    const auto got = f_062F14();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x18000U);
}

// P1 0x062EEA..0x062EF7, animation callback
void CampaignActor::f_062EEA() {
    const auto got = f_062F14();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x13800U);
}

// P1 0x062EF8..0x062F05, animation callback
void CampaignActor::f_062EF8() {
    const auto got = f_062F14();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0xE000U);
}

// P1 0x062F06..0x062F13, animation callback
void CampaignActor::f_062F06() {
    const auto got = f_062F14();
    const u16 d2 = got.d2;
    const u16 d6 = got.d6;
    f_062F1A(d2, d6, 0x7000U);
}

// P1 0x062F14..0x062F19, routine
auto CampaignActor::f_062F14() -> R062F14 {
    return {u16(0x3FU), u16(2U)};
}

// P1 0x062F1A..0x062F6B, routine
void CampaignActor::f_062F1A(u16 d2, u16 d6, u32 d7) {
    u32 kept{};
    u32 a0_2{};
    if (bit(0x13U, 0U)) {
        const u32 a0 = f_05E4C6(u16(0xFFEFU), u16(7U), d2, u16(0xFFFFU), u8(0U), u16(1U));
        kept = 0U - d7;
        a0_2 = a0;
    } else {
        const u32 a0_3 = f_05E4C6(u16(0x11U), u16(7U), d2, u16(0xFFFFU), u8(0U), u16(0U));
        kept = d7;
        a0_2 = a0_3;
    }
    w32(a0_2 + 0x30U, kept);
    w16(a0_2 + 0x72U, d6);
}

// P1 0x06319C..0x0631C1, animation callback
void CampaignActor::f_06319C() {
    const auto d0 = lng(0x30U);
    const u32 d0_2 = (s32(d0) >= 0 ? d0 : 0U - d0) >> 8;
    word(0x26U, d0_2);
    const u32 d0_3 = divu(d0_2, 0x20U);
    word(0x72U, d0_3);
    if (u16(d0_3 >> 16) == 0U) return;
    word(0x72U, word(0x72U) + 1U);
}

// P1 0x0631C2..0x0631ED, animation callback
void CampaignActor::f_0631C2() {
    const auto d0 = lng(0x30U);
    if (s32(s32(d0) >= 0 ? d0 : 0U - d0) <= 0x8000) {
        word(0x26U, 0U);
        return;
    }
    if (sword(0x26U) > 0x80) return;
    word(0x26U, 0U);
}

// P1 0x0631EE..0x063207, animation callback
void CampaignActor::f_0631EE() {
    word(0x26U, word(0x26U) - word(0x72U));
    if (sword(0x26U) > 0x10) return;
    word(0x26U, 0x10U);
}

// P1 0x06358C..0x0635AD, animation callback
void CampaignActor::f_06358C() {
    const auto d0 = lng(0x30U);
    const auto d0_2 = u16((s32(d0) >= 0 ? d0 : 0U - d0) >> 8);
    const auto d0_3 = u16(s16(d0_2) <= 0x200 ? u32(d0_2) : 0x200U);
    word(0x26U, d0_3);
    byte(0x7BU) = u8(d0_3 == 0U ? 0xFFU : 0U);
}

// P1 0x0635AE..0x0635D5, animation callback
void CampaignActor::f_0635AE() {
    const auto a0 = u32(spawn(0x64D96U, 0x1DU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
    w16(a0 + 0x6CU, word(0x72U));
}

// P1 0x0642FC..0x064353, animation callback
void CampaignActor::f_0642FC() {
    const auto d0 = lng(0x30U);
    const auto d0_2 = u16((s32(d0) >= 0 ? d0 : 0U - d0) >> 8);
    word(0x26U, s16(d0_2) <= 0x200 ? d0_2 : 0x200U);
    if (byte(0x7CU) != 0U) return;
    const auto d0_3 = lng(0x30U);
    if (s32(s32(d0_3) >= 0 ? d0_3 : 0U - d0_3) <= 0x9000) {
        lng(0x30U, 0U);
        word(0x26U, 0U);
        return;
    }
    if (sword(0x26U) > 0x90) return;
    lng(0x30U, 0U);
    word(0x26U, 0U);
}

// P1 0x06461A..0x06462D, animation callback
void CampaignActor::f_06461A() {
    byte(0x7CU) = u8(byte(0x7CU) + 1U);
    if (byte(0x7CU) < 0x40U) return;
    byte(0x7CU) = 0U;
}

// P1 0x0647CE..0x064807, state
void CampaignActor::f_0647CE() {
    palette(0x103U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    anim(0x64736U, 0x100U);
    sound(0x10F2U);
    set(0x64808U);
    f_064808();
}

// P1 0x064808..0x064853, state
void CampaignActor::f_064808() {
    refresh();
    if (!tick()) return;
    u32 a4 = 0x6488CU;
    while (ok) {
        if (r16(a4) == 0xFFFFU) break;
        const u32 a0 = f_05E520(r16(a4), r16(a4 + 2U), u16(0xEU), u16(0U), u8(0U));
        w16(a0 + 0x72U, r16(a4 + 4U));
        a4 = a4 + 6U;
    }
    set(0x64854U);
}

// P1 0x064854..0x06486F, state
void CampaignActor::f_064854() {
    word(0x6CU, 4U);
    byte(0x14U) |= 8U;
    sound(0x1141U);
    set(0x64870U);
    f_064870();
}

// P1 0x064870..0x06488B, state
void CampaignActor::f_064870() {
    refresh();
    tick();
    const auto v = u32(word(0x6CU));
    word(0x6CU, v - 1U);
    if (u16(v) != 1U) return;
    leave();
}

// P1 0x064A70..0x064A7F, animation callback
void CampaignActor::f_064A70() {
    byte(0x78U) = u8((u8(rng()) & 3U) == 0U ? 0xFFU : 0U);
}

// P1 0x064A94..0x064AFF, state
void CampaignActor::f_064A94() {
    byte(0x76U) = byte(0x67U);
    f_090670();
    word(0x72U, word(0x6CU));
    word(0x74U, word(0x6EU));
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    palette(0x105U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    anim(0x648FEU, 0x100U);
    lng(0x50U, 0x64A88U);
    lng(0x60U, 0U);
    word(0x4EU, 0x64U);
    snap_to_floor();
    set(0x64B00U);
    f_064B00();
}

// P1 0x064B00..0x064B51, state
void CampaignActor::f_064B00() {
    f_05E442();
    if (hurt()) {
        if (byte(0x58U) == 0x10U) {
            byte(0x67U) = byte(0x76U);
            set(0x64B52U);
        }
        byte(0x58U) = 0U;
        word(0x4EU, 0x64U);
        byte(0x14U) &= 0x7FU;
    }
    tick();
    if (!offscreen(0x64A80U)) return;
    leave();
}

// P1 0x064B52..0x064B77, state
void CampaignActor::f_064B52() {
    const auto a0 = u32(spawn(0x14B66U, 0x1DU).a0);
    place(a0, 0U, 0U);
    byte(0x7AU) = 2U;
    set(0x64B78U);
    f_064B78();
}

// P1 0x064B78..0x064BAF, state
void CampaignActor::f_064B78() {
    f_05E442();
    tick();
    if (byte(0x7AU) == 3U) f_0B6CA8();
    tick();
    if (!offscreen(0x64A80U)) return;
    leave();
}

// P1 0x064D96..0x064DDD, state
void CampaignActor::f_064D96() {
    palette(0x124U, 0U);
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    word(0x7AU, 0U);
    word(0x6EU, 0x258U);
    word(0x70U, 0U);
    lng(0x72U, 0xFFFFFFFFU);
    word(0x76U, f_05EA3E());
    word(0x78U, (word(0x76U) << 3) - 0x20U);
    f_064DDE();
}

// P1 0x064DDE..0x064DFB, state
void CampaignActor::f_064DDE() {
    anim(0x64BD2U, 0x100U);
    f_06511C();
    lng(0x60U, 0U);
    set(0x64DFCU);
    f_064DFC();
}

// P1 0x064DFC..0x064E3D, state
void CampaignActor::f_064DFC() {
    if (f_0650A4()) {
        anim(0x64CE0U, 0x100U);
        lng(0x60U, 0U);
        set(0x6503EU);
        f_06503E();
        return;
    }
    if (f_0650B8()) {
        f_064EFA();
        return;
    }
    f_05E442();
    if (!tick()) {
        f_06508E();
        return;
    }
    if ((u8(rng()) & 1U) != 0U) {
        set(0x64DDEU);
        f_06508E();
        return;
    }
    set(0x64E3EU);
    f_06508E();
}

// P1 0x064E3E..0x064EB7, state
void CampaignActor::f_064E3E() {
    anim(0x64C60U, 0x100U);
    f_06511C();
    lng(0x60U, 0xFFFF0000U);
    byte(0x13U) &= 0xFEU;
    if ((u8(rng()) & 1U) == 0U) {
        if (sword(0x70U) < -3) {
            word(0x70U, word(0x70U) + 1U);
            lng(0x60U, 0U - lng(0x60U));
            byte(0x13U) = u8(byte(0x13U) ^ 1U);
        } else {
            word(0x70U, word(0x70U) - 1U);
        }
        set(0x64EB8U);
        f_064EB8();
        return;
    }
    if (sword(0x70U) > 3) {
        word(0x70U, word(0x70U) - 1U);
        set(0x64EB8U);
        f_064EB8();
        return;
    }
    word(0x70U, word(0x70U) + 1U);
    lng(0x60U, 0U - lng(0x60U));
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    set(0x64EB8U);
    f_064EB8();
}

// P1 0x064EB8..0x064EF9, state
void CampaignActor::f_064EB8() {
    if (f_0650A4()) {
        anim(0x64CE0U, 0x100U);
        lng(0x60U, 0U);
        set(0x6503EU);
        f_06503E();
        return;
    }
    if (f_0650B8()) {
        f_064EFA();
        return;
    }
    f_05E442();
    if (!tick()) {
        f_06508E();
        return;
    }
    if ((u8(rng()) & 1U) != 0U) {
        set(0x64DDEU);
        f_06508E();
        return;
    }
    set(0x64E3EU);
    f_06508E();
}

// P1 0x064EFA..0x064F47, routine
void CampaignActor::f_064EFA() {
    anim(0x64C9EU, 0x100U);
    f_06511C();
    if (s16(r16(lng(0x72U) + 0x3CU) + word(0x78U)) <= sword(0x3CU)) {
        lng(0x60U, 0xFFFF0000U);
        byte(0x13U) &= 0xFEU;
        set(0x64F48U);
        f_064F48();
        return;
    }
    lng(0x60U, 0x10000U);
    byte(0x13U) |= 1U;
    set(0x64F48U);
    f_064F48();
}

// P1 0x064F48..0x064F8F, state
void CampaignActor::f_064F48() {
    if (f_0650A4()) {
        anim(0x64CE0U, 0x100U);
        lng(0x60U, 0U);
        set(0x6503EU);
        f_06503E();
        return;
    }
    if (f_0650DC()) {
        f_064DDE();
        return;
    }
    const auto v = u16(r16(lng(0x72U) + 0x3CU) + word(0x78U));
    if (sword(0x60U) >= 0) {
        if (s16(v) <= sword(0x3CU)) {
            f_064F90();
            return;
        }
    } else if (s16(v) >= sword(0x3CU)) {
        f_064F90();
        return;
    }
    f_05E442();
    tick();
    f_06508E();
}

// P1 0x064F90..0x064FC9, state
void CampaignActor::f_064F90() {
    anim(0x64BD2U, 0x100U);
    f_06511C();
    byte(0x13U) &= 0xFEU;
    if (s16(r16(lng(0x72U) + 0x3CU)) >= sword(0x3CU)) byte(0x13U) |= 1U;
    lng(0x60U, 0U);
    set(0x64FCAU);
    f_064FCA();
}

// P1 0x064FCA..0x06503D, state
void CampaignActor::f_064FCA() {
    if (f_0650A4()) {
        anim(0x64CE0U, 0x100U);
        lng(0x60U, 0U);
        set(0x6503EU);
        f_06503E();
        return;
    }
    if (f_0650DC()) {
        f_064DDE();
        return;
    }
    word(0x7AU, word(0x7AU) + 1U);
    if (sword(0x7AU) >= 6) {
        word(0x7AU, 0U);
        const auto v = u16(r16(lng(0x72U) + 0x3CU) + word(0x78U) - word(0x3CU));
        if (s16(s16(v) >= 0 ? v : 0U - v) > 0x10) {
            f_064EFA();
            return;
        }
    }
    f_05E442();
    if (!tick()) {
        f_06508E();
        return;
    }
    set(0x64F90U);
    f_06508E();
}

// P1 0x06503E..0x06508D, state
void CampaignActor::f_06503E() {
    stand();
    if (!tick()) {
        f_06508E();
        return;
    }
    const auto v = word(0x6CU);
    const u32 a0 = f_05E4C6(u16(0U), u16(0U), r16(s16(v + v) + 0x64BCCU), u16(0xFFFFU), u8(0U), u16(0U));
    if (!bit(0x13U, 0U)) {
        leave();
        return;
    }
    w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
    leave();
}

// P1 0x06508E..0x0650A3, routine
void CampaignActor::f_06508E() {
    if (!offscreen(0x64BC4U)) return;
    leave();
}

// P1 0x0650A4..0x0650B7, routine
bool CampaignActor::f_0650A4() {
    const auto v = u32(word(0x6EU));
    word(0x6EU, v - 1U);
    if (u16(v) != 1U) return false;
    return true;
}

// P1 0x0650B8..0x0650DB, routine
bool CampaignActor::f_0650B8() {
    const auto a0 = u32(strike(0x64BB0U).target);
    if (a0 == 0U) return false;
    lng(0x72U, a0);
    return true;
}

// P1 0x0650DC..0x06511B, routine
bool CampaignActor::f_0650DC() {
    if ((r8(lng(0x72U) + 0x14U) & 0x80U) != 0U) return true;
    if (!f_0022D4(lng(0x72U))) return true;
    if (r32(lng(0x72U) + 0x50U) != 0U) return false;
    return true;
}

// P1 0x06511C..0x06512F, routine
void CampaignActor::f_06511C() {
    word(0x26U, (u8(rng()) & 0x3FU) + 0xC0U);
}

// P1 0x06CD6E..0x06CD97, routine
bool CampaignActor::f_06CD6E() {
    if (hurt()) {
        byte(0x9DU) = byte(0x58U);
        byte(0x58U) = 0U;
    }
    if (!bit(0x14U, 7U)) return false;
    return true;
}

// P1 0x06CD98..0x06CDE3, routine
void CampaignActor::f_06CD98() {
    const auto d0 = u8(rng());
    const u32 v = d0 & 3U;
    if (u8(v) == 0U) {
        anim(0x6C5C0U, 0x100U);
        return;
    }
    if (u8(v) != 1U) {
        anim(0x6C584U, 0x100U);
        return;
    }
    anim(0x6C5A2U, 0x100U);
}

// P1 0x06CDE4..0x06CDED, state
void CampaignActor::f_06CDE4() {
    f_06D4CA();
    leave();
}

// P1 0x06CDEE..0x06CE35, state
void CampaignActor::f_06CDEE() {
    byte(0x94U) = 0U;
    f_06D45A();
    const auto v = word(0x84U);
    const auto v_2 = u16(v + v);
    lng(0x7CU, r32(s16(v_2 + v_2) + 0x6CD5AU));
    f_06CD98();
    const auto d0 = u16(random(0x1E1U));
    const u32 d0_2 = u32(s16(d0 + word(0x70U) - 0xF0U)) << 8;
    lng(0x30U, d0_2);
    if (s32(d0_2) < 0) {
        set(0x6CE36U);
        f_06CE36();
        return;
    }
    byte(0x13U) |= 1U;
    set(0x6CE36U);
    f_06CE36();
}

// P1 0x06CE36..0x06CE5B, state
void CampaignActor::f_06CE36() {
    lng(0x34U, lng(0x7CU));
    lng(0x7CU, lng(0x7CU) + 0x1400U);
    if (f_06CD6E()) {
        f_06D1D4();
        return;
    }
    advance();
    f_06D3AA();
    if (gone) return;
    f_06D63E();
    if (gone) return;
}

// P1 0x06CE5C..0x06CE69, state
void CampaignActor::f_06CE5C() {
    byte(0x94U) = 2U;
    f_06D45A();
    f_06D07A();
}

// P1 0x06CE6A..0x06CE75, state
void CampaignActor::f_06CE6A() {
    byte(0x94U) = 3U;
    set(0x6CE76U);
    f_06CE76();
}

// P1 0x06CE76..0x06CE91, state
void CampaignActor::f_06CE76() {
    if (s16(f_05DA60()) < 0) {
        f_06CEE0();
        return;
    }
    byte(0x97U) = 0xAU;
    set(0x6CE92U);
    f_06CE92();
}

// P1 0x06CE92..0x06CEDF, state
void CampaignActor::f_06CE92() {
    if (byte(0x97U) == 0U) {
        strike(0x6CD26U);
        f_06CEE0();
        return;
    }
    while (ok) {
        const auto a0 = u32(spawn(0x6CEF8U, 0xEU).a0);
        inherit(a0, 0U, 0U);
        const auto d0 = u8(random(0x80U));
        const auto v = u8(d0 - 0x40U);
        w8(a0 + 0x98U, v);
        w16(a0 + 0x28U, r16(a0 + 0x28U) + s8(v));
        const auto v_2 = u32(byte(0x97U));
        byte(0x97U) = u8(v_2 - 1U);
        if (u8(v_2) == 1U) break;
    }
    strike(0x6CD26U);
    f_06CEE0();
}

// P1 0x06CEE0..0x06CEF7, routine
void CampaignActor::f_06CEE0() {
    if (sword(0x3CU) > -0x40) {
        refresh();
        return;
    }
    leave();
}

// P1 0x06CEF8..0x06CF05, state
void CampaignActor::f_06CEF8() {
    byte(0x94U) = 3U;
    f_06D45A();
    f_06CD98();
    byte(0x5EU) = 0U;
    f_06D5F2();
    set(0x6D13CU);
}

// P1 0x06CF06..0x06CF17, state
void CampaignActor::f_06CF06() {
    f_06D588();
    byte(0x9CU) = 0U;
    f_06D044();
    set(0x6CF18U);
    f_06CF18();
}

// P1 0x06CF18..0x06CF75, state
void CampaignActor::f_06CF18() {
    if (!f_0022B4()) {
        leave();
        return;
    }
    f_06D00A();
    const auto v = word(0x92U);
    word(0x92U, v - 1U);
    if (s16(v - 1U) < 0) word(0x92U, 0U);
    if (word(0x92U) != 0U || byte(0x9CU) == 0U) {
        byte(0x9CU) = 0U;
        return;
    }
    const auto got = spawn(0x6CF76U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    f_06D044();
    byte(0x9CU) = 0U;
}

// P1 0x06CF76..0x06CFF1, state
void CampaignActor::f_06CF76() {
    if (f_00373E()) {
        palette(0x3BAU, 0U);
    } else {
        palette(0x37AU, 0U);
    }
    byte(0x13U) &= 0xFEU;
    const auto d0 = u8(rng());
    u16 d1{};
    if (s8(d0) >= 0) {
        d1 = u16(0xCU);
    } else {
        byte(0x13U) |= 1U;
        d1 = u16(0U - 0xCU);
    }
    const auto a0 = r32(lng(0xCU) + 0x80U);
    lng(0x28U, r32(a0 + 0x28U));
    lng(0x2CU, r32(a0 + 0x2CU));
    word(0x28U, word(0x28U) + d1);
    word(0x2CU, word(0x2CU) + 0x10U);
    anim(0x6C970U, 0x100U);
    set(0x6CFF2U);
    f_06CFF2();
}

// P1 0x06CFF2..0x06D009, state
void CampaignActor::f_06CFF2() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x06D00A..0x06D043, routine
void CampaignActor::f_06D00A() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x80U, 0U);
    const auto got = f_06D818();
    const u8 d0 = got.d0;
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) {
        advance();
        return;
    }
    lng(0x80U, a0);
    const auto got_2 = polar(0x20000U, d0);
    const auto d0_2 = u32(got_2.x);
    const auto d1 = u32(got_2.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    advance();
}

// P1 0x06D044..0x06D057, routine
void CampaignActor::f_06D044() {
    word(0x92U, u16(random(0x50U)) + 0x28U);
}

// P1 0x06D058..0x06D079, state
void CampaignActor::f_06D058() {
    byte(0x94U) = 1U;
    f_06D45A();
    spawn(0x6D358U, 0x1DU);
    if (word(0x86U) == 0U) {
        f_06D07A();
        return;
    }
    f_06CD98();
    byte(0x5EU) = 0U;
    f_06D5F2();
    set(0x6D13CU);
}

// P1 0x06D07A..0x06D09D, routine
void CampaignActor::f_06D07A() {
    byte(0x13U) &= 0xFEU;
    lng(0x60U, 0U);
    anim(0x6C786U, 0x100U);
    f_06D396();
    set(0x6D09EU);
    f_06D09E();
}

// P1 0x06D09E..0x06D13B, state
void CampaignActor::f_06D09E() {
    stand();
    const auto carry = f_06D63E();
    if (gone) return;
    if (carry) anim(0x6C786U, 0x100U);
    const auto v = word(0x8AU);
    word(0x8AU, v - 1U);
    if (s16(v - 1U) < 0) {
        f_06D396();
        if ((u8(rng()) & 1U) != 0U) {
            anim(0x6C860U, 0x100U);
        } else {
            anim(0x6C7DCU, 0x100U);
        }
    }
    f_06D3AA();
    if (gone) return;
    if (f_06CD6E()) {
        f_06D1D4();
        return;
    }
    const auto v_2 = word(0x90U);
    word(0x90U, v_2 - 1U);
    if (s16(v_2 - 1U) >= 0) {
        if (r16(0x10E7A0U) < word(0x8EU)) return;
        word(0x8EU, 0xFFFFU);
    }
    f_06CD98();
    byte(0x5EU) = 0U;
    f_06D5F2();
    set(0x6D13CU);
}

// P1 0x06D13C..0x06D1A7, state
void CampaignActor::f_06D13C() {
    if (byte(0x94U) == 1U) {
        f_06D66E();
        f_06D75C();
    }
    if (byte(0x94U) == 2U) {
        if (f_06D72A()) {
            f_06D07A();
            return;
        }
        f_06D6B8();
    }
    if (byte(0x94U) == 3U) {
        f_06D6FA();
        f_06D5D0();
    }
    advance();
    f_06D63E();
    if (gone) return;
    f_06D3AA();
    if (gone) return;
    if (f_06CD6E()) {
        f_06D1D4();
        return;
    }
    if (byte(0x5EU) == 0U) return;
    f_06D3C0();
    word(0x8CU, 7U);
    set(0x6D1A8U);
}

// P1 0x06D1A8..0x06D1D3, state
void CampaignActor::f_06D1A8() {
    lng(0x30U, lng(0x78U));
    lng(0x34U, lng(0x7CU));
    advance();
    f_06D63E();
    if (gone) return;
    if (f_06CD6E()) {
        f_06D1D4();
        return;
    }
    f_06D3AA();
    if (gone) return;
    const auto v = word(0x8CU);
    word(0x8CU, v - 1U);
    if (s16(v - 1U) >= 0) return;
    f_06CD98();
    byte(0x5EU) = 0U;
    f_06D5F2();
    set(0x6D13CU);
}

// P1 0x06D1D4..0x06D213, routine
void CampaignActor::f_06D1D4() {
    sound(0x10F0U);
    if (byte(0x9DU) != 7U) {
        anim(0x6C5DAU, 0x100U);
        set(0x6D214U);
        return;
    }
    anim(0x6C6BAU, 0x100U);
    set(0x6D214U);
}

// P1 0x06D214..0x06D279, state
void CampaignActor::f_06D214() {
    refresh();
    if (!tick()) {
        f_06D3AA();
        if (gone) return;
        return;
    }
    if (byte(0x9DU) != 7U) {
        anim(0x6C62CU, 0x100U);
    } else {
        anim(0x6C6F8U, 0x100U);
    }
    if (byte(0x94U) == 3U) {
        const auto a0 = lng(0xCU);
        w8(a0 + 0x97U, r8(a0 + 0x97U) + 1U);
    }
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    set(0x6D27AU);
}

// P1 0x06D27A..0x06D2F5, state
void CampaignActor::f_06D27A() {
    if (!bit(0x13U, 6U)) {
        fall_surface();
        tick();
        f_06D3AA();
        if (gone) return;
        return;
    }
    byte(0x99U) = 0xFFU;
    if (u8(random(3U)) == 0U) {
        byte(0x99U) = 8U;
        byte(0x9AU) = 0U;
    }
    const auto d0 = u16(s8(byte(0x99U)) < 0 ? 0x100U : 0x200U);
    if (byte(0x9DU) != 7U) {
        anim(0x6C66EU, d0);
        set(0x6D2F6U);
        return;
    }
    anim(0x6C73AU, d0);
    set(0x6D2F6U);
}

// P1 0x06D2F6..0x06D357, state
void CampaignActor::f_06D2F6() {
    if (!bit(0x13U, 6U)) {
        if (s32(lng(0x34U)) > 0) lng(0x34U, 0U);
        lng(0x30U, 0U);
        fall_surface();
    } else {
        f_06D7AA();
        collide_surface();
    }
    tick();
    byte(0x9BU) = u8(byte(0x9BU) + 1U);
    if (byte(0x9BU) >= 0x50U) {
        leave_with_children();
        return;
    }
    if (byte(0x9BU) != 0x28U) {
        f_06D3AA();
        if (gone) return;
        return;
    }
    byte(0x14U) |= 8U;
    f_06D3AA();
    if (gone) return;
}

// P1 0x06D358..0x06D375, state
void CampaignActor::f_06D358() {
    f_003076(u16(0U), u16(0U));
    lng(0x50U, 0x6CD1AU);
    word(0x4EU, 0x7000U);
    set(0x6D376U);
    f_06D376();
}

// P1 0x06D376..0x06D395, state
void CampaignActor::f_06D376() {
    refresh();
    if (!hurt()) return;
    w8(lng(0xCU) + 0x5EU, 1U);
    byte(0x58U) = 0U;
}

// P1 0x06D396..0x06D3A9, routine
void CampaignActor::f_06D396() {
    word(0x8AU, u16(random(0xDCU)) + 0x50U);
}

// P1 0x06D3AA..0x06D3BF, routine
void CampaignActor::f_06D3AA() {
    if (!offscreen(0x6CCD2U)) return;
    leave_with_children();
}

// P1 0x06D3C0..0x06D3F5, routine
void CampaignActor::f_06D3C0() {
    const auto d0 = u8(rng());
    const auto got = polar(0x38000U, u8(d0 & 0x7FU));
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x78U, d0_2);
    lng(0x7CU, d1);
    byte(0x13U) &= 0xFEU;
    if (s32(lng(0x78U)) < 0) return;
    byte(0x13U) |= 1U;
}

// P1 0x06D3F6..0x06D433, routine
void CampaignActor::f_06D3F6() {
    if (byte(0x94U) == 3U || word(0x6CU) == 0U) {
        palette(0x94U, 0U);
        byte(0x95U) = 0U;
        return;
    }
    palette(0xB7U, 0U);
    byte(0x95U) = 1U;
}

// P1 0x06D434..0x06D459, routine
void CampaignActor::f_06D434() {
    lng(0x50U, byte(0x94U) != 0U ? (byte(0x94U) != 3U ? 0x6CCEAU : 0x6CD0EU) : 0x6CCF6U);
}

// P1 0x06D45A..0x06D491, routine
void CampaignActor::f_06D45A() {
    f_06D3F6();
    f_06D492();
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    f_06D434();
    word(0x4EU, u16(difficulty(0xF7880U)));
    byte(0x9BU) = 0U;
    byte(0x96U) = 0U;
    byte(0x9DU) = 0U;
    word(0x90U, 0x7FFFU);
}

// P1 0x06D492..0x06D4C9, routine
void CampaignActor::f_06D492() {
    if (byte(0x94U) == 1U) {
        word(0x86U, word(0x70U));
        word(0x8EU, word(0x72U));
        return;
    }
    if (byte(0x94U) != 2U) return;
    word(0x8EU, word(0x6EU));
    word(0x6CU, word(0x28U));
    word(0x6EU, word(0x2CU));
}

// P1 0x06D4CA..0x06D4D9, routine
void CampaignActor::f_06D4CA() {
    const auto v = u16(word(0x6EU) - 1U);
    if (v > 5U) {
        fail("trap");
        return;
    }
    auto d1 = u16(0U);
    u16 d0 = v;
    while (ok) {
        const auto got = spawn(0x6CDEEU, 0x1DU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0U, 0U);
        f_06D540(a0);
        u8 d0_2{};
        while (ok) {
            d0_2 = u8(random(5U));
            if ((shr(u32(s16(d1)), d0_2 & 0x1FU) & 1U) == 0U) break;
        }
        w16(a0 + 0x84U, d0_2 & 0x1FU);
        const auto v_2 = u16(d0 - 1U);
        if (s16(v_2) < 0) break;
        d1 = u16(d1 | shl(1U, d0_2 & 0x1FU));
        d0 = v_2;
    }
}

// P1 0x06D540..0x06D565, routine
void CampaignActor::f_06D540(u32 a0) {
    w16(a0 + 0x6CU, word(0x6CU));
    w16(a0 + 0x6EU, word(0x6EU));
    w16(a0 + 0x70U, word(0x70U));
    w16(a0 + 0x72U, word(0x72U));
    w16(a0 + 0x74U, word(0x74U));
    w16(a0 + 0x76U, word(0x76U));
}

// P1 0x06D566..0x06D587, routine
auto CampaignActor::f_06D566() -> R06D566 {
    const auto d0 = u16(random(0x11U));
    const auto d0_2 = u16(random(0x11U));
    return {u16(d0_2 - 8U), u16(d0 - 8U)};
}

// P1 0x06D588..0x06D5CF, routine
void CampaignActor::f_06D588() {
    auto d0 = u16(word(0x6EU) - 1U);
    while (ok) {
        const auto got = f_06D566();
        const u16 d0_2 = got.d0;
        const u16 d1 = got.d1;
        const auto a0 = u32(spawn(0x6D058U, 0x1DU).a0);
        inherit(a0, d0_2, d1);
        f_06D540(a0);
        w16(a0 + 0x88U, u16(random(0x101U)) + 0x100U);
        const auto v = u16(d0 - 1U);
        if (s16(v) < 0) break;
        d0 = v;
    }
}

// P1 0x06D5D0..0x06D5F1, routine
void CampaignActor::f_06D5D0() {
    const auto d0 = u8(rng());
    const auto got = polar(0x40000U, d0);
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, lng(0x30U) + d0_2);
    lng(0x34U, lng(0x34U) + d1);
}

// P1 0x06D5F2..0x06D63D, routine
void CampaignActor::f_06D5F2() {
    if (byte(0x94U) != 2U) return;
    u8 d0{};
    while (ok) {
        d0 = u8(random(3U));
        if (d0 != byte(0x96U)) break;
    }
    byte(0x96U) = d0;
    byte(0x13U) &= 0xFEU;
    const u16 d0_2 = f_06D710().d0;
    if (s16(d0_2 - word(0x28U)) >= 0) byte(0x13U) |= 1U;
    word(0x90U, u16(random(0x3DU)) + 0x3CU);
}

// P1 0x06D63E..0x06D66D, routine
bool CampaignActor::f_06D63E() {
    if (byte(0x95U) == 0U) return tick();
    const u16 d0 = f_05DA60();
    if (s16(d0) < 0) return tick();
    f_05E5B0(d0, 0x6CD56U);
    leave_with_children();
    return {};
}

// P1 0x06D66E..0x06D6B7, routine
void CampaignActor::f_06D66E() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    const auto d0 = r32(lng(0xCU) + 0x80U);
    if (d0 == 0U) return;
    const u8 d0_2 = f_06D822(d0).d0;
    const auto got = polar(u32(sword(0x88U)) << 8, d0_2);
    const auto d0_3 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_3);
    lng(0x34U, d1);
    byte(0x13U) &= 0xFEU;
    if (s32(d0_3) < 0) return;
    byte(0x13U) |= 1U;
}

// P1 0x06D6B8..0x06D6BB, routine
void CampaignActor::f_06D6B8() {
    const auto got = f_06D710();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    f_06D6BC(d0, d1);
}

// P1 0x06D6BC..0x06D6F9, routine
void CampaignActor::f_06D6BC(u16 d0, u16 d1) {
    const auto d0_2 = u8(heading(u16(d0 - word(0x28U)), u16(d1 - word(0x2CU))));
    const auto got = polar(0x10000U, byte(0x94U) != 2U ? d0_2 : u8(d0_2 + (s8(d0_2 + 0x40U) < 0 ? 0x18U : 0xE8U)));
    const auto d0_3 = u32(got.x);
    const auto d1_2 = u32(got.y);
    lng(0x30U, d0_3);
    lng(0x34U, d1_2);
}

// P1 0x06D6FA..0x06D70F, routine
void CampaignActor::f_06D6FA() {
    const auto a0 = lng(0xCU);
    f_06D6BC(u16(r16(a0 + 0x28U) + s8(byte(0x98U))), r16(a0 + 0x2CU));
}

// P1 0x06D710..0x06D729, routine
auto CampaignActor::f_06D710() -> R06D710 {
    const auto v = u16(byte(0x96U) & 3U);
    const auto v_2 = u16(v + v);
    const auto v_3 = u16(v_2 + v_2);
    return {r16(a + 0x6CU + s16(v_3)), r16(a + 0x6EU + s16(v_3))};
}

// P1 0x06D72A..0x06D75B, routine
bool CampaignActor::f_06D72A() {
    const auto got = f_06D710();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    const auto v = u16(d0 - word(0x28U));
    const auto v_2 = u16(d1 - word(0x2CU));
    if ((s16(v) >= 0 ? v : u16(0U - v)) > 3U || (s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) > 3U) return false;
    return true;
}

// P1 0x06D75C..0x06D7A9, routine
void CampaignActor::f_06D75C() {
    const auto d0 = r32(lng(0xCU) + 0x80U);
    const auto v = u16(peek16(d0 + 0x3CU) - word(0x3CU));
    if (d0 == 0U || (s16(v) >= 0 ? v : u16(0U - v)) > 0xAU || u16(word(0x40U) - r16(d0 + 0x40U)) > 0x32U) return;
    f_06D5D0();
    if (r8(lng(0xCU) + 0x9CU) != 0U) return;
    const auto a1 = lng(0xCU);
    w8(a1 + 0x9CU, r8(a1 + 0x9CU) + 1U);
}

// P1 0x06D7AA..0x06D817, routine
void CampaignActor::f_06D7AA() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    if (s8(byte(0x99U)) < 0) return;
    const auto d0 = u16(random(7U));
    const auto v = u16(d0 - 3U);
    const auto v_2 = u8(byte(0x99U) + v);
    const auto d0_2 = u16(v_2 <= 0x10U ? (s8(v_2) >= 0 ? u32(v) : 0U) : 0U);
    byte(0x99U) = u8(byte(0x99U) + d0_2);
    const auto d0_3 = u32(d0_2) << 16;
    lng(0x30U, d0_3);
    const auto d0_4 = u16(random(u16(3U)));
    const auto v_3 = u16(d0_4 - 1U);
    const auto v_4 = u8(byte(0x9AU) + v_3);
    const auto d0_5 = u16(v_4 <= 1U ? (s8(v_4) >= 0 ? u32(v_3) : 1U) : 0U);
    byte(0x9AU) = u8(byte(0x9AU) + d0_5);
    lng(0x34U, u32(d0_5) << 16);
}

// P1 0x06D818..0x06D821, routine
auto CampaignActor::f_06D818() -> R06D818 {
    const auto got = f_003400();
    const u8 d0 = got.d0;
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) return {d0, a0, carry};
    const auto got_2 = f_06D822(a0);
    const u8 d0_2 = got_2.d0;
    const auto carry_2 = got_2.carry;
    return {d0_2, a0, carry_2};
}

// P1 0x06D822..0x06D845, routine
auto CampaignActor::f_06D822(u32 a0) -> R06D822 {
    const auto d0 = u8(heading(u16(r16(a0 + 0x3CU) - word(0x3CU)), u16(r16(a0 + 0x40U) + 0x20U - word(0x40U))));
    return {d0, false};
}

// P1 0x06D846..0x06D879, routine
void CampaignActor::f_06D846() {
    if (byte(0x74U) != 0U) {
        byte(0x74U) = 0xFFU;
        return;
    }
    const auto got = spawn(0x6DA90U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        byte(0x74U) = 0xFFU;
        return;
    }
    inherit(a0, 0U, 0xFFECU);
    byte(0x74U) = 0xFFU;
}

// P1 0x06D87A..0x06D921, state
void CampaignActor::f_06D87A() {
    byte(0x94U) = 4U;
    byte(0x74U) = 0U;
    word(0x72U, 0U);
    byte(0x75U) = 0U;
    byte(0x76U) = 0U;
    palette(0x142U, 0U);
    palette(0x143U, 0U);
    anim(0x6C9C2U, 0x100U);
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    word(0x4EU, u16(difficulty(0xF7880U)));
    lng(0x50U, 0x6CD02U);
    stop();
    refresh();
    tick();
    lng(0x6EU, u32(s16(u16(difficulty(0xF78A2U)))) << 8);
    const auto d0 = lng(0x6EU);
    lng(0x30U, sword(0x3CU) <= 0xA0 ? d0 : 0U - d0);
    set(0x6D922U);
}

// P1 0x06D922..0x06DA2D, state
void CampaignActor::f_06D922() {
    if (u16(word(0x3CU) - 0x28U) < 0xF0U) byte(0x76U) = 0xFFU;
    if (word(0x72U) != 0U) word(0x72U, word(0x72U) - 1U);
    if (f_06CD6E()) {
        f_06DA46();
        return;
    }
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (!carry) {
        const auto v = u16(word(0x3CU) - r16(a0 + 0x3CU));
        u16 d0{};
        if (s32(lng(0x30U)) < 0) {
            if (s16(v) > -0x30) {
                d0 = v;
            } else {
                lng(0x30U, lng(0x6EU));
                d0 = v;
            }
        } else {
            u16 d0_2{};
            if (s16(v) < 0x30) {
                d0_2 = v;
            } else {
                const u32 d0_3 = 0U - lng(0x6EU);
                lng(0x30U, d0_3);
                d0_2 = u16(d0_3);
            }
            d0 = d0_2;
        }
        if (word(0x72U) == 0U) {
            if ((s16(d0) >= 0 ? d0 : u16(0U - d0)) <= 4U) {
                if (byte(0x76U) != 0U && byte(0x75U) != 0U) {
                    byte(0x12U) = byte(0x17U);
                    anim(0x6CAA0U, 0x100U);
                    f_090670();
                    f_06D846();
                    set(0x6DA2EU);
                    f_06DA2E();
                    return;
                }
                word(0x72U, u32(difficulty(0xF78D4U)) >> 1);
                byte(0x75U) = 0xFFU;
            }
        }
    }
    lng(0x34U, 0U);
    const auto v_2 = u16(word(0x40U) - 0x100U - word(0x6CU));
    if ((s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) > 4U) lng(0x34U, s16(v_2) < 0 ? 0x18000U : 0xFFFE8000U);
    advance();
    tick();
    f_06D3AA();
}

// P1 0x06DA2E..0x06DA45, state
void CampaignActor::f_06DA2E() {
    if (f_06CD6E()) {
        f_06DA46();
        return;
    }
    advance();
    tick();
    f_06D3AA();
}

// P1 0x06DA46..0x06DA75, routine
void CampaignActor::f_06DA46() {
    byte(0x12U) = byte(0x17U);
    f_06D846();
    anim(0x6CB1EU, 0x100U);
    f_090670();
    sound(0x10F0U);
    set(0x6DA76U);
    f_06DA76();
}

// P1 0x06DA76..0x06DA8F, state
void CampaignActor::f_06DA76() {
    refresh();
    if (!tick()) {
        f_06D3AA();
        return;
    }
    leave();
}

// P1 0x06DA90..0x06DAC5, state
void CampaignActor::f_06DA90() {
    palette(0x143U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    stop();
    anim(0x6CBC0U, 0x100U);
    set(0x6DAC6U);
    f_06DAC6();
}

// P1 0x06DAC6..0x06DB1D, state
void CampaignActor::f_06DAC6() {
    fall_surface();
    if (!bit(0x13U, 6U)) {
        if (u16(u32(strike(0x6CD46U).hit_class)) == 0U) {
            tick();
            f_06D3AA();
            return;
        }
    }
    release_palettes();
    palette(0x4BBU, 0U);
    anim(0x6CBF2U, 0x100U);
    byte(0x5FU) = 0xFFU;
    set(0x6DB1EU);
    f_06DB1E();
}

// P1 0x06DB1E..0x06DB47, state
void CampaignActor::f_06DB1E() {
    if (byte(0x5FU) != 0U) strike(0x6CD36U);
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x06DB48..0x06DB4D, state
void CampaignActor::f_06DB48() {
    leave();
}

// P1 0x06F4E0..0x06F4FB, state
void CampaignActor::f_06F4E0() {
    lng(0x30U, 0xFFFD0000U);
    f_06F464(0x6F620U);
    if (gone) return;
    byte(0x98U) = 0U;
    set(0x6F4FCU);
    f_06F4FC();
}

// P1 0x06F4FC..0x06F549, state
void CampaignActor::f_06F4FC() {
    if (bit(0x14U, 7U)) {
        f_06EFE8();
        return;
    }
    byte(0x94U) = u8(byte(0x94U) + 2U);
    lng(0x34U, u32(polar(0x10000U, byte(0x94U)).y));
    byte(0x96U) = u8(byte(0x96U) + (s8(byte(0x94U)) < 0 ? 1U : 0xFFU));
    f_06EDC0();
    f_06EE3A();
    advance();
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06F54A..0x06F595, routine
void CampaignActor::f_06F54A() {
    if (byte(0x95U) != 0U) {
        palette(0xFFU, 0U);
        anim(0x6E710U, 0x100U);
        return;
    }
    palette(0xFDU, 0U);
    anim(0x6E5DCU, 0x100U);
}

// P1 0x06F596..0x06F59B, routine
void CampaignActor::f_06F596() {
    byte(0x9AU) = 1U;
    f_06F59C();
}

// P1 0x06F59C..0x06F5D1, routine
void CampaignActor::f_06F59C() {
    const auto v = u32(byte(0x9AU));
    byte(0x9AU) = u8(v - 1U);
    if (u8(v) != 1U) {
        word(0x88U, 3U);
        return;
    }
    word(0x88U, u16(random(0x14U)) + 0x14U);
    byte(0x9AU) = u8(u8(random(3U)) + 1U);
}

// P1 0x06F5D2..0x06F61F, routine
void CampaignActor::f_06F5D2() {
    const auto a0 = lng(0xCU);
    f_06EB28(r16(a0 + 0x28U), r16(a0 + 0x2CU));
    byte(0x95U) = u8(r8(lng(0xCU) + 0x95U) != 0U ? 0U : 1U);
    f_06F54A();
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        byte(0x94U) = 6U;
        return;
    }
    byte(0x13U) |= 1U;
    lng(0x30U, 0U - lng(0x30U));
    byte(0x94U) = 6U;
}

// P1 0x06F620..0x06F62F, state
void CampaignActor::f_06F620() {
    lng(0x30U, 0xFFFD0000U);
    f_06F5D2();
    set(0x6F630U);
    f_06F630();
}

// P1 0x06F630..0x06F65B, state
void CampaignActor::f_06F630() {
    refresh();
    const auto v = u16(r16(lng(0xCU) + 0x28U) - word(0x28U));
    if ((s16(v) >= 0 ? v : u16(0U - v)) < 0x60U) return;
    f_06F596();
    set(0x6F65CU);
    f_06F65C();
}

// P1 0x06F65C..0x06F675, state
void CampaignActor::f_06F65C() {
    const auto v = word(0x88U);
    word(0x88U, v - 1U);
    if (s16(v - 1U) >= 0) {
        f_06F4FC();
        return;
    }
    f_06F676(u8(0U), lng(0xCU));
    f_06F59C();
    f_06F4FC();
}

// P1 0x06F676..0x06F6A9, routine
void CampaignActor::f_06F676(u8 d0, u32 a0) {
    const auto carry = f_0022D4(a0);
    if (!carry || (r8(a0 + 0x14U) & 0x80U) != 0U) return;
    const auto a0_2 = u32(spawn(0x6F6AAU, 0x2CU).a0);
    w32(a0_2 + 0x70U, a0);
    w8(a0_2 + 0x99U, d0);
}

// P1 0x06F6AA..0x06F74D, state
void CampaignActor::f_06F6AA() {
    f_06EB34();
    byte(0x95U) = r8(lng(0xCU) + 0x95U);
    byte(0x94U) = 8U;
    u32 d0{};
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        d0 = 0xFFF10000U;
    } else {
        byte(0x94U) = 0U;
        byte(0x13U) |= 1U;
        d0 = 0xF0000U;
    }
    lng(0x30U, d0);
    lng(0x34U, 0U);
    palette(0xFEU, 0U);
    u16 d0_2{};
    u16 d1{};
    if (byte(0x95U) != 0U) {
        anim(0x6E7ECU, 0x100U);
        d0_2 = u16(!bit(0x13U, 0U) ? 0xFFF0U : u32(u16(0U - 0xFFF0U)));
        d1 = u16(0U);
    } else {
        byte(0x13U) &= 0xFEU;
        anim(0x6E682U, 0x100U);
        d0_2 = u16(0U);
        d1 = u16(0xFFF8U);
    }
    f_003076(d0_2, d1);
    set(0x6F74EU);
    f_06F74E();
}

// P1 0x06F74E..0x06F779, state
void CampaignActor::f_06F74E() {
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U) {
        leave();
        return;
    }
    refresh();
    if (!tick()) return;
    set(0x6F77AU);
}

// P1 0x06F77A..0x06F7E7, state
void CampaignActor::f_06F77A() {
    const auto a0 = lng(0xCU);
    f_06EB28(r16(a0 + 0x28U), r16(a0 + 0x2CU));
    if (byte(0x95U) != 0U) {
        anim(0x6EA4EU, 0x100U);
        word(0x28U, word(0x28U) + (!bit(0x13U, 0U) ? 0xFFF0U : 0U - 0xFFF0U));
    } else {
        anim(0x6E9C8U, 0x100U);
        word(0x2CU, word(0x2CU) - 8U);
    }
    if (byte(0x99U) == 0U) {
        set(0x6F7E8U);
        f_06F7E8();
        return;
    }
    f_06F16A(lng(0x70U));
    set(0x6F7E8U);
    f_06F7E8();
}

// P1 0x06F7E8..0x06F83F, state
void CampaignActor::f_06F7E8() {
    advance();
    const auto a0 = lng(0x70U);
    const auto v = u16(peek16(a0 + 0x28U) - word(0x28U));
    const auto v_2 = u16(peek16(a0 + 0x2CU) - word(0x2CU));
    if (r8(a0 + 0x98U) == 0U && (s16(v) >= 0 ? v : u16(0U - v)) <= 8U && (s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) <= 5U) {
        w8(a0 + 0x14U, r8(a0 + 0x14U) | 0x80U);
        leave();
        return;
    }
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06F840..0x06F84F, routine
void CampaignActor::f_06F840() {
    byte(0x98U) = u8(random(4U));
}

// P1 0x06F850..0x06F875, state
void CampaignActor::f_06F850() {
    lng(0x30U, 0xFFFD0000U);
    f_06F464(0x6F950U);
    if (gone) return;
    word(0x8EU, word(0x2CU));
    lng(0x34U, 0U);
    f_06F596();
    f_06F840();
    set(0x6F876U);
    f_06F876();
}

// P1 0x06F876..0x06F8A5, state
void CampaignActor::f_06F876() {
    if (bit(0x14U, 7U)) {
        f_06EFE8();
        return;
    }
    const auto v = word(0x88U);
    word(0x88U, v - 1U);
    if (s16(v - 1U) < 0) {
        f_06F676(u8(0U), lng(0x70U));
        f_06F59C();
    }
    f_06F900();
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06F8A6..0x06F8FF, routine
void CampaignActor::f_06F8A6(u32 a0) {
    if ((r8(a0 + 0x14U) & 0x80U) != 0U) return;
    const auto v = u16(r16(a0 + 0x28U) - word(0x28U));
    const auto v_2 = u16(peek16(a0 + 0x2CU) - word(0x2CU));
    if ((s16(v) >= 0 ? v : u16(0U - v)) > 8U || (s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) > 5U) return;
    if (r8(a0 + 0x98U) != 3U) w8(a0 + 0x14U, r8(a0 + 0x14U) | 0x80U);
    if (byte(0x98U) == 3U) return;
    byte(0x14U) |= 0x80U;
}

// P1 0x06F900..0x06F94F, routine
void CampaignActor::f_06F900() {
    const auto v = u16(word(0x28U) - 0x128U);
    word(0x2CU, word(0x8EU) + divu((s16(v) >= 0 ? v : u16(0U - v)) * 0x32U, 0x128U));
    const auto v_2 = u16(word(0x28U) - 0x128U);
    u16 d0{};
    if (sword(0x30U) < 0) {
        d0 = v_2;
    } else {
        d0 = u16(0U - v_2);
    }
    byte(0x96U) = u8(byte(0x96U) + (s16(d0) >= 0 ? 1U : 0xFFU));
    f_06EDC0();
    f_06EE3A();
    advance();
}

// P1 0x06F950..0x06F991, state
void CampaignActor::f_06F950() {
    lng(0x30U, 0xFFFD0000U);
    f_06F5D2();
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    const u32 v = 0U - lng(0x30U);
    lng(0x30U, v);
    word(0x28U, s32(v) < 0 ? 0x1EFU : 0x61U);
    word(0x8EU, r16(lng(0xCU) + 0x8EU));
    lng(0x34U, 0U);
    f_06F596();
    f_06F840();
    set(0x6F992U);
    f_06F992();
}

// P1 0x06F992..0x06F9C9, state
void CampaignActor::f_06F992() {
    f_06F8A6(lng(0xCU));
    if (bit(0x14U, 7U)) {
        f_06EFE8();
        return;
    }
    const auto v = word(0x88U);
    word(0x88U, v - 1U);
    if (s16(v - 1U) < 0) {
        f_06F676(u8(0U), lng(0xCU));
        f_06F59C();
    }
    f_06F900();
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06F9CA..0x06FA07, state
void CampaignActor::f_06F9CA() {
    lng(0x30U, 0xFFFD0000U);
    f_06F464(0x6FA46U);
    if (gone) return;
    word(0x2CU, word(0x2CU) - 0x20U);
    word(0x8EU, word(0x2CU));
    lng(0x34U, 0U);
    word(0x90U, u16(random(0x1EU)) + 0x23U);
    byte(0x98U) = 0U;
    set(0x6FA08U);
    f_06FA08();
}

// P1 0x06FA08..0x06FA45, state
void CampaignActor::f_06FA08() {
    if (bit(0x14U, 7U)) {
        f_06EFE8();
        return;
    }
    const auto v = u32(word(0x90U));
    word(0x90U, v - 1U);
    if (u16(v) == 1U) {
        if (s8(u8(rng())) < 0) spawn(0x6FAC8U, 0x2CU);
    }
    f_06F900();
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06FA46..0x06FA6F, state
void CampaignActor::f_06FA46() {
    lng(0x30U, 0xFFFD0000U);
    f_06F5D2();
    word(0x8EU, r16(lng(0xCU) + 0x8EU));
    lng(0x34U, 0U);
    f_06F596();
    byte(0x98U) = 0U;
    set(0x6FA70U);
    f_06FA70();
}

// P1 0x06FA70..0x06FA97, state
void CampaignActor::f_06FA70() {
    refresh();
    const auto v = u16(r16(lng(0xCU) + 0x28U) - word(0x28U));
    if ((s16(v) >= 0 ? v : u16(0U - v)) < 0x50U) return;
    set(0x6FA98U);
    f_06FA98();
}

// P1 0x06FA98..0x06FAC7, state
void CampaignActor::f_06FA98() {
    if (bit(0x14U, 7U)) {
        f_06EFE8();
        return;
    }
    const auto v = word(0x88U);
    word(0x88U, v - 1U);
    if (s16(v - 1U) < 0) {
        f_06F676(u8(0U), lng(0xCU));
        f_06F59C();
    }
    f_06F900();
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06FAC8..0x06FB0F, state
void CampaignActor::f_06FAC8() {
    f_002FAA();
    const auto a0 = lng(0xCU);
    lng(0x70U, r32(a0 + 0x70U));
    byte(0x95U) = r8(a0 + 0x95U);
    f_06EB28(u16(!bit(0x13U, 0U) ? 0x1EFU : 0x61U), u16(0x10FU));
    f_06F54A();
    byte(0x96U) = 0xCU;
    f_06EDC0();
    f_06EE3A();
    set(0x6FB10U);
    f_06FB10();
}

// P1 0x06FB10..0x06FBAF, state
void CampaignActor::f_06FB10() {
    if (byte(0x95U) == 0U && s16(word(0x2CU) - r16(lng(0x70U) + 0x2CU)) <= 0x28) {
        f_06F676(u8(1U), lng(0x70U));
        word(0x84U, 0x1EU);
        set(0x6FBB0U);
        f_06FBB0();
        return;
    }
    f_06F8A6(lng(0x70U));
    if (bit(0x14U, 7U)) {
        w8(lng(0x70U) + 0x14U, r8(lng(0x70U) + 0x14U) | 0x80U);
        f_06EFE8();
        return;
    }
    const auto a0 = lng(0x70U);
    if ((r8(a0 + 0x14U) & 0x80U) == 0U) {
        const auto d0 = u8(heading(u16(r16(a0 + 0x28U) - word(0x28U)), u16(r16(a0 + 0x2CU) - word(0x2CU))));
        const auto got = polar(0x50000U, d0);
        const auto d0_2 = u32(got.x);
        const auto d1 = u32(got.y);
        lng(0x30U, d0_2);
        lng(0x34U, d1);
    }
    advance();
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06FBB0..0x06FBD7, state
void CampaignActor::f_06FBB0() {
    const auto v = word(0x84U);
    word(0x84U, v - 1U);
    if (s16(v - 1U) >= 0) {
        refresh();
        tick();
        return;
    }
    lng(0x30U, 0U);
    lng(0x34U, 0x50000U);
    set(0x6FBD8U);
    f_06FBD8();
}

// P1 0x06FBD8..0x06FBE9, state
void CampaignActor::f_06FBD8() {
    advance();
    f_06EB80();
    if (gone) return;
    tick();
}

// P1 0x06FE12..0x06FE69, state
void CampaignActor::f_06FE12() {
    byte(0x7BU) = 0U;
    f_002EA6(u16(0U), u16(0x1FFU), 0U);
    word(0x64U, 0xFFFFU);
    word(0x1EU, 0xFFFFU);
    word(0x70U, 0U);
    if (u8(r16(0x10C31EU)) != 5U) {
        f_07022C();
    } else {
        f_070264();
    }
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    set(0x6FE6AU);
    f_06FE6A();
}

// P1 0x06FE6A..0x06FE93, state
void CampaignActor::f_06FE6A() {
    if ((u8(r16(0x10C31EU)) != 5U ? 0xEU : 0x12U) != byte(0x5FU)) return;
    set(0x6FF16U);
}

// P1 0x06FE94..0x06FEEB, state
void CampaignActor::f_06FE94() {
    byte(0x7BU) = 1U;
    f_002EA6(u16(0U), u16(0x1FFU), 0U);
    word(0x64U, 0xFFFFU);
    word(0x1EU, 0xFFFFU);
    word(0x70U, 0U);
    if (u8(r16(0x10C31EU)) != 5U) {
        f_07026A();
    } else {
        f_0702A4();
    }
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    set(0x6FEECU);
    f_06FEEC();
}

// P1 0x06FEEC..0x06FF15, state
void CampaignActor::f_06FEEC() {
    if ((u8(r16(0x10C31EU)) != 5U ? 0x11U : 0x15U) != byte(0x5FU)) return;
    set(0x6FF16U);
}

// P1 0x06FF16..0x06FF1B, state
void CampaignActor::f_06FF16() {
    set(0x6FF1CU);
    f_06FF1C();
}

// P1 0x06FF1C..0x06FF31, state
void CampaignActor::f_06FF1C() {
    word(0x70U, word(0x70U) + 2U);
    if (sword(0x70U) < 0x26) return;
    set(0x6FF32U);
}

// P1 0x06FF32..0x06FF61, state
void CampaignActor::f_06FF32() {
    byte(0x5EU) = 0xFFU;
    if (byte(0x7BU) != 0U) {
        w8(lng(0xCU) + 0x5EU, 1U);
        leave();
        return;
    }
    w8(lng(0xCU) + 0x5EU, 1U);
    leave();
}

// P1 0x06FF62..0x06FF87, state
void CampaignActor::f_06FF62() {
    f_002EA6(u16(0U), u16(0x1FFU), 0U);
    word(0x72U, word(0x70U));
    front_layer();
    set(0x6FF88U);
    f_06FF88();
}

// P1 0x06FF88..0x06FFF5, state
void CampaignActor::f_06FF88() {
    const auto v = word(0x70U);
    word(0x70U, v - 1U);
    if (s16(v - 1U) >= 0) return;
    palette(0x3BEU, 0U);
    byte(0x13U) |= 1U;
    word(0x74U, 0x1FFU);
    byte(0x1DU) = 0xFFU;
    byte(0x7AU) = 0U;
    word(0x64U, 0xFFFFU);
    word(0x1EU, 0xFFFFU);
    stop();
    const auto d0 = u32(byte(0x5EU));
    const auto d0_2 = u16(u8(d0) <= 0xDU ? u32(u16(d0)) : 0U);
    const auto v_2 = u16(d0_2 + d0_2);
    anim(r32(s16(v_2 + v_2) + 0x70438U), 0x100U);
    f_07007A();
}

// P1 0x06FFF6..0x07001B, state
void CampaignActor::f_06FFF6() {
    f_002EA6(u16(0U), u16(0x1FFU), 0U);
    word(0x72U, word(0x70U));
    front_layer();
    set(0x7001CU);
    f_07001C();
}

// P1 0x07001C..0x070079, state
void CampaignActor::f_07001C() {
    const auto v = word(0x70U);
    word(0x70U, v - 1U);
    if (s16(v - 1U) >= 0) return;
    palette(0x3BEU, 0U);
    byte(0x13U) |= 1U;
    word(0x74U, 0x1FFU);
    byte(0x1DU) = 0xFFU;
    byte(0x7AU) = 0U;
    stop();
    const auto v_2 = r16(0x10C31EU);
    const u16 d0 = u8(v_2) <= 5U ? v_2 : u16((v_2 & 0xFF00U) | 0U);
    const auto v_3 = u16(d0 + d0);
    anim(r32(s16(v_3 + v_3) + 0x704ACU), 0x100U);
    f_07007A();
}

// P1 0x07007A..0x070099, routine
void CampaignActor::f_07007A() {
    word(0x78U, r8(lng(0xCU) + 0x7BU) != 0U ? 0x18U : 0x30U);
    set(0x7009AU);
    f_07009A();
}

// P1 0x07009A..0x070119, state
void CampaignActor::f_07009A() {
    if (r8(lng(0xCU) + 0x7BU) == 0U) {
        f_0702E2();
        const u32 d1 = u32(word(0x6CU)) << 16;
        if (s32(lng(0x3CU) + lng(0x30U)) > s32(d1)) lng(0x30U, d1 - lng(0x3CU));
        const u32 d1_2 = u32(word(0x6EU)) << 16;
        if (s32(lng(0x40U) + lng(0x34U)) < s32(d1_2)) lng(0x34U, d1_2 - lng(0x40U));
    } else {
        f_0702AC();
    }
    advance();
    tick();
    if (!f_070318()) return;
    palette(0x200U, 0U);
    set(0x7011AU);
}

// P1 0x07011A..0x070139, state
void CampaignActor::f_07011A() {
    byte(0x12U) = byte(0x18U);
    const auto a0 = lng(0xCU);
    w8(a0 + 0x5FU, r8(a0 + 0x5FU) + 1U);
    byte(0x1DU) = 0xFFU;
    byte(0x1CU) = 0xFFU;
    set(0x7013AU);
    f_07013A();
}

// P1 0x07013A..0x07016F, state
void CampaignActor::f_07013A() {
    if (byte(0x5FU) == 0U || (r16(lng(0xCU) + 0x70U) & 8U) == 0U) tick();
    if (r8(lng(0xCU) + 0x5EU) != 0xFFU) return;
    set(0x70170U);
}

// P1 0x070170..0x07017B, state
void CampaignActor::f_070170() {
    word(0x76U, 0U);
    set(0x7017CU);
    f_07017C();
}

// P1 0x07017C..0x0701ED, state
void CampaignActor::f_07017C() {
    word(0x76U, word(0x76U) + 0x1FFU);
    if (bit(0x76U, 7U)) word(0x76U, 0x7FFFU);
    const auto d0 = u8(heading(u16(0xA0U - word(0x3CU)), u16(0x190U - word(0x40U))));
    const auto got = polar(u32(sword(0x76U)) << 8, u8(d0 - 0x80U));
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    advance();
    tick();
    if (!offscreen(0x704C4U)) return;
    leave();
}

// P1 0x0701EE..0x07022B, routine
void CampaignActor::f_0701EE(u32 a1) {
    auto minus = s16(r16(a1)) < 0;
    u32 a1_2 = a1;
    while (ok) {
        if (minus) break;
        const auto a0 = u32(spawn(0x6FF62U, 0U).a0);
        inherit(a0, 0U, 0U);
        w8(a0 + 0x5EU, r8(a1_2));
        w8(a0 + 0x5FU, r8(a1_2 + 1U));
        w16(a0 + 0x70U, r16(a1_2 + 2U));
        w16(a0 + 0x6CU, r16(a1_2 + 4U));
        w16(a0 + 0x6EU, r16(a1_2 + 6U));
        minus = s16(r16(a1_2 + 8U)) < 0;
        a1_2 = a1_2 + 8U;
    }
}

// P1 0x07022C..0x070263, routine
void CampaignActor::f_07022C() {
    const auto a0 = u32(spawn(0x6FFF6U, 0U).a0);
    inherit(a0, 0U, 0U);
    w8(a0 + 0x5FU, 0U);
    w16(a0 + 0x70U, 0xEU);
    w16(a0 + 0x6CU, 0xF0U);
    w16(a0 + 0x6EU, 0x1A8U);
    f_0701EE(0x6FBEAU);
}

// P1 0x070264..0x070269, routine
void CampaignActor::f_070264() {
    f_0701EE(0x6FC54U);
}

// P1 0x07026A..0x0702A3, routine
void CampaignActor::f_07026A() {
    const auto a0 = u32(spawn(0x6FFF6U, 0U).a0);
    inherit(a0, 0U, 0U);
    w8(a0 + 0x5FU, 0U);
    w16(a0 + 0x70U, 0xEU);
    w16(a0 + 0x6CU, 0xF0U);
    w16(a0 + 0x6EU, 0x1A8U);
    f_0701EE(0x6FCE6U);
}

// P1 0x0702A4..0x0702AB, routine
void CampaignActor::f_0702A4() {
    f_0701EE(0x6FD68U);
}

// P1 0x0702AC..0x0702E1, routine
void CampaignActor::f_0702AC() {
    const auto v = u16(word(0x6CU) - word(0x3CU));
    const auto v_2 = u16(word(0x6EU) - word(0x40U));
    if (v == 0U && v_2 == 0U) return;
    lng(0x30U, u32(s16(v << 6)) << 8);
    lng(0x34U, u32(s16(v_2 << 6)) << 8);
}

// P1 0x0702E2..0x070317, routine
void CampaignActor::f_0702E2() {
    const auto v = u16(word(0x6CU) - word(0x3CU));
    const auto v_2 = u16(word(0x6EU) - word(0x40U));
    if (v == 0U && v_2 == 0U) return;
    lng(0x30U, v * 0xC000U);
    lng(0x34U, 0U - u16(0U - v_2) * 0xC000U);
}

// P1 0x070318..0x0703AB, routine
bool CampaignActor::f_070318() {
    if (word(0x74U) == 0U) return true;
    if (s16(f_00371C(word(0x3CU), word(0x40U), word(0x6CU), word(0x6EU))) <= 0x30) {
        const auto v = u16(word(0x74U) - word(0x78U));
        word(0x74U, v);
        if (s16(v) < 0) {
            word(0x74U, 0U);
            return true;
        }
    }
    const auto v_2 = word(0x74U);
    byte(0x1CU) = (v_2 & 0x100U) != 0U ? u8(v_2) : u8(0U - v_2);
    if (bit(0x74U, 0U) || byte(0x7AU) != 0U) return false;
    palette(0x3AAU, 0U);
    byte(0x7AU) = 0xFFU;
    byte(0x13U) &= 0xFEU;
    byte(0x13U) &= 0xFDU;
    return false;
}

// P1 0x0704CC..0x07053D, state
void CampaignActor::f_0704CC() {
    water_wake(2U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    palette(0x3CAU, 0U);
    palette(0x3D8U, 0U);
    byte(0x13U) &= 0xFEU;
    snap_to_floor();
    word(0x4EU, u16(difficulty(0xF96D0U)));
    lng(0x50U, 0x70650U);
    anim(0x70636U, 0x100U);
    flash_palette(0x3CBU);
    set(0x7053EU);
    f_07053E();
}

// P1 0x07053E..0x07059D, state
void CampaignActor::f_07053E() {
    fall_surface();
    tick();
    if (word(0x6EU) == 0U) terrain_slot(0x70702U);
    if (s16(word(0x3CU) - 0x148U) >= 0) return;
    if (offscreen(0x7067CU, false)) {
        leave();
        return;
    }
    if (!hurt()) return;
    if (bit(0x14U, 7U)) set(0x7059EU);
    byte(0x58U) = 0U;
}

// P1 0x07059E..0x070601, state
void CampaignActor::f_07059E() {
    sound(0x1021U);
    lng(0x70U, 0x7065CU);
    if (word(0x6EU) == 0U) free_terrain_slot();
    emitter(0x7068CU);
    emitter(0x7069EU);
    emitter(0x706B0U);
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    switch (r32(s16(v_2 + v_2) + 0x70684U)) {
    case 0x705F6U: {
        break;
    }
    case 0x7061CU: {
        f_0D3650(u16(1U), u8(0U));
        lng(0x70U, 0x7066CU);
        f_054782();
        break;
    }
    default: fail();
    }
    word(0x74U, 8U);
    set(0x70602U);
    f_070602();
}

// P1 0x070602..0x07061B, state
void CampaignActor::f_070602() {
    strike(lng(0x70U));
    const auto v = word(0x74U);
    word(0x74U, v - 1U);
    if (s16(v - 1U) >= 0) return;
    leave();
}

// P1 0x07072A..0x07079D, state
void CampaignActor::f_07072A() {
    word(0x6EU, word(0x6CU));
    word(0x6EU, word(0x6EU) & 1U);
    word(0x1EU, word(0x1EU) + 1U);
    byte(0x13U) &= 0xFEU;
    palette(0x4ACU, 0U);
    const auto v = word(0x6EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x70EF0U), 0x100U);
    word(0x4EU, u16(difficulty(0xF96E2U)));
    const auto v_3 = word(0x6EU);
    const auto v_4 = u16(v_3 + v_3);
    lng(0x50U, r32(s16(v_4 + v_4) + 0x710FEU));
    flash_palette(0x4C0U);
    set(0x7079EU);
    f_07079E();
}

// P1 0x07079E..0x0707D5, state
void CampaignActor::f_07079E() {
    refresh();
    tick();
    if (s16(word(0x3CU) - 0x148U) >= 0) {
        f_07089C();
        return;
    }
    if (!hurt()) {
        f_07089C();
        return;
    }
    if (bit(0x14U, 7U)) set(0x707D6U);
    byte(0x58U) = 0U;
    f_07089C();
}

// P1 0x0707D6..0x070847, state
void CampaignActor::f_0707D6() {
    sound(0x1029U);
    const auto a0 = lng(0xCU);
    w8(a0 + 0x72U, r8(a0 + 0x72U) | shl(1U, word(0x6EU) & 7U));
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    spawn(r32(s16(v_2 + v_2) + 0x7114AU), 0x1DU);
    anim(0x70F54U, 0x100U);
    byte(0x13U) |= 0x20U;
    const auto d0 = u32(word(0x6EU));
    const u32 d0_2 = u16(d0) != 0U ? d0 : 0xFFFFU;
    lng(0x30U, (d0_2 << 16) | (d0_2 >> 16));
    lng(0x34U, 0x30000U);
    word(0x70U, 3U);
    set(0x70848U);
    f_070848();
}

// P1 0x070848..0x07089B, state
void CampaignActor::f_070848() {
    const auto kept = lng(0x34U);
    if (sword(0x70U) < 0) {
        collide_surface();
    } else {
        word(0x70U, word(0x70U) - 1U);
        advance();
    }
    if (bit(0x13U, 6U)) {
        const auto d1 = u32(s32(kept) >> 1);
        lng(0x30U, u32(s32(lng(0x30U)) >> 1));
        lng(0x34U, 0U - (d1 + (s32(d1) >> 1)));
    }
    lng(0x34U, lng(0x34U) - 0x5000U);
    tick();
    f_07089C();
}

// P1 0x07089C..0x0708BD, routine
void CampaignActor::f_07089C() {
    if (sword(0x3CU) <= -0x30) {
        leave();
        return;
    }
    if (sword(0x40U) > 0xD0) return;
    leave();
}

// P1 0x0708BE..0x0708C5, state
void CampaignActor::f_0708BE() {
    word(0x6CU, 0U);
    f_0708CC();
}

// P1 0x0708C6..0x0708CB, state
void CampaignActor::f_0708C6() {
    word(0x6CU, 1U);
    f_0708CC();
}

// P1 0x0708CC..0x070A65, routine
void CampaignActor::f_0708CC() {
    f_070EDC();
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    palette(0x4ABU, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0x70FA0U, 0x100U);
    const auto a0 = u32(spawn(0x7072AU, 0U).a0);
    inherit(a0, 0xFFA8U, 0x18U);
    const auto v = word(0x6CU);
    w16(a0 + 0x6CU, v + v);
    const auto a0_2 = u32(spawn(0x7072AU, 0U).a0);
    inherit(a0_2, 0x40U, 0x18U);
    const auto v_2 = word(0x6CU);
    w16(a0_2 + 0x6CU, v_2 + v_2 + 1U);
    const auto got = spawn(0x70AA4U, 0x1DU);
    const auto a0_3 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0_3, 0xFFC0U, 0x60U);
    const auto got_2 = spawn(0x70AA4U, 0x1DU);
    const auto a0_4 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_4, 0xFFD0U, 0x60U);
    const auto got_3 = spawn(0x70AA4U, 0x1DU);
    const auto a0_5 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_5, 0xFFE0U, 0x60U);
    const auto got_4 = spawn(0x70AA4U, 0x1DU);
    const auto a0_6 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_6, 0xFFF0U, 0x60U);
    const auto got_5 = spawn(0x70AA4U, 0x1DU);
    const auto a0_7 = u32(got_5.a0);
    const auto carry_5 = got_5.made;
    if (carry_5) inherit(a0_7, 0U, 0x60U);
    const auto got_6 = spawn(0x70AA4U, 0x1DU);
    const auto a0_8 = u32(got_6.a0);
    const auto carry_6 = got_6.made;
    if (carry_6) inherit(a0_8, 0x10U, 0x60U);
    const auto got_7 = spawn(0x70AA4U, 0x1DU);
    const auto a0_9 = u32(got_7.a0);
    const auto carry_7 = got_7.made;
    if (carry_7) inherit(a0_9, 0x20U, 0x60U);
    byte(0x72U) = 0U;
    set(0x70A66U);
    f_070A66();
}

// P1 0x071172..0x07117D, state
void CampaignActor::f_071172() {
    f_0717EC();
    set(0x7117EU);
}

// P1 0x07117E..0x071197, state
void CampaignActor::f_07117E() {
    f_0717B8();
    if (r16(0x10E7A0U) < word(0x72U)) {
        f_071666();
        return;
    }
    set(0x71230U);
    f_071666();
}

// P1 0x071DCA..0x071E0B, state
void CampaignActor::f_071DCA() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) &= 0xFEU;
    word(0x72U, u16(difficulty(0xF974EU)));
    word(0x74U, word(0x72U));
    word(0x78U, u16(difficulty(0xF9790U)));
    word(0x7AU, 0U);
    set(0x71E0CU);
    f_071E0C();
}

// P1 0x071E0C..0x071E55, state
void CampaignActor::f_071E0C() {
    if (r16(0x10E7A0U) >= word(0x6EU)) {
        leave_with_children();
        return;
    }
    const auto v = word(0x74U);
    word(0x74U, v - 1U);
    if (s16(v - 1U) >= 0) return;
    word(0x74U, word(0x72U));
    refresh();
    if (offscreen(0x72822U, false)) return;
    f_071E56(0U);
    sound(0x10EEU);
}

// P1 0x071E56..0x071F07, routine
void CampaignActor::f_071E56(u32 d1) {
    const auto v = u32(word(0x78U));
    if (u16(v) != 0U) {
        word(0x7AU, word(0x7AU) + 1U);
        if (u16(v) == word(0x7AU)) {
            word(0x7AU, 0U);
            const auto got = spawn(0x71F20U, 0x1DU);
            const auto a0 = u32(got.a0);
            const auto carry = got.made;
            u32 d1_2{};
            if (!carry) {
                d1_2 = d1;
            } else {
                inherit(a0, 0U, 0U);
                const auto d1_3 = u32(r32(a0 + 0x40U));
                d1_2 = d1_3;
            }
            w16(a0 + 0x70U, f_071F08(u8(1U), d1_2).d0);
            return;
        }
    }
    const auto got_2 = spawn(0x71F20U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    u32 d1_4{};
    if (!carry_2) {
        d1_4 = d1;
    } else {
        inherit(a0_2, 0xFFECU, 0xFFFBU);
        const auto d1_5 = u32(r32(a0_2 + 0x40U));
        d1_4 = d1_5;
    }
    const auto got_3 = f_071F08(u8(2U), d1_4);
    const u16 d0 = got_3.d0;
    const u32 d1_6 = got_3.d1;
    w16(a0_2 + 0x70U, d0);
    const auto got_4 = spawn(0x71F20U, 0x1DU);
    const auto a0_3 = u32(got_4.a0);
    const auto carry_3 = got_4.made;
    u32 d1_7{};
    if (!carry_3) {
        d1_7 = d1_6;
    } else {
        inherit(a0_3, 0x14U, 5U);
        const auto d1_8 = u32(r32(a0_3 + 0x40U));
        d1_7 = d1_8;
    }
    w16(a0_3 + 0x70U, f_071F08(u8(0U), d1_7).d0);
}

// P1 0x071F08..0x071F1F, routine
auto CampaignActor::f_071F08(u8 d0, u32 d1) -> R071F08 {
    const u32 d1_2 = (d1 & 0xFFFF0000U) | word(0x6CU);
    return {u16((shr(d1_2, d0 & 0x1FU) & 1U) == 0U ? 0U : 1U), d1_2};
}

// P1 0x071F20..0x071F55, state
void CampaignActor::f_071F20() {
    const auto v = word(0x70U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x72488U), 0x100U);
    palette(0x4BBU, 0U);
    word(0x76U, 0xFFFFU);
    set(0x71F56U);
    f_071F56();
}

// P1 0x071F56..0x071F95, state
void CampaignActor::f_071F56() {
    refresh();
    if (tick()) {
        leave();
        return;
    }
    const auto v = word(0x76U);
    if (s16(v) < 0) return;
    const auto v_2 = word(0x70U);
    const auto v_3 = u16(v_2 + v_2);
    const auto v_4 = u16(v + v);
    strike(r32(r32(s16(v_3 + v_3) + 0x727C2U) + s16(v_4 + v_4)));
}

// P1 0x071F96..0x071FCF, state
void CampaignActor::f_071F96() {
    word(0x6CU, u16(difficulty(0xF97D2U)));
    word(0x6EU, word(0x6CU));
    byte(0x72U) = 0U;
    const auto a0 = u32(spawn(0x72032U, 0U).a0);
    inherit(a0, 0U, 0U);
    set(0x71FD0U);
    f_071FD0();
}

// P1 0x071FD0..0x071FDF, state
void CampaignActor::f_071FD0() {
    if (byte(0x72U) == 0U) return;
    set(0x71FE0U);
    f_071FE0();
}

// P1 0x071FE0..0x072009, state
void CampaignActor::f_071FE0() {
    const auto v = u32(word(0x6EU));
    word(0x6EU, v - 1U);
    if (u16(v) >= 1U) return;
    stand();
    word(0x6EU, word(0x6CU));
    if (offscreen(0x7282AU, false)) {
        leave();
        return;
    }
    const auto got = spawn(0x721F6U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0U, 0U);
}

// P1 0x072032..0x07203B, state
void CampaignActor::f_072032() {
    f_072252();
    set(0x7203CU);
    f_07203C();
}

// P1 0x07203C..0x072055, state
void CampaignActor::f_07203C() {
    advance();
    if (!tick()) {
        f_0722B6();
        return;
    }
    set(0x72056U);
    f_0722B6();
}

// P1 0x072056..0x07206F, state
void CampaignActor::f_072056() {
    anim(0x726F2U, 0x100U);
    byte(0x73U) = 0xFFU;
    set(0x72070U);
    f_072070();
}

// P1 0x072070..0x07208F, state
void CampaignActor::f_072070() {
    fall_surface();
    tick();
    if (!bit(0x13U, 7U)) {
        f_0722B6();
        return;
    }
    set(0x72090U);
    f_0722B6();
}

// P1 0x072090..0x0720D5, state
void CampaignActor::f_072090() {
    sound(0x1035U);
    f_09B132();
    const auto got = spawn(0x72156U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    word(0x70U, 1U);
    word(0x26U, 0U);
    byte(0x73U) = 0U;
    set(0x720D6U);
    f_0720D6();
}

// P1 0x0720D6..0x07211B, state
void CampaignActor::f_0720D6() {
    stand();
    tick();
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) >= 1U) {
        f_0722B6();
        return;
    }
    emitter(0x7283AU);
    emitter(0x7284CU);
    spawn(0x72192U, 0x1DU);
    set(0x7211CU);
    f_0722B6();
}

// P1 0x07211C..0x072127, state
void CampaignActor::f_07211C() {
    word(0x70U, 2U);
    set(0x72128U);
    f_072128();
}

// P1 0x072128..0x072155, state
void CampaignActor::f_072128() {
    stand();
    tick();
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) >= 1U) {
        f_0722B6();
        return;
    }
    w8(lng(0xCU) + 0x72U, 1U);
    f_0C8006();
    set(0x7222EU);
    f_0722B6();
}

// P1 0x072156..0x072179, state
void CampaignActor::f_072156() {
    palette(0x204U, 0U);
    anim(0x6CFCU, 0x100U);
    set(0x7217AU);
    f_07217A();
}

// P1 0x07217A..0x072191, state
void CampaignActor::f_07217A() {
    stand();
    if (!tick()) return;
    leave();
}

// P1 0x072192..0x0721D1, state
void CampaignActor::f_072192() {
    palette(0x456U, 0U);
    anim(0x727B6U, 0x100U);
    f_003076(u16(0x10U), u16(0xFFA8U));
    word(0x1EU, r16(lng(0xCU) + 0x1EU) - 1U);
    set(0x721D2U);
    f_0721D2();
}

// P1 0x0721D2..0x0721F5, state
void CampaignActor::f_0721D2() {
    refresh();
    tick();
    if (!offscreen(0x72832U)) return;
    leave();
}

// P1 0x0721F6..0x0721FF, state
void CampaignActor::f_0721F6() {
    f_072252();
    set(0x72200U);
    f_072200();
}

// P1 0x072200..0x072219, state
void CampaignActor::f_072200() {
    advance();
    if (!tick()) {
        f_0722A0();
        return;
    }
    set(0x7221AU);
    f_0722A0();
}

// P1 0x07221A..0x07222D, state
void CampaignActor::f_07221A() {
    anim(0x726F2U, 0x100U);
    byte(0x73U) = 0xFFU;
    f_07222E();
}

// P1 0x07222E..0x072239, state
void CampaignActor::f_07222E() {
    stop();
    set(0x7223AU);
    f_07223A();
}

// P1 0x07223A..0x072251, state
void CampaignActor::f_07223A() {
    lng(0x34U, lng(0x34U) - 0x5000U);
    advance();
    tick();
    f_0722A0();
}

// P1 0x072252..0x07229F, routine
void CampaignActor::f_072252() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x4BAU, 0U);
    anim(0x7264CU, 0x100U);
    byte(0x13U) &= 0xFEU;
    lng(0x30U, 0U);
    lng(0x34U, 0xFFFFA000U);
    byte(0x14U) |= 0x40U;
    word(0x4EU, 0x7FFFU);
    byte(0x73U) = 0U;
}

// P1 0x0722A0..0x0722B5, routine
void CampaignActor::f_0722A0() {
    if (!offscreen(0x7282AU)) {
        f_0722B6();
        return;
    }
    leave();
}

// P1 0x0722B6..0x0722D1, routine
void CampaignActor::f_0722B6() {
    if (byte(0x73U) == 0U) {
        hurt();
        return;
    }
    strike(0x72806U);
    hurt();
}

// P1 0x0722D2..0x072341, state
void CampaignActor::f_0722D2() {
    f_002EA6(word(0x28U), word(0x2CU), 0x10E76AU);
    const auto got = spawn(0x72416U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x445U, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0x7279EU, 0x100U);
    w8(0x105CD6U, 0U);
    set(0x72342U);
    f_072342();
}

// P1 0x072342..0x07234F, state
void CampaignActor::f_072342() {
    if (r8(0x105CD6U) == 0U) {
        f_072350();
        return;
    }
    set(0x7235EU);
    f_072350();
}

// P1 0x072350..0x07235D, state
void CampaignActor::f_072350() {
    refresh();
    tick();
}

// P1 0x07235E..0x0723A1, state
void CampaignActor::f_07235E() {
    f_054C90();
    const auto got = spawn(0x72156U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFF8U, 0xFFC0U);
    word(0x6CU, word(0x2CU));
    lng(0x30U, 0U);
    lng(0x34U, 0x40000U);
    set(0x723A2U);
    f_0723A2();
}

// P1 0x0723A2..0x0723C5, state
void CampaignActor::f_0723A2() {
    advance();
    tick();
    if (s16(word(0x2CU) - word(0x6CU)) < 0x50) return;
    set(0x723C6U);
}

// P1 0x0723C6..0x0723CF, state
void CampaignActor::f_0723C6() {
    byte(0x6EU) = 0U;
    set(0x723D0U);
    f_0723D0();
}

// P1 0x0723D0..0x072415, state
void CampaignActor::f_0723D0() {
    const auto v = u16(word(0x6EU) + 1U);
    word(0x6EU, v);
    if (v < 0x19U) set(0x72350U);
    const auto kept = lng(0x2CU);
    lng(0x2CU, lng(0x2CU) + (u32(s16(r16(u8(v << 7) + 0x2E0086U))) << 8));
    refresh();
    tick();
    lng(0x2CU, kept);
}

// P1 0x072416..0x072451, state
void CampaignActor::f_072416() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x44BU, 0U);
    byte(0x13U) |= 4U;
    byte(0x13U) &= 0xFEU;
    anim(0x727AAU, 0x100U);
    set(0x72452U);
    f_072452();
}

// P1 0x072452..0x07245F, state
void CampaignActor::f_072452() {
    refresh();
    tick();
}

// P1 0x07247A..0x072485, state
void CampaignActor::f_07247A() {
    w8(0x105CD6U, 1U);
    leave();
}

// P1 0x0928AA..0x0928B1, routine
u16 CampaignActor::f_0928AA() {
    return r16(0x10C354U);
}

// P1 0x09D9A2..0x09D9B9, routine
void CampaignActor::f_09D9A2(u16 d0) {
    word(0x74U, d0);
    anim(r32(lng(0x70U) + s16(d0)), 0x100U);
}

// P1 0x09D9BA..0x09D9D9, routine
bool CampaignActor::f_09D9BA(u8 d0) {
    if (byte(0x80U) == 0U || (d0 & 0x22U) != 0x22U) return false;
    return true;
}

// P1 0x09D9DA..0x09DA57, routine
u16 CampaignActor::f_09D9DA(u16 d4) {
    u16 d4_2{};
    if (byte(0x86U) != 0U || byte(0x87U) == 0U) {
        d4_2 = d4;
    } else {
        const auto carry = f_0D4256(u8(word(0x6CU))).carry;
        if (!carry) {
            d4_2 = d4;
        } else {
            byte(0x87U) = u8(byte(0x87U) - 1U);
            byte(0x86U) = 0xFU;
            const auto a0 = u32(spawn(0x9EC06U, 0x2CU).a0);
            inherit(a0, 0U, word(0x7EU));
            const auto a0_2 = u32(spawn(0x9EC42U, 0xEU).a0);
            w16(a0_2 + 0x6CU, 0xC000U);
            inherit(a0_2, 0U, 0U);
            const auto d4_3 = u16(r32(0x10E77EU));
            w8(a0_2 + 0x5BU, byte(0x5BU));
            sound(0x1084U);
            d4_2 = d4_3;
        }
    }
    return d4_2;
}

// P1 0x09DA58..0x09DB83, routine
void CampaignActor::f_09DA58() {
    const auto d1 = lng(0x34U);
    const u32 d1_2 = s32(d1) > 0 ? d1 : 0U - d1;
    const auto d0 = u8(heading(u16(((0U - lng(0x30U)) << 4) >> 16), u16(((s32(d1_2) > 0x38000 ? d1_2 : 0x38000U) << 4) >> 16)));
    const auto v = u8((d0 >> 2) - 8U);
    const auto d0_2 = u8(s8(v) <= 8 ? (v != 8U || lng(0x30U) != 0U ? u32(u8(v + 1U)) : 8U) : u32(u8(v + 1U)));
    const auto d0_3 = u8(s8(d0_2) < 0x10 ? u32(d0_2) : 0x10U);
    const auto d0_4 = u8(byte(0x8DU) != 0U ? (!bit(0x81U, 2U) ? (!bit(0x81U, 3U) ? (s32(lng(0x30U)) >= 0 ? (s32(lng(0x30U)) <= 0 ? 8U : 9U) : 7U) : 0x10U) : 0U) : (s32(lng(0x34U)) >= 0 ? (s8(d0_3) >= 0 ? u32(d0_3) : 0U) : (s32(lng(0x30U)) >= 0 ? (s32(lng(0x30U)) <= 0 ? 8U : 9U) : 7U)));
    const auto v_2 = byte(0x82U);
    byte(0x82U) = s8(d0_4) >= s8(v_2) ? (s8(d0_4) <= s8(v_2) ? v_2 : u8(v_2 + 1U)) : u8(v_2 - 1U);
}

// P1 0x09DB84..0x09DBD9, routine
void CampaignActor::f_09DB84() {
    if (byte(0x8EU) != 1U) return;
    if (byte(0x8DU) != 0U) {
        byte(0x8DU) = u8(byte(0x8DU) - 1U);
        lng(0x34U, 0U);
    }
    u8 d1{};
    if (byte(0x8EU) != 1U) {
        d1 = byte(0x81U);
    } else {
        const u32 a0 = f_09F192(u8(word(0x6CU)));
        d1 = u8(r16(a0 + 2U));
    }
    if ((d1 & 0x20U) == 0U || s32(lng(0x34U)) > 0) return;
    byte(0x8DU) = 6U;
}

// P1 0x09DBDA..0x09DBEF, routine
auto CampaignActor::f_09DBDA() -> R09DBDA {
    refresh();
    const auto v = word(0x40U);
    const u16 d0 = f_0928AA();
    return {d0, v};
}

// P1 0x09DBF0..0x09DD25, state
void CampaignActor::f_09DBF0() {
    byte(0x8EU) = u8(word(0x6CU));
    word(0x64U, 0x8810U);
    word(0x1EU, 0x8810U);
    lng(0x50U, 0x9D976U);
    snap_to_floor();
    word(0x4EU, 0x30U);
    byte(0x78U) = 0x13U;
    byte(0x79U) = 0x21U;
    byte(0x7AU) = 0xECU;
    byte(0x7BU) = 0x21U;
    if (byte(0x8EU) != 1U) {
        const auto a0 = u32(spawn(0x738F8U, 0xEU).a0);
        w32(a0 + 0x6CU, a + 0x78U);
        w8(a0 + 0x70U, 3U);
        w8(a0 + 0x71U, 4U);
        w8(a0 + 0x72U, 0U);
        byte(0x7CU) = 1U;
        const auto a0_2 = u32(spawn(0x738F8U, 0xEU).a0);
        w32(a0_2 + 0x6CU, a + 0x7AU);
        w8(a0_2 + 0x70U, 2U);
        w8(a0_2 + 0x71U, 4U);
        w8(a0_2 + 0x72U, 2U);
        byte(0x7DU) = 2U;
    } else {
        const auto a0_3 = u32(spawn(0x738F8U, 0xEU).a0);
        w32(a0_3 + 0x6CU, a + 0x78U);
        w8(a0_3 + 0x70U, 0U);
        w8(a0_3 + 0x71U, 4U);
        w8(a0_3 + 0x72U, 0U);
        byte(0x7CU) = 1U;
        const auto a0_4 = u32(spawn(0x738F8U, 0xEU).a0);
        w32(a0_4 + 0x6CU, a + 0x7AU);
        w8(a0_4 + 0x70U, 0U);
        w8(a0_4 + 0x71U, 4U);
        w8(a0_4 + 0x72U, 2U);
        byte(0x7DU) = 2U;
    }
    byte(0x87U) = 0xAU;
    word(0x88U, 0U);
    spawn(0x9EAD0U, 0x1DU);
    byte(0x76U) = 1U;
    set(0x9DD26U);
}

// P1 0x09DD26..0x09DD67, state
void CampaignActor::f_09DD26() {
    release_palettes();
    palette(2U, 0U);
    lng(0x70U, 0x9B98EU);
    f_09D9A2(u16(0U));
    byte(0x14U) &= 0x7FU;
    const auto got = f_09DBDA();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    if (s16(d1 - d0) < 0) {
        set(0x9DD68U);
        f_09DD68();
        return;
    }
    f_06BBBA(u16(0U), u16(0x28U));
    set(0x9DD68U);
    f_09DD68();
}

// P1 0x09DD68..0x09DDB7, state
void CampaignActor::f_09DD68() {
    const auto got = f_09DBDA();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    if (s16(d1 - d0) < 0) {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        advance();
        tick();
        f_09DDB8();
        return;
    }
    if (bit(0x13U, 6U)) {
        lng(0x60U, 0U);
        slide_surface();
        tick();
        f_09DDB8();
        return;
    }
    lng(0x30U, 0U);
    lng(0x34U, lng(0x34U) - 0x5000U);
    collide_surface();
    tick();
    f_09DDB8();
}

// P1 0x09DDB8..0x09DE39, routine
void CampaignActor::f_09DDB8() {
    if (offscreen(0x9D982U)) {
        leave();
        return;
    }
    if (bit(0x14U, 7U)) {
        if (!f_09EFCC()) return;
        set(0x9E8B2U);
        return;
    }
    const auto got = f_09DBDA();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    if (s16(d1 - d0) < 0) return;
    const auto got_2 = boarding_player(0x9D98AU);
    const auto d0_2 = u16(u16(got_2));
    const auto carry = got_2 >= 0;
    if (!carry) return;
    word(0x6CU, d0_2);
    const auto got_3 = f_0D4070(u8(d0_2), u16(0U), u16(0U));
    const u16 d0_3 = got_3.d0;
    const auto carry_2 = got_3.carry;
    if (!carry_2) return;
    word(0x6EU, d0_3);
    f_0D414A(u8(word(0x6CU)), u8(3U), byte(0x87U), u8(3U), u16(0x30U));
    set(0x9DE3AU);
}

// P1 0x09DE3A..0x09DE67, state
void CampaignActor::f_09DE3A() {
    byte(0x76U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    byte(0x80U) = 0U;
    f_09D9A2(u16(0x18U));
    sound(0x1092U);
    set(0x9DE68U);
    f_09DE68();
}

// P1 0x09DE68..0x09DEAB, state
void CampaignActor::f_09DE68() {
    u16 d4_2{};
    if (bit(0x13U, 6U)) {
        lng(0x60U, 0U);
        ground_move_surface();
        const auto d4 = u16(reference_x());
        d4_2 = d4;
    } else {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        air_move_surface();
        const auto d4_3 = u16(reference_x());
        d4_2 = d4_3;
    }
    f_003094();
    const auto got = tick();
    const auto d4_4 = u16(u16(drew ? 0U : d4_2 & 0xFF00U));
    const auto carry = got;
    if (!carry) {
        f_09E9B8(d4_4);
        return;
    }
    set(0x9DF34U);
    f_09E9B8(d4_4);
}

// P1 0x09DEAC..0x09DECF, state
void CampaignActor::f_09DEAC() {
    byte(0x77U) = 1U;
    byte(0x76U) = 1U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    f_09D9A2(u16(0x1CU));
    set(0x9DED0U);
    f_09DED0();
}

// P1 0x09DED0..0x09DF33, state
void CampaignActor::f_09DED0() {
    const auto got = f_09DBDA();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    u16 d4_2{};
    if (s16(d1 - d0) >= 0) {
        if (bit(0x13U, 6U)) {
            lng(0x60U, 0U);
            ground_move_surface();
            const auto d4 = u16(reference_x());
            d4_2 = d4;
        } else {
            lng(0x30U, 0U);
            lng(0x34U, lng(0x34U) - 0x5000U);
            air_move_surface();
            const auto d4_3 = u16(reference_x());
            d4_2 = d4_3;
        }
    } else {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        advance();
        const auto d4_4 = u16(reference_x());
        d4_2 = d4_4;
    }
    f_003094();
    if (!tick()) {
        f_09DDB8();
        return;
    }
    set(0x9DD26U);
    f_09DDB8();
}

// P1 0x09DF34..0x09DF55, state
void CampaignActor::f_09DF34() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    byte(0x80U) = 1U;
    f_09D9A2(u16(4U));
    set(0x9DF56U);
    f_09DF56();
}

// P1 0x09DF56..0x09DFE7, state
void CampaignActor::f_09DF56() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    ground_move_surface();
    const auto d4 = u16(reference_x());
    f_003094();
    tick();
    const auto d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    if (!bit(0x13U, 6U)) set(0x9E2B8U);
    if (bit(0x81U, 3U)) set(0x9DFE8U);
    if (bit(0x81U, 2U)) set(0x9DFE8U);
    if (bit(0x81U, 1U)) set(0x9E0EAU);
    if (bit(0x81U, 5U)) set(0x9E2D8U);
    if (bit(0x81U, 7U)) {
        byte(0x77U) = 1U;
        set(0x9E55EU);
        f_09E9B8(d4_2);
        return;
    }
    u16 d4_3{};
    if (!bit(0x81U, 6U)) {
        d4_3 = d4_2;
    } else {
        const u16 d4_4 = f_09D9DA(d4_2);
        d4_3 = d4_4;
    }
    f_09E9B8(d4_3);
}

// P1 0x09DFE8..0x09E00F, state
void CampaignActor::f_09DFE8() {
    byte(0x82U) = 1U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    byte(0x80U) = 1U;
    f_09D9A2(u16(0x30U));
    set(0x9E010U);
    f_09E010();
}

// P1 0x09E010..0x09E0E9, state
void CampaignActor::f_09E010() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    u32 d7{};
    if (!bit(0x81U, 3U)) {
        if (!bit(0x81U, 2U)) {
            set(0x9DF34U);
            d7 = 0U;
        } else {
            byte(0x82U) = 0U;
            d7 = 0xFFFF0000U;
        }
    } else {
        byte(0x82U) = 1U;
        d7 = 0x10000U;
    }
    lng(0x60U, d7);
    ground_move_surface();
    const auto d4 = u16(reference_x());
    f_003094();
    const auto got = tick();
    const auto d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    const auto carry = got;
    if (carry) {
        f_09D9A2(u16(0x30U));
        if (!bit(0x81U, 3U) && !bit(0x81U, 2U)) set(0x9DF34U);
    }
    if (!bit(0x13U, 6U)) set(0x9E2B8U);
    if (bit(0x81U, 1U)) set(0x9E0EAU);
    if (bit(0x81U, 5U)) set(0x9E2D8U);
    u16 d4_3{};
    if (!bit(0x81U, 6U)) {
        d4_3 = d4_2;
    } else {
        const u16 d4_4 = f_09D9DA(d4_2);
        d4_3 = d4_4;
    }
    if (!bit(0x81U, 7U)) {
        f_09E9B8(d4_3);
        return;
    }
    byte(0x77U) = 1U;
    set(0x9E55EU);
    f_09E9B8(d4_3);
}

// P1 0x09E0EA..0x09E0ED, state
void CampaignActor::f_09E0EA() {
    byte(0x84U) = 0U;
    f_09E0EE();
}

// P1 0x09E0EE..0x09E135, state
void CampaignActor::f_09E0EE() {
    byte(0x77U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    f_09D9A2(u16(0x20U));
    const auto v = u32(word(0x74U));
    const auto a1 = r32(lng(0x70U) + s16(v));
    const auto d1 = u32(byte(0x84U));
    if (u16(v) != 0x20U) {
        set(0x9E136U);
        f_09E136();
        return;
    }
    anim(r32(a1 + d1), 0x100U);
    set(0x9E136U);
    f_09E136();
}

// P1 0x09E136..0x09E1E5, state
void CampaignActor::f_09E136() {
    u32 a0{};
    u16 d4{};
    u16 d4_2{};
    bool carry{};
    u16 d4_3{};
    u16 d4_4{};
    byte(0x80U) = 1U;
    a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    ground_move_surface();
    d4 = u16(reference_x());
    f_003094();
    if (!bit(0x13U, 6U)) {
        set(0x9E2B8U);
        byte(0x80U) = 0U;
    }
    const auto got = tick();
    d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    carry = got;
    if (carry) {
        if (f_09D9BA(byte(0x81U))) {
            byte(0x77U) = 1U;
            set(0x9DEACU);
            f_0D410C(u8(word(0x6CU)), u8(1U));
            byte(0x76U) = 1U;
            d4_3 = d4_2;
            goto at_09E1D4;
        }
    }
    if (!bit(0x81U, 1U)) set(0x9E1EAU);
    if (bit(0x81U, 5U)) set(0x9E2D8U);
    if (!bit(0x81U, 6U)) {
        d4_3 = d4_2;
    } else {
        d4_4 = f_09D9DA(d4_2);
        d4_3 = d4_4;
    }
at_09E1D4:
    if (!bit(0x81U, 7U)) {
        f_09E9B8(d4_3);
        return;
    }
    byte(0x77U) = 1U;
    set(0x9E55EU);
    f_09E9B8(d4_3);
}

// P1 0x09E1EA..0x09E237, state
void CampaignActor::f_09E1EA() {
    byte(0x77U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    byte(0x80U) = 1U;
    f_09D9A2(u16(0x24U));
    const auto v = u32(word(0x74U));
    const auto a1 = r32(lng(0x70U) + s16(v));
    const auto d1 = u32(byte(0x84U));
    if (u16(v) != 0x24U) {
        set(0x9E238U);
        f_09E238();
        return;
    }
    anim(r32(a1 + d1), 0x100U);
    set(0x9E238U);
    f_09E238();
}

// P1 0x09E238..0x09E2B7, state
void CampaignActor::f_09E238() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    ground_move_surface();
    const auto d4 = u16(reference_x());
    f_003094();
    const auto got = tick();
    const auto d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    const auto carry = got;
    if (carry) set(0x9DF34U);
    if (!bit(0x13U, 6U)) set(0x9E2B8U);
    if (bit(0x81U, 1U)) set(0x9E0EEU);
    if (bit(0x81U, 5U)) set(0x9E2D8U);
    u16 d4_3{};
    if (!bit(0x81U, 6U)) {
        d4_3 = d4_2;
    } else {
        const u16 d4_4 = f_09D9DA(d4_2);
        d4_3 = d4_4;
    }
    if (!bit(0x81U, 7U)) {
        f_09E9B8(d4_3);
        return;
    }
    byte(0x77U) = 1U;
    set(0x9E55EU);
    f_09E9B8(d4_3);
}

// P1 0x09E2B8..0x09E2CB, state
void CampaignActor::f_09E2B8() {
    f_09D9A2(u16(0xCU));
    lng(0x30U, lng(0x60U));
    byte(0x77U) = 0U;
    set(0x9E37EU);
    f_09E37E();
}

// P1 0x09E2CC..0x09E2D7, state
void CampaignActor::f_09E2CC() {
    lng(0x34U, 0xC8918U);
    f_09E308();
}

// P1 0x09E2D8..0x09E307, state
void CampaignActor::f_09E2D8() {
    lng(0x34U, 0xC8918U);
    const auto a0 = u32(spawn(0x9EEBEU, 0x2CU, 0x1013ECU).a0);
    w32(a0 + 0x70U, 0x9C6E2U);
    place(a0, 0U, 0U);
    f_09E308();
}

// P1 0x09E308..0x09E37D, routine
void CampaignActor::f_09E308() {
    byte(0x77U) = 0U;
    const auto a0 = u32(spawn(0x9EDBCU, 0x2CU).a0);
    inherit(a0, 0U, 0U);
    w32(a0 + 0x70U, 0x9C4EEU);
    lng(0x30U, lng(0x60U));
    f_09D9A2(u16(0x2CU));
    word(0x82U, 0x800U);
    const auto a0_2 = u32(spawn(0x9EE10U, 0x2CU).a0);
    inherit(a0_2, 0U, 0U);
    w32(a0_2 + 0x70U, 0x9C634U);
    byte(0x8DU) = 0U;
    w16(a0_2 + 0x74U, word(0x74U));
    sound(0x1090U);
    set(0x9E37EU);
    f_09E37E();
}

// P1 0x09E37E..0x09E457, state
void CampaignActor::f_09E37E() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    const auto d7 = lng(0x30U);
    lng(0x30U, !bit(0x81U, 3U) ? (!bit(0x81U, 2U) ? d7 : (s32(d7 - 0xAAAAU) >= -0x38000 ? d7 - 0xAAAAU : 0xFFFC8000U)) : (s32(d7 + 0xAAAAU) <= 0x38000 ? d7 + 0xAAAAU : 0x38000U));
    f_09DA58();
    f_09DB84();
    lng(0x34U, lng(0x34U) - ((s32(lng(0x34U)) >> 5) + 0xBC14U));
    air_move_surface();
    const auto d4 = u16(reference_x());
    if (bit(0x13U, 6U)) {
        set(0x9E458U);
        lng(0x30U, 0U);
        lng(0x34U, 0U);
        lng(0x60U, 0U);
        const u32 a0_2 = f_09F192(u8(word(0x6CU)));
        byte(0x81U) = u8(r16(a0_2));
    }
    tick();
    const auto d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    if (word(0x74U) == 0xCU && bit(0x81U, 5U)) set(0x9E2CCU);
    u16 d4_3{};
    if (!bit(0x81U, 6U)) {
        d4_3 = d4_2;
    } else {
        const u16 d4_4 = f_09D9DA(d4_2);
        d4_3 = d4_4;
    }
    f_09E9B8(d4_3);
}

// P1 0x09E458..0x09E495, state
void CampaignActor::f_09E458() {
    byte(0x77U) = 0U;
    byte(0x80U) = 1U;
    f_09D9A2(u16(0x28U));
    const auto a0 = u32(spawn(0x9EEBEU, 0x2CU, 0x1013ECU).a0);
    w32(a0 + 0x70U, 0x9C6E2U);
    place(a0, 0U, 0U);
    set(0x9E496U);
    f_09E496();
}

// P1 0x09E496..0x09E55D, state
void CampaignActor::f_09E496() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    lng(0x60U, !bit(0x81U, 3U) ? (!bit(0x81U, 2U) ? 0U : 0xFFFF0000U) : 0x10000U);
    if (!ledge_ahead(u16(word(0x60U) << 4))) lng(0x60U, 0U);
    ground_move_surface();
    const auto d4 = u16(reference_x());
    f_003094();
    const auto got = tick();
    const auto d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    const auto carry = got;
    if (carry) set(0x9DF34U);
    if (!bit(0x13U, 6U)) set(0x9E2B8U);
    if (byte(0x8CU) != 0U && bit(0x81U, 5U)) set(0x9E2D8U);
    u16 d4_3{};
    if (!bit(0x81U, 6U)) {
        d4_3 = d4_2;
    } else {
        const u16 d4_4 = f_09D9DA(d4_2);
        d4_3 = d4_4;
    }
    if (!bit(0x81U, 7U)) {
        f_09E9B8(d4_3);
        return;
    }
    byte(0x77U) = 1U;
    set(0x9E55EU);
    f_09E9B8(d4_3);
}

// P1 0x09E55E..0x09E5FD, state
void CampaignActor::f_09E55E() {
    byte(0x76U) = 1U;
    word(0x88U, 0U);
    lng(0x34U, 0x16D23EU);
    const auto a0 = u32(spawn(0x9EEBEU, 0x2CU, 0x1013ECU).a0);
    w32(a0 + 0x70U, 0x9C6E2U);
    place(a0, 0U, 0U);
    const auto a0_2 = u32(spawn(0x9EDBCU, 0x2CU).a0);
    inherit(a0_2, 0U, 0U);
    w32(a0_2 + 0x70U, 0x9C4EEU);
    lng(0x30U, 0U);
    f_09D9A2(u16(4U));
    word(0x82U, 0x800U);
    const auto a0_3 = u32(spawn(0x9EE10U, 0x2CU).a0);
    inherit(a0_3, 0U, 0U);
    w32(a0_3 + 0x70U, 0x9C634U);
    byte(0x8DU) = 0U;
    w16(a0_3 + 0x74U, word(0x74U));
    set(0x9E5FEU);
    f_09E5FE();
}

// P1 0x09E5FE..0x09E65F, state
void CampaignActor::f_09E5FE() {
    lng(0x34U, lng(0x34U) - ((s32(lng(0x34U)) >> 5) + 0x17829U));
    advance();
    const auto d4 = u16(reference_x());
    if (f_09F040()) set(0x9E804U);
    tick();
    const auto d0 = u32(strike(0x9B95EU).hit_class);
    if (u16(d0) == 2U) set(0x9E804U);
    if (u16(d0) == 3U) set(0x9E804U);
    if (sword(0x40U) > 0x120) return;
    set(0x9E804U);
}

// P1 0x09E660..0x09E675, state
void CampaignActor::f_09E660() {
    byte(0x77U) = 0U;
    byte(0x80U) = 1U;
    f_09D9A2(u16(0x14U));
    set(0x9E676U);
    f_09E676();
}

// P1 0x09E676..0x09E6E5, state
void CampaignActor::f_09E676() {
    lng(0x34U, lng(0x34U) - ((s32(lng(0x34U)) >> 5) + 0xBC14U));
    air_move_surface();
    const auto d4 = u16(reference_x());
    if (bit(0x13U, 6U)) set(0x9E6E6U);
    const auto got = tick();
    const auto d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    const auto carry = got;
    if (!carry) {
        if (!bit(0x13U, 6U)) {
            f_09E9B8(d4_2);
            return;
        }
        lng(0x30U, 0U);
        lng(0x34U, 0U);
        lng(0x60U, 0U);
        f_09E9B8(d4_2);
        return;
    }
    set(0x9E2B8U);
    if (bit(0x13U, 6U)) {
        set(0x9E458U);
        lng(0x30U, 0U);
        lng(0x34U, 0U);
        lng(0x60U, 0U);
    }
    f_09E9B8(d4_2);
}

// P1 0x09E6E6..0x09E707, state
void CampaignActor::f_09E6E6() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    byte(0x80U) = 1U;
    f_09D9A2(u16(0x10U));
    set(0x9E708U);
    f_09E708();
}

// P1 0x09E708..0x09E74D, state
void CampaignActor::f_09E708() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    ground_move_surface();
    const auto d4 = u16(reference_x());
    f_003094();
    const auto got = tick();
    const auto d4_2 = u16(u16(drew ? 0U : d4 & 0xFF00U));
    const auto carry = got;
    if (carry) set(0x9DF34U);
    if (bit(0x13U, 6U)) {
        f_09E9B8(d4_2);
        return;
    }
    byte(0x8AU) = 0x42U;
    set(0x9E2B8U);
    f_09E9B8(d4_2);
}

// P1 0x09E74E..0x09E783, state
void CampaignActor::f_09E74E() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    byte(0x80U) = 1U;
    f_09D9A2(u16(0x38U));
    sound(0x10E9U);
    f_06BBD8(u16(0U), u16(0x40U));
    set(0x9E784U);
    f_09E784();
}

// P1 0x09E784..0x09E7B5, state
void CampaignActor::f_09E784() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    byte(0x81U) = u8(r16(a0));
    if (!bit(0x81U, 5U)) {
        f_09E7B6();
        return;
    }
    byte(0x77U) = 1U;
    byte(0x76U) = 1U;
    f_09D9A2(u16(0x3CU));
    set(0x9E7B6U);
    f_09E7B6();
}

// P1 0x09E7B6..0x09E803, state
void CampaignActor::f_09E7B6() {
    refresh();
    const auto d4 = u16(reference_x());
    if (byte(0x77U) == 0U) {
        if (!f_0D4070(u8(word(0x6CU)), u16(0U), u16(0U)).carry) {
            byte(0x77U) = 1U;
            byte(0x76U) = 1U;
            f_09D9A2(u16(0x3CU));
            set(0x9E7B6U);
        }
    }
    if (!f_09EFCC()) {
        tick();
        return;
    }
    set(0x9E8B2U);
    tick();
}

// P1 0x09E804..0x09E8B1, state
void CampaignActor::f_09E804() {
    f_0062AA();
    f_0D3650(u16(1U), u8(0U));
    const u32 a0 = f_0D2F2A();
    w32(a0 + 0x30U, 0xFFF30000U);
    w32(a0 + 0x34U, 0x280000U);
    w16(a0 + 0x4EU, 0xAU);
    const u32 a0_2 = f_0D2F2A();
    w32(a0_2 + 0x30U, 0xB0000U);
    w32(a0_2 + 0x34U, 0x250000U);
    w16(a0_2 + 0x4EU, 7U);
    const u32 a0_3 = f_0D2F2A();
    w32(a0_3 + 0x30U, 0xA0000U);
    w32(a0_3 + 0x34U, 0x10000U);
    w16(a0_3 + 0x4EU, 7U);
    const u32 a0_4 = f_0D2F2A();
    w32(a0_4 + 0x30U, 0x80000U);
    w32(a0_4 + 0x34U, 0xFFFC0000U);
    w16(a0_4 + 0x4EU, 5U);
    const auto a0_5 = u32(spawn(0xD2DE6U, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 0U, 0x10U);
    strike(0x9B96EU);
    f_09E8DC();
}

// P1 0x09E8B2..0x09E8DB, state
void CampaignActor::f_09E8B2() {
    strike(0x9B97EU);
    const auto a0 = u32(spawn(0x5096U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
    f_09E8DC();
}

// P1 0x09E8DC..0x09E92B, routine
void CampaignActor::f_09E8DC() {
    sound(0x1034U);
    f_09D9A2(u16(0x40U));
    set(0x9E9B0U);
    refresh();
    const auto d4 = u16(reference_x());
    tick();
    if (byte(0x76U) != 0U || byte(0x77U) != 0U) return;
    f_0D4070(u8(word(0x6CU)), u16(0U), u16(0U));
    f_0D410C(u8(word(0x6CU)), u8(0U));
}

// P1 0x09E92C..0x09E953, state
void CampaignActor::f_09E92C() {
    lng(0x30U, 0U);
    if (s32(lng(0x34U)) >= 0) lng(0x34U, 0U);
    lng(0x60U, 0U);
    byte(0x77U) = 0U;
    byte(0x80U) = 0U;
    f_09D9A2(u16(0x38U));
    set(0x9E954U);
    f_09E954();
}

// P1 0x09E954..0x09E985, state
void CampaignActor::f_09E954() {
    if (byte(0x77U) != 0U) {
        f_09E986();
        return;
    }
    if (f_0D4070(u8(word(0x6CU)), u16(0U), u16(0U)).carry) {
        f_09E986();
        return;
    }
    byte(0x77U) = 1U;
    byte(0x76U) = 1U;
    f_09D9A2(u16(0x3CU));
    set(0x9E986U);
    f_09E986();
}

// P1 0x09E986..0x09E9AF, state
void CampaignActor::f_09E986() {
    lng(0x34U, lng(0x34U) - 0x5000U);
    advance();
    const auto d4 = u16(reference_x());
    tick();
    if (!offscreen(0x9D982U)) return;
    set(0x9E8B2U);
}

// P1 0x09E9B0..0x09E9B5, state
void CampaignActor::f_09E9B0() {
    leave();
}

// P1 0x09E9B8..0x09EA7B, routine
void CampaignActor::f_09E9B8(u16 d4) {
    const auto v = u32(byte(0x86U));
    byte(0x86U) = u8(v - 1U);
    if (u8(v) < 1U) byte(0x86U) = 0U;
    if (!bit(0x14U, 7U) && byte(0x8AU) != 0U) {
        const auto v_2 = u32(byte(0x8AU));
        byte(0x8AU) = u8(v_2 - 1U);
        if (u8(v_2) == 1U) {
            byte(0x58U) = 0U;
            byte(0x14U) &= 0xBFU;
        }
    }
    if (!bit(0x14U, 6U)) {
        if (f_0D4294(u8(word(0x6CU)))) {
            f_09EA7C(d4);
            byte(0x14U) |= 0x40U;
            if (bit(0x13U, 6U)) {
                set(0x9E6E6U);
            } else {
                set(0x9E660U);
            }
            byte(0x8AU) = 0x42U;
        }
    }
    if (bit(0x14U, 7U) && bit(0x13U, 6U)) set(0x9E74EU);
    if (byte(0x77U) == 0U) {
        if (!f_0D4070(u8(word(0x6CU)), u16(0U), u16(0U)).carry) set(0x9DEACU);
    }
    const auto got = f_09DBDA();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    if (s16(d1 - d0) >= 0) return;
    set(0x9E92CU);
}

// P1 0x09EA7C..0x09EACF, routine
void CampaignActor::f_09EA7C(u16 d4) {
    sound(0x1089U);
    u16 d0{};
    u16 d1{};
    u16 d3{};
    u16 d2{};
    if (!bit(0x59U, 7U)) {
        d0 = u16(0x7DU);
        d1 = u16(0x7CU);
        d3 = u16(0x78U);
        d2 = u16(0x7AU);
    } else {
        d0 = u16(0x7CU);
        d1 = u16(0x7DU);
        d3 = u16(0x7AU);
        d2 = u16(0x78U);
    }
    const auto flag = u16((d4 & 0xFF00U) | r8(a + s16(d0))) != 0U;
    w8(a + s16(flag ? d0 : d1), 0U);
    w16(a + s16(flag ? d2 : d3), 0x8000U);
}

// P1 0x09EAD0..0x09EB1D, state
void CampaignActor::f_09EAD0() {
    f_003076(u16(0U), u16(0U));
    const auto a4 = lng(0xCU);
    const auto v = r16(a4 + 0x6EU);
    palette(r16(s16(v + v) + 0x69BC4U), 0U);
    const auto v_2 = r16(a4 + 0x6EU);
    const auto v_3 = u16(v_2 + v_2);
    lng(0x70U, r32(s16(v_3 + v_3) + 0x9C726U));
    f_09D9A2(r16(a4 + 0x74U));
    word(0x6EU, r16(a4 + 0x6EU));
    set(0x9EB1EU);
    f_09EB1E();
}

// P1 0x09EB1E..0x09EC05, state
void CampaignActor::f_09EB1E() {
    refresh();
    const auto a4 = lng(0xCU);
    word(0x1EU, r16(a4 + 0x1EU));
    if (r16(a4 + 0x74U) != word(0x74U)) {
        if (r16(a4 + 0x6EU) != word(0x6EU)) {
            release_palettes();
            const auto v = r16(a4 + 0x6EU);
            palette(r16(s16(v + v) + 0x69BC4U), 0U);
            const auto v_2 = r16(a4 + 0x6EU);
            const auto v_3 = u16(v_2 + v_2);
            lng(0x70U, r32(s16(v_3 + v_3) + 0x9C726U));
            word(0x6EU, r16(a4 + 0x6EU));
        }
        f_09D9A2(r16(a4 + 0x74U));
        const auto v_4 = u32(word(0x74U));
        const auto a1 = r32(lng(0x70U) + s16(v_4));
        const auto d1 = u32(r8(a4 + 0x85U));
        byte(0x85U) = u8(d1);
        u16 d0{};
        u32 a1_2{};
        if (u16(v_4) != 0x20U) {
            d0 = u16(v_4);
            a1_2 = a1;
        } else {
            const auto a1_3 = r32(a1 + d1);
            anim(a1_3, 0x100U);
            d0 = u16(0x100U);
            a1_2 = a1_3;
        }
        if (d0 == 0x24U) anim(r32(a1_2 + d1), 0x100U);
    }
    if (word(0x74U) != 8U) {
        byte(0x82U) = r8(a4 + 0x82U);
    } else {
        byte(0x82U) = r8(a4 + 0x82U);
    }
    if (r8(a4 + 0x76U) == 0U) tick();
    if (word(0x74U) != 0x40U) return;
    leave();
}

// P1 0x09EC06..0x09EC29, state
void CampaignActor::f_09EC06() {
    palette(3U, 0U);
    anim(0x9C37CU, 0x100U);
    set(0x9EC2AU);
    f_09EC2A();
}

// P1 0x09EC2A..0x09EC41, state
void CampaignActor::f_09EC2A() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x09EC42..0x09EC91, state
void CampaignActor::f_09EC42() {
    byte(0x13U) |= 0x20U;
    word(0x64U, 0xE000U);
    word(0x1EU, 0xE000U);
    anim(0x88C42U, 0x100U);
    palette(0x258U, 0U);
    lng(0x30U, u32(polar(0x100000U, byte(0x6CU)).x));
    lng(0x34U, 0U);
    set(0x9EC92U);
}

// P1 0x09EC92..0x09ED29, state
void CampaignActor::f_09EC92(u16 d0) {
    u32 d0_2{};
    u16 v{};
    byte(0x77U) = u8((s16((d0 & 0xFF00U) | byte(0x6CU)) >> 3) & 0x1FU);
    fall_surface();
    if (!bit(0x13U, 6U) && !bit(0x14U, 0U)) {
        d0_2 = u32(strike(0x9B94EU).hit_class);
        if (u16(d0_2) < 6U) {
            v = u16(d0_2 + d0_2);
            switch (u16(v + v)) {
            case 0U: {
                break;
            }
            case 4U: {
                break;
            }
            case 8U: {
                goto at_09ECFC;
            }
            case 0xCU: {
                goto at_09ECFC;
            }
            case 0x10U: {
                break;
            }
            case 0x14U: {
                break;
            }
            default: fail();
            }
        }
        if (!bit(0x14U, 1U)) goto at_09ED02;
        byte(0x13U) |= 2U;
    }
at_09ECFC:
    set(0x898F0U);
at_09ED02:
    tick();
    if (u16(word(0x3CU) + 0x10U) < 0x160U && s16(word(0x40U) - 0x100U) >= 0) return;
    leave();
}

// P1 0x09ED5C..0x09ED73, state
void CampaignActor::f_09ED5C() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x09EDA4..0x09EDBB, state
void CampaignActor::f_09EDA4() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x09EDBC..0x09EDE7, state
void CampaignActor::f_09EDBC() {
    palette(0x204U, 0U);
    f_003076(u16(0U), u16(0U));
    anim(lng(0x70U), 0x100U);
    set(0x9EDE8U);
    f_09EDE8();
}

// P1 0x09EDE8..0x09EE0F, state
void CampaignActor::f_09EDE8() {
    refresh();
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) - 1U);
    if (!tick()) return;
    leave();
}

// P1 0x09EE10..0x09EE3F, state
void CampaignActor::f_09EE10() {
    palette(0x204U, 0U);
    byte(0x8DU) = 0U;
    f_003076(u16(0U), u16(0U));
    anim(lng(0x70U), 0x100U);
    set(0x9EE40U);
    f_09EE40();
}

// P1 0x09EE40..0x09EEBD, state
void CampaignActor::f_09EE40() {
    refresh();
    const auto a4 = lng(0xCU);
    if (r8(a4 + 0x8DU) != 6U) {
        byte(0x8DU) = 0U;
    } else {
        if (byte(0x8DU) != 0U) {
            anim(0x9C5E2U, 0x100U);
            byte(0x8DU) = 0U;
        } else {
            anim(0x9C5D8U, 0x100U);
            byte(0x8DU) = 1U;
        }
    }
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) - 1U);
    tick();
    if (r16(lng(0xCU) + 0x74U) == word(0x74U)) return;
    set(0x9EDE8U);
}

// P1 0x09EEBE..0x09EEDD, state
void CampaignActor::f_09EEBE() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    anim(lng(0x70U), 0x100U);
    set(0x9EEDEU);
    f_09EEDE();
}

// P1 0x09EEDE..0x09EEF5, state
void CampaignActor::f_09EEDE() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x09EFCC..0x09EFD7, routine
bool CampaignActor::f_09EFCC() {
    if (word(0x88U) >= 0x53U) {
        fail("trap");
        return {};
    }
    if (word(0x88U) < 0x28U) {
        word(0x88U, word(0x88U) + 1U);
        return false;
    }
    const auto v = u16(word(0x88U) - 0x28U);
    if (r16(s16(v + v) + 0x9EF76U) == 0U) return true;
    release_palettes();
    const auto v_2 = u16(word(0x88U) - 0x28U);
    palette(r16(s16(v_2 + v_2) + 0x9EF76U), 0U);
    word(0x88U, word(0x88U) + 1U);
    return false;
}

// P1 0x09F040..0x09F04B, routine
bool CampaignActor::f_09F040() {
    if (word(0x88U) >= 0x2EU) {
        fail("trap");
        return {};
    }
    if (word(0x88U) < 3U) {
        word(0x88U, word(0x88U) + 1U);
        return false;
    }
    const auto v = u16(word(0x88U) - 3U);
    if (r16(s16(v + v) + 0x9EF76U) == 0U) return true;
    release_palettes();
    const auto v_2 = u16(word(0x88U) - 3U);
    palette(r16(s16(v_2 + v_2) + 0x9EF76U), 0U);
    word(0x88U, word(0x88U) + 1U);
    return false;
}

// P1 0x09F0B4..0x09F0DB, routine
void CampaignActor::f_09F0B4() {
    w32(0x10E7D6U, 0U);
    w16(0x10E7DAU, 0U);
    w32(0x10E7DCU, 0U);
    w16(0x10E7E0U, 0U);
    w32(0x10E7E2U, 0U);
    w32(0x10E7E6U, 0U);
}

// P1 0x0B5784..0x0B578D, state
void CampaignActor::f_0B5784() {
    byte(0x95U) = 1U;
    snap_to_floor();
    set(0xB57AAU);
    f_0B57AA();
}

// P1 0x0B578E..0x0B5797, state
void CampaignActor::f_0B578E() {
    byte(0x95U) = 1U;
    f_0B57D6();
}

// P1 0x0B5798..0x0B57A9, state
void CampaignActor::f_0B5798() {
    byte(0x95U) = 0U;
    snap_to_floor();
    set(0xB57AAU);
    f_0B57AA();
}

// P1 0x0B57AA..0x0B57CF, state
void CampaignActor::f_0B57AA() {
    stand();
    const u32 a0 = f_003400().a0;
    lng(0x80U, a0);
    if (!f_0B68A0(a0)) {
        f_0B6736();
        if (gone) return;
        return;
    }
    if (f_0B68FA(a0)) {
        f_0B583C();
        return;
    }
    f_0B6736();
    if (gone) return;
}

// P1 0x0B57D0..0x0B57D5, state
void CampaignActor::f_0B57D0() {
    byte(0x95U) = 0U;
    f_0B57D6();
}

// P1 0x0B57D6..0x0B583B, routine
void CampaignActor::f_0B57D6() {
    stand();
    lng(0x80U, f_003400().a0);
    const auto self = std::exchange(a, lng(0x80U));
    sweep_child(self, 0U, r16(self + 0x6EU), 4U);
    a = self;
    refresh();
    if (sword(0x3CU) < -0x20) word(0x28U, word(0x28U) + (0xFFE0U - word(0x3CU)));
    if (sword(0x3CU) <= 0x160) {
        snap_to_floor();
        f_0B583C();
        return;
    }
    word(0x28U, word(0x28U) + (0x160U - word(0x3CU)));
    snap_to_floor();
    f_0B583C();
}

// P1 0x0B583C..0x0B59F3, routine
void CampaignActor::f_0B583C() {
    release_palettes();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    if (byte(0x95U) != 0U) {
        palette(0x17EU, 0U);
        palette(0x17FU, 0U);
        palette(0x187U, 0U);
        flash_palette(0x180U);
    } else {
        palette(0x3FCU, 0U);
        palette(0x3FDU, 0U);
        palette(0xF2U, 0U);
        flash_palette(0xACU);
    }
    const auto d0 = u16(difficulty(0xF89F8U));
    word(0x4EU, d0);
    lng(0x84U, u32(difficulty(0xF8ABEU)) << 8);
    lng(0x60U, 0U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    byte(0x7BU) = 0U;
    byte(0x94U) = 0U;
    byte(0x93U) = 0U;
    const auto d0_2 = u16(random(0x18U));
    word(0x8EU, (byte(0x95U) != 0U ? 0x58U : 0x38U) - d0_2);
    word(0x88U, word(0x28U));
    if (sword(0x3CU) <= 0) {
        set(0xB5AAAU);
        return;
    }
    if (sword(0x3CU) >= 0x160) {
        set(0xB5AAAU);
        return;
    }
    if (bit(0x6DU, 7U)) {
        const auto a0 = u32(spawn(0x14B66U, 0x1DU).a0);
        place(a0, 0U, 0U);
        byte(0x7AU) = 0U;
        word(0x6CU, word(0x6CU) & 0xFF7FU);
        set(0xB5A86U);
    } else {
        registry(0xB6E92U);
        anim(0xB6F8CU, 0x100U);
        set(0xB59F4U);
    }
    word(0x90U, 0U);
    if (word(0x6CU) != 1U) return;
    if (byte(0x95U) != 0U) {
        const auto d0_3 = u16(difficulty(0xF8B42U));
        word(0x90U, d0_3);
        return;
    }
    const auto d0_4 = u16(difficulty(0xF8B00U));
    word(0x90U, d0_4);
}

// P1 0x0B59F4..0x0B5A0F, state
void CampaignActor::f_0B59F4() {
    f_05E442();
    if (!tick()) {
        f_0B6718();
        if (gone) return;
        return;
    }
    set(0xB5A10U);
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5A10..0x0B5A45, state
void CampaignActor::f_0B5A10() {
    registry(0xB6E84U);
    anim(0xB702AU, 0x100U);
    if (f_0B67A4().d0 == 0U) byte(0x13U) |= 1U;
    lng(0x60U, 0U);
    set(0xB5A46U);
    f_0B5A46();
}

// P1 0x0B5A46..0x0B5A85, state
void CampaignActor::f_0B5A46() {
    f_05E442();
    if (!tick()) {
        f_0B6718();
        if (gone) return;
        return;
    }
    if (!f_0B695C()) {
        set(0xB5AAAU);
        f_0B6718();
        if (gone) return;
        return;
    }
    if (!f_0B6A52()) {
        set(0xB5E2EU);
    } else {
        set(0xB5F7CU);
    }
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5A86..0x0B5A8F, state
void CampaignActor::f_0B5A86() {
    lng(0x60U, 0U);
    set(0xB5A90U);
    f_0B5A90();
}

// P1 0x0B5A90..0x0B5AA9, state
void CampaignActor::f_0B5A90() {
    f_05E442();
    if (byte(0x7AU) == 0U) {
        f_0B6718();
        if (gone) return;
        return;
    }
    set(0xB5A10U);
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5AAA..0x0B5B3F, state
void CampaignActor::f_0B5AAA() {
    anim(0xB708EU, 0x100U);
    lng(0x50U, 0xB6DDCU);
    registry(0xB6E84U);
    const auto got = f_0B67A4();
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        f_0B5F7C();
        return;
    }
    lng(0x80U, f_003400().a0);
    if (word(0x6CU) != 2U) {
        if (d0 != 0U) {
            if (bit(0x13U, 0U)) {
                f_0B5C40();
                return;
            }
        } else if (!bit(0x13U, 0U)) {
            f_0B5C40();
            return;
        }
    }
    if (word(0x6CU) == 1U) {
        f_0B5F7C();
        return;
    }
    lng(0x60U, lng(0x84U));
    if (bit(0x13U, 0U)) {
        set(0xB5B40U);
        f_0B5B40();
        return;
    }
    lng(0x60U, 0U - lng(0x60U));
    set(0xB5B40U);
    f_0B5B40();
}

// P1 0x0B5B40..0x0B5C3F, state
void CampaignActor::f_0B5B40() {
    f_05E442();
    tick();
    if (f_003400().carry) {
        set(0xB5F7CU);
    } else {
        if (f_0B6A78()) set(0xB5F7CU);
        if (f_0B695C()) {
            if (!f_0B6A52()) {
                set(0xB5E2EU);
            } else {
                set(0xB5F7CU);
            }
        }
        if (f_0B680E()) set(0xB5C40U);
    }
    f_0B685C();
    if (byte(0x93U) != 0U) byte(0x93U) = u8(byte(0x93U) - 1U);
    if (!hurt()) {
        f_0B6718();
        if (gone) return;
        return;
    }
    if (bit(0x14U, 7U)) {
        if (!f_0B6AB0()) {
            if (byte(0x58U) == 7U) {
                byte(0x12U) = byte(0x19U);
                byte(0x5AU) = 0xFFU;
            }
            set(0xB5D56U);
        } else {
            set(0xB5DB4U);
        }
    }
    byte(0x58U) = 0U;
    if (byte(0x93U) != 0U) {
        f_0B6718();
        if (gone) return;
        return;
    }
    byte(0x93U) = 0x18U;
    const auto a0 = u32(spawn(0xB62A2U, 0x2CU, 0x1013ECU).a0);
    const auto d0 = u8(rng());
    const auto d0_2 = u8(rng());
    place(a0, u16((d0_2 & 7U) - 3U), u16(0x10U + (d0 & 7U)));
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5C40..0x0B5C6D, state
void CampaignActor::f_0B5C40() {
    lng(0x50U, 0xB6DDCU);
    registry(0xB6E84U);
    anim(0xB7370U, 0x100U);
    lng(0x60U, 0U);
    set(0xB5C6EU);
    f_0B5C6E();
}

// P1 0x0B5C6E..0x0B5D55, state
void CampaignActor::f_0B5C6E() {
    f_05E442();
    if (tick()) {
        if (!f_0B695C()) {
            set(0xB5AAAU);
        } else {
            if (!f_0B6A52()) {
                set(0xB5E2EU);
            } else {
                set(0xB5F7CU);
            }
        }
        if (f_0B680E()) set(0xB5C40U);
    }
    if (byte(0x93U) != 0U) byte(0x93U) = u8(byte(0x93U) - 1U);
    if (!hurt()) {
        f_0B6718();
        if (gone) return;
        return;
    }
    if (bit(0x14U, 7U)) {
        if (!f_0B6AB0()) {
            if (byte(0x58U) == 7U) {
                byte(0x12U) = byte(0x19U);
                byte(0x5AU) = 0xFFU;
            }
            set(0xB5D56U);
        } else {
            set(0xB5DB4U);
        }
    }
    byte(0x58U) = 0U;
    if (byte(0x93U) != 0U) {
        f_0B6718();
        if (gone) return;
        return;
    }
    byte(0x93U) = 0x18U;
    const auto a0 = u32(spawn(0xB62A2U, 0x2CU, 0x1013ECU).a0);
    const auto d0 = u8(rng());
    const auto d0_2 = u8(rng());
    place(a0, u16((d0_2 & 7U) - 3U), u16(0x10U + (d0 & 7U)));
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5D56..0x0B5D97, state
void CampaignActor::f_0B5D56() {
    lng(0x50U, 0U);
    registry(0U);
    anim(0xB73A6U, 0x100U);
    byte(0x5FU) = 0xFFU;
    f_090670();
    lng(0x60U, 0U);
    sound(0x1143U);
    set(0xB5D98U);
    f_0B5D98();
}

// P1 0x0B5D98..0x0B5DB3, state
void CampaignActor::f_0B5D98() {
    f_05E442();
    if (tick()) {
        leave();
        return;
    }
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5DB4..0x0B5E11, state
void CampaignActor::f_0B5DB4() {
    lng(0x50U, 0U);
    registry(0U);
    anim(0xB757CU, 0x100U);
    byte(0x5FU) = 0xFFU;
    byte(0x5AU) = 0xFFU;
    if (s8(byte(0x59U)) >= 0) {
        byte(0x13U) &= 0xFEU;
    } else {
        byte(0x13U) |= 1U;
    }
    f_090670();
    f_0B6D3A();
    f_0B6AD6();
    lng(0x60U, 0U);
    set(0xB5E12U);
    f_0B5E12();
}

// P1 0x0B5E12..0x0B5E2D, state
void CampaignActor::f_0B5E12() {
    f_05E442();
    if (tick()) {
        leave();
        return;
    }
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5E2E..0x0B5E93, state
void CampaignActor::f_0B5E2E() {
    lng(0x50U, 0xB6DDCU);
    registry(0xB6E84U);
    anim(0xB714EU, 0x100U);
    lng(0x60U, 0U);
    if (word(0x6CU) != 1U) {
        set(0xB5E94U);
        f_0B5E94();
        return;
    }
    if (byte(0x95U) != 0U) {
        word(0x90U, u16(difficulty(0xF8B42U)));
        set(0xB5E94U);
        f_0B5E94();
        return;
    }
    word(0x90U, u16(difficulty(0xF8B00U)));
    set(0xB5E94U);
    f_0B5E94();
}

// P1 0x0B5E94..0x0B5F7B, state
void CampaignActor::f_0B5E94() {
    f_05E442();
    if (tick()) {
        if (!f_0B695C()) {
            set(0xB5AAAU);
        } else {
            if (!f_0B6A52()) {
                set(0xB5E2EU);
            } else {
                set(0xB5F7CU);
            }
        }
        if (f_0B680E()) set(0xB5C40U);
    }
    if (byte(0x93U) != 0U) byte(0x93U) = u8(byte(0x93U) - 1U);
    if (!hurt()) {
        f_0B6718();
        if (gone) return;
        return;
    }
    if (bit(0x14U, 7U)) {
        if (!f_0B6AB0()) {
            if (byte(0x58U) == 7U) {
                byte(0x12U) = byte(0x19U);
                byte(0x5AU) = 0xFFU;
            }
            set(0xB5D56U);
        } else {
            set(0xB5DB4U);
        }
    }
    byte(0x58U) = 0U;
    if (byte(0x93U) != 0U) {
        f_0B6718();
        if (gone) return;
        return;
    }
    byte(0x93U) = 0x18U;
    const auto a0 = u32(spawn(0xB62A2U, 0x2CU, 0x1013ECU).a0);
    const auto d0 = u8(rng());
    const auto d0_2 = u8(rng());
    place(a0, u16((d0_2 & 7U) - 3U), u16(0x10U + (d0 & 7U)));
    f_0B6718();
    if (gone) return;
}

// P1 0x0B5F7C..0x0B5FA9, state
void CampaignActor::f_0B5F7C() {
    lng(0x50U, 0xB6DDCU);
    registry(0xB6E84U);
    anim(0xB7046U, 0x100U);
    lng(0x60U, 0U);
    set(0xB5FAAU);
    f_0B5FAA();
}

// P1 0x0B5FAA..0x0B6081, state
void CampaignActor::f_0B5FAA() {
    f_05E442();
    tick();
    if (!f_003400().carry) {
        if (!f_0B6A78()) set(0xB5AAAU);
        if (f_0B695C()) {
            if (!f_0B6A52()) {
                set(0xB5E2EU);
            } else {
                set(0xB5FAAU);
            }
        }
        if (f_0B680E()) set(0xB5C40U);
    }
    if (!hurt()) {
        f_0B6718();
        if (gone) return;
        return;
    }
    if (bit(0x14U, 7U)) {
        if (!f_0B6AB0()) {
            if (byte(0x58U) == 7U) {
                byte(0x12U) = byte(0x19U);
                byte(0x5AU) = 0xFFU;
            }
            set(0xB5D56U);
        } else {
            set(0xB5DB4U);
        }
    }
    byte(0x58U) = 0U;
    const auto a0 = u32(spawn(0xB62A2U, 0x2CU, 0x1013ECU).a0);
    const auto d0 = u8(rng());
    const auto d0_2 = u8(rng());
    place(a0, u16((d0_2 & 7U) - 3U), u16(8U + (d0 & 7U)));
    f_0B6718();
    if (gone) return;
}

// P1 0x0B6082..0x0B60E1, state
void CampaignActor::f_0B6082() {
    release_palettes();
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    palette(0x3FBU, 0U);
    anim(0xB72A6U, 0x100U);
    f_003076(u16(0U), u16(0U));
    const auto a0 = lng(0xCU);
    byte(0x5EU) = 0xFFU;
    if ((r8(a0 + 0x13U) & 1U) == 0U) {
        set(0xB60E2U);
        return;
    }
    byte(0x13U) |= 1U;
    set(0xB60E2U);
}

// P1 0x0B60E2..0x0B612D, state
void CampaignActor::f_0B60E2() {
    stand();
    if (tick()) {
        leave();
        return;
    }
    if (byte(0x5EU) != 0xFFU) strike(r32(s16(((0U & 0xFF00U) | byte(0x5EU)) << 2) + 0xB6DBCU));
    if (r8(lng(0xCU) + 0x5FU) == 0U) return;
    leave();
}

// P1 0x0B612E..0x0B616D, state
void CampaignActor::f_0B612E() {
    release_palettes();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x3FDU, 0U);
    const auto d0 = u32((((0U & 1U) != 0U ? 0U : 0xFFFF0000U) | byte(0x12U)));
    anim(0xB75FCU, 0x100U);
    f_0B6C28((d0 & 0xFFFF0000U) | 0x100U);
    byte(0x5EU) = 0U;
    set(0xB61AEU);
}

// P1 0x0B616E..0x0B61AD, state
void CampaignActor::f_0B616E() {
    release_palettes();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x3FDU, 0U);
    const auto d0 = u32((((0U & 1U) != 0U ? 0U : 0xFFFF0000U) | byte(0x12U)));
    anim(0xB76B6U, 0x100U);
    f_0B6C28((d0 & 0xFFFF0000U) | 0x100U);
    byte(0x5EU) = 0U;
    set(0xB61AEU);
}

// P1 0x0B61AE..0x0B620D, state
void CampaignActor::f_0B61AE() {
    if (s32(lng(0x30U)) < 0) {
        if (s32(lng(0x30U)) <= 0x1000) lng(0x30U, lng(0x30U) + 0x1000U);
    } else {
        if (s32(lng(0x30U)) >= 0x1000) lng(0x30U, lng(0x30U) - 0x1000U);
    }
    lng(0x34U, lng(0x34U) - 0x1000U);
    fall_surface();
    tick();
    if (!bit(0x13U, 6U)) {
        f_0B6718();
        if (gone) return;
        return;
    }
    if (byte(0x5EU) != 0U) {
        leave();
        return;
    }
    byte(0x13U) &= 0xBFU;
    byte(0x5EU) = 0xFFU;
    lng(0x34U, 0U - lng(0x34U));
    word(0x26U, word(0x8CU));
    const auto a0 = u32(spawn(0xB624EU, 0x2CU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
    f_0B6718();
    if (gone) return;
}

// P1 0x0B624E..0x0B6285, state
void CampaignActor::f_0B624E() {
    release_palettes();
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    palette(0x204U, 0U);
    anim(0x6C82U, 0x100U);
    set(0xB6286U);
}

// P1 0x0B6286..0x0B62A1, state
void CampaignActor::f_0B6286() {
    stand();
    if (tick()) {
        leave();
        return;
    }
    f_0B6718();
    if (gone) return;
}

// P1 0x0B62A2..0x0B62F1, state
void CampaignActor::f_0B62A2() {
    release_palettes();
    palette(0x16AU, 0U);
    anim(0x74CEU, 0x100U);
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 0x7FU);
    const u32 d0_2 = u32(s16((v & 1U) == 0U ? v : 0U - v)) << 8;
    lng(0x30U, d0_2);
    lng(0x34U, lng(0x34U) - (d0_2 & 0x7FFFU));
    set(0xB62F2U);
    f_0B62F2();
}

// P1 0x0B62F2..0x0B630D, state
void CampaignActor::f_0B62F2() {
    advance();
    if (tick()) {
        leave();
        return;
    }
    f_0B6718();
    if (gone) return;
}

// P1 0x0B630E..0x0B63A5, state
void CampaignActor::f_0B630E() {
    lng(0x84U, u32(difficulty(0xF8ABEU)) << 8);
    const auto a0 = u32(spawn(0xB63A6U, 0x1DU).a0);
    w8(a0 + 0x67U, byte(0x67U));
    w32(a0 + 0x84U, lng(0x84U));
    w32(a0 + 0x80U, a);
    w16(a0 + 0x6CU, word(0x6CU));
    w16(a0 + 0x6EU, word(0x70U));
    word(0x70U, word(0x6EU));
    w16(a0 + 0x72U, word(0x72U));
    word(0x72U, 0xFFFFU);
    w16(a0 + 0x74U, word(0x74U));
    place(a0, u16(word(0x6CU) != 0U ? 0xFFE0U : 0x20U), 0U);
    lng(0x60U, lng(0x84U));
    word(0x78U, (0U & 0xFF00U) | byte(0x67U));
    f_090670();
    f_0149F6();
}

// P1 0x0B63A6..0x0B6475, state
void CampaignActor::f_0B63A6() {
    anim(0xB708EU, 0x100U);
    lng(0x50U, 0xB6DDCU);
    registry(0xB6E84U);
    release_palettes();
    palette(0x3FCU, 0U);
    palette(0x3FDU, 0U);
    palette(0xF2U, 0U);
    flash_palette(0xACU);
    snap_to_floor();
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    byte(0x7BU) = 0xFFU;
    byte(0x95U) = 0U;
    word(0x8EU, 0x38U - u16(random(0x18U)));
    word(0x4EU, u16(difficulty(0xF8A3AU)));
    lng(0x60U, lng(0x84U));
    if (word(0x6CU) == 0U) {
        lng(0x60U, 0U - lng(0x60U));
    } else {
        byte(0x13U) |= 1U;
    }
    stand();
    word(0x88U, word(0x28U));
    set(0xB6476U);
}

// P1 0x0B6476..0x0B6561, state
void CampaignActor::f_0B6476() {
    slide_surface();
    tick();
    if (f_0B6A78()) {
        word(0x6CU, 0U);
        lng(0x80U, f_003400().a0);
        set(0xB5F7CU);
    }
    if (f_0B69DE()) {
        word(0x6CU, 0U);
        lng(0x80U, f_003400().a0);
        set(0xB5E2EU);
    }
    if (byte(0x93U) != 0U) byte(0x93U) = u8(byte(0x93U) - 1U);
    if (hurt()) {
        if (bit(0x14U, 7U)) {
            if (!f_0B6AB0()) {
                if (byte(0x58U) == 7U) {
                    byte(0x12U) = byte(0x19U);
                    byte(0x5AU) = 0xFFU;
                }
                set(0xB5D56U);
            } else {
                set(0xB5DB4U);
            }
        }
        byte(0x58U) = 0U;
        if (byte(0x93U) == 0U) {
            byte(0x93U) = 0x18U;
            const auto a0 = u32(spawn(0xB62A2U, 0x2CU, 0x1013ECU).a0);
            const auto d0 = u8(rng());
            const auto d0_2 = u8(rng());
            place(a0, u16((d0_2 & 7U) - 3U), u16(0x10U + (d0 & 7U)));
        }
    }
    f_0B6D7A();
    f_0B6718();
    if (gone) return;
}

// P1 0x0B6562..0x0B65DD, state
void CampaignActor::f_0B6562() {
    word(0x64U, 0xE06CU);
    word(0x1EU, 0xE06CU);
    release_palettes();
    palette(0xF5U, 0U);
    flash_palette(0xF6U);
    lng(0x50U, 0xB6DE8U);
    word(0x4EU, u16(difficulty(0xF8B84U)));
    snap_to_floor();
    byte(0x5EU) = 0U;
    anim(0xB7704U, 0x100U);
    const auto a0 = u32(spawn(0xB6662U, 0x1DU).a0);
    place(a0, 0U, 0U);
    set(0xB65DEU);
    f_0B65DE();
}

// P1 0x0B65DE..0x0B6661, state
void CampaignActor::f_0B65DE() {
    stand();
    tick();
    terrain_slot(0xB6EA0U);
    if (!hurt()) {
        f_0B6718();
        if (gone) return;
        return;
    }
    if (bit(0x14U, 7U)) {
        free_terrain_slot();
        byte(0x5EU) = 0xFFU;
        emitter(0xB6F28U);
        emitter(0xB6F3AU);
        const auto a0 = u32(spawn(0x5096U, 0x2CU).a0);
        place(a0, 0U, 0x20U);
        sound(0x1035U);
        set(0xB66C8U);
    }
    byte(0x58U) = 0U;
    f_0B6718();
    if (gone) return;
}

// P1 0x0B6662..0x0B66A1, state
void CampaignActor::f_0B6662() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    release_palettes();
    palette(0xF5U, 0U);
    flash_palette(0xF6U);
    anim(0xB76F8U, 0x100U);
    set(0xB66A2U);
    f_0B66A2();
}

// P1 0x0B66A2..0x0B66C7, state
void CampaignActor::f_0B66A2() {
    stand();
    f_002DD6();
    tick();
    if (r8(lng(0xCU) + 0x5EU) == 0U) return;
    leave();
}

// P1 0x0B66C8..0x0B66FB, state
void CampaignActor::f_0B66C8() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0xB7710U, 0x100U);
    f_090670();
    strike(0xB6E74U);
    set(0xB66FCU);
    f_0B66FC();
}

// P1 0x0B66FC..0x0B6717, state
void CampaignActor::f_0B66FC() {
    stand();
    if (tick()) {
        leave();
        return;
    }
    f_0B6718();
    if (gone) return;
}

// P1 0x0B6718..0x0B6735, routine
void CampaignActor::f_0B6718() {
    if (!offscreen(0xB6DACU)) return;
    byte(0x5EU) = 0xFFU;
    leave();
}

// P1 0x0B6736..0x0B6753, routine
void CampaignActor::f_0B6736() {
    if (!offscreen(0xB6DB4U)) return;
    byte(0x5EU) = 0xFFU;
    leave();
}

// P1 0x0B6754..0x0B6781, animation callback
void CampaignActor::f_0B6754() {
    if (byte(0x95U) != 0U) {
        sound(0x1144U);
        f_07637E();
        return;
    }
    sound(0x1144U);
    f_0B6782();
}

// P1 0x0B6782..0x0B6793, routine
void CampaignActor::f_0B6782() {
    spawn(0xB6082U, 0x1DU);
}

// P1 0x0B6794..0x0B679B, animation callback
void CampaignActor::f_0B6794() {
    byte(0x12U) = byte(0x17U);
}

// P1 0x0B679C..0x0B67A3, animation callback
void CampaignActor::f_0B679C() {
    byte(0x12U) = byte(0x18U);
}

// P1 0x0B67A4..0x0B680D, routine
auto CampaignActor::f_0B67A4() -> R0B67A4 {
    if (word(0x6CU) == 2U) return {u16(sword(0x70U) < 0 ? 1U : 0U), false};
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    return {u16(s16(r16(a0 + 0x3CU)) < sword(0x3CU) ? 1U : 0U), (carry ? 0xFFFFU : 0U) != 0U ? true : false};
}

// P1 0x0B680E..0x0B685B, routine
bool CampaignActor::f_0B680E() {
    if (word(0x6CU) == 2U) return false;
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) return false;
    lng(0x80U, a0);
    if (s16(r16(a0 + 0x3CU)) < sword(0x3CU)) {
        if (!bit(0x13U, 0U)) return false;
        return true;
    }
    if (bit(0x13U, 0U)) return false;
    return true;
}

// P1 0x0B685C..0x0B689F, routine
void CampaignActor::f_0B685C() {
    if (word(0x6CU) != 2U) return;
    if (sword(0x70U) < 0) {
        if (s16(word(0x28U) - word(0x88U)) > sword(0x70U)) return;
        word(0x6CU, 1U);
        return;
    }
    if (s16(word(0x28U) - word(0x88U)) >= sword(0x70U)) word(0x6CU, 1U);
}

// P1 0x0B68A0..0x0B68F9, routine
bool CampaignActor::f_0B68A0(u32 a0) {
    const auto v = u32(word(0x6EU));
    if (u16(v) == 0U) return true;
    if (s16(v) < 0) {
        if (sword(0x3CU) < s16(r16(a0 + 0x3CU)) || s16(v + word(0x3CU)) > s16(r16(a0 + 0x3CU))) return false;
        return true;
    }
    if (sword(0x3CU) > s16(r16(a0 + 0x3CU)) || s16(v + word(0x3CU)) < s16(r16(a0 + 0x3CU))) return false;
    return true;
}

// P1 0x0B68FA..0x0B6953, routine
bool CampaignActor::f_0B68FA(u32 a0) {
    const auto v = u32(word(0x76U));
    if (u16(v) == 0U) return true;
    if (s16(v) < 0) {
        if (sword(0x40U) < s16(r16(a0 + 0x40U)) || s16(v + word(0x40U)) > s16(r16(a0 + 0x40U))) return false;
        return true;
    }
    if (sword(0x40U) > s16(r16(a0 + 0x40U)) || s16(v + word(0x40U)) < s16(r16(a0 + 0x40U))) return false;
    return true;
}

// P1 0x0B6954..0x0B695B, animation callback
void CampaignActor::f_0B6954() {
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
}

// P1 0x0B695C..0x0B69DD, routine
bool CampaignActor::f_0B695C() {
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) return false;
    if (word(0x6CU) == 1U) {
        bool carry_2{};
        if (word(0x90U) != 0U) {
            word(0x90U, word(0x90U) - 1U);
            carry_2 = false;
        } else {
            carry_2 = true;
        }
        return carry_2;
    }
    f_0B6D7A();
    lng(0x80U, a0);
    const auto v = u16(word(0x3CU) - r16(a0 + 0x3CU));
    if (s16(v) < 0) {
        if (!bit(0x13U, 0U) || s16(0U - v) > sword(0x8EU)) return false;
        return true;
    }
    if (bit(0x13U, 0U) || s16(v) > sword(0x8EU)) return false;
    return true;
}

// P1 0x0B69DE..0x0B6A51, routine
bool CampaignActor::f_0B69DE() {
    const auto v = u16(word(0x88U) - word(0x28U));
    bool carry_2{};
    if (s16(s16(v) >= 0 ? v : 0U - v) < sword(0x6EU)) {
        const auto got = f_003400();
        const u32 a0 = got.a0;
        const auto carry = got.carry;
        if (!carry) {
            lng(0x80U, a0);
            const auto v_2 = u16(word(0x3CU) - r16(a0 + 0x3CU));
            if (s16(v_2) < 0) {
                if (bit(0x13U, 0U) && s16(0U - v_2) <= sword(0x8EU)) return true;
            } else if (!bit(0x13U, 0U) && s16(v_2) <= sword(0x8EU)) return true;
        }
        carry_2 = false;
    } else {
        carry_2 = true;
    }
    return carry_2;
}

// P1 0x0B6A52..0x0B6A77, routine
bool CampaignActor::f_0B6A52() {
    if (sword(0x3CU) <= 0x10) return true;
    if (sword(0x3CU) < 0x128) return false;
    return true;
}

// P1 0x0B6A78..0x0B6AAF, routine
bool CampaignActor::f_0B6A78() {
    bool carry{};
    if (!ledge_ahead(u16(bit(0x13U, 0U) ? 0x10U : u32(u16(0U - 0x10U))))) {
        if (word(0x6CU) == 2U) word(0x6CU, 1U);
        carry = true;
    } else {
        carry = false;
    }
    return carry;
}

// P1 0x0B6AB0..0x0B6AD5, routine
bool CampaignActor::f_0B6AB0() {
    if (byte(0x58U) == 0xAU) return true;
    if (byte(0x58U) != 0xBU) return false;
    return true;
}

// P1 0x0B6AD6..0x0B6C27, routine
void CampaignActor::f_0B6AD6() {
    const auto a0 = u32(spawn(0xB612EU, 0x2CU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
    if (bit(0x13U, 0U)) w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
    const auto a0_2 = u32(spawn(0xB612EU, 0x2CU, 0x1013ECU).a0);
    place(a0_2, 0U, 0U);
    if (bit(0x13U, 0U)) w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) | 1U);
    const auto a0_3 = u32(spawn(0xB616EU, 0x2CU, 0x1013ECU).a0);
    place(a0_3, 0U, 0U);
    if (bit(0x13U, 0U)) w8(a0_3 + 0x13U, r8(a0_3 + 0x13U) | 1U);
    const auto a0_4 = u32(spawn(0xB616EU, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 0U, 0U);
    if (bit(0x13U, 0U)) w8(a0_4 + 0x13U, r8(a0_4 + 0x13U) | 1U);
    const auto a0_5 = u32(spawn(0xB616EU, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 0U, 0U);
    if (bit(0x13U, 0U)) w8(a0_5 + 0x13U, r8(a0_5 + 0x13U) | 1U);
    const auto a0_6 = u32(spawn(0xB616EU, 0x2CU, 0x1013ECU).a0);
    place(a0_6, 0U, 0U);
    if (bit(0x13U, 0U)) w8(a0_6 + 0x13U, r8(a0_6 + 0x13U) | 1U);
    const auto a0_7 = u32(spawn(0xB616EU, 0x2CU, 0x1013ECU).a0);
    place(a0_7, 0U, 0U);
    if (!bit(0x13U, 0U)) return;
    w8(a0_7 + 0x13U, r8(a0_7 + 0x13U) | 1U);
}

// P1 0x0B6C28..0x0B6CA7, routine
void CampaignActor::f_0B6C28(u32 d0) {
    const auto d0_2 = u8(rng());
    const auto v = u16(d0_2 & 0x3FU);
    const u32 d0_3 = !bit(0x13U, 0U) ? (d0 & 0xFFFF0000U) | u16(v - 0xFU) : (d0 & 0xFFFF0000U) | u16(v + 0x50U);
    byte(0x92U) = u8(d0_3);
    const auto d0_4 = u16(rng());
    const u32 d0_5 = (((d0_3 & 0xFFFF0000U) | d0_4) & 0x1FFFFU) + 0x80000U;
    lng(0x84U, d0_5);
    const auto got = polar(d0_5, byte(0x92U));
    const auto d0_6 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_6);
    lng(0x34U, d1);
    const auto d0_7 = u8(rng());
    if ((d0_7 & 1U) == 0U) byte(0x13U) = u8(byte(0x13U) ^ 1U);
    word(0x26U, (d0_7 & 0x7FU) + 0xC0U);
    word(0x8CU, (u8(rng()) & 0x7FU) + 0x120U);
}

// P1 0x0B6CA8..0x0B6D39, routine
void CampaignActor::f_0B6CA8() {
    release_palettes();
    palette(0x3FCU, 0U);
    palette(0x3FDU, 0U);
    palette(0xF2U, 0U);
    flash_palette(0xACU);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    word(0x6CU, 0U);
    byte(0x95U) = 0U;
    word(0x8EU, 0x38U - u16(random(0x18U)));
    word(0x4EU, u16(difficulty(0xF8A7CU)));
    lng(0x84U, u32(difficulty(0xF8ABEU)) << 8);
    set(0xB5AAAU);
}

// P1 0x0B6D3A..0x0B6D5D, animation callback
void CampaignActor::f_0B6D3A() {
    const auto v = u32(word(0x72U));
    const auto v_2 = word(0x74U);
    if (u16(v) == 0xFFFFU) return;
    f_05E520(u16(0U), u16(8U), u16(v), v_2, u8(0U));
}

// P1 0x0B6D5E..0x0B6D79, animation callback
void CampaignActor::f_0B6D5E() {
    const auto a0 = lng(0xCU);
    if (byte(0x7BU) == 0U || r8(a0 + 0x7AU) != 0U) return;
    w8(a0 + 0x7AU, 1U);
}

// P1 0x0B6D7A..0x0B6DAB, routine
void CampaignActor::f_0B6D7A() {
    const auto a0 = lng(0xCU);
    const auto v = u16(peek16(a0 + 0x3CU) - peek16(a0 + 0x3CU));
    if (byte(0x7BU) == 0U || r8(a0 + 0x7AU) != 0U || s16(s16(v) >= 0 ? v : 0U - v) < 0x30) return;
    w8(a0 + 0x7AU, 1U);
}

// P1 0x0C792A..0x0C7999, state
void CampaignActor::f_0C792A() {
    w16(u32(spawn(0xC79A2U, 0U).a0) + 0x74U, 0U);
    const auto a0 = u32(spawn(0xC79AAU, 0U).a0);
    w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
    w16(a0 + 0x74U, 0x4000U);
    const auto a0_2 = u32(spawn(0xC79A2U, 0U).a0);
    w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) | 1U);
    w16(a0_2 + 0x74U, 0x8000U);
    w16(u32(spawn(0xC79AAU, 0U).a0) + 0x74U, 0xC000U);
    word(0x74U, 0x4000U);
    set(0xC799AU);
    f_0C799A();
}

// P1 0x0C799A..0x0C79A1, state
void CampaignActor::f_0C799A() {
    word(0x74U, word(0x74U) - 0x100U);
}

// P1 0x0C79A2..0x0C79A9, state
void CampaignActor::f_0C79A2() {
    f_0C79AE(u16(0U));
}

// P1 0x0C79AA..0x0C79AD, state
void CampaignActor::f_0C79AA() {
    f_0C79AE(u16(1U));
}

// P1 0x0C79AE..0x0C79EF, routine
void CampaignActor::f_0C79AE(u16 d0) {
    const auto v = u16(d0 + d0);
    anim(r32(s16(v + v) + 0xC72AEU), 0x100U);
    palette(0x35FU, 0U);
    lng(0x28U, 0U);
    lng(0x2CU, 0x1800000U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    set(0xC79F0U);
    f_0C79F0();
}

// P1 0x0C79F0..0x0C7A3B, state
void CampaignActor::f_0C79F0() {
    refresh();
    const auto v = u16(r16(lng(0xCU) + 0x74U) + word(0x74U));
    if (s16(v) < 0) return;
    const auto v_2 = u8(v >> 8);
    byte(0x1CU) = u8(u16(polar(0xFFFFU, v_2).y) >> 8);
    word(0x28U, (u32(polar(0x8800U, v_2).x) >> 8) + 0xA0U);
    tick();
}

// P1 0x0C8006..0x0C80D9, routine
void CampaignActor::f_0C8006() {
    layer_rect(0x10C538U, 0xC7A72U, 1U, 1U, 6U, 3U, 0x1AU, 0x25U);
    layer_rect(0x10C538U, 0xC7A72U, 0U, 4U, 7U, 1U, 0x19U, 0x22U);
    layer_rect(0x10C538U, 0xC7A72U, 1U, 5U, 6U, 2U, 0x1AU, 0x21U);
    layer_rect(0x10C538U, 0xC7A72U, 2U, 7U, 5U, 2U, 0x1BU, 0x1FU);
    layer_rect(0x10C538U, 0xC7A72U, 2U, 9U, 4U, 1U, 0x1BU, 0x1DU);
}

// P1 0x0C80F6..0x0C813F, routine
void CampaignActor::f_0C80F6(u16 d1) {
    const auto d1_2 = u16(d1 < 0xDU ? u32(d1) : 0xBU);
    const auto v = r16(0x10E810U);
    w16(0x10E810U, v + 3U);
    layer_rect(0x10C538U, 0xC7A5AU, 0x10U, u16(d1_2 + d1_2 + d1_2), 0x18U, 3U, 0x10U, u16(0x66U + v));
}

// P1 0x0C8176..0x0C81C1, state
void CampaignActor::f_0C8176() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x46CU, 0U);
    const auto v = word(0x6EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xC81EAU), 0x100U);
    set(0xC81C2U);
    f_0C81C2();
}

// P1 0x0C81C2..0x0C81E9, state
void CampaignActor::f_0C81C2() {
    refresh();
    tick();
    if (r16(0x10E7A0U) < word(0x6CU)) return;
    leave();
}

// P1 0x0C8242..0x0C8277, state
void CampaignActor::f_0C8242() {
    while (ok) {
        if (s16((r16(0x10E794U) >> 4) + 0x13U - 0x66U - r16(0x10E810U)) < 0) break;
        const u8 d0 = f_0208A8();
        f_0C80F6(u16(d0));
    }
}

// P1 0x0C886C..0x0C8875, stage hook
void CampaignActor::f_0C886C() {
    w8(0x10E82AU, 1U);
}

// The computed jump at P1 0x02161C, routine
void CampaignActor::f_F2161C(u32 a1) {
    switch (a1) {
    case 0x21DB8U: {
        f_021DB8();
        return;
    }
    case 0x21DF4U: {
        f_021DF4();
        return;
    }
    case 0x21E30U: {
        f_021E30();
        return;
    }
    case 0x21E40U: {
        f_021E40();
        return;
    }
    case 0x21E64U: {
        f_021E64();
        return;
    }
    default: fail();
    }
}

}  // namespace mslug2::recomp
