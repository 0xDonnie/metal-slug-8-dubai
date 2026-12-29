// Generated from the original code by the drafting tool described in docs/reconstruction.md ("Later missions"), then
// compared with MAME state by state.
// Routines that belong to Mission 1.
#include "campaign_actor.h"

namespace mslug2::recomp {

// P1 0x000D92..0x000DAB, routine
u16 CampaignActor::f_000D92() {
    if ((r8(0x100013U) & 8U) == 0U) return u16(r8(0x100012U) + 1U);
    return u16(0U);
}

// P1 0x000DAE..0x000DC5, routine
void CampaignActor::f_000DAE() {
    w8(0x100013U, r8(0x100013U) & 0xEFU);
    w32(0x100006U, 0xDACU);
    w32(0x10000AU, 0xDACU);
}

// P1 0x000DDC..0x000DE5, routine
void CampaignActor::f_000DDC(u16 d7, u32 a0, u32 a1) {
    u32 a0_2 = a0;
    u32 a1_2 = a1;
    auto d7_2 = u16(d7 - 1U);
    while (ok) {
        w8(a1_2, r8(a0_2));
        if (u16(d7_2 - 1U) == 0xFFFFU) break;
        a0_2 = a0_2 + 1U;
        a1_2 = a1_2 + 1U;
        d7_2 = u16(d7_2 - 1U);
    }
}

// P1 0x0050AE..0x0050C5, state
void CampaignActor::f_0050AE() {
    anim(0x68B0U, 0x100U);
    f_00518C(0x65C8U);
}

// P1 0x0050C6..0x0050DD, state
void CampaignActor::f_0050C6() {
    anim(0x6BE8U, 0x100U);
    f_00518C(0x65C0U);
}

// P1 0x0050DE..0x0050F5, state
void CampaignActor::f_0050DE() {
    anim(0x6C00U, 0x100U);
    f_00518C(0x65C0U);
}

// P1 0x00524A..0x005273, state
void CampaignActor::f_00524A() {
    anim(0x823AU, 0x100U);
    palette(0x20DU, 0U);
    lng(0x80U, 0x65F8U);
    f_0065A2();
    byte(0x13U) &= 0xFDU;
    lng(0x50U, 0U);
    set(0x535EU);
    f_00535E();
}

// P1 0x005274..0x00529D, state
void CampaignActor::f_005274() {
    anim(0x6C30U, 0x100U);
    palette(0x36CU, 0U);
    lng(0x80U, 0x65C0U);
    byte(0x13U) &= 0xFDU;
    lng(0x50U, 0U);
    set(0x535EU);
    f_00535E();
}

// P1 0x00529E..0x0052C7, state
void CampaignActor::f_00529E() {
    anim(0x7F70U, 0x100U);
    lng(0x80U, 0x65E8U);
    palette(0x20DU, 0U);
    byte(0x13U) &= 0xFDU;
    lng(0x50U, 0U);
    set(0x535EU);
    f_00535E();
}

// P1 0x0052C8..0x0052F1, state
void CampaignActor::f_0052C8() {
    palette(0x204U, 0U);
    anim(0x7E90U, 0x100U);
    lng(0x80U, 0x65F0U);
    byte(0x13U) &= 0xFDU;
    lng(0x50U, 0U);
    set(0x535EU);
    f_00535E();
}

// P1 0x0052F2..0x005349, state
void CampaignActor::f_0052F2() {
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    anim(0x830AU, 0x100U);
    if (f_00373E()) {
        palette(0x3BAU, 0U);
    } else {
        palette(0x37AU, 0U);
    }
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    lng(0x80U, 0x65F0U);
    byte(0x13U) &= 0xFDU;
    lng(0x50U, 0U);
    set(0x535EU);
    f_00535E();
}

// P1 0x005C10..0x005C61, state
void CampaignActor::f_005C10() {
    const auto d0 = u16(rng());
    word(0x60U, (d0 & 0x700U) + 0x100U);
    if ((d0 & 2U) != 0U) {
        anim(0x72CAU, 0x100U);
        palette(0x29EU, 0U);
        f_005CA2();
        return;
    }
    anim(0x7274U, 0x100U);
    palette(0x29EU, 0U);
    f_005CA2();
}

// P1 0x00631E..0x006321, routine
void CampaignActor::f_00631E() {
    f_006322(u16(0x10U));
}

// P1 0x006322..0x006357, routine
void CampaignActor::f_006322(u16 d0) {
    u16 d0_2 = d0;
    while (ok) {
        const auto got = spawn(0x5C10U, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0U, 0x40U);
        if (s16(d0_2 - 1U) <= 0) break;
        d0_2 = u16(d0_2 - 1U);
    }
}

// P1 0x008A20..0x008A6B, state
void CampaignActor::f_008A20() {
    sound(0x10F3U);
    byte(0x7FU) = 0U;
    word(0x76U, 0U);
    lng(0x60U, 0U);
    const auto got = spawn(0x8B18U, 0xEU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w8(a0 + 0x5BU, byte(0x5BU));
    lng(0x60U, 0x100000U);
    set(0x8A6CU);
    f_008A6C();
}

// P1 0x008A6C..0x008B09, state
void CampaignActor::f_008A6C() {
    refresh();
    word(0x76U, word(0x76U) - 1U);
    if (sword(0x76U) > 0) {
        f_0089B0();
        return;
    }
    word(0x76U, 2U);
    byte(0x7FU) = u8(byte(0x7FU) + 1U);
    const auto got = spawn(0x8B18U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w8(a0 + 0x5BU, byte(0x5BU));
    w32(a0 + 0x60U, lng(0x60U));
    w8(a0 + 0x7FU, byte(0x7FU));
    const auto got_2 = spawn(0x8B18U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    w8(a0_2 + 0x5BU, byte(0x5BU));
    w32(a0_2 + 0x60U, 0U - lng(0x60U));
    w8(a0_2 + 0x7FU, byte(0x7FU));
    if (s8(byte(0x7FU)) < 4) {
        f_0089B0();
        return;
    }
    set(0x8B0AU);
    f_0089B0();
}

// P1 0x008B0A..0x008B17, state
void CampaignActor::f_008B0A() {
    f_0928C6(word(0x6CU));
    f_008814();
}

// P1 0x008B18..0x008B49, state
void CampaignActor::f_008B18() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0xD5U, 0U);
    anim(0xA7BEEU, 0x100U);
    set(0x8B4AU);
}

// P1 0x008B4A..0x008B69, state
void CampaignActor::f_008B4A() {
    while (ok) {
        if (s8(byte(0x7FU)) <= 0) break;
        slide_surface();
        if (!bit(0x13U, 6U)) {
            leave();
            return;
        }
        byte(0x7FU) = u8(byte(0x7FU) - 1U);
    }
    strike(0x8FB8U);
    set(0x8B86U);
    f_008B8C();
}

// P1 0x008B86..0x008B8B, state
void CampaignActor::f_008B86() {
    refresh();
    f_008B8C();
}

// P1 0x008B8C..0x008BC5, routine
void CampaignActor::f_008B8C() {
    if (tick()) set(0x8814U);
    if (word(0x3CU) >= 0x140U) set(0x8814U);
    if (u16(word(0x40U) - 0x100U) < 0x140U) return;
    set(0x8814U);
}

// P1 0x008BC6..0x008CD9, routine
void CampaignActor::f_008BC6() {
    const auto v = u32(r16(0x10000EU));
    if (u16(v) == word(0x76U)) return;
    word(0x76U, v);
    const u32 a1 = word(0x6CU) != 0U ? 0x105B16U : 0x105B0EU;
    byte(0x6EU) = r8(a1 + 4U);
    const auto v_2 = r8(a1 + 5U);
    const u32 v_3 = a1 + 5U;
    w8(v_3, r8(v_3) - 1U);
    word(0x74U, s8(v_2));
    const auto v_4 = r16(a1);
    u16 d0{};
    if ((r8(lng(0xCU) + 0x13U) & 1U) != 0U) {
        if (!bit(0x13U, 0U) && s8(byte(0x74U)) <= 0) w8(a1 + 6U, 0U);
        byte(0x13U) |= 1U;
        d0 = u16(0U - v_4);
    } else {
        if (bit(0x13U, 0U) && s8(byte(0x74U)) <= 0) w8(a1 + 6U, 0U);
        byte(0x13U) &= 0xFEU;
        d0 = v_4;
    }
    const auto v_5 = r16(a1 + 2U);
    word(0x78U, d0);
    word(0x7AU, v_5);
    const auto flag = byte(0x6EU) != 0U;
    const auto a1_2 = lng(0xCU);
    w16(a1_2 + 0x2CU, r16(a1_2 + 0x2CU) + 1U);
    w16(a1_2 + 0x40U, r16(a1_2 + 0x40U) + 1U);
    const auto self = std::exchange(a, a1_2);
    const auto d6 = u8(sweep_child(self, 0xFFU, u16(flag ? 0U : u32(d0)), u16(flag ? u32(v_5) : 0U)));
    a = self;
    w16(a1_2 + 0x2CU, r16(a1_2 + 0x2CU) - 1U);
    w16(a1_2 + 0x40U, r16(a1_2 + 0x40U) - 1U);
    byte(0x7DU) = d6;
    f_003076(word(0x78U), word(0x7AU));
    f_00305A();
    refresh();
    if (byte(0x6EU) != 0xFFU) {
        byte(0x13U) &= 0xFDU;
        return;
    }
    byte(0x13U) |= 2U;
}

// P1 0x008CDA..0x008D07, routine
bool CampaignActor::f_008CDA() {
    return r8((word(0x6CU) != 0U ? 0x105B16U : 0x105B0EU) + 6U) != 0U ? false : true;
}

// P1 0x008D08..0x008D93, routine
bool CampaignActor::f_008D08() {
    if (byte(0x7DU) == 0U) {
        if (!f_008E20()) {
            byte(0x7EU) = 0U;
            lng(0x30U, bit(0x13U, 0U) ? 0xFFF00000U : 0x100000U);
            lng(0x34U, 0U);
            while (ok) {
                if (wall_beside(word(0x30U), 0U)) break;
                advance();
                tick();
                if (f_008E20()) break;
                if (sword(0x3CU) <= 0x10 || sword(0x3CU) >= 0x130) return byte(0x7EU) != 0U ? true : false;
            }
        }
    }
    byte(0x7EU) = 1U;
    return byte(0x7EU) != 0U ? true : false;
}

// P1 0x008D94..0x008E1F, routine
bool CampaignActor::f_008D94() {
    if (byte(0x7DU) == 0U) {
        if (!f_008E52()) {
            byte(0x7EU) = 0U;
            const auto v = byte(0x13U);
            lng(0x30U, 0U);
            lng(0x34U, (v & 2U) != 0U ? 0xFFF00000U : 0x100000U);
            while (ok) {
                if (wall_beside(0U, word(0x34U))) break;
                advance();
                tick();
                if (f_008E52()) break;
                if (sword(0x40U) <= 0x100 || sword(0x40U) >= 0x200) return byte(0x7EU) != 0U ? true : false;
            }
        }
    }
    byte(0x7EU) = 1U;
    return byte(0x7EU) != 0U ? true : false;
}

// P1 0x008E20..0x008E51, routine
bool CampaignActor::f_008E20() {
    return u16(u32(strike(sword(0x74U) <= 0 ? 0x8F68U : 0x8F58U).hit_class)) != 0U ? true : false;
}

// P1 0x008E52..0x008E83, routine
bool CampaignActor::f_008E52() {
    return u16(u32(strike(sword(0x74U) <= 0 ? 0x8F88U : 0x8F78U).hit_class)) != 0U ? true : false;
}

// P1 0x008E84..0x008EBD, routine
void CampaignActor::f_008E84() {
    stop();
    const auto d0 = u8(rng());
    const auto d0_2 = u16((d0 & 7U) * 0xCU);
    lng(0x34U, r32(s16(d0_2) + 0x8FD0U));
    lng(0x70U, r32(s16(d0_2) + 0x8FD4U));
    const auto d0_3 = r32(s16(d0_2) + 0x8FD8U);
    lng(0x30U, bit(0x13U, 0U) ? d0_3 : 0U - d0_3);
}

// P1 0x008EBE..0x008F57, routine
void CampaignActor::f_008EBE() {
    stop();
    if ((r16(0x10000EU) & 3U) != 0U) return;
    const auto v = u32(byte(0x6EU));
    if (u8(v) == 0U) {
        const auto got_3 = spawn(0x881CU, 0x1DU);
        const auto a0_3 = u32(got_3.a0);
        const auto carry_3 = got_3.made;
        if (carry_3) inherit(a0_3, 0x18U, 0U);
        return;
    }
    if (s8(v) < 0) {
        const auto got = spawn(0x8830U, 0x1DU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (!carry) return;
        inherit(a0, 0U, 0x18U);
        return;
    }
    const auto got_2 = spawn(0x8824U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0x18U);
}

// P1 0x00A088..0x00A127, state
void CampaignActor::f_00A088() {
    if (byte(0x5EU) == 0U) return;
    f_096B12(0U, 0x1000000U, 0x10D5BEU);
    f_096B12(0U, 0x1000000U, 0x10E644U);
    auto d0 = u16(0U);
    while (ok) {
        if (r32(s16(d0 << 4) + 0x9A3CU) == 0xFFFFFFFFU) break;
        w8(u32(spawn(0xA4FAU, 0x2CU).a0) + 0x5EU, d0);
        d0 = u16(d0 + 1U);
    }
    spawn(0xA4C6U, 0x2CU);
    spawn(0xA5D8U, 0x2CU);
    spawn(0xA66AU, 0x2CU);
    byte(0x5EU) = 0U;
    set(0xA128U);
}

// P1 0x00A128..0x00A167, state
void CampaignActor::f_00A128() {
    if (s8(r8(0x105BCCU)) < 2) return;
    lng(0x28U, 0U);
    lng(0x2CU, 0U);
    lng(0x30U, 0x400000U);
    lng(0x34U, 0U);
    word(0x6CU, 0U);
    word(0x6EU, 0x14U);
    set(0xA168U);
}

// P1 0x00A168..0x00A209, state
void CampaignActor::f_00A168() {
    const auto v = word(0x6CU);
    const auto v_2 = r16(s16(v + v) + 0x9FECU);
    word(0x28U, v_2);
    w16(0x105B1EU, v_2);
    if (sword(0x6CU) < 0x13) word(0x6CU, word(0x6CU) + 1U);
    const auto v_3 = u32(word(0x6EU));
    word(0x6EU, v_3 - 1U);
    if (u16(v_3) == 1U) {
        lng(0x28U, 0U);
        lng(0x30U, 0U);
        f_085F4E(u16(0x1FU), u16(0x1FU), u16(0x1FU), u8(0U));
        f_000DAE();
        f_096B12(lng(0x28U), 0x1000000U, 0x10C538U);
        set(0xA20AU);
    }
    f_096B12(u32(s32(lng(0x28U)) >> 1), 0x1000000U, 0x10D5BEU);
    f_096B12(u32(s32(lng(0x28U)) >> 1), 0x1000000U, 0x10E644U);
}

// P1 0x00A20A..0x00A241, state
void CampaignActor::f_00A20A() {
    free_children();
    scene_sprites(0x963EU);
    scene_camera(0x9828U);
    spawn(0xA2B2U, 0x2CU);
    word(0x6CU, 0x4B0U);
    set(0xA242U);
}

// P1 0x00A242..0x00A255, state
void CampaignActor::f_00A242() {
    f_085F4E(u16(0U), u16(0U), u16(0U), u8(0x10U));
    set(0xA256U);
    f_00A256();
}

// P1 0x00A256..0x00A26F, state
void CampaignActor::f_00A256() {
    const auto v = u32(word(0x6CU));
    word(0x6CU, v - 1U);
    if (u16(v) != 1U) return;
    f_000DAE();
    w8(lng(0xCU) + 0x5EU, 0xFFU);
}

// P1 0x00A270..0x00A2AF, state
void CampaignActor::f_00A270() {
    f_07905C();
    scene_sprites(0x963EU);
    scene_camera(0x9828U);
    spawn(0xA2B2U, 0x2CU);
    spawn(0xA304U, 0x2CU);
    set(0xA2B0U);
    f_00A2B0();
}

// P1 0x00A2B0..0x00A2B1, state
void CampaignActor::f_00A2B0() {
}

// P1 0x00A2B2..0x00A2F5, state
void CampaignActor::f_00A2B2() {
    palette(0xDFU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    word(0x28U, 0xA0U);
    word(0x2CU, 0x160U);
    byte(0x13U) |= 4U;
    anim(0x98D4U, 0x100U);
    set(0xA2F6U);
}

// P1 0x00A2F6..0x00A303, state
void CampaignActor::f_00A2F6() {
    refresh();
    tick();
}

// P1 0x00A304..0x00A341, state
void CampaignActor::f_00A304() {
    palette(0x91U, 0U);
    word(0x64U, 0x50U);
    word(0x1EU, 0x50U);
    word(0x28U, 0xA0U);
    word(0x2CU, 0x130U);
    anim(0x9FE0U, 0x100U);
    set(0xA342U);
}

// P1 0x00A342..0x00A373, state
void CampaignActor::f_00A342(u16 d1) {
    f_078E92(u16(0x7257U), d1, 0x9548U, 0x798FEU);
    f_078C3C(u16(0x7278U), u16(3U), u8(1U), u16(2U), 0x10FDDAU);
    f_00A2F6();
}

// P1 0x00A374..0x00A3CB, state
void CampaignActor::f_00A374() {
    auto d0 = u16(0xDU);
    while (ok) {
        w8(u32(spawn(0xA442U, 0x2CU).a0) + 0x5EU, d0);
        if (u16(d0 - 1U) == 0xFFFFU) break;
        d0 = u16(d0 - 1U);
    }
    f_085F4E(u16(0xFFE1U), u16(0xFFE1U), u16(0xFFE1U), u8(0U));
    word(0x28U, 0xF0U);
    word(0x2CU, 0x118U);
    byte(0x5EU) = 0U;
    byte(0x5FU) = 0U;
    word(0x6CU, 4U);
    word(0x6EU, 0x28U);
    set(0xA3CCU);
    f_00A3CC();
}

// P1 0x00A3CC..0x00A441, state
void CampaignActor::f_00A3CC() {
    if (byte(0x5EU) == 0U && byte(0x5FU) == 1U) {
        f_085F4E(u16(0U), u16(0U), u16(0U), u8(0x20U));
        byte(0x5EU) = 0xFFU;
    }
    const auto v = u32(word(0x6CU));
    word(0x6CU, v - 1U);
    if (u16(v) == 1U) {
        word(0x6CU, 4U);
        byte(0x5FU) = u8(byte(0x5FU) + 1U);
        byte(0x5FU) = u8(byte(0x5FU) & 3U);
    }
    if (sword(0x2CU) < 0x180) {
        lng(0x2CU, lng(0x2CU) + 0xE000U);
        return;
    }
    word(0x2CU, 0x180U);
    const auto v_2 = u32(word(0x6EU));
    word(0x6EU, v_2 - 1U);
    if (u16(v_2) != 1U) return;
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave_with_children();
}

// P1 0x00A442..0x00A48B, state
void CampaignActor::f_00A442() {
    const auto v = u16(byte(0x5EU) << 3);
    palette(r16(s16(v) + 0x98E4U), 0U);
    word(0x64U, r16(s16(v) + 0x98E6U));
    word(0x1EU, r16(s16(v) + 0x98E6U));
    anim(r32(s16(v) + 0x98E0U), 0x100U);
    byte(0x13U) |= 4U;
    set(0xA48CU);
}

// P1 0x00A48C..0x00A4C5, state
void CampaignActor::f_00A48C() {
    const auto a1 = r32(s16(byte(0x5EU) << 2) + 0x9570U);
    const auto a0 = lng(0xCU);
    const auto v = u16(r8(a0 + 0x5FU) << 2);
    const auto v_2 = r16(a1 + 2U + s16(v));
    const auto v_3 = r16(a0 + 0x2CU);
    word(0x28U, r16(a1 + s16(v)) + r16(a0 + 0x28U));
    word(0x2CU, v_2 + v_3);
    f_00A2F6();
}

// P1 0x00A4C6..0x00A4D1, state
void CampaignActor::f_00A4C6() {
    word(0x6EU, 0U);
    set(0xA4D2U);
    f_00A4D2();
}

// P1 0x00A4D2..0x00A4F9, state
void CampaignActor::f_00A4D2() {
    word(0x6EU, word(0x6EU) + 1U);
    fade_palette_slot(0x15U, 0x8FU, u8(word(0x6EU)));
    if (word(0x6EU) != 0x20U) return;
    leave();
}

// P1 0x00A4FA..0x00A5B1, state
void CampaignActor::f_00A4FA() {
    palette(0x90U, 0U);
    word(0x64U, 0x20U);
    word(0x1EU, 0x20U);
    const auto v = u16(byte(0x5EU) << 4);
    word(0x28U, r16(s16(v) + 0x9A44U));
    word(0x2CU, r16(s16(v) + 0x9A46U));
    anim(r32(s16(v) + 0x9A3CU), 0x100U);
    const auto v_2 = u8(r16(s16(v) + 0x9A48U));
    const auto d0 = r32(s16(v) + 0x9A40U);
    u32 d0_2{};
    if (s8(byte(0x5EU)) < 0x13) {
        d0_2 = d0;
    } else {
        const auto d0_3 = u32(random(0x2000U));
        d0_2 = (d0_3 << 4) + d0;
    }
    const auto got = polar(d0_2, v_2);
    const auto d0_4 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_4);
    lng(0x34U, d1);
    if (s8(byte(0x5EU)) < 0x13) {
        set(0xA5B2U);
        return;
    }
    const auto d0_5 = u16(random(8U));
    word(0x28U, word(0x28U) + (d0_5 - 4U));
    const auto d0_6 = u16(random(8U));
    word(0x2CU, word(0x2CU) + (d0_6 - 4U));
    set(0xA5B2U);
}

// P1 0x00A5B2..0x00A5D7, state
void CampaignActor::f_00A5B2() {
    lng(0x34U, lng(0x34U) - 0x6000U);
    advance();
    tick();
    if (word(0x2CU) >= 0x80U) return;
    leave();
}

// P1 0x00A5D8..0x00A615, state
void CampaignActor::f_00A5D8() {
    palette(0x90U, 0U);
    word(0x64U, 0x40U);
    word(0x1EU, 0x40U);
    word(0x28U, 0x350U);
    word(0x2CU, 0x188U);
    anim(0x9FA8U, 0x100U);
    set(0xA616U);
}

// P1 0x00A616..0x00A651, state
void CampaignActor::f_00A616() {
    refresh();
    tick();
    if (word(0x28U) != 0x10U) {
        word(0x28U, word(0x28U) - 0x20U);
        return;
    }
    anim(0x9FB4U, 0x100U);
    f_00A708();
    set(0xA652U);
}

// P1 0x00A652..0x00A669, state
void CampaignActor::f_00A652() {
    refresh();
    if (!tick()) return;
    set(0x23B0U);
}

// P1 0x00A66A..0x00A6AD, state
void CampaignActor::f_00A66A() {
    palette(0x8CU, 0U);
    word(0x64U, 0x30U);
    word(0x1EU, 0x30U);
    byte(0x13U) |= 4U;
    word(0x28U, 0x208U);
    word(0x2CU, 0x180U);
    anim(0x9FD4U, 0x100U);
    set(0xA6AEU);
}

// P1 0x00A6AE..0x00A6ED, state
void CampaignActor::f_00A6AE() {
    if (r8(0x105BCCU) != 1U) return;
    refresh();
    tick();
    if (word(0x28U) != 0xF8U) {
        word(0x28U, word(0x28U) - 0x10U);
        return;
    }
    w8(0x105BCCU, 2U);
    set(0xA6EEU);
}

// P1 0x00A6EE..0x00A707, state
void CampaignActor::f_00A6EE() {
    const auto kept = lng(0x28U);
    lng(0x28U, lng(0x28U) + r32(lng(0xCU) + 0x28U));
    f_00A2F6();
    lng(0x28U, kept);
}

// P1 0x00A708..0x00A74D, routine
void CampaignActor::f_00A708() {
    w32(0x10000AU, 0xAC04U);
    w32(0x100006U, 0xA74EU);
    w16(0x105B22U, 0U);
    w16(0x105B24U, 0x38U);
    w16(0x105B26U, 0U);
    w16(0x105B28U, 0xFFF8U);
    w16(0x105B2AU, 8U);
    w8(0x105BCCU, 0U);
}

// P1 0x00ADD2..0x00ADED, state
void CampaignActor::f_00ADD2() {
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    byte(0x13U) |= 4U;
    byte(0x93U) = 0xFFU;
    f_00AE04();
}

// P1 0x00ADEE..0x00AE03, state
void CampaignActor::f_00ADEE() {
    snap_to_floor();
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    byte(0x93U) = 0U;
    f_00AE04();
}

// P1 0x00AE04..0x00AE39, routine
void CampaignActor::f_00AE04() {
    if (word(0x72U) == 0xFFFFU) {
        byte(0x91U) = 0U;
        f_00AE78();
        return;
    }
    const auto a0 = u32(spawn(0x906D6U, 0x1DU).a0);
    const auto v = word(0x72U);
    const auto v_2 = u16(v + v);
    w32(a0 + 0x6CU, r32(s16(v_2 + v_2) + 0xF9C02U));
    byte(0x91U) = 0U;
    f_00AE78();
}

// P1 0x00AE3A..0x00AE5B, state
void CampaignActor::f_00AE3A() {
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    byte(0x13U) |= 4U;
    byte(0x91U) = 1U;
    byte(0x93U) = 0xFFU;
    f_00AE78();
}

// P1 0x00AE5C..0x00AE77, state
void CampaignActor::f_00AE5C() {
    snap_to_floor();
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    byte(0x91U) = 1U;
    byte(0x93U) = 0U;
    f_00AE78();
}

// P1 0x00AE78..0x00AEFF, routine
void CampaignActor::f_00AE78() {
    w8(0x105BCEU, 0U);
    release_palettes();
    lng(0x50U, 0U);
    palette(0x1BU, 0U);
    palette(0x20BU, 0U);
    palette(0x3BAU, 0U);
    byte(0x12U) = byte(0x17U);
    word(0x4EU, u16(difficulty(0xF8F76U)));
    word(0x84U, u16(difficulty(0xF8F88U)));
    word(0x82U, u16(difficulty(0xF8F9AU)));
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    byte(0x92U) = 0U;
    set(0xAF00U);
}

// P1 0x00AF00..0x00AF15, state
void CampaignActor::f_00AF00() {
    anim(0xC26AU, 0x100U);
    set(0xAF16U);
    f_00AF16();
}

// P1 0x00AF16..0x00AF35, state
void CampaignActor::f_00AF16() {
    stand();
    tick();
    if (!f_00BB26()) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    set(0xAF36U);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00AF36..0x00AF75, state
void CampaignActor::f_00AF36() {
    lng(0x50U, 0U);
    if (word(0x6EU) == 0U) {
        f_00AFB8();
        return;
    }
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    anim(0xC494U, 0x100U);
    word(0x80U, word(0x3CU));
    lng(0x60U, 0U - (u32(word(0x84U)) << 8));
    set(0xAF76U);
    f_00AF76();
}

// P1 0x00AF76..0x00AFB7, state
void CampaignActor::f_00AF76() {
    if (byte(0x93U) != 0U) {
        lng(0x30U, lng(0x60U));
        lng(0x34U, 0U);
        collide_surface();
    } else {
        slide_surface();
    }
    tick();
    if (!f_00BB72()) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    set(0xAFB8U);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00AFB8..0x00AFC1, state
void CampaignActor::f_00AFB8() {
    word(0x86U, 0xFU);
    lng(0x50U, 0U);
    anim(0xC26AU, 0x100U);
    set(0xAFE6U);
    f_00AFE6();
}

// P1 0x00AFC2..0x00AFE5, state
void CampaignActor::f_00AFC2() {
    word(0x86U, 0x32U);
    lng(0x50U, 0U);
    anim(0xC26AU, 0x100U);
    set(0xAFE6U);
    f_00AFE6();
}

// P1 0x00AFE6..0x00B047, state
void CampaignActor::f_00AFE6() {
    stand();
    tick();
    const auto v = u32(word(0x86U));
    word(0x86U, v - 1U);
    if (u16(v) == 1U) set(0xB048U);
    if (byte(0x91U) == 0U) {
        if (f_09063E(u8(word(0x7AU))) == 0U) set(0xB164U);
        f_00BB0E();
        if (gone) return;
        return;
    }
    if (!bit(0x5EU, 7U)) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    if (f_09063E(u8(word(0x7AU))) != 0U) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    set(0xB164U);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B048..0x00B065, state
void CampaignActor::f_00B048() {
    lng(0x50U, 0U);
    anim(0xC2ACU, 0x100U);
    set(0xB066U);
    f_00B066();
}

// P1 0x00B066..0x00B145, state
void CampaignActor::f_00B066() {
    stand();
    if (bit(0x5EU, 0U)) {
        if (byte(0x91U) != 0U) {
            if (!bit(0x5EU, 1U)) {
                w8(0x105BCEU, 0xFFU);
                byte(0x5EU) |= 2U;
                if (word(0x72U) != 0xFFFFU) {
                    const auto a0 = u32(spawn(0x906D6U, 0x1DU).a0);
                    const auto v = word(0x72U);
                    const auto v_2 = u16(v + v);
                    w32(a0 + 0x6CU, r32(s16(v_2 + v_2) + 0xF9C08U));
                }
            }
        } else {
            w8(0x105BCEU, 0xFFU);
            byte(0x5EU) &= 0xFEU;
        }
    }
    if (!tick()) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    if (byte(0x91U) == 0U) {
        if (f_09063E(u8(word(0x7AU))) != 0U) {
            set(0xAFC2U);
        } else {
            set(0xB164U);
        }
        f_00BB0E();
        if (gone) return;
        return;
    }
    if (!bit(0x5EU, 7U)) {
        set(0xAFC2U);
        f_00BB0E();
        if (gone) return;
        return;
    }
    if (f_09063E(u8(word(0x7AU))) != 0U) {
        set(0xAFC2U);
        f_00BB0E();
        if (gone) return;
        return;
    }
    set(0xB164U);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B146..0x00B163, state
void CampaignActor::f_00B146() {
    anim(0xC32CU, 0x100U);
    word(0x86U, 0U);
    set(0xB19AU);
    f_00B19A();
}

// P1 0x00B164..0x00B199, state
void CampaignActor::f_00B164() {
    w8(0x105BCEU, 0U);
    lng(0x50U, 0U);
    if (word(0x70U) == 0U) {
        f_00B4A4();
        return;
    }
    f_090670();
    anim(0xC3D8U, 0x100U);
    word(0x86U, 0U);
    set(0xB19AU);
    f_00B19A();
}

// P1 0x00B19A..0x00B2C1, state
void CampaignActor::f_00B19A() {
    stand();
    if (tick()) anim(0xC3D8U, 0x100U);
    if (!f_00BB4C()) {
        if (!f_00BB90()) {
            word(0x86U, 0U);
        } else {
            word(0x86U, word(0x86U) + 1U);
            if (sword(0x86U) >= sword(0x82U)) {
                if (!f_003400().carry) {
                    if (!f_00BC48(u16(0x18U))) {
                        set(0xB3DAU);
                    } else {
                        set(0xB2C2U);
                    }
                }
            }
        }
    } else {
        if (word(0x7EU) != 0U) {
            if (word(0x7EU) != 1U) {
                if (byte(0x92U) == 0U) {
                    const auto a0 = u32(spawn(0xB9F0U, 0x1DU).a0);
                    u16 d0{};
                    if (sword(0x3CU) > 0xA0) {
                        w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
                        d0 = u16(0xFFE4U);
                    } else {
                        d0 = u16(0x1CU);
                    }
                    place(a0, d0, 0xA0U);
                    byte(0x92U) = 0xFFU;
                }
            } else {
                lng(0x50U, 0xC24EU);
            }
        } else {
            if (byte(0x92U) != 0U) {
                if (word(0x8EU) != 0U) {
                    word(0x8EU, word(0x8EU) - 1U);
                } else {
                    set(0xB4A4U);
                }
            } else {
                word(0x8EU, 0x28U);
                byte(0x92U) = 0xFFU;
            }
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    set(0xB51CU);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B2C2..0x00B2D5, state
void CampaignActor::f_00B2C2() {
    anim(0xC43EU, 0x100U);
    f_00B2E6();
}

// P1 0x00B2D6..0x00B2E5, state
void CampaignActor::f_00B2D6() {
    anim(0xC452U, 0x100U);
    f_00B2E6();
}

// P1 0x00B2E6..0x00B327, routine
void CampaignActor::f_00B2E6() {
    lng(0x50U, 0xC242U);
    if (!f_00BCC6().carry) {
        byte(0x13U) &= 0xFEU;
    } else {
        byte(0x13U) |= 1U;
    }
    const u32 d0 = u32(word(0x84U)) << 8;
    lng(0x60U, !bit(0x13U, 0U) ? d0 : 0U - d0);
    word(0x86U, 0U);
    set(0xB328U);
    f_00B328();
}

// P1 0x00B328..0x00B3D9, state
void CampaignActor::f_00B328() {
    f_05E442();
    tick();
    if (!f_00BB4C()) {
        if (f_00BB90()) {
            if (!f_00BC48(u16(0x20U))) set(0xB3DAU);
            word(0x86U, 0U);
        } else {
            word(0x86U, word(0x86U) + 1U);
            if (sword(0x86U) >= 8) {
                byte(0x13U) &= 0xFEU;
                lng(0x50U, 0U);
                set(0xB146U);
            }
        }
    } else {
        byte(0x13U) &= 0xFEU;
        lng(0x50U, 0U);
        set(0xB146U);
    }
    if (f_003400().carry) {
        byte(0x13U) &= 0xFEU;
        lng(0x50U, 0U);
        set(0xB146U);
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    set(0xB51CU);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B3DA..0x00B3FD, state
void CampaignActor::f_00B3DA() {
    lng(0x50U, 0xC242U);
    anim(0xC4EAU, 0x100U);
    byte(0x5EU) &= 0xFBU;
    set(0xB3FEU);
    f_00B3FE();
}

// P1 0x00B3FE..0x00B4A3, state
void CampaignActor::f_00B3FE() {
    stand();
    if (tick()) {
        if (!f_00BB4C()) {
            if (f_00BB90()) {
                if (f_00BC72(u16(0x20U))) {
                    set(0xB2D6U);
                } else {
                    set(0xB3DAU);
                }
            } else {
                byte(0x13U) &= 0xFEU;
                lng(0x50U, 0U);
                set(0xB146U);
            }
        } else {
            byte(0x13U) &= 0xFEU;
            lng(0x50U, 0U);
            set(0xB146U);
        }
    }
    if (bit(0x5EU, 2U)) strike(0xC25AU);
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    set(0xB51CU);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B4A4..0x00B4CF, state
void CampaignActor::f_00B4A4() {
    lng(0x50U, 0U);
    anim(0xC494U, 0x100U);
    const u32 d0 = u32(word(0x84U)) << 8;
    lng(0x60U, d0 + d0);
    set(0xB4D0U);
    f_00B4D0();
}

// P1 0x00B4D0..0x00B50D, state
void CampaignActor::f_00B4D0() {
    if (byte(0x93U) != 0U) {
        lng(0x30U, lng(0x60U));
        lng(0x34U, 0U);
        collide_surface();
    } else {
        slide_surface();
    }
    tick();
    if (!bit(0x14U, 7U)) {
        f_00BB0E();
        if (gone) return;
        return;
    }
    set(0xB51CU);
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B51C..0x00B569, state
void CampaignActor::f_00B51C() {
    sound(0x1043U);
    f_00BCE6(0xBF92U);
    const auto a0 = u32(spawn(0xB986U, 0x2CU).a0);
    place(a0, 0U, 0U);
    w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
    const auto a0_2 = u32(spawn(0xB986U, 0x2CU).a0);
    place(a0_2, 0U, 0U);
    f_00B56A();
}

// P1 0x00B840..0x00B8CB, state
void CampaignActor::f_00B840() {
    if ((u8(rng()) & 1U) != 0U) {
        anim(0xCA22U, 0x100U);
    } else {
        anim(0xC9E0U, 0x100U);
    }
    const auto d0 = u8(rng());
    const u32 v = d0 & 3U;
    if (u8(v) != 0U) {
        if ((v & 1U) != 0U) byte(0x13U) |= 1U;
        if ((v & 2U) != 0U) byte(0x13U) |= 2U;
    }
    release_palettes();
    palette(0x17U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    set(0xB976U);
}

// P1 0x00B8CC..0x00B975, state
void CampaignActor::f_00B8CC() {
    if ((u8(rng()) & 1U) != 0U) {
        anim(0xC66EU, 0x100U);
    } else {
        anim(0xC5F0U, 0x100U);
    }
    const auto d0 = u8(rng());
    const u32 v = d0 & 3U;
    if (u8(v) != 0U) {
        if ((v & 1U) != 0U) byte(0x13U) |= 1U;
        if ((v & 2U) != 0U) byte(0x13U) |= 2U;
    }
    release_palettes();
    if (f_00373E()) {
        palette(0x19U, 0U);
    } else {
        palette(0x18U, 0U);
    }
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    byte(0x5FU) = 0U;
    byte(0x5EU) = 1U;
    set(0xB976U);
}

// P1 0x00B976..0x00B985, state
void CampaignActor::f_00B976() {
    f_00BE7A();
    if (gone) return;
    tick();
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B986..0x00B9D3, state
void CampaignActor::f_00B986() {
    if (f_00373E()) {
        palette(0x3BAU, 0U);
    } else {
        palette(0x20BU, 0U);
    }
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    anim(0xCA64U, 0x100U);
    set(0xB9D4U);
}

// P1 0x00B9D4..0x00B9EF, state
void CampaignActor::f_00B9D4() {
    stand();
    if (tick()) {
        leave();
        return;
    }
    f_00BB0E();
    if (gone) return;
}

// P1 0x00B9F0..0x00BA2B, state
void CampaignActor::f_00B9F0() {
    release_palettes();
    palette(0x3FEU, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    anim(0xCCD2U, 0x100U);
    byte(0x13U) |= 0x20U;
    set(0xBA2CU);
    f_00BA2C();
}

// P1 0x00BA2C..0x00BA49, state
void CampaignActor::f_00BA2C() {
    fall_surface();
    tick();
    if (!bit(0x13U, 6U)) return;
    set(0xBA4AU);
}

// P1 0x00BA4A..0x00BA5F, state
void CampaignActor::f_00BA4A() {
    anim(0xCCF2U, 0x100U);
    set(0xBA60U);
    f_00BA60();
}

// P1 0x00BA60..0x00BA77, state
void CampaignActor::f_00BA60() {
    stand();
    if (!tick()) return;
    set(0xBA78U);
}

// P1 0x00BA78..0x00BA8D, state
void CampaignActor::f_00BA78() {
    anim(0xCC16U, 0x100U);
    set(0xBA8EU);
    f_00BA8E();
}

// P1 0x00BA8E..0x00BAA5, state
void CampaignActor::f_00BA8E() {
    stand();
    if (!tick()) return;
    set(0xBAA6U);
}

// P1 0x00BAA6..0x00BAC5, state
void CampaignActor::f_00BAA6() {
    if (bit(0x13U, 0U)) {
        f_00BADE();
        return;
    }
    anim(0xCB20U, 0x100U);
    set(0xBAC6U);
    f_00BAC6();
}

// P1 0x00BAC6..0x00BADD, state
void CampaignActor::f_00BAC6() {
    stand();
    if (!tick()) return;
    set(0xBADEU);
}

// P1 0x00BADE..0x00BAFB, state
void CampaignActor::f_00BADE() {
    anim(0xCB50U, 0x100U);
    lng(0x60U, 0x20000U);
    set(0xBAFCU);
    f_00BAFC();
}

// P1 0x00BAFC..0x00BB0D, state
void CampaignActor::f_00BAFC() {
    slide_surface();
    tick();
    f_00BB0E();
    if (gone) return;
}

// P1 0x00BB26..0x00BB4B, routine
bool CampaignActor::f_00BB26() {
    const auto v = u32(word(0x6CU));
    return u16(v) != 0U ? (s16(v) > s16(r16(0x10E7A0U)) ? false : true) : true;
}

// P1 0x00BB4C..0x00BB71, routine
bool CampaignActor::f_00BB4C() {
    const auto v = u32(word(0x7CU));
    return u16(v) != 0U ? (s16(v) > s16(r16(0x10E7A0U)) ? false : true) : false;
}

// P1 0x00BB72..0x00BB8F, routine
bool CampaignActor::f_00BB72() {
    return s16(word(0x3CU) + word(0x6EU)) > sword(0x80U) ? false : true;
}

// P1 0x00BB90..0x00BC47, routine
bool CampaignActor::f_00BB90() {
    const auto got = f_003360();
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) return false;
    if (d0 == 3U) {
        const auto self_3 = std::exchange(a, 0x101494U);
        const auto carry_4 = f_0034F0(self_3);
        a = self_3;
        if (carry_4) return false;
        const auto self_4 = std::exchange(a, 0x10153CU);
        const auto carry_5 = f_0034F0(self_4);
        a = self_4;
        return carry_5 ? false : true;
    }
    if (d0 == 1U) {
        const auto self_2 = std::exchange(a, 0x101494U);
        const auto carry_3 = f_0034F0(self_2);
        a = self_2;
        return carry_3 ? false : true;
    }
    if (d0 != 2U) return true;
    const auto self = std::exchange(a, 0x10153CU);
    const auto carry_2 = f_0034F0(self);
    a = self;
    return carry_2 ? false : true;
}

// P1 0x00BC48..0x00BC71, routine
bool CampaignActor::f_00BC48(u16 d1) {
    const u32 a0 = f_00BCC6().a0;
    const auto v = u16(word(0x3CU) - r16(a0 + 0x3CU));
    return s16(s16(v) >= 0 ? v : 0U - v) < s16(d1) ? false : true;
}

// P1 0x00BC72..0x00BCC5, routine
bool CampaignActor::f_00BC72(u16 d1) {
    const auto got = f_00BCC6();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (!carry) {
        if (bit(0x13U, 0U)) return true;
    } else if (!bit(0x13U, 0U)) return true;
    const auto v = u16(word(0x3CU) - r16(a0 + 0x3CU));
    return s16(s16(v) >= 0 ? v : 0U - v) < s16(d1) ? false : true;
}

// P1 0x00BCC6..0x00BCE5, routine
auto CampaignActor::f_00BCC6() -> R00BCC6 {
    const u32 a0 = f_003400().a0;
    return {a0, s16(word(0x3CU) - r16(a0 + 0x3CU)) >= 0 ? true : false};
}

// P1 0x01D7A2..0x01D7CF, state
void CampaignActor::f_01D7A2() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDEE();
    f_01EE2E();
    anim(0x1FAE2U, 0x100U);
    set(0x1D7D0U);
    f_01D7D0();
}

// P1 0x01D7D0..0x01D7ED, state
void CampaignActor::f_01D7D0() {
    if (!f_01EE02()) {
        f_01D7EE();
        return;
    }
    anim(0x1FAEEU, 0x100U);
    set(0x1D7EEU);
    f_01D7EE();
}

// P1 0x01D7EE..0x01D805, state
void CampaignActor::f_01D7EE() {
    refresh();
    f_003094();
    f_01ED9C();
    if (gone) return;
    tick();
}

// P1 0x01D806..0x01D833, state
void CampaignActor::f_01D806() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDEE();
    f_01EE2E();
    anim(0x1FB1CU, 0x100U);
    set(0x1D834U);
    f_01D834();
}

// P1 0x01D834..0x01D851, state
void CampaignActor::f_01D834() {
    if (!f_01EE02()) {
        f_01D852();
        return;
    }
    anim(0x1FB28U, 0x100U);
    set(0x1D852U);
    f_01D852();
}

// P1 0x01D852..0x01D869, state
void CampaignActor::f_01D852() {
    refresh();
    f_003094();
    f_01ED9C();
    if (gone) return;
    tick();
}

// P1 0x01D86A..0x01D897, state
void CampaignActor::f_01D86A() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    palette(0x325U, 0U);
    anim(0x1FD86U, 0x100U);
    f_01D898();
}

// P1 0x01D898..0x01D8F9, state
void CampaignActor::f_01D898() {
    byte(0x86U) = u8(rng());
    const auto d0 = u8(rng());
    const auto got = polar(u32(s16(d0 + 0x100U)) << 8, byte(0x86U));
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    word(0x72U, (u8(rng()) & 3U) + 2U);
    if (s32(lng(0x30U)) >= 0) {
        byte(0x13U) |= 1U;
        set(0x1D8FAU);
        f_01D8FA();
        return;
    }
    byte(0x13U) &= 0xFEU;
    set(0x1D8FAU);
    f_01D8FA();
}

// P1 0x01D8FA..0x01D929, state
void CampaignActor::f_01D8FA() {
    f_01ED08();
    refresh();
    f_003094();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x1D898U);
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01D938..0x01D9AF, state
void CampaignActor::f_01D938() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    word(0x80U, 1U);
    f_01EDB4();
    palette(0x325U, 0U);
    anim(0x1FB6EU, 0x100U);
    lng(0x50U, 0x1FB56U);
    word(0x4EU, 0x64U);
    byte(0x5EU) = 0U;
    while (ok) {
        word(0x6EU, word(0x6EU) - 1U);
        if (sword(0x6EU) < 0) break;
        const auto a0 = u32(spawn(0x1DCD0U, 0x1DU).a0);
        place(a0, 0U, 0U);
    }
    set(0x1D9B0U);
    f_01D9B0();
}

// P1 0x01D9B0..0x01D9DB, state
void CampaignActor::f_01D9B0() {
    refresh();
    f_003094();
    tick();
    if (hurt()) set(0x1D9DCU);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01D9DC..0x01D9F5, state
void CampaignActor::f_01D9DC() {
    anim(0x1FB7EU, 0x100U);
    byte(0x58U) = 0U;
    set(0x1D9F6U);
    f_01D9F6();
}

// P1 0x01D9F6..0x01DA1B, state
void CampaignActor::f_01D9F6() {
    refresh();
    f_003094();
    if (tick()) set(0x1DA1CU);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DA1C..0x01DA27, state
void CampaignActor::f_01DA1C() {
    word(0x4EU, 0x64U);
    set(0x1DA28U);
    f_01DA28();
}

// P1 0x01DA28..0x01DA53, state
void CampaignActor::f_01DA28() {
    refresh();
    f_003094();
    tick();
    if (hurt()) set(0x1DA54U);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DA54..0x01DA6D, state
void CampaignActor::f_01DA54() {
    anim(0x1FC00U, 0x100U);
    byte(0x58U) = 0U;
    set(0x1DA6EU);
    f_01DA6E();
}

// P1 0x01DA6E..0x01DA93, state
void CampaignActor::f_01DA6E() {
    refresh();
    f_003094();
    if (tick()) set(0x1DA94U);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DA94..0x01DA9F, state
void CampaignActor::f_01DA94() {
    word(0x4EU, 0x64U);
    set(0x1DAA0U);
    f_01DAA0();
}

// P1 0x01DAA0..0x01DACB, state
void CampaignActor::f_01DAA0() {
    refresh();
    f_003094();
    tick();
    if (hurt()) set(0x1DACCU);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DACC..0x01DAE5, state
void CampaignActor::f_01DACC() {
    anim(0x1FC82U, 0x100U);
    byte(0x58U) = 0U;
    set(0x1DAE6U);
    f_01DAE6();
}

// P1 0x01DAE6..0x01DB0B, state
void CampaignActor::f_01DAE6() {
    refresh();
    f_003094();
    if (tick()) set(0x1DB0CU);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DB0C..0x01DB17, state
void CampaignActor::f_01DB0C() {
    word(0x4EU, 0x64U);
    set(0x1DB18U);
    f_01DB18();
}

// P1 0x01DB18..0x01DB43, state
void CampaignActor::f_01DB18() {
    refresh();
    f_003094();
    tick();
    if (hurt()) set(0x1DB44U);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DB44..0x01DB65, state
void CampaignActor::f_01DB44() {
    lng(0x50U, 0U);
    anim(0x1FD04U, 0x100U);
    byte(0x58U) = 0U;
    set(0x1DB66U);
    f_01DB66();
}

// P1 0x01DB66..0x01DB8B, state
void CampaignActor::f_01DB66() {
    refresh();
    f_003094();
    if (tick()) set(0x1DB8CU);
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DB8C..0x01DBA7, state
void CampaignActor::f_01DB8C() {
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
    f_01DBEC();
}

// P1 0x01DBBE..0x01DBEB, state
void CampaignActor::f_01DBBE() {
    fall_surface();
    const auto carry = false;
    if (carry) {
        leave_with_children();
        return;
    }
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DBEC..0x01DC0F, routine
void CampaignActor::f_01DBEC() {
    if (word(0x80U) != 0U) return;
    if (r32(lng(0xCU) + 0x50U) != 0U) return;
    set(0x1DBBEU);
}

// P1 0x01DC60..0x01DC81, state
void CampaignActor::f_01DC60() {
    refresh();
    f_003094();
    if (!hurt()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1DC82U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DC82..0x01DC95, state
void CampaignActor::f_01DC82() {
    byte(0x5EU) = 1U;
    word(0x72U, 0x14U);
    set(0x1DC96U);
}

// P1 0x01DC96..0x01DC9F, state
void CampaignActor::f_01DC96() {
    byte(0x5EU) = 0U;
    set(0x1DCA0U);
    f_01DCA0();
}

// P1 0x01DCA0..0x01DCCF, state
void CampaignActor::f_01DCA0() {
    refresh();
    f_003094();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) > 0) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    word(0x4EU, 0x64U);
    byte(0x5EU) = 0U;
    set(0x1DC60U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DCD0..0x01DCED, state
void CampaignActor::f_01DCD0() {
    palette(0x325U, 0U);
    anim(0x1FD86U, 0x100U);
    f_01DCEE();
}

// P1 0x01DCEE..0x01DD17, state
void CampaignActor::f_01DCEE() {
    const auto a1 = lng(0xCU);
    byte(0x86U) = u8(heading(u16(r16(a1 + 0x28U) - 0xCU - word(0x28U)), u16(r16(a1 + 0x2CU) - 0x18U - word(0x2CU))));
    f_01DD22();
}

// P1 0x01DD18..0x01DD21, state
void CampaignActor::f_01DD18() {
    byte(0x86U) = u8(rng());
    f_01DD22();
}

// P1 0x01DD22..0x01DD79, routine
void CampaignActor::f_01DD22() {
    const auto d0 = u32(rng());
    const auto got = polar(d0 + 0x18000U, byte(0x86U));
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    if (s32(lng(0x30U)) >= 0) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    word(0x72U, (u8(rng()) & 3U) + 1U);
    set(0x1DD7AU);
    f_01DD7A();
}

// P1 0x01DD7A..0x01DDD9, state
void CampaignActor::f_01DD7A() {
    f_01ED08();
    refresh();
    f_003094();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) {
        if ((u8(rng()) & 3U) != 0U) {
            set(0x1DD18U);
        } else {
            set(0x1DCEEU);
        }
    }
    if (r8(lng(0xCU) + 0x5EU) != 0U) set(0x1DDDAU);
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DDDA..0x01DE3F, state
void CampaignActor::f_01DDDA() {
    const auto a1 = lng(0xCU);
    byte(0x86U) = u8(heading(u16(word(0x28U) + 0xCU - r16(a1 + 0x28U)), u16(word(0x2CU) + 0x18U - r16(a1 + 0x2CU))));
    const auto got = polar(0x30000U, byte(0x86U));
    const auto d0 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0);
    lng(0x34U, d1);
    if (s32(lng(0x30U)) >= 0) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    word(0x72U, 4U);
    set(0x1DE40U);
    f_01DE40();
}

// P1 0x01DE40..0x01DE6F, state
void CampaignActor::f_01DE40() {
    f_01ED08();
    refresh();
    f_003094();
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x1DCEEU);
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DE94..0x01DEC5, state
void CampaignActor::f_01DE94() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDEE();
    f_01EE74();
    word(0x80U, 0U);
    anim(0x1FDA2U, 0x100U);
    set(0x1DEC6U);
    f_01DEC6();
}

// P1 0x01DEC6..0x01DEFB, state
void CampaignActor::f_01DEC6() {
    if (f_01EE02()) {
        anim(0x1FDE4U, 0x100U);
        set(0x1DEFCU);
    }
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DEFC..0x01DF49, state
void CampaignActor::f_01DEFC() {
    if (word(0x80U) == 0U) {
        f_01DF4A();
        return;
    }
    const auto a0 = u32(spawn(0x1DF62U, 0x1DU).a0);
    place(a0, 0U, 0x20U);
    w16(a0 + 0x6CU, !bit(0x13U, 0U) ? 0U : 1U);
    w16(a0 + 0x6EU, 0x300U);
    w16(a0 + 0x70U, word(0x70U));
    set(0x1DF4AU);
    f_01DF4A();
}

// P1 0x01DF4A..0x01DF61, state
void CampaignActor::f_01DF4A() {
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DF62..0x01DF99, state
void CampaignActor::f_01DF62() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    f_01EDB4();
    f_01EDD2();
    lng(0x30U, 0U - lng(0x30U));
    word(0x84U, 0x10U);
    f_01EE74();
    anim(0x1FE76U, 0x100U);
    set(0x1DF9AU);
    f_01DF9A();
}

// P1 0x01DF9A..0x01DFC1, state
void CampaignActor::f_01DF9A() {
    f_01ED36();
    lng(0x34U, lng(0x34U) + (u32(sword(0x84U)) << 8));
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01DFC2..0x01DFFB, state
void CampaignActor::f_01DFC2() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDD2();
    palette(0x328U, 0U);
    anim(0x1FE82U, 0x100U);
    set(0x1DFFCU);
}

// P1 0x01DFFC..0x01E017, state
void CampaignActor::f_01DFFC() {
    f_01ED7C();
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E018..0x01E04F, state
void CampaignActor::f_01E018() {
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    f_01EDB4();
    f_01EDD2();
    palette(0x2F8U, 0U);
    anim(0x1FF10U, 0x100U);
    set(0x1E050U);
    f_01E050();
}

// P1 0x01E050..0x01E07F, state
void CampaignActor::f_01E050() {
    word(0x84U, 0xEU);
    word(0x72U, 8U);
    const auto d0 = u16(random(8U));
    word(0x72U, word(0x72U) + d0);
    anim(0x1FF10U, 0x100U);
    set(0x1E080U);
    f_01E080();
}

// P1 0x01E080..0x01E0C1, state
void CampaignActor::f_01E080() {
    refresh();
    f_003094();
    f_01ED36();
    tick();
    if (sword(0x40U) >= 0x1D0) {
        set(0x1E0C2U);
        return;
    }
    word(0x72U, word(0x72U) - 1U);
    if (word(0x72U) != 0U) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1E0C2U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E0C2..0x01E0F1, state
void CampaignActor::f_01E0C2() {
    word(0x84U, 0xFFF2U);
    word(0x72U, 8U);
    const auto d0 = u16(random(8U));
    word(0x72U, word(0x72U) + d0);
    anim(0x1FF3EU, 0x100U);
    set(0x1E0F2U);
    f_01E0F2();
}

// P1 0x01E0F2..0x01E133, state
void CampaignActor::f_01E0F2() {
    refresh();
    f_003094();
    f_01ED36();
    tick();
    if (sword(0x40U) < 0x160) {
        set(0x1E050U);
        return;
    }
    word(0x72U, word(0x72U) - 1U);
    if (word(0x72U) != 0U) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1E050U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E14C..0x01E175, state
void CampaignActor::f_01E14C() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDEE();
    palette(0x2F8U, 0U);
    set(0x1E176U);
}

// P1 0x01E176..0x01E18B, state
void CampaignActor::f_01E176() {
    anim(0x1FEE4U, 0x100U);
    set(0x1E18CU);
    f_01E18C();
}

// P1 0x01E18C..0x01E1E5, state
void CampaignActor::f_01E18C() {
    refresh();
    f_003094();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    if (word(0x6EU) == 0U) {
        if (!f_01EEE8(u16(0x60U))) {
            f_01E3FA();
        } else {
            set(0x1E282U);
        }
        f_01ED9C();
        if (gone) return;
        return;
    }
    if (!f_01EE02()) {
        f_01E3FA();
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1E282U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E1E6..0x01E1FB, state
void CampaignActor::f_01E1E6() {
    anim(0x1FEF0U, 0x100U);
    set(0x1E1FCU);
    f_01E1FC();
}

// P1 0x01E1FC..0x01E21B, state
void CampaignActor::f_01E1FC() {
    refresh();
    f_003094();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    f_01E3FA();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E21C..0x01E25B, state
void CampaignActor::f_01E21C() {
    const auto d0 = u32(random(2U));
    word(0x6CU, d0);
    if (u16(d0) != 0U) {
        lng(0x30U, 0x8000U);
    } else {
        lng(0x30U, 0xFFFF8000U);
    }
    f_01EDB4();
    anim(0x1FEB0U, 0x100U);
    set(0x1E25CU);
    f_01E25C();
}

// P1 0x01E25C..0x01E281, state
void CampaignActor::f_01E25C() {
    refresh();
    f_003094();
    f_01ED08();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1E176U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E282..0x01E2B9, state
void CampaignActor::f_01E282() {
    word(0x2CU, word(0x2CU) + 4U);
    word(0x72U, 0x1EU);
    const auto d0 = u16(random(0x10U));
    word(0x72U, word(0x72U) + d0);
    refresh();
    f_003094();
    tick();
    set(0x1E2BAU);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E2BA..0x01E2E9, state
void CampaignActor::f_01E2BA() {
    byte(0x86U) = u8(u8(random(0x20U)) + 0x10U);
    refresh();
    f_003094();
    tick();
    set(0x1E2EAU);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E2EA..0x01E345, state
void CampaignActor::f_01E2EA() {
    const auto d0 = u16(random(0x100U));
    const auto v = u16(d0 + 0x300U);
    word(0x7EU, v);
    const auto got = polar(u32(s16(v)) << 8, byte(0x86U));
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    byte(0x13U) |= 1U;
    anim(0x1FF10U, 0x100U);
    refresh();
    f_003094();
    tick();
    set(0x1E346U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E346..0x01E391, state
void CampaignActor::f_01E346() {
    refresh();
    f_003094();
    f_01ED08();
    tick();
    word(0x72U, word(0x72U) - 1U);
    if (word(0x72U) != 0U) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    lng(0x30U, u32(sword(0x7EU)) << 8);
    lng(0x34U, 0U);
    set(0x1E050U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E392..0x01E3B9, state
void CampaignActor::f_01E392() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDD2();
    palette(0x2F8U, 0U);
    set(0x1E3BAU);
    f_01E3BA();
}

// P1 0x01E3BA..0x01E3CF, state
void CampaignActor::f_01E3BA() {
    anim(0x1FEE4U, 0x100U);
    set(0x1E3D0U);
    f_01E3D0();
}

// P1 0x01E3D0..0x01E3F9, state
void CampaignActor::f_01E3D0() {
    refresh();
    f_003094();
    tick();
    if (!f_01EEE8(u16(0x60U))) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1E282U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E3FA..0x01E413, routine
void CampaignActor::f_01E3FA() {
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 3U);
    const auto v_2 = u16(v + v);
    lng(0U, r32(s16(v_2 + v_2) + 0x1FAC2U));
}

// P1 0x01E448..0x01E47F, state
void CampaignActor::f_01E448() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDD2();
    palette(0x2F9U, 0U);
    anim(0x1FF4AU, 0x100U);
    set(0x1E480U);
    f_01E480();
}

// P1 0x01E480..0x01E49B, state
void CampaignActor::f_01E480() {
    refresh();
    f_003094();
    f_01ED7C();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E49C..0x01E4BF, state
void CampaignActor::f_01E49C() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDD2();
    f_01EEA2();
    f_01E6B4();
    set(0x1E4C0U);
}

// P1 0x01E4C0..0x01E4DB, state
void CampaignActor::f_01E4C0() {
    f_01ED7C();
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E4DC..0x01E4FB, state
void CampaignActor::f_01E4DC() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDD2();
    f_01EEA2();
    set(0x1E4FCU);
}

// P1 0x01E4FC..0x01E511, state
void CampaignActor::f_01E4FC() {
    anim(0x200CAU, 0x100U);
    set(0x1E512U);
    f_01E512();
}

// P1 0x01E512..0x01E56D, state
void CampaignActor::f_01E512() {
    refresh();
    f_003094();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    if (!f_01EEE8(u16(0x60U))) {
        f_01E5E0();
        f_01ED9C();
        if (gone) return;
        return;
    }
    const auto d0 = u8(rng());
    word(0x6EU, 0x200U);
    word(0x6EU, word(0x6EU) + d0);
    word(0x6CU, 1U);
    f_01EDB4();
    f_01EDD2();
    f_01E6B4();
    set(0x1E4C0U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E56E..0x01E583, state
void CampaignActor::f_01E56E() {
    anim(0x200D6U, 0x100U);
    set(0x1E584U);
    f_01E584();
}

// P1 0x01E584..0x01E5A3, state
void CampaignActor::f_01E584() {
    refresh();
    f_003094();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    f_01E5E0();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E5A4..0x01E5B9, state
void CampaignActor::f_01E5A4() {
    anim(0x2008CU, 0x100U);
    set(0x1E5BAU);
    f_01E5BA();
}

// P1 0x01E5BA..0x01E5DF, state
void CampaignActor::f_01E5BA() {
    refresh();
    f_003094();
    f_01ED7C();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1E4FCU);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E5E0..0x01E5F9, routine
void CampaignActor::f_01E5E0() {
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 3U);
    const auto v_2 = u16(v + v);
    lng(0U, r32(s16(v_2 + v_2) + 0x1FAD2U));
}

// P1 0x01E624..0x01E653, state
void CampaignActor::f_01E624() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDD2();
    f_01EEA2();
    anim(0x2008CU, 0x100U);
    set(0x1E654U);
}

// P1 0x01E654..0x01E6B3, state
void CampaignActor::f_01E654() {
    f_01ED7C();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    if (!f_01EEE8(u16(0x60U))) {
        anim(0x2008CU, 0x100U);
        f_01ED9C();
        if (gone) return;
        return;
    }
    const auto d0 = u8(rng());
    word(0x6EU, 0x200U);
    word(0x6EU, word(0x6EU) + (d0 & 0xF0U));
    word(0x6CU, 1U);
    f_01EDB4();
    f_01EDD2();
    f_01E6B4();
    set(0x1E4C0U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E6B4..0x01E6D9, routine
void CampaignActor::f_01E6B4() {
    const auto v = u16((u32(sword(0x6EU)) >> 8) & 7U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x1FF64U), 0x100U);
}

// P1 0x01E6DA..0x01E711, state
void CampaignActor::f_01E6DA() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDEE();
    palette(0x2FDU, 0U);
    anim(0x20122U, 0x100U);
    set(0x1E712U);
    f_01E712();
}

// P1 0x01E712..0x01E72F, state
void CampaignActor::f_01E712() {
    if (!f_01EE02()) {
        f_01E730();
        return;
    }
    anim(0x2012EU, 0x100U);
    set(0x1E730U);
    f_01E730();
}

// P1 0x01E730..0x01E747, state
void CampaignActor::f_01E730() {
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E772..0x01E7AF, state
void CampaignActor::f_01E772() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    f_01EDB4();
    f_01EDD2();
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    palette(0x2FEU, 0U);
    anim(0x2013AU, 0x100U);
    set(0x1E7B0U);
    f_01E7B0();
}

// P1 0x01E7B0..0x01E7F1, state
void CampaignActor::f_01E7B0() {
    refresh();
    f_003094();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    if (word(0x6CU) != 0U) {
        word(0x28U, word(0x28U) + 0x48U);
    } else {
        word(0x28U, word(0x28U) - 0x48U);
    }
    word(0x72U, word(0x70U));
    set(0x1E7F2U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E7F2..0x01E825, state
void CampaignActor::f_01E7F2() {
    const auto v = u32(word(0x72U));
    word(0x72U, v - 1U);
    if (u16(v) == 1U) {
        anim(0x2013AU, 0x100U);
        set(0x1E7B0U);
    }
    refresh();
    f_003094();
    f_01ED08();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E826..0x01E879, state
void CampaignActor::f_01E826() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    f_01EDB4();
    f_01EDEE();
    palette(0x324U, 0U);
    anim(0x201C4U, 0x100U);
    set(0x1E87AU);
    refresh();
    f_003094();
    if (!f_01EE02()) return;
    set(0x1E87AU);
}

// P1 0x01E87A..0x01E89B, state
void CampaignActor::f_01E87A() {
    refresh();
    f_003094();
    if (tick()) {
        leave_with_children();
        return;
    }
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E89C..0x01E8CD, state
void CampaignActor::f_01E89C() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    f_01EDB4();
    f_01EDD2();
    lng(0x30U, u32(s32(lng(0x30U)) >> 1));
    palette(0x325U, 0U);
    lng(0x78U, lng(0x30U));
    f_01E8CE();
}

// P1 0x01E8CE..0x01E905, state
void CampaignActor::f_01E8CE() {
    anim(0x2023EU, 0x100U);
    f_01EDB4();
    lng(0x30U, 0U);
    if (word(0x6CU) != 0U) {
        word(0x82U, 8U);
        set(0x1E906U);
        f_01E906();
        return;
    }
    word(0x82U, 0xFFF8U);
    set(0x1E906U);
    f_01E906();
}

// P1 0x01E906..0x01E95B, state
void CampaignActor::f_01E906() {
    f_01ED7C();
    refresh();
    f_003094();
    lng(0x30U, lng(0x30U) + (u32(sword(0x82U)) << 8));
    const auto d0 = lng(0x30U);
    if (word(0x6CU) != 0U) {
        if (s32(d0) >= s32(lng(0x78U))) set(0x1E95CU);
    } else {
        if (s32(d0) <= s32(lng(0x78U))) set(0x1E95CU);
    }
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E95C..0x01E96F, state
void CampaignActor::f_01E95C() {
    const auto d0 = u8(rng());
    word(0x72U, word(0x72U) + (d0 & 7U));
    set(0x1E970U);
    f_01E970();
}

// P1 0x01E970..0x01E99F, state
void CampaignActor::f_01E970() {
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x1E9A0U);
    f_01ED7C();
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01E9A0..0x01E9CB, state
void CampaignActor::f_01E9A0() {
    word(0x72U, (u8(rng()) & 7U) + 0xCU);
    word(0x82U, 0U - word(0x82U));
    anim(0x20258U, 0x100U);
    set(0x1E9CCU);
    f_01E9CC();
}

// P1 0x01E9CC..0x01EA39, state
void CampaignActor::f_01E9CC() {
    f_01ED7C();
    refresh();
    f_003094();
    lng(0x30U, lng(0x30U) + (u32(sword(0x82U)) << 8));
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x1EA3AU);
    if (word(0x6CU) != 0U) {
        if (s32(lng(0x30U)) <= 0) set(0x1EA3AU);
    } else {
        if (s32(lng(0x30U)) >= 0) set(0x1EA3AU);
    }
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01EA3A..0x01EA4F, state
void CampaignActor::f_01EA3A() {
    anim(0x20264U, 0x100U);
    set(0x1EA50U);
    f_01EA50();
}

// P1 0x01EA50..0x01EA7B, state
void CampaignActor::f_01EA50() {
    refresh();
    f_003094();
    if (!tick()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    lng(0x78U, 0U - lng(0x78U));
    word(0x6CU, word(0x6CU) ^ 1U);
    set(0x1E8CEU);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01EA7C..0x01EA9D, state
void CampaignActor::f_01EA7C() {
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    f_01EDB4();
    f_01EDD2();
    palette(0x32AU, 0U);
    f_01EA9E();
}

// P1 0x01EA9E..0x01EACD, state
void CampaignActor::f_01EA9E() {
    word(0x84U, 4U);
    word(0x72U, 6U);
    const auto d0 = u8(rng());
    word(0x72U, word(0x72U) + (d0 & 7U));
    anim(0x202ACU, 0x100U);
    set(0x1EACEU);
    f_01EACE();
}

// P1 0x01EACE..0x01EB0F, state
void CampaignActor::f_01EACE() {
    refresh();
    f_003094();
    f_01ED36();
    tick();
    if (sword(0x40U) >= 0x1D0) {
        set(0x1EB10U);
        return;
    }
    word(0x72U, word(0x72U) - 1U);
    if (word(0x72U) != 0U) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1EB10U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01EB10..0x01EB3F, state
void CampaignActor::f_01EB10() {
    word(0x84U, 0xFFFCU);
    word(0x72U, 6U);
    const auto d0 = u8(rng());
    word(0x72U, word(0x72U) + (d0 & 7U));
    anim(0x202ACU, 0x100U);
    set(0x1EB40U);
    f_01EB40();
}

// P1 0x01EB40..0x01EB81, state
void CampaignActor::f_01EB40() {
    refresh();
    f_003094();
    f_01ED36();
    tick();
    if (sword(0x40U) < 0x160) {
        set(0x1EA9EU);
        return;
    }
    word(0x72U, word(0x72U) - 1U);
    if (word(0x72U) != 0U) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    set(0x1EA9EU);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01EB82..0x01EBDB, state
void CampaignActor::f_01EB82() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    f_01EDD2();
    lng(0x34U, 0xFFFD0000U);
    word(0x84U, 0x10U);
    palette(0x324U, 0U);
    anim(0x202E6U, 0x100U);
    word(0x72U, (u8(rng()) & 0xFU) + 0xCU);
    set(0x1EBDCU);
}

// P1 0x01EBDC..0x01EC1D, state
void CampaignActor::f_01EBDC() {
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x1EC1EU);
    if (s32(lng(0x34U)) >= 0x4000) set(0x1EC1EU);
    f_01ED36();
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01EC1E..0x01EC57, state
void CampaignActor::f_01EC1E() {
    lng(0x34U, 0U - ((u16(rng()) & 0x3FFFU) + 0x4000U));
    word(0x84U, 4U);
    word(0x72U, 0xBU);
    anim(0x202F2U, 0x100U);
    set(0x1EC58U);
    f_01EC58();
}

// P1 0x01EC58..0x01EC87, state
void CampaignActor::f_01EC58() {
    word(0x72U, word(0x72U) - 1U);
    if (sword(0x72U) <= 0) set(0x1EC88U);
    f_01ED36();
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01EC88..0x01EC9D, state
void CampaignActor::f_01EC88() {
    anim(0x202FEU, 0x100U);
    set(0x1EC9EU);
    f_01EC9E();
}

// P1 0x01EC9E..0x01ECB9, state
void CampaignActor::f_01EC9E() {
    f_01ED08();
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01ECBA..0x01ECEF, state
void CampaignActor::f_01ECBA() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_01EDB4();
    palette(0x32AU, 0U);
    anim(0x2030AU, 0x100U);
    set(0x1ECF0U);
}

// P1 0x01ECF0..0x01ED07, state
void CampaignActor::f_01ECF0() {
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x01ED08..0x01ED35, routine
void CampaignActor::f_01ED08() {
    if (lng(0x30U) != 0U) lng(0x28U, lng(0x28U) + lng(0x30U));
    if (lng(0x34U) == 0U) return;
    lng(0x2CU, lng(0x2CU) + lng(0x34U));
}

// P1 0x01ED36..0x01ED7B, routine
void CampaignActor::f_01ED36() {
    if (lng(0x30U) != 0U) lng(0x28U, lng(0x28U) + lng(0x30U));
    if (lng(0x34U) != 0U) lng(0x2CU, lng(0x2CU) + lng(0x34U));
    lng(0x30U, lng(0x30U) + (u32(sword(0x82U)) << 8));
    lng(0x34U, lng(0x34U) + (u32(sword(0x84U)) << 8));
}

// P1 0x01ED7C..0x01ED8B, routine
void CampaignActor::f_01ED7C() {
    lng(0x28U, lng(0x28U) + lng(0x30U));
}

// P1 0x01ED9C..0x01EDB3, routine
void CampaignActor::f_01ED9C() {
    if (!offscreen(0x1FABAU)) return;
    leave_with_children();
}

// P1 0x01EDB4..0x01EDD1, routine
void CampaignActor::f_01EDB4() {
    if (!bit(0x6DU, 0U)) {
        byte(0x13U) &= 0xFEU;
        return;
    }
    byte(0x13U) |= 1U;
}

// P1 0x01EDD2..0x01EDED, routine
void CampaignActor::f_01EDD2() {
    lng(0x30U, u32(sword(0x6EU)) << 8);
    if (bit(0x13U, 0U)) return;
    lng(0x30U, 0U - lng(0x30U));
}

// P1 0x01EDEE..0x01EE01, routine
void CampaignActor::f_01EDEE() {
    const auto v = word(0x6EU);
    lng(0x74U, r32(0x10E7A0U));
    lng(0x74U, lng(0x74U) + (u32(s16(v)) << 8));
}

// P1 0x01EE02..0x01EE2D, routine
bool CampaignActor::f_01EE02() {
    return word(0x6EU) != 0U ? (r32(0x10E7A0U) < lng(0x74U) ? false : true) : false;
}

// P1 0x01EE2E..0x01EE73, routine
void CampaignActor::f_01EE2E() {
    const auto v = u32(word(0x70U));
    if (u16(v) == 1U) {
        palette(0x2F6U, 0U);
        return;
    }
    if (u16(v) != 2U) {
        palette(0x34AU, 0U);
        return;
    }
    palette(0x33DU, 0U);
}

// P1 0x01EE74..0x01EEA1, routine
void CampaignActor::f_01EE74() {
    if (u8(word(0x70U)) != 1U) {
        palette(0x349U, 0U);
        return;
    }
    palette(0x2F7U, 0U);
}

// P1 0x01EEA2..0x01EEE7, routine
void CampaignActor::f_01EEA2() {
    const auto v = u32(word(0x70U));
    if (u16(v) == 1U) {
        palette(0x2FBU, 0U);
        return;
    }
    if (u16(v) != 2U) {
        palette(0x2FAU, 0U);
        return;
    }
    palette(0x2FCU, 0U);
}

// P1 0x01EEE8..0x01EF1B, routine
bool CampaignActor::f_01EEE8(u16 d0) {
    if (s16(word(0x3CU) - r16(0x1014D0U)) < s16(d0) || s16(word(0x3CU) - r16(0x101578U)) < s16(d0)) return true;
    return false;
}

// P1 0x01EF1C..0x01EFBB, state
void CampaignActor::f_01EF1C() {
    snap_to_floor();
    release_palettes();
    palette(0x13AU, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    anim(0x20388U, 0x100U);
    word(0x7AU, 0x10U);
    spawn(0x1EFEAU, 0x1DU);
    w16(u32(spawn(0x1F030U, 0x1DU).a0) + 0x7CU, 0U);
    w16(u32(spawn(0x1F030U, 0x1DU).a0) + 0x7CU, 1U);
    w16(u32(spawn(0x1F030U, 0x1DU).a0) + 0x7CU, 2U);
    f_09B664(0x20344U);
    set(0x1EFBCU);
    f_01EFBC();
}

// P1 0x01EFBC..0x01EFE9, state
void CampaignActor::f_01EFBC() {
    refresh();
    f_003094();
    tick();
    if (word(0x7AU) != 0U) {
        word(0x7AU, word(0x7AU) - 1U);
        f_01ED9C();
        if (gone) return;
        return;
    }
    word(0x7AU, 0x20U);
    f_01ED9C();
    if (gone) return;
}

// P1 0x01EFEA..0x01F02F, state
void CampaignActor::f_01EFEA() {
    release_palettes();
    palette(0x13AU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x20394U, 0x100U);
    word(0x7CU, 1U);
    f_003076(u16(0U), u16(0U));
    set(0x1EFBCU);
    f_01EFBC();
}

// P1 0x01F030..0x01F05F, state
void CampaignActor::f_01F030() {
    const auto v = u16(word(0x7CU) << 2);
    f_003076(r16(s16(v) + 0x20326U), r16(s16(v) + 0x20328U));
    word(0x7AU, 0U);
    byte(0x5EU) = 0U;
    lng(0x50U, 0x20368U);
    set(0x1F060U);
    f_01F060();
}

// P1 0x01F060..0x01F0F9, state
void CampaignActor::f_01F060() {
    refresh();
    if (hurt()) {
        if (u16(word(0x7CU) << 3) == r16(lng(0xCU) + 0x7AU)) {
            const auto a0 = u32(spawn(0x1F174U, 0x1DU).a0);
            const auto d0 = u8(rng());
            place(a0, u16((d0 & 7U) - 4U), 0U);
        }
        byte(0x58U) = 0U;
    }
    if (word(0x7AU) != 0U) {
        word(0x7AU, word(0x7AU) - 1U);
        f_01ED9C();
        if (gone) return;
        return;
    }
    if (f_01F0FA()) {
        const auto a0_2 = u32(spawn(0x1F174U, 0x1DU).a0);
        const auto d0_2 = u8(rng());
        place(a0_2, u16((d0_2 & 7U) - 4U), 0U);
        word(0x7AU, 0x20U);
    }
    f_01ED9C();
    if (gone) return;
}

// P1 0x01F0FA..0x01F173, routine
bool CampaignActor::f_01F0FA() {
    if (f_0037D2(u8(0U), 0x20374U)) {
        if (f_003282(u8(0U)).carry) {
            if (f_0D4320(u8(0U)).d0 == 0U) return true;
        }
    }
    if (!f_0037D2(u8(1U), 0x20374U)) return false;
    if (!f_003282(u8(1U)).carry) return false;
    if (f_0D4320(u8(0U)).d0 != 0U) return false;
    return true;
}

// P1 0x01F174..0x01F1C9, state
void CampaignActor::f_01F174() {
    release_palettes();
    palette(0x20BU, 0U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    anim(0x74CEU, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0xFFFFA000U);
    byte(0x13U) |= 0x20U;
    byte(0x5FU) = 0U;
    word(0x7AU, 0x10U);
    set(0x1F1CAU);
    f_01F1CA();
}

// P1 0x01F1CA..0x01F1E5, state
void CampaignActor::f_01F1CA() {
    advance();
    if (tick()) {
        leave();
        return;
    }
    f_01ED9C();
    if (gone) return;
}

// P1 0x01F1E6..0x01F243, state
void CampaignActor::f_01F1E6() {
    release_palettes();
    palette(0x20BU, 0U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 0x7FU);
    const u32 d0_2 = u32(s16((v & 1U) == 0U ? v : 0U - v)) << 8;
    lng(0x30U, d0_2);
    lng(0x34U, lng(0x34U) - (d0_2 & 0x7FFFU));
    anim(0x74CEU, 0x100U);
    set(0x1F1CAU);
    f_01F1CA();
}

// P1 0x01F244..0x01F29B, state
void CampaignActor::f_01F244() {
    release_palettes();
    palette(0x16BU, 0U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    if (r16(0x6CU) != 0U) {
        anim(0x203BEU, 0x100U);
    } else {
        anim(0x203ACU, 0x100U);
    }
    word(0x4EU, 1U);
    set(0x1F29CU);
    f_01F29C();
}

// P1 0x01F29C..0x01F2E1, state
void CampaignActor::f_01F29C() {
    refresh();
    tick();
    if (!hurt()) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_01ED9C();
        if (gone) return;
        return;
    }
    sound(0x10A6U);
    emitter(0x20332U);
    leave();
}

// P1 0x01F2E2..0x01F329, state
void CampaignActor::f_01F2E2() {
    snap_to_floor();
    release_palettes();
    palette(0x13BU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x203A0U, 0x100U);
    f_09B664(0x20358U);
    set(0x1F32AU);
    f_01F32A();
}

// P1 0x01F32A..0x01F341, state
void CampaignActor::f_01F32A() {
    refresh();
    f_003094();
    tick();
    f_01ED9C();
    if (gone) return;
}

// P1 0x040CE0..0x040CED, state
void CampaignActor::f_040CE0() {
    f_04229A();
    byte(0x96U) &= 0x7FU;
    f_040D34();
}

// P1 0x040CEE..0x040CFB, state
void CampaignActor::f_040CEE() {
    f_04229A();
    byte(0x96U) |= 0x80U;
    f_040D34();
}

// P1 0x040CFC..0x040D0F, state
void CampaignActor::f_040CFC() {
    f_04229A();
    byte(0x96U) &= 0x7FU;
    byte(0x96U) |= 0x40U;
    f_040D34();
}

// P1 0x040D10..0x040D21, state
void CampaignActor::f_040D10() {
    f_04234C();
    byte(0x96U) &= 0x7FU;
    f_04277C();
    f_040D34();
}

// P1 0x040D22..0x040D33, state
void CampaignActor::f_040D22() {
    f_04234C();
    byte(0x96U) |= 0x80U;
    f_04277C();
    f_040D34();
}

// P1 0x040D34..0x040DB1, routine
void CampaignActor::f_040D34() {
    snap_to_floor();
    refresh();
    water_wake(2U);
    f_0423C6();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    lng(0x50U, 0x429F2U);
    const auto d0 = u16(difficulty(bit(0x94U, 7U) ? 0xF886AU : 0xF87BCU));
    if (s16(d0) <= 5) byte(0x96U) |= 1U;
    word(0x86U, d0);
    f_042814();
    lng(0x6CU, f_003400().a0);
    if (f_003704()) {
        anim(0x42A5EU, 0x100U);
        set(0x40FAEU);
        f_040FAE();
        return;
    }
    if (!bit(0x94U, 3U)) {
        f_040DB2();
        return;
    }
    const auto d0_2 = u16(difficulty(bit(0x94U, 7U) ? 0xF8834U : 0xF8768U));
    const u32 d0_3 = u32(s16(d0_2)) << 8;
    lng(0x60U, bit(0x13U, 0U) ? d0_3 : 0U - d0_3);
    anim(0x42B3AU, 0x100U);
    set(0x41836U);
    f_041836();
}

// P1 0x040DB2..0x040DED, routine
void CampaignActor::f_040DB2() {
    byte(0x95U) |= 2U;
    f_042814();
    lng(0x60U, bit(0x95U, 0U) ? 0x8000U : 0xFFFF8000U);
    byte(0x90U) = 0xFU;
    anim(0x42AF8U, 0x100U);
    set(0x40DEEU);
    f_040DEE();
}

// P1 0x040DEE..0x040E49, state
void CampaignActor::f_040DEE() {
    stand();
    if (f_0424DC()) {
        if (f_042578()) {
            set(0x416C4U);
        } else {
            byte(0x95U) = u8(byte(0x95U) ^ 1U);
            byte(0x90U) = 0xFU;
            lng(0x60U, 0U - lng(0x60U));
        }
    }
    f_0423AA();
    byte(0x90U) = u8(byte(0x90U) - 1U);
    if (s8(byte(0x90U)) > 0) {
        tick();
        f_040EC4();
        return;
    }
    byte(0x95U) = u8(byte(0x95U) ^ 1U);
    byte(0x90U) = 0xFU;
    lng(0x60U, 0U - lng(0x60U));
    tick();
    f_040EC4();
}

// P1 0x040E4A..0x040EB7, state
void CampaignActor::f_040E4A() {
    if (f_0426F6()) {
        f_04158C();
        return;
    }
    if (f_04272A()) {
        f_0414CC();
        return;
    }
    if (!bit(0x94U, 7U)) {
        f_040DB2();
        return;
    }
    byte(0x95U) &= 0xFDU;
    f_042814();
    const auto d0 = u16(difficulty(bit(0x94U, 7U) ? 0xF8834U : 0xF8768U));
    const u32 d0_2 = u32(s16(d0)) << 8;
    lng(0x60U, bit(0x13U, 0U) ? d0_2 : 0U - d0_2);
    anim(0x42A5EU, 0x100U);
    set(0x40EB8U);
    f_040EB8();
}

// P1 0x040EB8..0x040EC3, state
void CampaignActor::f_040EB8() {
    stand();
    tick();
    f_040EC4();
}

// P1 0x040EC4..0x040F97, routine
void CampaignActor::f_040EC4() {
    if (!f_003400().carry) {
        if (!f_04249E()) {
            if (!f_0424DC()) {
                if (f_04269E()) set(0x4119CU);
                if (f_042538()) set(0x416BAU);
                if (s8(byte(0x8EU)) >= 0) {
                    byte(0x8EU) = u8(byte(0x8EU) - 1U);
                } else {
                    if (f_042632()) set(0x40FCEU);
                }
                if (f_042662()) {
                    set(0x41258U);
                    if (bit(0x96U, 6U)) {
                        byte(0x96U) |= 0x80U;
                        f_042814();
                        set(0x40FCEU);
                    }
                }
            } else {
                if (f_042578()) set(0x416C4U);
            }
        } else {
            set(0x41462U);
        }
        if (f_04272A()) set(0x414CCU);
        if (f_0426F6()) set(0x4158CU);
    }
    if (f_0425EA()) set(0x41498U);
    if (!f_0425AA()) {
        f_041BE8();
        return;
    }
    set(0x410E6U);
    f_041BE8();
}

// P1 0x040FAE..0x040FCD, state
void CampaignActor::f_040FAE() {
    stand();
    tick();
    if (f_003704()) {
        f_041BE8();
        return;
    }
    set(0x40E4AU);
    f_041BE8();
}

// P1 0x040FCE..0x041047, state
void CampaignActor::f_040FCE() {
    f_042814();
    const auto d0 = u16(difficulty(bit(0x94U, 7U) ? 0xF8834U : 0xF8768U));
    const u32 d0_2 = u32(s16(d0)) << 8;
    lng(0x60U, bit(0x13U, 0U) ? d0_2 : 0U - d0_2);
    stand();
    if (f_0424DC()) {
        f_040E4A();
        return;
    }
    if (bit(0x95U, 1U)) {
        anim(0x42B44U, 0x100U);
        set(0x41048U);
        f_041048();
        return;
    }
    anim(0x42B3AU, 0x100U);
    set(0x41048U);
    f_041048();
}

// P1 0x041048..0x0410E5, state
void CampaignActor::f_041048() {
    f_0423AA();
    tick();
    f_04288E();
    if (f_04261C()) set(0x4140AU);
    if (f_003400().carry) {
        set(0x4140AU);
        f_041BE8();
        return;
    }
    if (f_0426F6()) set(0x4158CU);
    if (f_04272A()) set(0x4140AU);
    if (f_04249E()) {
        set(0x4140AU);
        f_041BE8();
        return;
    }
    if (f_0424DC()) {
        set(0x4140AU);
        if (f_042578()) set(0x416C4U);
        f_041BE8();
        return;
    }
    if (f_042538()) set(0x416BAU);
    if (f_042632()) {
        f_041BE8();
        return;
    }
    set(0x4140AU);
    f_041BE8();
}

// P1 0x0410E6..0x041159, state
void CampaignActor::f_0410E6() {
    const auto d0 = u16(difficulty(bit(0x94U, 7U) ? 0xF8834U : 0xF8768U));
    const u32 d0_2 = u32(s16(d0)) << 8;
    const u32 d0_3 = bit(0x13U, 0U) ? d0_2 : 0U - d0_2;
    lng(0x60U, !bit(0x94U, 4U) ? d0_3 : d0_3 + d0_3);
    if (bit(0x95U, 1U)) {
        anim(0x42B44U, 0x100U);
        set(0x4115AU);
        f_04115A();
        return;
    }
    anim(0x42B3AU, 0x100U);
    set(0x4115AU);
    f_04115A();
}

// P1 0x04115A..0x04119B, state
void CampaignActor::f_04115A() {
    f_0423AA();
    tick();
    if (f_0424DC()) set(0x416C4U);
    if (!f_0425AA()) {
        byte(0x94U) |= 0x20U;
        set(0x4140AU);
        f_041BE8();
        return;
    }
    if (!f_04261C()) {
        f_041BE8();
        return;
    }
    set(0x4140AU);
    f_041BE8();
}

// P1 0x04119C..0x041219, state
void CampaignActor::f_04119C() {
    if (sword(0x3CU) <= 0xA0) {
        if (!bit(0x13U, 0U)) {
            f_041462();
            return;
        }
    } else if (bit(0x13U, 0U)) {
        f_041462();
        return;
    }
    const auto d0 = u16(difficulty(bit(0x94U, 7U) ? 0xF8834U : 0xF8768U));
    const u32 d0_2 = (u32(s16(d0)) << 1) << 8;
    lng(0x60U, bit(0x13U, 0U) ? d0_2 : 0U - d0_2);
    const auto d0_3 = u8(rng());
    byte(0x8FU) = u8((d0_3 & 7U) + 8U);
    anim(0x42B3AU, 0x100U);
    set(0x4121AU);
    f_04121A();
}

// P1 0x04121A..0x041257, state
void CampaignActor::f_04121A() {
    f_0423AA();
    tick();
    if (f_0424DC()) set(0x416C4U);
    if (f_04261C()) set(0x4140AU);
    byte(0x8FU) = u8(byte(0x8FU) - 1U);
    if (s8(byte(0x8FU)) > 0) {
        f_041BE8();
        return;
    }
    set(0x4140AU);
    f_041BE8();
}

// P1 0x041258..0x0412E5, state
void CampaignActor::f_041258() {
    if (f_0426C8()) {
        lng(0x34U, 0xB3333U);
        lng(0x70U, 0xFFFEE148U);
        if (bit(0x13U, 0U)) {
            lng(0x30U, 0x4CCCCU);
        } else {
            lng(0x30U, 0xFFFB3334U);
        }
        anim(0x42BE6U, 0x100U);
        set(0x412E6U);
        f_0412E6();
        return;
    }
    lng(0x34U, 0xAAAAAU);
    lng(0x70U, 0xFFFE38E4U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0xFFFAAAABU);
    } else {
        lng(0x30U, 0x55555U);
    }
    anim(0x42BC2U, 0x100U);
    set(0x412E6U);
    f_0412E6();
}

// P1 0x0412E6..0x04130D, state
void CampaignActor::f_0412E6() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    tick();
    if (!bit(0x13U, 6U)) {
        f_041C16();
        return;
    }
    set(0x413B6U);
    f_041C16();
}

// P1 0x04130E..0x041399, state
void CampaignActor::f_04130E() {
    if (sword(0x3CU) <= 0xA0) {
        if (bit(0x13U, 0U)) {
            f_041462();
            return;
        }
    } else if (!bit(0x13U, 0U)) {
        f_041462();
        return;
    }
    const auto d0 = u16(difficulty(bit(0x94U, 7U) ? 0xF8834U : 0xF8768U));
    const u32 d0_2 = (u32(s16(d0)) << 1) << 8;
    lng(0x60U, bit(0x13U, 0U) ? d0_2 : 0U - d0_2);
    if (bit(0x95U, 1U)) {
        anim(0x42B44U, 0x100U);
        set(0x4139AU);
        f_04139A();
        return;
    }
    anim(0x42B3AU, 0x100U);
    set(0x4139AU);
    f_04139A();
}

// P1 0x04139A..0x0413B5, state
void CampaignActor::f_04139A() {
    f_0423AA();
    tick();
    if (!f_0424DC()) {
        f_041C06();
        return;
    }
    set(0x416C4U);
    f_041C06();
}

// P1 0x0413B6..0x0413EF, state
void CampaignActor::f_0413B6() {
    if (!bit(0x96U, 1U)) {
        anim(0x43070U, 0x100U);
        set(0x413F0U);
        f_0413F0();
        return;
    }
    byte(0x96U) &= 0xFDU;
    anim(0x43086U, 0x100U);
    set(0x413F0U);
    f_0413F0();
}

// P1 0x0413F0..0x041409, state
void CampaignActor::f_0413F0() {
    stand();
    if (!tick()) {
        f_041C16();
        return;
    }
    set(0x40E4AU);
    f_041C16();
}

// P1 0x04140A..0x041439, state
void CampaignActor::f_04140A() {
    if (bit(0x96U, 0U)) {
        byte(0x96U) &= 0xFEU;
        f_040E4A();
        return;
    }
    byte(0x8EU) = 0xFU;
    anim(0x42C7AU, 0x100U);
    set(0x4143AU);
    f_04143A();
}

// P1 0x04143A..0x041461, state
void CampaignActor::f_04143A() {
    stand();
    if (!tick()) {
        f_041C16();
        return;
    }
    set(0x40E4AU);
    if (!f_04249E()) {
        f_041C16();
        return;
    }
    set(0x41462U);
    f_041C16();
}

// P1 0x041462..0x04147D, state
void CampaignActor::f_041462() {
    byte(0x91U) = 6U;
    anim(0x42AC8U, 0x100U);
    set(0x4147EU);
    f_04147E();
}

// P1 0x04147E..0x041497, state
void CampaignActor::f_04147E() {
    stand();
    if (!tick()) {
        f_041C16();
        return;
    }
    set(0x40E4AU);
    f_041C16();
}

// P1 0x041498..0x0414CB, state
void CampaignActor::f_041498() {
    word(0x86U, 0x7FFFU);
    byte(0x94U) &= 0xDFU;
    byte(0x94U) &= 0xBFU;
    byte(0x94U) |= 0x10U;
    word(0x7CU, bit(0x13U, 0U) ? 0xFF00U : 0x200U);
    f_041462();
}

// P1 0x0414CC..0x04151B, state
void CampaignActor::f_0414CC() {
    if (bit(0x94U, 7U)) {
        if (byte(0x93U) == 0U) {
            f_041498();
            return;
        }
        byte(0x93U) = u8(byte(0x93U) - 1U);
    }
    f_0427F4();
    f_042792();
    if (bit(0x95U, 1U)) {
        anim(0x42D82U, 0x100U);
        set(0x4151CU);
        f_04151C();
        return;
    }
    anim(0x42D82U, 0x100U);
    set(0x4151CU);
    f_04151C();
}

// P1 0x04151C..0x04158B, state
void CampaignActor::f_04151C() {
    if (bit(0x13U, 6U)) {
        stand();
    } else {
        fall_surface();
    }
    if (!tick()) {
        f_041C16();
        return;
    }
    f_042814();
    word(0x86U, u16(difficulty(bit(0x94U, 7U) ? 0xF8858U : 0xF87AAU)));
    lng(0x6CU, f_0034B0().a0);
    set(0x40E4AU);
    if (bit(0x13U, 6U)) {
        f_041C16();
        return;
    }
    set(0x417B6U);
    f_041C16();
}

// P1 0x04158C..0x0415FD, state
void CampaignActor::f_04158C() {
    if (bit(0x94U, 7U)) {
        if (byte(0x93U) == 0U) {
            f_041498();
            return;
        }
        byte(0x93U) = u8(byte(0x93U) - 1U);
    }
    f_0427F4();
    word(0x86U, u16(difficulty(bit(0x94U, 7U) ? 0xF88ACU : 0xF87CEU)));
    if (bit(0x95U, 1U)) {
        anim(0x42CCCU, 0x100U);
        set(0x415FEU);
        f_0415FE();
        return;
    }
    anim(0x42CC2U, 0x100U);
    set(0x415FEU);
    f_0415FE();
}

// P1 0x0415FE..0x041617, state
void CampaignActor::f_0415FE() {
    stand();
    if (!tick()) {
        f_041BE8();
        return;
    }
    set(0x41618U);
    f_041BE8();
}

// P1 0x041618..0x04162D, state
void CampaignActor::f_041618() {
    anim(0x42D28U, 0x100U);
    set(0x4162EU);
    f_04162E();
}

// P1 0x04162E..0x041651, state
void CampaignActor::f_04162E() {
    stand();
    if (!tick()) {
        strike(0x42A0EU);
        f_041BE8();
        return;
    }
    set(0x41652U);
    strike(0x42A0EU);
    f_041BE8();
}

// P1 0x041652..0x041667, state
void CampaignActor::f_041652() {
    anim(0x42D3EU, 0x100U);
    set(0x41668U);
    f_041668();
}

// P1 0x041668..0x0416B9, state
void CampaignActor::f_041668() {
    stand();
    if (!tick()) {
        f_041BE8();
        return;
    }
    if (bit(0x96U, 6U)) byte(0x96U) &= 0x7FU;
    f_042814();
    word(0x86U, u16(difficulty(bit(0x94U, 7U) ? 0xF8858U : 0xF87AAU)));
    set(0x40E4AU);
    f_041BE8();
}

// P1 0x0416BA..0x0416C3, state
void CampaignActor::f_0416BA() {
    byte(0x13U) |= 0x20U;
    anim(0x42E44U, 0x100U);
    set(0x416E8U);
    f_0416E8();
}

// P1 0x0416C4..0x0416E7, state
void CampaignActor::f_0416C4() {
    if ((u8(rng()) & 1U) != 0U) {
        anim(0x42E44U, 0x100U);
        set(0x416E8U);
        f_0416E8();
        return;
    }
    anim(0x42EB6U, 0x100U);
    lng(0x34U, 0xA0000U);
    lng(0x70U, 0xFFFEC000U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0x8000U);
        set(0x41788U);
        f_041788();
        return;
    }
    lng(0x30U, 0xFFFF8000U);
    set(0x41788U);
    f_041788();
}

// P1 0x0416E8..0x041701, state
void CampaignActor::f_0416E8() {
    stand();
    if (!tick()) {
        f_041C16();
        return;
    }
    set(0x41702U);
    f_041C16();
}

// P1 0x041702..0x041743, state
void CampaignActor::f_041702() {
    anim(0x42E96U, 0x100U);
    lng(0x34U, 0x80000U);
    lng(0x70U, 0xFFFE0000U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0x10000U);
        set(0x41788U);
        f_041788();
        return;
    }
    lng(0x30U, 0xFFFF0000U);
    set(0x41788U);
    f_041788();
}

// P1 0x041788..0x0417B5, state
void CampaignActor::f_041788() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    tick();
    if (!bit(0x13U, 6U)) {
        f_041C16();
        return;
    }
    byte(0x13U) &= 0xDFU;
    set(0x413B6U);
    f_041C16();
}

// P1 0x0417B6..0x0417CB, state
void CampaignActor::f_0417B6() {
    anim(0x42BC2U, 0x100U);
    set(0x417CCU);
    f_0417CC();
}

// P1 0x0417CC..0x0417EB, state
void CampaignActor::f_0417CC() {
    fall_surface();
    tick();
    if (!bit(0x13U, 6U)) {
        f_041C16();
        return;
    }
    set(0x413B6U);
    f_041C16();
}

// P1 0x041836..0x041851, state
void CampaignActor::f_041836() {
    f_0423AA();
    tick();
    if (!f_0424DC()) {
        f_041BE8();
        return;
    }
    set(0x41852U);
    f_041BE8();
}

// P1 0x041852..0x041871, state
void CampaignActor::f_041852() {
    if (bit(0x94U, 2U)) {
        byte(0x96U) |= 2U;
        anim(0x42F9EU, 0x100U);
        f_0418B6();
        return;
    }
    anim(0x42E44U, 0x100U);
    set(0x41872U);
    f_041872();
}

// P1 0x041872..0x04188B, state
void CampaignActor::f_041872() {
    stand();
    if (!tick()) {
        f_041BE8();
        return;
    }
    set(0x4188CU);
    f_041BE8();
}

// P1 0x04188C..0x04189F, state
void CampaignActor::f_04188C() {
    anim(0x42E96U, 0x100U);
    f_0418B6();
}

// P1 0x0418B6..0x041913, routine
void CampaignActor::f_0418B6() {
    byte(0x13U) |= 0x20U;
    lng(0x34U, 0xAAAAAU);
    lng(0x70U, 0xFFFE38E4U);
    lng(0x30U, 0U);
    const u16 d0 = f_003084(u16(bit(0x13U, 0U) ? 0xEE0U : 0xDD8U), 0U).d0;
    const u32 d0_2 = u32(s16(d0 - word(0x3CU))) << 8;
    lng(0x30U, d0_2 == 0U ? d0_2 : u32(s16(divs(d0_2, 0x12U))) << 8);
    set(0x41914U);
    f_041914();
}

// P1 0x041914..0x0419E1, state
void CampaignActor::f_041914() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    const auto got = f_003084(u16(bit(0x13U, 0U) ? 0xEE0U : 0xDD8U), u16(0xA0U));
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    word(0x74U, d0);
    word(0x76U, d1);
    const u16 d0_2 = f_00371C(d0, d1, word(0x3CU), word(0x40U));
    word(0x7EU, d0_2);
    if (s16(d0_2) <= 0x14) {
        const auto v = word(0x76U);
        const auto v_2 = word(0x40U);
        word(0x28U, word(0x28U) + (word(0x74U) - word(0x3CU)));
        word(0x2CU, word(0x2CU) + (v - v_2));
        refresh();
        f_053E02(u8(bit(0x13U, 0U) ? 1U : 0U));
        set(0x419E2U);
    }
    if (sword(0x7EU) <= 0x30) {
        byte(0x58U) = 0U;
        byte(0x14U) &= 0x7FU;
        byte(0x13U) &= 0xBFU;
    }
    tick();
    if (!bit(0x13U, 6U)) {
        f_041C16();
        return;
    }
    byte(0x13U) &= 0xDFU;
    byte(0x13U) &= 0xFBU;
    set(0x413B6U);
    f_041C16();
}

// P1 0x0419E2..0x041A59, state
void CampaignActor::f_0419E2() {
    const auto got = f_003084(u16(bit(0x13U, 0U) ? 0xEE0U : 0xDD8U), u16(0xA0U));
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    const auto v = word(0x40U);
    word(0x28U, word(0x28U) + (d0 - word(0x3CU)));
    word(0x2CU, word(0x2CU) + (d1 - v));
    lng(0x50U, 0U);
    byte(0x58U) = 0U;
    byte(0x14U) &= 0x7FU;
    byte(0x13U) &= 0xFBU;
    if (bit(0x94U, 2U)) {
        anim(0x43046U, 0x100U);
        set(0x41A5AU);
        f_041A5A();
        return;
    }
    anim(0x4301CU, 0x100U);
    set(0x41A5AU);
    f_041A5A();
}

// P1 0x041A5A..0x041A73, state
void CampaignActor::f_041A5A() {
    stand();
    if (!tick()) {
        f_041C16();
        return;
    }
    set(0x41A74U);
    f_041C16();
}

// P1 0x041A74..0x041B8B, state
void CampaignActor::f_041A74() {
    if (!bit(0x94U, 2U)) {
        anim(0x42E96U, 0x100U);
        lng(0x34U, 0x80000U);
        lng(0x70U, 0xFFFEAAABU);
        if (bit(0x13U, 0U)) {
            lng(0x30U, 0xFFFD5556U);
        } else {
            lng(0x30U, 0x2AAAAU);
        }
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        set(0x41B8CU);
        f_041B8C();
        return;
    }
    byte(0x96U) |= 2U;
    anim(0x42F9EU, 0x100U);
    lng(0x34U, 0x66666U);
    lng(0x70U, 0xFFFF92C6U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0U);
    } else {
        lng(0x30U, 0U);
    }
    const u32 a0 = f_003400().a0;
    const u32 d0 = u32(s16(divs(u32(s32(r32(a0 + 0x3CU) - lng(0x3CU)) >> 8), 0x28U))) << 8;
    const u32 d0_2 = s32(d0) >= -0x40000 ? d0 : 0xFFFC0000U;
    const u32 d0_3 = s32(d0_2) <= 0x40000 ? d0_2 : 0x40000U;
    const u32 d0_4 = s32(d0_3) <= -0x10000 || s32(d0_3) >= 0x10000 ? d0_3 : (s32(d0_3) >= 0 ? 0x10000U : 0xFFFF0000U);
    lng(0x30U, d0_4);
    if (s32(d0_4) >= 0) {
        byte(0x13U) |= 1U;
        set(0x41B8CU);
        f_041B8C();
        return;
    }
    byte(0x13U) &= 0xFEU;
    set(0x41B8CU);
    f_041B8C();
}

// P1 0x041B8C..0x041BE7, state
void CampaignActor::f_041B8C() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    if (sword(0x34U) < 0) lng(0x50U, 0x429F2U);
    tick();
    if (bit(0x13U, 6U)) {
        byte(0x13U) &= 0xDFU;
        lng(0x50U, 0x429F2U);
        set(0x413B6U);
    }
    if (!bit(0x94U, 2U)) {
        f_041C16();
        return;
    }
    strike(0x42A1EU);
    f_041C16();
}

// P1 0x041BE8..0x041C05, routine
void CampaignActor::f_041BE8() {
    if (!bit(0x96U, 2U)) {
        f_041C06();
        return;
    }
    word(0x88U, word(0x88U) - 1U);
    if (sword(0x88U) > 0) {
        f_041C06();
        return;
    }
    set(0x4130EU);
    f_041C06();
}

// P1 0x041C06..0x041C15, routine
void CampaignActor::f_041C06() {
    if (bit(0x13U, 6U)) {
        f_041C16();
        return;
    }
    set(0x417B6U);
    f_041C16();
}

// P1 0x041C16..0x041C85, routine
void CampaignActor::f_041C16() {
    word(0x86U, word(0x86U) - 1U);
    if (!hurt()) {
        f_041C86();
        return;
    }
    f_042920();
    f_0429DC();
    const auto v = u32(byte(0x58U));
    if (u8(v) == 2U) set(0x41D2CU);
    if (u8(v) == 1U) set(0x41D8AU);
    if (u8(v) == 0xCU) set(0x41D8AU);
    if (u8(v) == 0xDU) set(0x41D8AU);
    if (u8(v) == 9U) set(0x41D8AU);
    if (bit(0x13U, 6U)) {
        f_041C86();
        return;
    }
    set(0x41F22U);
    f_041C86();
}

// P1 0x041C86..0x041CAB, routine
void CampaignActor::f_041C86() {
    if (sword(0x3CU) < -0x60) set(0x4209EU);
    if (!offscreen(0x42A2EU)) return;
    set(0x4209EU);
}

// P1 0x041CAC..0x041D11, state
void CampaignActor::f_041CAC() {
    f_090670();
    sound(0x103EU);
    const auto got = spawn(0x52F2U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    if (bit(0x94U, 0U)) {
        anim(0x4318AU, 0x100U);
        set(0x41D12U);
        f_041D12();
        return;
    }
    anim(0x430BAU, 0x100U);
    set(0x41D12U);
    f_041D12();
}

// P1 0x041D12..0x041D2B, state
void CampaignActor::f_041D12() {
    stand();
    if (!tick()) {
        f_041C86();
        return;
    }
    set(0x4209EU);
    f_041C86();
}

// P1 0x041D2C..0x041D6F, state
void CampaignActor::f_041D2C() {
    f_090670();
    sound(0x1041U);
    if (bit(0x94U, 0U)) {
        anim(0x4332AU, 0x100U);
        set(0x41D70U);
        f_041D70();
        return;
    }
    anim(0x4325AU, 0x100U);
    set(0x41D70U);
    f_041D70();
}

// P1 0x041D70..0x041D89, state
void CampaignActor::f_041D70() {
    stand();
    if (!tick()) {
        f_041C86();
        return;
    }
    set(0x4209EU);
    f_041C86();
}

// P1 0x041D8A..0x041E21, state
void CampaignActor::f_041D8A() {
    f_042442();
    f_090670();
    const auto got = spawn(0x52F2U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    sound(0x103EU);
    lng(0x34U, 0x66666U);
    lng(0x70U, 0xFFFF5C29U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0xFFFE6667U);
    } else {
        lng(0x30U, 0x19999U);
    }
    if (bit(0x94U, 0U)) {
        anim(0x43474U, 0x100U);
        set(0x41E22U);
        f_041E22();
        return;
    }
    anim(0x433FAU, 0x100U);
    set(0x41E22U);
    f_041E22();
}

// P1 0x041E22..0x041E49, state
void CampaignActor::f_041E22() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    tick();
    if (!bit(0x13U, 6U)) {
        f_041C86();
        return;
    }
    set(0x41E4AU);
    f_041C86();
}

// P1 0x041E4A..0x041EAB, state
void CampaignActor::f_041E4A() {
    lng(0x34U, 0x2AAAAU);
    lng(0x70U, 0xFFFF1C72U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0xFFFE0000U);
    } else {
        lng(0x30U, 0x20000U);
    }
    if (bit(0x94U, 0U)) {
        anim(0x434C6U, 0x100U);
        set(0x41EACU);
        f_041EAC();
        return;
    }
    anim(0x4344CU, 0x100U);
    set(0x41EACU);
    f_041EAC();
}

// P1 0x041EAC..0x041ED3, state
void CampaignActor::f_041EAC() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    tick();
    if (!bit(0x13U, 6U)) {
        f_041C86();
        return;
    }
    set(0x41ED4U);
    f_041C86();
}

// P1 0x041ED4..0x041F07, state
void CampaignActor::f_041ED4() {
    if (bit(0x94U, 0U)) {
        anim(0x434DCU, 0x100U);
        set(0x41F08U);
        f_041F08();
        return;
    }
    anim(0x43462U, 0x100U);
    set(0x41F08U);
    f_041F08();
}

// P1 0x041F08..0x041F21, state
void CampaignActor::f_041F08() {
    stand();
    if (!tick()) {
        f_041C86();
        return;
    }
    set(0x4209EU);
    f_041C86();
}

// P1 0x041F22..0x041F47, state
void CampaignActor::f_041F22() {
    f_090670();
    sound(0x103EU);
    anim(0x434EEU, 0x100U);
    set(0x41F48U);
    f_041F48();
}

// P1 0x041F48..0x041F61, state
void CampaignActor::f_041F48() {
    stand();
    if (!tick()) {
        f_041C86();
        return;
    }
    set(0x4209EU);
    f_041C86();
}

// P1 0x041F62..0x041F9F, state
void CampaignActor::f_041F62() {
    f_042390();
    snap_to_floor();
    refresh();
    water_wake(2U);
    if (sword(0x3CU) < 0xA0) byte(0x13U) |= 1U;
    f_0423C6();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    lng(0x50U, 0x429F2U);
    f_041FA0();
}

// P1 0x041FA0..0x041FC9, state
void CampaignActor::f_041FA0() {
    const auto d0 = lng(0x78U);
    lng(0x60U, bit(0x13U, 0U) ? d0 : 0U - d0);
    anim(0x42B3AU, 0x100U);
    set(0x41FCAU);
    f_041FCA();
}

// P1 0x041FCA..0x041FE7, state
void CampaignActor::f_041FCA() {
    f_0423AA();
    tick();
    if (!bit(0x14U, 0U)) {
        f_041C16();
        return;
    }
    set(0x41FE8U);
    f_041C16();
}

// P1 0x041FE8..0x041FFD, state
void CampaignActor::f_041FE8() {
    anim(0x42C7AU, 0x100U);
    set(0x41FFEU);
    f_041FFE();
}

// P1 0x041FFE..0x042015, state
void CampaignActor::f_041FFE() {
    f_042426();
    if (!tick()) {
        f_041C16();
        return;
    }
    set(0x42016U);
    f_041C16();
}

// P1 0x042016..0x04202B, state
void CampaignActor::f_042016() {
    anim(0x42AC8U, 0x100U);
    set(0x4202CU);
    f_04202C();
}

// P1 0x04202C..0x042043, state
void CampaignActor::f_04202C() {
    f_042426();
    if (!tick()) {
        f_041C16();
        return;
    }
    set(0x42044U);
    f_041C16();
}

// P1 0x042044..0x04207B, state
void CampaignActor::f_042044() {
    word(0x86U, (u8(rng()) & 0x1FU) + 0x14U);
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 3U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x42A3EU), 0x100U);
    set(0x4207CU);
    f_04207C();
}

// P1 0x04207C..0x04209D, state
void CampaignActor::f_04207C() {
    f_042426();
    tick();
    word(0x86U, word(0x86U) - 1U);
    if (sword(0x86U) > 0) {
        f_041C16();
        return;
    }
    set(0x41FA0U);
    f_041C16();
}

// P1 0x04209E..0x0420A3, state
void CampaignActor::f_04209E() {
    leave();
}

// P1 0x0420A6..0x0420AB, state
void CampaignActor::f_0420A6() {
    leave_with_children();
}

// P1 0x0420AE..0x042157, state
void CampaignActor::f_0420AE() {
    const auto d0 = u8(difficulty(0xF88EEU));
    const auto v = u16(d0 & 7U);
    const auto v_2 = u16(v << 3);
    lng(0x34U, r32(s16(v_2) + 0xF8910U));
    lng(0x70U, r32(s16(v_2) + 0xF8914U));
    const auto v_3 = u32(r16(s16(v + v) + 0xF8900U));
    const u32 d0_2 = u32(s16(divs(u32(s16(r16(lng(0xCU) + 0x84U))) << 8, u16(v_3) != 0U ? u32(u16(v_3)) : 1U))) << 5;
    lng(0x30U, (d0_2 << 2) + d0_2);
    palette(0x16CU, 0U);
    palette(0x16DU, 0U);
    palette(0x16EU, 0U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    anim(0x4357CU, 0x100U);
    set(0x42158U);
    f_042158();
}

// P1 0x042158..0x0421D1, state
void CampaignActor::f_042158() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    if (sword(0x40U) >= 0x1D0 && s32(lng(0x34U)) >= 0) lng(0x34U, 0U);
    tick();
    if (bit(0x13U, 6U)) set(0x421D2U);
    if (u16(u32(strike(0x429FEU).hit_class)) != 0U) set(0x420A6U);
    const auto v = byte(0x92U);
    byte(0x12U) = r8(a + s16((v & 3U) + 0x17U));
    const auto v_2 = u8(v + 1U);
    byte(0x92U) = u8(s8(v_2) < 3 ? u32(v_2) : 0U);
    f_041C86();
}

// P1 0x0421D2..0x0421FB, state
void CampaignActor::f_0421D2() {
    release_palettes();
    palette(0x3FEU, 0U);
    anim(0x436B4U, 0x100U);
    set(0x421FCU);
    f_0421FC();
}

// P1 0x0421FC..0x042215, state
void CampaignActor::f_0421FC() {
    refresh();
    if (!tick()) {
        f_041C86();
        return;
    }
    set(0x420A6U);
    f_041C86();
}

// P1 0x042216..0x04226D, state
void CampaignActor::f_042216() {
    palette(0x3FEU, 0U);
    lng(0x34U, 0x66666U);
    lng(0x70U, 0xFFFF5C29U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0x19999U);
    } else {
        lng(0x30U, 0xFFFE6667U);
    }
    byte(0x14U) |= 8U;
    anim(0x435E6U, 0x100U);
    set(0x4226EU);
    f_04226E();
}

// P1 0x04226E..0x042299, state
void CampaignActor::f_04226E() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x70U));
    tick();
    if (!bit(0x13U, 6U)) {
        word(0x26U, word(0x26U) - 4U);
        f_041C86();
        return;
    }
    set(0x420A6U);
    word(0x26U, word(0x26U) - 4U);
    f_041C86();
}

// P1 0x04229A..0x042333, routine
void CampaignActor::f_04229A() {
    if (word(0x6CU) != 0U) {
        byte(0x96U) |= 0x20U;
        if (word(0x6CU) != 1U) byte(0x96U) |= 0x10U;
    }
    if (word(0x6EU) != 0U) byte(0x96U) |= 8U;
    if (word(0x70U) != 0U) {
        if (word(0x70U) == 1U) byte(0x13U) |= 1U;
        byte(0x94U) |= 8U;
        f_07817E();
        byte(0x13U) |= 4U;
    }
    const auto v = u32(word(0x72U));
    if (u16(v) != 0U) {
        if (u16(v) == 1U) byte(0x94U) |= 4U;
        if ((u8(rng()) & 1U) == 0U) byte(0x94U) |= 4U;
    }
    const auto v_2 = u32(word(0x74U));
    if (u16(v_2) == 0U) {
        word(0x8AU, 0xFFFFU);
        f_042334();
        return;
    }
    word(0x88U, v_2);
    byte(0x96U) |= 4U;
    word(0x8AU, 0xFFFFU);
    f_042334();
}

// P1 0x042334..0x04234B, routine
void CampaignActor::f_042334() {
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    word(0x72U, 0U);
    word(0x74U, 0U);
}

// P1 0x04234C..0x04238F, routine
void CampaignActor::f_04234C() {
    byte(0x94U) |= 0x80U;
    byte(0x96U) |= 0x20U;
    const auto v = u32(word(0x6EU));
    word(0x7CU, v);
    if (u16(v) == 0U) byte(0x94U) |= 0x20U;
    if (word(0x6CU) != 0U) byte(0x94U) |= 0x40U;
    byte(0x93U) = u8(word(0x70U));
    word(0x8AU, word(0x72U));
    word(0x8CU, word(0x74U));
    f_042334();
}

// P1 0x042390..0x0423A9, routine
void CampaignActor::f_042390() {
    lng(0x78U, u32(sword(0x6CU)) << 8);
    word(0x8AU, word(0x6EU));
    word(0x8CU, word(0x70U));
    f_042334();
}

// P1 0x0423AA..0x0423C5, routine
void CampaignActor::f_0423AA() {
    if (!bit(0x13U, 6U)) {
        fall_surface();
        return;
    }
    slide_surface();
}

// P1 0x0423C6..0x042425, routine
void CampaignActor::f_0423C6() {
    if (f_00373E()) {
        if (sword(0x8AU) >= 0) {
            palette(0xB8U, 0U);
            return;
        }
        palette(0xB8U, 0U);
        return;
    }
    if (sword(0x8AU) >= 0) {
        palette(0x3FEU, 0U);
    } else {
        palette(0x3FEU, 0U);
    }
}

// P1 0x042426..0x042441, routine
void CampaignActor::f_042426() {
    if (!bit(0x13U, 6U)) {
        fall_surface();
        return;
    }
    stand();
}

// P1 0x042442..0x04245B, routine
void CampaignActor::f_042442() {
    if (s8(byte(0x59U)) < 0) {
        byte(0x13U) |= 1U;
        return;
    }
    byte(0x13U) &= 0xFEU;
}

// P1 0x04245C..0x042475, routine
u32 CampaignActor::f_04245C() {
    const auto a0 = lng(0x6CU);
    const auto carry = f_0032BC(a0).carry;
    u32 a0_2{};
    if (carry) {
        a0_2 = a0;
    } else {
        const u32 a0_3 = f_003400().a0;
        lng(0x6CU, a0_3);
        a0_2 = a0_3;
    }
    return a0_2;
}

// P1 0x042476..0x042489, routine
u16 CampaignActor::f_042476(u32 a0) {
    const auto v = u16(word(0x3CU) - r16(a0 + 0x3CU));
    return s16(v) >= 0 ? v : u16(0U - v);
}

// P1 0x04248A..0x04249D, routine
u16 CampaignActor::f_04248A(u32 a0) {
    const auto v = u16(word(0x40U) - r16(a0 + 0x40U));
    return s16(v) >= 0 ? v : u16(0U - v);
}

// P1 0x04249E..0x0424CF, routine
bool CampaignActor::f_04249E() {
    if (bit(0x94U, 7U) && !bit(0x94U, 5U)) return false;
    byte(0x91U) = u8(byte(0x91U) - 1U);
    if (s8(byte(0x91U)) > 0) return false;
    byte(0x91U) = 0U;
    const u32 a0 = f_04245C();
    return f_0034F0(a0);
}

// P1 0x0424DC..0x042537, routine
bool CampaignActor::f_0424DC() {
    const auto v = u32(word(0x60U));
    const auto d0 = u16(u16(v) != 0U ? u32(u16(v)) : (bit(0x13U, 0U) ? 2U : u32(u16(0U - 2U))));
    const auto v_2 = u16(d0 + d0);
    bool carry{};
    if (bit(0x13U, 5U)) {
        byte(0x13U) &= 0xDFU;
        if (!ledge_ahead(v_2)) {
            byte(0x13U) |= 0x20U;
            carry = false;
        } else {
            byte(0x13U) |= 0x20U;
            carry = true;
        }
    } else {
        const auto carry_2 = ledge_ahead(v_2);
        carry = carry_2;
    }
    return !carry;
}

// P1 0x042538..0x042577, routine
bool CampaignActor::f_042538() {
    if (!bit(0x96U, 3U)) return false;
    const u32 a0 = f_04245C();
    const auto carry = f_0034F0(a0);
    if (carry || s16(word(0x40U) - r16(a0 + 0x40U)) < 0x10) return false;
    if (s16(f_042476(a0)) > 0x30) return false;
    return true;
}

// P1 0x042578..0x04258D, routine
bool CampaignActor::f_042578() {
    if (!bit(0x96U, 5U)) return false;
    return true;
}

// P1 0x04258E..0x0425A9, routine
auto CampaignActor::f_04258E() -> R04258E {
    const auto v = word(0x7CU);
    u16 d0{};
    if (!bit(0x94U, 6U)) {
        d0 = v;
    } else {
        const u16 d0_2 = f_003084(v, 0U).d0;
        d0 = d0_2;
    }
    const auto v_2 = word(0x3CU);
    return {s16(d0 - v_2) < 0, overflows_sub<16>(d0, v_2)};
}

// P1 0x0425AA..0x0425E9, routine
bool CampaignActor::f_0425AA() {
    if (!bit(0x94U, 7U) || bit(0x94U, 5U)) return false;
    const auto got = f_04258E();
    const auto minus = got.minus;
    const auto over = got.over;
    if (minus != over) {
        if (bit(0x13U, 0U)) return false;
        return true;
    }
    if (!bit(0x13U, 0U)) return false;
    return true;
}

// P1 0x0425EA..0x04261B, routine
bool CampaignActor::f_0425EA() {
    if (!bit(0x94U, 7U) || bit(0x94U, 4U) || byte(0x93U) != 0U || sword(0x86U) > 0) return false;
    return true;
}

// P1 0x04261C..0x042631, routine
bool CampaignActor::f_04261C() {
    if (bit(0x14U, 0U)) return true;
    return false;
}

// P1 0x042632..0x042661, routine
bool CampaignActor::f_042632() {
    if (bit(0x94U, 7U)) return false;
    const u32 a0 = f_04245C();
    if (f_0034F0(a0)) return false;
    const u16 d0 = f_042476(a0);
    if (s16(d0) < sword(0x80U)) return false;
    return true;
}

// P1 0x042662..0x04269D, routine
bool CampaignActor::f_042662() {
    if (bit(0x94U, 7U)) return false;
    const u32 a0 = f_04245C();
    if (f_0034F0(a0)) return false;
    if (s16(f_04248A(a0)) > 0x20) return false;
    const u16 d0 = f_042476(a0);
    if (s16(d0) > sword(0x82U)) return false;
    return true;
}

// P1 0x04269E..0x0426C7, routine
bool CampaignActor::f_04269E() {
    const auto v = word(0x3CU);
    if (bit(0x94U, 7U) || (s16(v) >= 0x20 && s16(v) <= 0x120)) return false;
    return true;
}

// P1 0x0426C8..0x0426F5, routine
bool CampaignActor::f_0426C8() {
    if (bit(0x13U, 0U)) {
        if (sword(0x3CU) < 0x40) return true;
        return false;
    }
    if (sword(0x3CU) > 0x100) return true;
    return false;
}

// P1 0x0426F6..0x042729, routine
bool CampaignActor::f_0426F6() {
    const auto v = word(0x3CU);
    if (s16(v) < 0x10 || s16(v) > 0x130 || !bit(0x96U, 7U)) return false;
    return !f_003462(0U, 0U, 0x42A36U).carry;
}

// P1 0x04272A..0x04277B, routine
bool CampaignActor::f_04272A() {
    const auto v = word(0x3CU);
    if (s16(v) < 0x10 || s16(v) > 0x130 || bit(0x96U, 7U)) return false;
    if (sword(0x86U) > 0) return false;
    if (f_04269E()) return false;
    const u32 a0 = f_04245C();
    if (f_0034F0(a0)) return false;
    const u16 d0 = f_042476(a0);
    if (s16(d0) > sword(0x80U)) return false;
    return true;
}

// P1 0x04277C..0x042791, routine
void CampaignActor::f_04277C() {
    refresh();
    const auto got = f_04258E();
    const auto minus = got.minus;
    const auto over = got.over;
    if (minus != over) return;
    byte(0x13U) |= 1U;
}

// P1 0x042792..0x0427F3, routine
void CampaignActor::f_042792() {
    const u32 a0 = f_04245C();
    const auto carry = f_0034F0(a0);
    const auto v = u16(peek16(a0 + 0x3CU) - word(0x3CU));
    const u16 d0 = bit(0x13U, 0U) ? v : u16(0U - v);
    const auto d0_2 = u16(s16(d0) >= 0x30 ? u32(d0) : 0x30U);
    const u16 d0_3 = s16(d0_2) <= sword(0x80U) ? d0_2 : word(0x80U);
    word(0x84U, carry ? (bit(0x13U, 0U) ? 0x30U : 0U - 0x30U) : (bit(0x13U, 0U) ? d0_3 : 0U - d0_3));
}

// P1 0x0427F4..0x042813, routine
void CampaignActor::f_0427F4() {
    if (!bit(0x96U, 4U)) return;
    if ((u8(rng()) & 1U) != 0U) return;
    byte(0x96U) = u8(byte(0x96U) ^ 0x20U);
}

// P1 0x042814..0x042885, routine
void CampaignActor::f_042814() {
    if (bit(0x96U, 7U)) {
        word(0x80U, 0x20U);
        word(0x82U, 0x20U);
        const auto d0 = u8(rng());
        word(0x80U, word(0x80U) + ((d0 & 8U) - 4U));
        return;
    }
    word(0x80U, u16(difficulty(bit(0x94U, 7U) ? 0xF8846U : 0xF8822U)));
    word(0x82U, u16(difficulty(0xF8810U)));
    const auto d0_2 = u8(rng());
    word(0x80U, word(0x80U) + ((d0_2 & 0x1CU) - 0xEU));
}

// P1 0x04288E..0x0428E9, routine
void CampaignActor::f_04288E() {
    if (!bit(0x96U, 6U) || !bit(0x96U, 7U)) return;
    const u32 a0 = f_04245C();
    if (f_0034F0(a0)) return;
    const u16 d0 = f_042476(a0);
    if (s16(u16(difficulty(bit(0x94U, 7U) ? 0xF8846U : 0xF8822U))) > s16(d0)) return;
    byte(0x96U) &= 0x7FU;
    f_042814();
}

// P1 0x0428EA..0x042917, animation callback
void CampaignActor::f_0428EA() {
    const auto got = spawn(0x420AEU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        byte(0x94U) |= 1U;
        return;
    }
    inherit(a0, 0xFFF0U, 0x18U);
    byte(0x94U) |= 1U;
}

// P1 0x042918..0x04291F, animation callback
void CampaignActor::f_042918() {
    byte(0x94U) &= 0xFEU;
}

// P1 0x042920..0x042943, routine
void CampaignActor::f_042920() {
    if (word(0x8AU) == 0xFFFFU) return;
    f_05E520(u16(0U), u16(0x10U), word(0x8AU), word(0x8CU), u8(0U));
}

// P1 0x042944..0x04296D, routine
void CampaignActor::f_042944() {
    const auto got = spawn(0x42216U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        f_042974();
        return;
    }
    inherit(a0, 0U, 0x10U);
    f_042974();
}

// P1 0x04296E..0x042973, routine
void CampaignActor::f_04296E() {
    byte(0x94U) |= 1U;
    f_042974();
}

// P1 0x042974..0x0429DB, routine
void CampaignActor::f_042974() {
    release_palettes();
    if (f_00373E()) {
        palette(0xB8U, 0U);
    } else {
        palette(0x3FEU, 0U);
    }
    if (s8(byte(0x59U)) < 0) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    const auto d0 = u8(rng());
    if ((d0 & 1U) != 0U) {
        set(0x41F22U);
        return;
    }
    set(0x41D8AU);
}

// P1 0x0429DC..0x0429F1, routine
void CampaignActor::f_0429DC() {
    const auto d0 = u8(rng());
    lng(0U, r32(s16((d0 & 3U) << 2) + 0x42A4EU));
}

// P1 0x045728..0x04576F, state
void CampaignActor::f_045728() {
    f_046158();
    f_0461EA();
    water_wake(3U);
    word(0x7CU, u16(difficulty(0xF9062U)));
    lng(0x70U, u32(s16(u16(difficulty(0xF900EU)))) << 8);
    lng(0x78U, 0x462F0U);
    if (!bit(0x8EU, 1U)) {
        f_045852();
        return;
    }
    f_0457D6();
}

// P1 0x045770..0x0457D5, state
void CampaignActor::f_045770() {
    f_0461B0();
    f_0461EA();
    water_wake(3U);
    word(0x7CU, u16(difficulty(0xF9224U)));
    lng(0x70U, u32(s16(u16(difficulty(0xF91D0U)))) << 8);
    const auto v = word(0x82U);
    const auto v_2 = word(0x3CU);
    word(0x82U, v_2 + (s16(v_2) <= 0xA0 ? v : 0U - v));
    lng(0x78U, 0x462B8U);
    byte(0x8EU) |= 0x80U;
    if (!bit(0x8EU, 1U)) {
        f_045852();
        return;
    }
    f_0457D6();
}

// P1 0x0457D6..0x0457EB, state
void CampaignActor::f_0457D6() {
    anim(0x46BBAU, 0x100U);
    set(0x457ECU);
    f_0457EC();
}

// P1 0x0457EC..0x045803, state
void CampaignActor::f_0457EC() {
    if (!f_04646A()) {
        f_045804();
        return;
    }
    byte(0x89U) = 0xCU;
    byte(0x5FU) = 0U;
    set(0x45804U);
    f_045804();
}

// P1 0x045804..0x04581B, state
void CampaignActor::f_045804() {
    if (byte(0x5FU) == 0U) {
        f_04624E();
        tick();
        byte(0x8EU) &= 0xFBU;
        f_045840();
        return;
    }
    byte(0x89U) = 9U;
    byte(0x5FU) = 0U;
    set(0x4581CU);
    f_04581C();
}

// P1 0x04581C..0x04582F, state
void CampaignActor::f_04581C() {
    f_04624E();
    tick();
    byte(0x8EU) |= 4U;
    f_045840();
}

// P1 0x045840..0x045851, routine
void CampaignActor::f_045840() {
    if (byte(0x5FU) == 0U) {
        f_045D74();
        return;
    }
    set(0x458D4U);
    f_045D74();
}

// P1 0x045852..0x045881, state
void CampaignActor::f_045852() {
    const auto d0 = lng(0x70U);
    lng(0x60U, sword(0x82U) >= sword(0x3CU) ? d0 : 0U - d0);
    anim(0x46AECU, 0x100U);
    f_04638C();
    set(0x45882U);
    f_045882();
}

// P1 0x045882..0x0458B7, state
void CampaignActor::f_045882() {
    if (f_046440()) {
        byte(0x89U) = 0xBU;
        byte(0x5FU) = 0U;
        set(0x458B8U);
        f_0458B8();
        return;
    }
    if (bit(0x13U, 6U)) {
        slide_surface();
        f_0458BC();
        return;
    }
    fall_surface();
    f_0458BC();
}

// P1 0x0458B8..0x0458BB, state
void CampaignActor::f_0458B8() {
    f_046270();
    f_0458BC();
}

// P1 0x0458BC..0x0458D3, routine
void CampaignActor::f_0458BC() {
    tick();
    if (byte(0x5FU) == 0U) {
        f_045D74();
        return;
    }
    set(0x458D4U);
    f_045D74();
}

// P1 0x0458D4..0x045905, state
void CampaignActor::f_0458D4() {
    if (bit(0x8EU, 1U)) {
        f_0459F6();
        return;
    }
    byte(0x89U) = 0U;
    byte(0x5FU) = 0U;
    anim(0x46AECU, 0x100U);
    lng(0x78U, 0x462B8U);
    set(0x45906U);
    f_045906();
}

// P1 0x045906..0x045959, state
void CampaignActor::f_045906() {
    f_046484();
    f_046270();
    const auto carry = f_0463B6();
    if (carry && lng(0x78U) != 0x46348U) {
        word(0x80U, 0U);
        lng(0x78U, 0x46348U);
    }
    if (lng(0x78U) == 0x46348U) {
        f_04595A();
        return;
    }
    if (f_0463F0()) set(0x45998U);
    if (!f_003400().carry) {
        f_04595A();
        return;
    }
    set(0x459F6U);
    f_04595A();
}

// P1 0x04595A..0x045997, routine
void CampaignActor::f_04595A() {
    tick();
    if (f_003400().carry) {
        f_045D48();
        return;
    }
    if (f_0464A8()) set(0x45B8EU);
    if (f_046572()) set(0x45A8EU);
    if (!f_0465FC()) {
        f_045D48();
        return;
    }
    set(0x45A40U);
    f_045D48();
}

// P1 0x045998..0x0459CD, state
void CampaignActor::f_045998() {
    if (bit(0x8EU, 1U)) {
        f_0459F6();
        return;
    }
    byte(0x89U) = 0U;
    byte(0x5FU) = 0U;
    anim(0x46AECU, 0x100U);
    lng(0x60U, 0U);
    lng(0x78U, 0x462F0U);
    set(0x459CEU);
    f_0459CE();
}

// P1 0x0459CE..0x0459F5, state
void CampaignActor::f_0459CE() {
    f_046484();
    f_046270();
    if (bit(0x14U, 0U)) lng(0x60U, 0U - lng(0x60U));
    if (!f_046416()) {
        f_04595A();
        return;
    }
    set(0x458D4U);
    f_04595A();
}

// P1 0x0459F6..0x045A33, state
void CampaignActor::f_0459F6() {
    byte(0x89U) = 0U;
    byte(0x5FU) = 0U;
    if (bit(0x8EU, 1U)) {
        anim(0x46BBAU, 0x100U);
        set(0x45A34U);
        f_045A34();
        return;
    }
    anim(0x46B6AU, 0x100U);
    set(0x45A34U);
    f_045A34();
}

// P1 0x045A34..0x045A3F, state
void CampaignActor::f_045A34() {
    f_046484();
    f_04624E();
    f_04595A();
}

// P1 0x045A40..0x045A6D, state
void CampaignActor::f_045A40() {
    byte(0x8EU) = u8(byte(0x8EU) ^ 1U);
    if (bit(0x8EU, 5U)) {
        byte(0x89U) = 6U;
        byte(0x5FU) = 0U;
        set(0x45A6EU);
        f_045A6E();
        return;
    }
    byte(0x89U) = 5U;
    byte(0x5FU) = 0U;
    set(0x45A6EU);
    f_045A6E();
}

// P1 0x045A6E..0x045A8D, state
void CampaignActor::f_045A6E() {
    f_046484();
    f_046270();
    tick();
    if (byte(0x5FU) == 0U) {
        f_045D48();
        return;
    }
    set(0x458D4U);
    f_045D48();
}

// P1 0x045A8E..0x045B05, state
void CampaignActor::f_045A8E() {
    if (bit(0x8EU, 1U)) {
        if (bit(0x8EU, 5U)) {
            byte(0x89U) = 8U;
            byte(0x5FU) = 0U;
        } else {
            byte(0x89U) = 7U;
            byte(0x5FU) = 0U;
        }
        anim(0x46C48U, 0x100U);
        set(0x45B06U);
        f_045B06();
        return;
    }
    if (bit(0x8EU, 5U)) {
        byte(0x89U) = 0xAU;
        byte(0x5FU) = 0U;
    } else {
        byte(0x89U) = 9U;
        byte(0x5FU) = 0U;
    }
    anim(0x46C0AU, 0x100U);
    set(0x45B06U);
    f_045B06();
}

// P1 0x045B06..0x045B23, state
void CampaignActor::f_045B06() {
    f_04624E();
    if (!tick()) {
        f_045D74();
        return;
    }
    byte(0x8EU) = u8(byte(0x8EU) ^ 2U);
    set(0x458D4U);
    f_045D74();
}

// P1 0x045B24..0x045B71, state
void CampaignActor::f_045B24() {
    sound(0x108EU);
    byte(0x89U) = 0xDU;
    byte(0x5FU) = 0U;
    byte(0x8EU) |= 0x20U;
    if (bit(0x8EU, 1U)) {
        anim(0x46BBAU, 0x100U);
        set(0x45B72U);
        f_045B72();
        return;
    }
    anim(0x46B6AU, 0x100U);
    set(0x45B72U);
    f_045B72();
}

// P1 0x045B72..0x045B8D, state
void CampaignActor::f_045B72() {
    f_04624E();
    tick();
    if (byte(0x5FU) == 0U) {
        f_045D74();
        return;
    }
    set(0x458D4U);
    f_045D74();
}

// P1 0x045B8E..0x045BEB, state
void CampaignActor::f_045B8E() {
    if (bit(0x8EU, 7U)) {
        const auto v = u32(word(0x84U));
        if (u16(v) == 0U) {
            f_045CE2();
            return;
        }
        if (s16(v) > 0) {
            const auto v_2 = u32(word(0x84U));
            word(0x84U, v_2 - 1U);
            if (u16(v_2) == 1U) {
                f_045CE2();
                return;
            }
        }
    }
    byte(0x89U) = 1U;
    byte(0x5FU) = 0U;
    if (bit(0x8EU, 1U)) {
        anim(0x46BBAU, 0x100U);
        set(0x45BECU);
        f_045BEC();
        return;
    }
    anim(0x46B6AU, 0x100U);
    set(0x45BECU);
    f_045BEC();
}

// P1 0x045BEC..0x045C07, state
void CampaignActor::f_045BEC() {
    f_04624E();
    tick();
    if (byte(0x5FU) == 0U) {
        f_045D48();
        return;
    }
    set(0x45C08U);
    f_045D48();
}

// P1 0x045C08..0x045C17, state
void CampaignActor::f_045C08() {
    byte(0x85U) = u8(difficulty(0xF9128U));
    f_045C18();
}

// P1 0x045C18..0x045C4F, state
void CampaignActor::f_045C18() {
    word(0x7CU, u16(difficulty(0xF90E6U)));
    if (bit(0x85U, 0U)) {
        byte(0x89U) = 3U;
        byte(0x5FU) = 0U;
        set(0x45C50U);
        f_045C50();
        return;
    }
    byte(0x89U) = 2U;
    byte(0x5FU) = 0U;
    set(0x45C50U);
    f_045C50();
}

// P1 0x045C50..0x045C91, state
void CampaignActor::f_045C50() {
    f_04624E();
    tick();
    if (s8(byte(0x85U)) <= 1) {
        if (byte(0x5FU) != 0U) set(0x45C92U);
        f_045D48();
        return;
    }
    word(0x7CU, word(0x7CU) - 1U);
    if (sword(0x7CU) > 1) {
        f_045D48();
        return;
    }
    byte(0x85U) = u8(byte(0x85U) - 1U);
    set(0x45C18U);
    f_045D48();
}

// P1 0x045C92..0x045CB1, state
void CampaignActor::f_045C92() {
    word(0x7CU, u16(difficulty(0xF90A4U)));
    byte(0x89U) = 4U;
    byte(0x5FU) = 0U;
    set(0x45CB2U);
    f_045CB2();
}

// P1 0x045CB2..0x045CE1, state
void CampaignActor::f_045CB2() {
    f_04624E();
    tick();
    if (byte(0x5FU) == 0U) {
        f_045D48();
        return;
    }
    if (bit(0x8EU, 1U)) {
        set(0x45A8EU);
        f_045D48();
        return;
    }
    set(0x458D4U);
    f_045D48();
}

// P1 0x045CE2..0x045CEB, state
void CampaignActor::f_045CE2() {
    byte(0x89U) = 0U;
    byte(0x5FU) = 0U;
    f_045CEC();
}

// P1 0x045CEC..0x045D1D, state
void CampaignActor::f_045CEC() {
    f_090670();
    lng(0x60U, bit(0x13U, 0U) ? 0x60000U : 0xFFFA0000U);
    anim(0x46C86U, 0x100U);
    set(0x45D1EU);
    f_045D1E();
}

// P1 0x045D1E..0x045D37, state
void CampaignActor::f_045D1E() {
    if (!bit(0x14U, 7U)) {
        f_045D38();
        return;
    }
    byte(0x89U) = 0xFFU;
    byte(0x5FU) = 0U;
    set(0x45D38U);
    f_045D38();
}

// P1 0x045D38..0x045D47, state
void CampaignActor::f_045D38() {
    slide_surface();
    tick();
    f_045D84();
}

// P1 0x045D48..0x045D73, routine
void CampaignActor::f_045D48() {
    if (!bit(0x8EU, 7U)) {
        word(0x7EU, word(0x7EU) - 1U);
        if (sword(0x7EU) <= 0) set(0x45CE2U);
    }
    if (!f_046642()) {
        f_045D74();
        return;
    }
    set(0x45B24U);
    f_045D74();
}

// P1 0x045D74..0x045D83, routine
void CampaignActor::f_045D74() {
    if (!bit(0x14U, 7U)) {
        f_045D84();
        return;
    }
    set(0x45CECU);
    f_045D84();
}

// P1 0x045D84..0x045D99, routine
void CampaignActor::f_045D84() {
    if (!offscreen(0x46A10U)) return;
    set(0x45D9AU);
}

// P1 0x045D9A..0x045DA5, state
void CampaignActor::f_045D9A() {
    byte(0x14U) |= 0x80U;
    leave();
}

// P1 0x045DA8..0x045DAD, state
void CampaignActor::f_045DA8() {
    leave_with_children();
}

// P1 0x045DB0..0x045E5B, state
void CampaignActor::f_045DB0() {
    f_003076(u16(0U), u16(0U));
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (!carry) {
        const auto a1 = lng(0xCU);
        if (r16(a0 + 0x3CU) >= word(0x3CU)) {
            byte(0x13U) |= 1U;
            w8(a1 + 0x8EU, r8(a1 + 0x8EU) | 1U);
        } else {
            byte(0x13U) &= 0xFEU;
            w8(a1 + 0x8EU, r8(a1 + 0x8EU) & 0xFEU);
        }
    }
    const auto got_2 = spawn(0x45ED8U, 0xEU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    word(0x4EU, 1U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    palette(0x3FEU, 0U);
    palette(0x118U, 0U);
    byte(0x12U) = byte(0x17U);
    anim(0x46ED8U, 0x100U);
    set(0x45E5CU);
    f_045E5C();
}

// P1 0x045E5C..0x045ED7, state
void CampaignActor::f_045E5C() {
    f_0466BE();
    if (s8(byte(0x89U)) >= 0) {
        if (tick()) w8(lng(0xCU) + 0x5FU, 0xFFU);
        const auto carry = hurt();
        if (carry && !bit(0x14U, 7U)) byte(0x58U) = 0U;
    }
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U) set(0x45D9AU);
    if (!bit(0x14U, 7U)) return;
    w8(lng(0xCU) + 0x14U, r8(lng(0xCU) + 0x14U) | 0x80U);
    if (bit(0x8EU, 5U)) {
        f_04296E();
        return;
    }
    f_042944();
}

// P1 0x045ED8..0x045F3F, state
void CampaignActor::f_045ED8() {
    f_003076(u16(0U), u16(0U));
    word(0x4EU, u16(difficulty(0xF8FCCU)));
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    palette(0x3FEU, 0U);
    if (bit(0x8EU, 1U)) {
        anim(0x4722EU, 0x100U);
        set(0x45F40U);
        f_045F40();
        return;
    }
    anim(0x47200U, 0x100U);
    set(0x45F40U);
    f_045F40();
}

// P1 0x045F40..0x045FD9, state
void CampaignActor::f_045F40() {
    f_046758();
    if (bit(0x8EU, 3U)) tick();
    if (hurt()) {
        if (bit(0x8EU, 3U)) {
            if (!bit(0x8EU, 5U)) {
                byte(0x58U) = 0U;
                if (bit(0x8EU, 1U)) {
                    anim(0x47280U, 0x100U);
                } else {
                    anim(0x4725CU, 0x100U);
                }
            }
            if (bit(0x14U, 7U)) w8(r32(lng(0xCU) + 0xCU) + 0x8EU, r8(r32(lng(0xCU) + 0xCU) + 0x8EU) | 0x10U);
        } else {
            byte(0x58U) = 0U;
        }
    }
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) == 0U) return;
    set(0x45D9AU);
}

// P1 0x045FDA..0x046035, state
void CampaignActor::f_045FDA() {
    stop();
    const auto d0 = u16(difficulty(0xF9020U));
    const u32 d0_2 = u32(s16(d0)) << 8;
    lng(0x30U, bit(0x13U, 0U) ? d0_2 : 0U - d0_2);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    palette(0x22U, 0U);
    anim(0x47342U, 0x100U);
    set(0x46036U);
    f_046036();
}

// P1 0x046036..0x04607F, state
void CampaignActor::f_046036() {
    collide_surface();
    if (bit(0x13U, 7U)) set(0x46080U);
    tick();
    if (u16(u32(strike(0x46A00U).hit_class)) != 0U) set(0x46080U);
    if (!offscreen(0x46A18U, false)) return;
    set(0x45DA8U);
}

// P1 0x046080..0x046083, state
void CampaignActor::f_046080() {
    f_045DA8();
}

// P1 0x046084..0x0460BD, state
void CampaignActor::f_046084() {
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    palette(0x117U, 0U);
    anim(0x4735CU, 0x100U);
    f_0460BE(u16((byte(0x8CU) & 3U) * 0xCU), 0x46A20U);
}

// P1 0x0460BE..0x0460E9, routine
void CampaignActor::f_0460BE(u16 d0, u32 a0) {
    lng(0x34U, r32(a0 + s16(d0)));
    lng(0x74U, r32(a0 + 4U + s16(d0)));
    const auto d0_2 = r32(a0 + 8U + s16(d0));
    lng(0x30U, bit(0x13U, 0U) ? d0_2 : 0U - d0_2);
    byte(0x13U) |= 0x20U;
    set(0x460EAU);
    f_0460EA();
}

// P1 0x0460EA..0x046123, state
void CampaignActor::f_0460EA() {
    lng(0x34U, lng(0x34U) + lng(0x74U));
    collide_surface();
    tick();
    if (bit(0x13U, 6U)) set(0x45DA8U);
    if (!offscreen(0x46A18U, false)) return;
    set(0x45DA8U);
}

// P1 0x046124..0x046157, state
void CampaignActor::f_046124() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x118U, 0U);
    anim(0x47402U, 0x100U);
    f_0460BE(u16(0U), 0x46A50U);
}

// P1 0x046158..0x046197, routine
void CampaignActor::f_046158() {
    if (word(0x6CU) == 0U) {
        byte(0x13U) |= 1U;
        byte(0x8EU) |= 1U;
    }
    if (word(0x6EU) != 0U) byte(0x8EU) |= 2U;
    word(0x82U, word(0x72U));
    byte(0x8AU) = u8(word(0x70U));
    const auto v = u32(word(0x74U));
    word(0x7EU, u16(v) != 0U ? v : 0x7FFFU);
    f_046198();
}

// P1 0x046198..0x0461AF, routine
void CampaignActor::f_046198() {
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    word(0x72U, 0U);
    word(0x74U, 0U);
}

// P1 0x0461B0..0x0461E9, routine
void CampaignActor::f_0461B0() {
    word(0x82U, word(0x72U));
    if (word(0x6CU) == 0U) {
        byte(0x13U) |= 1U;
        byte(0x8EU) |= 1U;
    }
    if (word(0x6EU) != 0U) byte(0x8EU) |= 2U;
    byte(0x84U) = u8(word(0x74U));
    byte(0x8AU) = u8(word(0x70U));
    f_046198();
}

// P1 0x0461EA..0x04624D, routine
void CampaignActor::f_0461EA() {
    snap_to_floor();
    refresh();
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    const auto got = spawn(0x45DB0U, 0xEU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    byte(0x89U) = 0xFFU;
    byte(0x5FU) = 0U;
    f_046484();
    palette(0x117U, 0U);
    lng(0x78U, 0x462F0U);
    byte(0x8DU) = 0U;
}

// P1 0x04624E..0x04626F, routine
void CampaignActor::f_04624E() {
    if (!bit(0x13U, 6U)) {
        fall_surface();
        return;
    }
    stop();
    stand();
}

// P1 0x046270..0x0462B7, routine
void CampaignActor::f_046270() {
    if (!bit(0x13U, 6U)) {
        fall_surface();
        return;
    }
    if (bit(0x8EU, 1U)) {
        lng(0x60U, 0U);
        stand();
        return;
    }
    const auto d0 = lng(0x78U);
    if (d0 == 0U) {
        stand();
        return;
    }
    f_F462A6(d0);
    f_04638C();
}

// P1 0x0462B8..0x0462EF, routine
void CampaignActor::f_0462B8() {
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) >= 0) {
        slide_surface();
        return;
    }
    const auto d0 = u32(s32(lng(0x70U)) >> 1);
    byte(0x8EU) = u8(byte(0x8EU) ^ 0x40U);
    lng(0x60U, bit(0x8EU, 6U) ? d0 : 0U - d0);
    word(0x80U, 0xFU);
    slide_surface();
}

// P1 0x0462F0..0x046347, routine
void CampaignActor::f_0462F0() {
    const auto v = lng(0x60U);
    if (v != 0U) {
        if (s32(v) < 0) {
            if (sword(0x3CU) < 0x20) lng(0x60U, 0U - lng(0x60U));
        } else {
            if (sword(0x3CU) > 0x120) lng(0x60U, 0U - lng(0x60U));
        }
        slide_surface();
        return;
    }
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) {
        slide_surface();
        return;
    }
    const auto d0 = lng(0x70U);
    lng(0x60U, sword(0x3CU) >= s16(r16(a0 + 0x3CU)) ? d0 : 0U - d0);
    slide_surface();
}

// P1 0x046348..0x04638B, routine
void CampaignActor::f_046348() {
    if (word(0x80U) == 0U) {
        word(0x80U, 0x1EU);
        const auto d0 = lng(0x70U);
        lng(0x60U, sword(0x3CU) <= 0xA0 ? d0 : 0U - d0);
        f_04638C();
    }
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        slide_surface();
        return;
    }
    lng(0x78U, 0x462B8U);
    slide_surface();
}

// P1 0x04638C..0x0463B5, routine
void CampaignActor::f_04638C() {
    const auto d0 = lng(0x60U);
    const auto d0_2 = u16((s32(d0) >= 0 ? d0 : 0U - d0) >> 8);
    const auto d0_3 = u16(s16(d0_2) >= 0x100 ? u32(d0_2) : 0x100U);
    word(0x26U, s16(d0_3) <= 0x400 ? d0_3 : 0x400U);
}

// P1 0x0463B6..0x0463EF, routine
bool CampaignActor::f_0463B6() {
    const auto v = lng(0x60U);
    if (bit(0x8EU, 7U) || v == 0U) return false;
    if (s32(v) < 0) {
        if (sword(0x3CU) <= 0x20) return true;
        return false;
    }
    if (sword(0x3CU) >= 0x120) return true;
    return false;
}

// P1 0x0463F0..0x046415, routine
bool CampaignActor::f_0463F0() {
    if (bit(0x8EU, 7U)) return false;
    if (f_04653E().carry) return true;
    if (!f_0464FE()) return true;
    return false;
}

// P1 0x046416..0x04643F, routine
bool CampaignActor::f_046416() {
    if (!f_0463F0()) {
        byte(0x88U) = u8(byte(0x88U) + 1U);
    } else {
        byte(0x88U) = 0U;
    }
    if (s8(byte(0x88U)) >= 6) return true;
    return false;
}

// P1 0x046440..0x046469, routine
bool CampaignActor::f_046440() {
    const auto v = word(0x3CU);
    const auto v_2 = word(0x82U);
    const auto flag = sword(0x60U) >= 0;
    return (flag ? s16(v - v_2) < 0 : s16(v_2 - v) < 0) != (flag ? overflows_sub<16>(v, v_2) : overflows_sub<16>(v_2, v)) ? false : true;
}

// P1 0x04646A..0x046483, routine
bool CampaignActor::f_04646A() {
    return sword(0x82U) < sword(0x3CU) ? false : true;
}

// P1 0x046484..0x0464A7, routine
void CampaignActor::f_046484() {
    if (f_0032BC(lng(0x6CU)).carry) return;
    const auto got = f_0034B0();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) return;
    lng(0x6CU, a0);
}

// P1 0x0464A8..0x0464FD, routine
bool CampaignActor::f_0464A8() {
    if (sword(0x3CU) < 0x20 || sword(0x3CU) > 0x120) return false;
    word(0x7CU, word(0x7CU) - 1U);
    if (sword(0x7CU) > 0) return false;
    word(0x7CU, 0U);
    difficulty(0xF91ACU);
    const auto d0 = lng(0x6CU);
    if (d0 == 0U) return false;
    const auto v = u16(word(0x3CU) - r16(d0 + 0x3CU));
    return (s16(v) >= 0 ? v : u16(0U - v)) < u16(d0);
}

// P1 0x0464FE..0x04653D, routine
bool CampaignActor::f_0464FE() {
    if (f_003400().carry) return false;
    const auto d0 = u32(difficulty(0xF91ACU));
    const auto d2 = lng(0x6CU);
    if (d2 == 0U) return false;
    const auto v = u16(word(0x3CU) - r16(d2 + 0x3CU));
    return (s16(v) >= 0 ? v : u16(0U - v)) < u16(d0);
}

// P1 0x04653E..0x046571, routine
auto CampaignActor::f_04653E() -> R04653E {
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) return {a0, false};
    const auto d0 = u32(difficulty(0xF91BEU));
    const auto v = u16(word(0x3CU) - r16(a0 + 0x3CU));
    return {a0, (s16(v) >= 0 ? v : u16(0U - v)) < u16(d0)};
}

// P1 0x046572..0x0465FB, routine
bool CampaignActor::f_046572() {
    if (f_04653E().carry) {
        if (bit(0x8EU, 1U)) return true;
        return false;
    }
    if (f_0464A8()) {
        const u8 d0 = f_0032BC(lng(0x6CU)).d0;
        if (f_0D4320(d0).d0 != 0U) {
            if (!bit(0x8AU, 0U)) {
                if (!bit(0x8EU, 1U)) return true;
            } else if (bit(0x8EU, 1U)) return true;
        } else {
            if (!bit(0x8AU, 1U)) {
                if (bit(0x8EU, 1U)) return true;
            } else if (!bit(0x8EU, 1U)) return true;
        }
    }
    return false;
}

// P1 0x0465FC..0x046641, routine
bool CampaignActor::f_0465FC() {
    const auto got = f_04653E();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    const u32 a0_2 = carry ? a0 : lng(0x6CU);
    if (a0_2 == 0U) return false;
    if (sword(0x3CU) > s16(r16(a0_2 + 0x3CU))) {
        if (bit(0x8EU, 0U)) return true;
        return false;
    }
    if (!bit(0x8EU, 0U)) return true;
    return false;
}

// P1 0x046642..0x046661, routine
bool CampaignActor::f_046642() {
    if (bit(0x8EU, 5U) || !bit(0x8EU, 4U)) return false;
    return true;
}

// P1 0x046662..0x0466BD, animation callback
void CampaignActor::f_046662() {
    const auto d0 = lng(0x30U);
    if (s32(!bit(0x13U, 0U) ? d0 : 0U - d0) >= 0) {
        byte(0x8BU) = u8(byte(0x8BU) - 1U);
        if (s8(byte(0x8BU)) < 0) byte(0x8BU) = 0xBU;
    } else {
        byte(0x8BU) = u8(byte(0x8BU) + 1U);
        if (s8(byte(0x8BU)) >= 0xC) byte(0x8BU) = 0U;
    }
    const auto v = u16((byte(0x8BU) & 0x7FU) << 1);
    byte(0x86U) = r8(s16(v) + 0x46A5CU);
    byte(0x87U) = r8(s16(v) + 0x46A5DU);
}

// P1 0x0466BE..0x046757, routine
void CampaignActor::f_0466BE() {
    const auto a0 = lng(0xCU);
    const auto v = r8(a0 + 0x87U);
    const auto v_2 = u16(s8(r8(a0 + 0x86U)));
    word(0x28U, (r8(a0 + 0x13U) & 1U) == 0U ? v_2 : 0U - v_2);
    word(0x2CU, s8(v));
    refresh();
    const auto a0_2 = lng(0xCU);
    word(0x1EU, r16(a0_2 + 0x1EU));
    byte(0x8EU) = r8(a0_2 + 0x8EU);
    u32 d1{};
    if (bit(0x8EU, 2U)) {
        word(0x1EU, word(0x1EU) + 1U);
        d1 = 0x469E8U;
    } else {
        word(0x1EU, word(0x1EU) - 1U);
        d1 = 0x469DCU;
    }
    const auto v_3 = u32(r8(a0_2 + 0x89U));
    lng(0x50U, u8(v_3) != 0xCU ? (u8(v_3) != 0xBU ? (u8(v_3) != 0xDU ? (s8(v_3) >= 0 ? d1 : 0U) : 0U) : 0U) : 0U);
    if (u8(v_3) == byte(0x89U)) return;
    byte(0x89U) = u8(v_3);
    f_04687E();
}

// P1 0x046758..0x046811, routine
void CampaignActor::f_046758() {
    refresh();
    const auto a0 = lng(0xCU);
    if ((r8(a0 + 0x13U) & 1U) != 0U) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    word(0x1EU, r16(a0 + 0x1EU) - 1U);
    const auto v = u8(r8(a0 + 0x8EU) ^ byte(0x8EU));
    byte(0x8EU) = r8(a0 + 0x8EU);
    byte(0x8DU) = r8(a0 + 0x8DU);
    if ((v & 0x20U) != 0U) {
        if (bit(0x8EU, 1U)) {
            anim(0x472D2U, 0x100U);
        } else {
            anim(0x472A4U, 0x100U);
        }
        lng(0x50U, bit(0x8EU, 5U) || byte(0x8DU) == 0U ? 0U : 0x469F4U);
        return;
    }
    if ((v & 4U) != 0U) {
        f_046812();
        lng(0x50U, bit(0x8EU, 5U) || byte(0x8DU) == 0U ? 0U : 0x469F4U);
        return;
    }
    if ((v & 2U) == 0U) {
        lng(0x50U, bit(0x8EU, 5U) || byte(0x8DU) == 0U ? 0U : 0x469F4U);
        return;
    }
    f_046812();
    lng(0x50U, bit(0x8EU, 5U) || byte(0x8DU) == 0U ? 0U : 0x469F4U);
}

// P1 0x046812..0x04687D, routine
void CampaignActor::f_046812() {
    if (bit(0x8EU, 5U)) {
        if (bit(0x8EU, 1U)) {
            anim(0x472D2U, 0x100U);
            return;
        }
        anim(0x472A4U, 0x100U);
        return;
    }
    if (bit(0x8EU, 1U)) {
        anim(0x4722EU, 0x100U);
    } else {
        anim(0x47200U, 0x100U);
    }
}

// P1 0x04687E..0x0468C1, routine
void CampaignActor::f_04687E() {
    const auto v = u16(byte(0x89U) & 0xFU);
    if (bit(0x8EU, 1U)) {
        const auto v_2 = u16(v + v);
        anim(r32(s16(v_2 + v_2) + 0x46AACU), 0x100U);
        return;
    }
    const auto v_3 = u16(v + v);
    anim(r32(s16(v_3 + v_3) + 0x46A74U), 0x100U);
}

// P1 0x0468C2..0x0468F3, animation callback
void CampaignActor::f_0468C2() {
    sound(0x10FFU);
    const auto got = spawn(0x45FDAU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0xFFE5U, 0x1FU);
}

// P1 0x0468F4..0x046925, animation callback
void CampaignActor::f_0468F4() {
    sound(0x10FFU);
    const auto got = spawn(0x45FDAU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0xFFE0U, 0x1FU);
}

// P1 0x046926..0x04694D, animation callback
u32 CampaignActor::f_046926() {
    const auto got = spawn(0x46124U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return a0;
    inherit(a0, 0xFFECU, 0x20U);
    return a0;
}

// P1 0x04694E..0x046959, animation callback
void CampaignActor::f_04694E() {
    const u32 a0 = f_046926();
    w8(a0 + 0x13U, r8(a0 + 0x13U) ^ 2U);
}

// P1 0x04695A..0x0469A7, animation callback
void CampaignActor::f_04695A() {
    const auto d0 = u8(rng());
    byte(0x8CU) = d0;
    auto d0_2 = u16((d0 & 1U) + 3U);
    while (ok) {
        const auto got = spawn(0x46084U, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 8U, 0x30U);
        w8(a0 + 0x8CU, byte(0x8CU));
        byte(0x8CU) = u8(byte(0x8CU) + 1U);
        if (s16(d0_2 - 1U) <= 0) break;
        d0_2 = u16(d0_2 - 1U);
    }
}

// P1 0x0469A8..0x0469AF, animation callback
void CampaignActor::f_0469A8() {
    byte(0x8EU) |= 4U;
}

// P1 0x0469B0..0x0469B7, animation callback
void CampaignActor::f_0469B0() {
    byte(0x8EU) &= 0xFBU;
}

// P1 0x0469B8..0x0469C9, animation callback
void CampaignActor::f_0469B8() {
    w8(lng(0xCU) + 0x8EU, r8(lng(0xCU) + 0x8EU) & 0xF7U);
    byte(0x8EU) &= 0xF7U;
}

// P1 0x0469CA..0x0469DB, animation callback
void CampaignActor::f_0469CA() {
    w8(lng(0xCU) + 0x8EU, r8(lng(0xCU) + 0x8EU) | 8U);
    byte(0x8EU) |= 8U;
}

// P1 0x053606..0x053643, routine
void CampaignActor::f_053606() {
    const auto a0 = lng(0x38U);
    if (a0 != 0x10C538U || r32(a0 + 0x2CU) != 0x531AEU) return;
    const auto v = u16(sword(0x28U) >> 4);
    const auto v_2 = u16(sword(0x2CU) >> 4);
    layer_rect(a0, 0x531F6U, v, u16(0U - v_2 + 7U), 1U, 1U, v, v_2);
}

// P1 0x05368A..0x053691, state
void CampaignActor::f_05368A() {
    set(0x53692U);
}

// P1 0x053692..0x0537D5, state
void CampaignActor::f_053692() {
    scene_sprites(0x53178U);
    f_000DDC(u16(0x26U), 0x10E76AU, 0x10C538U);
    f_000DDC(u16(0x26U), 0x10E76AU, 0x10D5BEU);
    f_000DDC(u16(0x26U), 0x10E76AU, 0x10E644U);
    f_000DDC(u16(0x26U), 0x10E76AU, 0x10E6CAU);
    f_096B12(u32(s32(r32(0x10E644U)) >> 1) - 0x100000U, r32(0x10E648U) + 0x80000U, 0x10E644U);
    f_096A74(u16(0U), u16(0x11U), 0x10E644U, 0x531D2U, 0x53252U);
    redraw_layer(0x10E644U);
    w16(0x10E66AU, 0x78U);
    w16(0x10E66CU, 0x78U);
    f_096A74(u16(0U), u16(0x11U), 0x10D5BEU, 0x531AEU, 0x53240U);
    redraw_layer(0x10D5BEU);
    w8(0x10C5B8U, r8(0x10C5B8U) | 8U);
    f_096A74(u16(0x74U), u16(0xBU), 0x10C538U, 0x531EAU, 0x53260U);
    redraw_layer(0x10C538U);
    f_096A74(u16(0U), u16(0x11U), 0x10E6CAU, 0x531BAU, 0x53246U);
    redraw_layer(0x10E6CAU);
    f_096842(0x10C538U);
    f_096842(0x10D5BEU);
    f_096842(0x10E644U);
    f_096842(0x10E6CAU);
    f_085E4A(u8(0U));
    leave();
}

// P1 0x0537D6..0x0537EB, stage hook
void CampaignActor::f_0537D6() {
    w32(0x10000AU, 0x53A9EU);
    w32(0x100006U, 0x537ECU);
}

// P1 0x053BDA..0x053BE5, state
void CampaignActor::f_053BDA() {
    byte(0x14U) |= 0x80U;
    leave();
}

// P1 0x053BE8..0x053C17, state
void CampaignActor::f_053BE8() {
    palette(0x442U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x54318U, 0x100U);
    set(0x53C18U);
    f_053C18();
}

// P1 0x053C18..0x053C3F, state
void CampaignActor::f_053C18() {
    f_003094();
    refresh();
    tick();
    if (!offscreen(0x5417AU)) return;
    set(0x53BDAU);
}

// P1 0x053C40..0x053C5B, state
void CampaignActor::f_053C40() {
    anim(0x544B8U, 0x100U);
    lng(0x70U, 0x5418AU);
    f_053C94();
}

// P1 0x053C5C..0x053C77, state
void CampaignActor::f_053C5C() {
    anim(0x544C4U, 0x100U);
    lng(0x70U, 0x54192U);
    f_053C94();
}

// P1 0x053C78..0x053C93, state
void CampaignActor::f_053C78() {
    anim(0x544D0U, 0x100U);
    lng(0x70U, 0x5419AU);
    f_053C94();
}

// P1 0x053C94..0x053CBF, routine
void CampaignActor::f_053C94() {
    palette(0x440U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    lng(0x30U, u32(sword(0x6CU)) << 8);
    set(0x53CC0U);
    f_053CC0();
}

// P1 0x053CC0..0x053CE7, state
void CampaignActor::f_053CC0() {
    advance();
    tick();
    if (sword(0x3CU) >= -0x80 && sword(0x3CU) <= 0x180) return;
    leave();
}

// P1 0x053CEA..0x053CEF, state
void CampaignActor::f_053CEA() {
    byte(0x76U) = 1U;
    f_053CF0();
}

// P1 0x053CF0..0x053D0F, state
void CampaignActor::f_053CF0() {
    byte(0x13U) |= 4U;
    palette(0x25U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_053D10();
}

// P1 0x053D10..0x053D59, state
void CampaignActor::f_053D10() {
    if (byte(0x76U) != 0U) {
        w8(0x105C3EU, 0U);
    } else {
        w8(0x105C3FU, 0U);
    }
    if (byte(0x76U) != 0U) {
        anim(0x54424U, 0x100U);
        set(0x53D5AU);
        f_053D5A();
        return;
    }
    anim(0x54384U, 0x100U);
    set(0x53D5AU);
    f_053D5A();
}

// P1 0x053D5A..0x053DE9, state
void CampaignActor::f_053D5A() {
    if (r8(byte(0x76U) != 0U ? 0x105C3EU : 0x105C3FU) == 0U) {
        word(0x26U, divu(0x200U, f_000D92()));
        refresh();
        tick();
        return;
    }
    w8(byte(0x76U) != 0U ? 0x105C3EU : 0x105C3FU, 0U);
    word(0x26U, 0x100U);
    if (byte(0x76U) != 0U) {
        anim(0x54452U, 0x100U);
        set(0x53DEAU);
        f_053DEA();
        return;
    }
    anim(0x543B2U, 0x100U);
    set(0x53DEAU);
    f_053DEA();
}

// P1 0x053DEA..0x053E01, state
void CampaignActor::f_053DEA() {
    refresh();
    if (!tick()) return;
    set(0x53D10U);
}

// P1 0x053E02..0x053E1D, routine
void CampaignActor::f_053E02(u8 d0) {
    w8(d0 != 0U ? 0x105C3EU : 0x105C3FU, 0xFFU);
}

// P1 0x053E1E..0x053E23, state
void CampaignActor::f_053E1E() {
    leave();
}

// P1 0x053E26..0x053EC5, state
void CampaignActor::f_053E26() {
    const auto d0 = u32(difficulty(0xF973CU));
    word(0x4EU, d0);
    word(0x74U, d0 >> 1);
    lng(0x50U, 0x541B8U);
    byte(0x77U) = 0U;
    palette(0x46EU, 0U);
    word(0x64U, 0x87E8U);
    word(0x1EU, 0x87E8U);
    f_003094();
    anim(0x54324U, 0x100U);
    const auto got = spawn(0x54026U, 0xEU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto got_2 = spawn(0x540C4U, 0xEU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) {
        set(0x53EC6U);
        f_053EC6();
        return;
    }
    inherit(a0_2, 0U, 0x80U);
    set(0x53EC6U);
    f_053EC6();
}

// P1 0x053EC6..0x053FB1, state
void CampaignActor::f_053EC6() {
    refresh();
    f_003094();
    tick();
    if (hurt()) {
        if (byte(0x58U) == 0xCU) {
            const auto a0 = u32(emitter(0x5420CU));
            w16(a0 + 0x64U, 0x8800U);
            w16(a0 + 0x1EU, 0x8800U);
        }
        byte(0x58U) = 0U;
        const auto v = u32(word(0x74U));
        if (s16(v) > sword(0x4EU)) {
            word(0x74U, v >> 1);
            const auto v_2 = u8(byte(0x77U) + 1U);
            const auto d0 = u8(s8(v_2) < 3 ? u32(v_2) : 2U);
            if (d0 != byte(0x77U)) {
                byte(0x77U) = d0;
                if (d0 != 1U) {
                    anim(0x5433CU, 0x100U);
                } else {
                    anim(0x54330U, 0x100U);
                }
                const auto a0_2 = u32(emitter(0x541E8U));
                w16(a0_2 + 0x64U, 0x8800U);
                w16(a0_2 + 0x1EU, 0x8800U);
                f_006322(u16(6U));
                sound(0x1035U);
            }
        }
    }
    if (bit(0x14U, 7U)) set(0x53FB2U);
    if (!offscreen(0x541A2U)) return;
    set(0x53FECU);
}

// P1 0x053FB2..0x053FEB, state
void CampaignActor::f_053FB2() {
    sound(0x1035U);
    f_00631E();
    const auto a0 = u32(emitter(0x541FAU));
    w16(a0 + 0x64U, 0x8800U);
    w16(a0 + 0x1EU, 0x8800U);
    f_054138();
    anim(0x54348U, 0x100U);
    f_053FEC();
}

// P1 0x053FEC..0x053FFD, state
void CampaignActor::f_053FEC() {
    byte(0x14U) |= 0x80U;
    f_090670();
    set(0x53FFEU);
    f_053FFE();
}

// P1 0x053FFE..0x054025, state
void CampaignActor::f_053FFE() {
    refresh();
    f_003094();
    tick();
    if (!offscreen(0x541A2U)) return;
    set(0x53BDAU);
}

// P1 0x054026..0x05405B, state
void CampaignActor::f_054026() {
    palette(0x46EU, 0U);
    word(0x64U, 0x87E8U);
    word(0x1EU, 0x87E8U);
    f_003094();
    anim(0x54354U, 0x100U);
    set(0x5405CU);
    f_05405C();
}

// P1 0x05405C..0x0540C3, state
void CampaignActor::f_05405C() {
    refresh();
    f_003094();
    tick();
    const auto v = u32(r8(lng(0xCU) + 0x77U));
    if (u8(v) != byte(0x77U)) {
        byte(0x77U) = u8(v);
        if (u8(v) != 1U) {
            anim(0x5436CU, 0x100U);
        } else {
            anim(0x54360U, 0x100U);
        }
    }
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) == 0U) return;
    set(0x53BDAU);
}

// P1 0x0540C4..0x0540E9, state
void CampaignActor::f_0540C4() {
    snap_to_floor();
    stand();
    f_09B664(0x5422AU);
    f_09B664(0x5425EU);
    set(0x540EAU);
    f_0540EA();
}

// P1 0x0540EA..0x054137, state
void CampaignActor::f_0540EA() {
    word(0x2CU, word(0x2CU) + 1U);
    refresh();
    terrain_slot(0x5429AU);
    word(0x2CU, word(0x2CU) - 1U);
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) == 0U) return;
    refresh();
    f_09B664(0x54244U);
    f_09B664(0x5427CU);
    free_terrain_slot();
    set(0x53BDAU);
}

// P1 0x054138..0x054147, routine
void CampaignActor::f_054138() {
    f_054148(0x10E6CAU);
    f_054148(0x10D5BEU);
}

// P1 0x054148..0x054169, routine
void CampaignActor::f_054148(u32 a0) {
    layer_rect(a0, 0x5430CU, 3U, 0U, 8U, 0xCU, 0x9FU, 0xBU);
}

// P1 0x0595DC..0x0595EF, state
void CampaignActor::f_0595DC() {
    f_090670();
    if (lng(0x6CU) == 0U) {
        fail("trap");
        return;
    }
    lng(0x6EU, (u32(word(0x6CU)) << 16) >> 5);
    palette(0x92U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    const auto d7 = lng(0x6EU);
    const auto d7_2 = u16((u16(d7) <= 0x8000U ? d7 : d7 + 0x10000U) >> 16);
    const auto d7_3 = u16(d7_2 <= 0xAU ? u32(d7_2) : 0xAU);
    anim(0x5957CU, r16(s16(d7_3 + d7_3) + 0x595C6U));
    lng(0x60U, 0U - lng(0x6EU));
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (!carry && r16(a0 + 0x28U) >= word(0x28U)) {
        byte(0x13U) |= 1U;
        lng(0x60U, lng(0x6EU));
    }
    snap_to_floor();
    sound(0x104FU);
    set(0x596B0U);
    f_0596B0();
}

// P1 0x0596B0..0x0596E5, state
void CampaignActor::f_0596B0() {
    f_05E442();
    if (bit(0x14U, 0U)) {
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        lng(0x60U, 0U - lng(0x60U));
    }
    tick();
    if (!offscreen(0x595BEU)) return;
    leave();
}

// P1 0x059844..0x059857, state
void CampaignActor::f_059844() {
    f_090670();
    if (lng(0x6EU) == 0U) {
        fail("trap");
        return;
    }
    byte(0x7CU) = 0U;
    byte(0x7AU) = 0U;
    byte(0x7BU) = 2U;
    lng(0x70U, (u32(word(0x70U)) << 16) >> 5);
    const auto a0 = u32(spawn(0x5995AU, 0x1DU).a0);
    w16(a0 + 0x6CU, word(0x6CU));
    w16(a0 + 0x6EU, word(0x6EU) + r16(0x10E7A0U));
    w32(a0 + 0x60U, lng(0x70U));
    w32(a0 + 0x74U, 0x596F2U);
    const auto a0_2 = u32(spawn(0x5995AU, 0x1DU).a0);
    w16(a0_2 + 0x6CU, word(0x6CU));
    w16(a0_2 + 0x6EU, word(0x6EU) + r16(0x10E7A0U));
    w32(a0_2 + 0x60U, lng(0x70U));
    w32(a0_2 + 0x74U, 0x596E6U);
    set(0x598F8U);
}

// P1 0x0598F8..0x05990F, state
void CampaignActor::f_0598F8() {
    word(0x78U, u16(random(0x1EU)) + 0x14U);
    set(0x59910U);
    f_059910();
}

// P1 0x059910..0x059959, state
void CampaignActor::f_059910() {
    if (byte(0x7BU) == 0U) {
        leave();
        return;
    }
    if (byte(0x7AU) == 0U) {
        const auto v = u32(word(0x78U));
        word(0x78U, v - 1U);
        if (u16(v) == 1U) byte(0x7AU) = 1U;
    }
    if (byte(0x7AU) != 3U) return;
    byte(0x7AU) = 0U;
    word(0x78U, u16(random(0x1EU)) + 0x14U);
}

// P1 0x05995A..0x0599C9, state
void CampaignActor::f_05995A() {
    lng(0x50U, 0x59824U);
    palette(0x92U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    if (!f_059B2E()) {
        if (word(0x6CU) == 0U) byte(0x13U) |= 1U;
    } else {
        if (word(0x6CU) == 0U) byte(0x13U) |= 1U;
    }
    f_003076(r16(s16(((r16(lng(0x74U) + 0xAU) << 1) + word(0x6CU)) << 1) + 0x59830U), u16(0U));
    snap_to_floor();
    f_0599CA();
}

// P1 0x0599CA..0x0599DF, state
void CampaignActor::f_0599CA() {
    anim(r32(lng(0x74U)), 0x100U);
    set(0x599E0U);
    f_0599E0();
}

// P1 0x0599E0..0x059A25, state
void CampaignActor::f_0599E0() {
    f_059B10();
    if (gone) return;
    f_059B38();
    const auto a3 = lng(0xCU);
    if (!f_059B2E()) {
        if (r8(a3 + 0x7AU) == 2U) set(0x59A26U);
    } else {
        if (r8(a3 + 0x7AU) == 1U) set(0x59A26U);
    }
    stand();
    tick();
}

// P1 0x059A26..0x059A3D, state
void CampaignActor::f_059A26() {
    anim(r32(lng(0x74U) + 4U), 0x100U);
    set(0x59A3EU);
    f_059A3E();
}

// P1 0x059A3E..0x059A7F, state
void CampaignActor::f_059A3E() {
    f_059B10();
    if (gone) return;
    f_059B38();
    stand();
    if (!tick()) return;
    const auto a3 = lng(0xCU);
    if (!f_059B2E()) {
        w8(a3 + 0x7AU, 3U);
        set(0x599CAU);
        return;
    }
    w8(a3 + 0x7AU, 2U);
    set(0x599CAU);
}

// P1 0x059A80..0x059AE9, state
void CampaignActor::f_059A80() {
    const auto d7 = lng(0x60U);
    const auto d7_2 = u16((u16(d7) <= 0x8000U ? d7 : d7 + 0x10000U) >> 16);
    const auto d7_3 = u16(d7_2 <= 0xAU ? u32(d7_2) : 0xAU);
    anim(0x5957CU, r16(s16(d7_3 + d7_3) + 0x595C6U));
    rng();
    const auto minus = rng_was_minus();
    if (minus) lng(0x60U, 0U - lng(0x60U));
    byte(0x13U) &= 0xFEU;
    if (sword(0x60U) >= 0) byte(0x13U) |= 1U;
    sound(0x104FU);
    set(0x59AEAU);
    f_059AEA();
}

// P1 0x059AEA..0x059B0F, state
void CampaignActor::f_059AEA() {
    f_059B10();
    if (gone) return;
    f_05E442();
    if (!bit(0x14U, 0U)) {
        tick();
        return;
    }
    lng(0x60U, 0U - lng(0x60U));
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    tick();
}

// P1 0x059B10..0x059B2D, routine
void CampaignActor::f_059B10() {
    if (!offscreen(0x5981CU)) return;
    const auto a4 = lng(0xCU);
    w8(a4 + 0x7BU, r8(a4 + 0x7BU) - 1U);
    leave();
}

// P1 0x059B2E..0x059B37, routine
bool CampaignActor::f_059B2E() {
    return r16(lng(0x74U) + 0xAU) == 0U;
}

// P1 0x059B38..0x059B89, routine
void CampaignActor::f_059B38() {
    if (word(0x6EU) < r16(0x10E7A0U)) {
        if (hurt()) {
            const auto v = byte(0x58U);
            u32 a4 = 0x59838U;
            while (ok) {
                const auto v_2 = u32(r8(a4));
                if (u8(v_2) == 0U) break;
                if (u8(v_2) == v) {
                    w8(lng(0xCU) + 0x7CU, 0xFFU);
                    byte(0x58U) = 0U;
                    return;
                }
                a4 = a4 + 1U;
            }
        }
    }
    if (r8(lng(0xCU) + 0x7CU) == 0U) {
        byte(0x58U) = 0U;
        return;
    }
    set(0x59A80U);
    byte(0x58U) = 0U;
}

// P1 0x059CF2..0x059D7F, state
void CampaignActor::f_059CF2() {
    f_090670();
    word(0x4EU, u16(difficulty(0xF77A8U)));
    lng(0x50U, 0x59BC2U);
    palette(0x95U, 0U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    anim(0x59BDAU, 0x100U);
    snap_to_floor();
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    word(0x72U, 0U);
    word(0x74U, 0U);
    lng(0x60U, 0U);
    stand();
    refresh();
    terrain_slot(0x59B92U);
    registry(0x59BB4U);
    set(0x59D80U);
    f_059D80();
}

// P1 0x059D80..0x059E19, state
void CampaignActor::f_059D80() {
    hurt();
    if (!bit(0x14U, 7U)) {
        stand();
        tick();
        terrain_slot(0x59B92U);
        if (!offscreen(0x59B8AU)) return;
        f_059E1A();
        return;
    }
    lng(0x50U, 0U);
    const auto a0 = u32(spawn(0x59ECCU, 0x1DU).a0);
    place(a0, 0U, 0x10U);
    w16(a0 + 0x6EU, (u8(rng()) & 1U) + 3U);
    debris_shower(0U, 0U, 16U, 0x0AU, 7U, 4U, 7U, 4U, 1U);
    const auto a0_2 = u32(spawn(0x50AEU, 0x2CU, 0x1013ECU).a0);
    w16(a0_2 + 0x64U, 0x1001U);
    w16(a0_2 + 0x1EU, 0x1001U);
    set(0x59E1AU);
}

// P1 0x059E1A..0x059E2F, state
void CampaignActor::f_059E1A() {
    sound(0x102EU);
    free_terrain_slot();
    leave();
}

// P1 0x059ECC..0x059F43, state
void CampaignActor::f_059ECC() {
    refresh();
    word(0x6CU, 0U);
    const auto d0 = u16(random(7U));
    byte(0x7AU) = r8(s16(d0) + 0x59EC4U);
    while (ok) {
        const auto a0 = u32(spawn(0x59F54U, 0x1DU).a0);
        place(a0, 0U, 0U);
        u8 v{};
        while (ok) {
            v = u8(word(0x6CU));
            if ((shr(byte(0x7AU), v & 7U) & 1U) != 0U) break;
            word(0x6CU, word(0x6CU) + 1U);
        }
        const u32 d7 = v * 0x10U;
        w32(a0 + 0x30U, r32(d7 + 0x59E32U));
        w32(a0 + 0x34U, r32(d7 + 0x59E36U));
        w32(a0 + 0x72U, r32(d7 + 0x59E3AU));
        w32(a0 + 0x76U, r32(d7 + 0x59E3EU));
        word(0x6CU, word(0x6CU) + 1U);
        const auto v_2 = u32(word(0x6EU));
        word(0x6EU, v_2 - 1U);
        if (u16(v_2) == 1U) break;
    }
    set(0x59F44U);
    f_059F44();
}

// P1 0x059F44..0x059F53, state
void CampaignActor::f_059F44() {
    if (word(0x70U) != 0U) return;
    leave();
}

// P1 0x059F54..0x059FCD, state
void CampaignActor::f_059F54() {
    word(0x6CU, 8U);
    byte(0x7BU) = 0U;
    lng(0x50U, 0x59BCEU);
    word(0x4EU, 1U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    palette(0xA3U, 0U);
    const auto v = word(0x30U);
    u16 d7{};
    if (s16(v) >= 0) {
        d7 = v;
    } else {
        byte(0x13U) |= 1U;
        d7 = u16(0U - v);
    }
    const auto v_2 = word(0x34U);
    const auto v_3 = u32(u16(d7 + (s16(v_2) >= 0 ? v_2 : 0U - v_2)) >> 1);
    const auto d7_2 = u16(u16(v_3) <= 8U ? u32(u16(v_3)) : 8U);
    anim(0x59BE6U, r16(s16(d7_2 + d7_2) + 0x59EB2U));
    set(0x59FCEU);
}

// P1 0x059FCE..0x059FDB, state
void CampaignActor::f_059FCE() {
    const auto v = u32(word(0x6CU));
    word(0x6CU, v - 1U);
    if (u16(v) != 1U) {
        f_05A00A();
        return;
    }
    set(0x59FDCU);
    f_059FDC();
}

// P1 0x059FDC..0x05A009, state
void CampaignActor::f_059FDC() {
    hurt();
    byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_05A00A();
        return;
    }
    anim(0x59C8CU, 0x100U);
    byte(0x7BU) = 0xFFU;
    set(0x5A00AU);
    f_05A00A();
}

// P1 0x05A00A..0x05A03B, state
void CampaignActor::f_05A00A() {
    collide_surface();
    if (bit(0x13U, 6U)) set(0x5A03CU);
    if (!tick()) {
        lng(0x30U, lng(0x30U) + lng(0x72U));
        lng(0x34U, lng(0x34U) + lng(0x76U));
        return;
    }
    const auto a4 = lng(0xCU);
    w16(a4 + 0x70U, r16(a4 + 0x70U) - 1U);
    leave();
}

// P1 0x05A03C..0x05A061, state
void CampaignActor::f_05A03C() {
    if (byte(0x7BU) == 0U) anim(0x59C8CU, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    set(0x5A062U);
    f_05A062();
}

// P1 0x05A062..0x05A081, state
void CampaignActor::f_05A062() {
    collide_surface();
    if (!tick()) return;
    const auto a4 = lng(0xCU);
    w16(a4 + 0x70U, r16(a4 + 0x70U) - 1U);
    leave();
}

// P1 0x05A12E..0x05A135, animation callback
void CampaignActor::f_05A12E() {
    word(0x6EU, 1U);
}

// P1 0x05A1C2..0x05A1C9, animation callback
void CampaignActor::f_05A1C2() {
    word(0x6EU, 5U);
}

// P1 0x05A226..0x05A24B, animation callback
void CampaignActor::f_05A226() {
    if (word(0x6CU) < 0x14U) return;
    word(0x6CU, 0x14U);
    if ((u8(rng()) & 0xFU) != 0U) return;
    word(0x6EU, 8U);
}

// P1 0x05A29A..0x05A2A1, animation callback
void CampaignActor::f_05A29A() {
    word(0x6EU, 5U);
}

// P1 0x05A2A2..0x05A2B3, state
void CampaignActor::f_05A2A2() {
    palette(0x4BCU, 0U);
    f_05A2D4();
}

// P1 0x05A2B4..0x05A2C5, state
void CampaignActor::f_05A2B4() {
    palette(0x4BDU, 0U);
    f_05A2D4();
}

// P1 0x05A2C6..0x05A2D3, state
void CampaignActor::f_05A2C6() {
    palette(0x4BEU, 0U);
    f_05A2D4();
}

// P1 0x05A2D4..0x05A345, routine
void CampaignActor::f_05A2D4() {
    f_090670();
    word(0x64U, 0x8821U);
    word(0x1EU, 0x8821U);
    anim(0x5A08AU, 0x100U);
    snap_to_floor();
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x6EU, 0U);
    refresh();
    lng(0x60U, 0xFFFF0000U);
    lng(0x70U, 0xC00U);
    byte(0x13U) |= 1U;
    if (sword(0x3CU) >= 0xA0) {
        set(0x5A346U);
        return;
    }
    lng(0x60U, 0U - lng(0x60U));
    lng(0x70U, 0U - lng(0x70U));
    byte(0x13U) &= 0xFEU;
    set(0x5A346U);
}

// P1 0x05A346..0x05A373, state
void CampaignActor::f_05A346() {
    const auto v = word(0x6EU);
    const auto v_2 = u16(v + v);
    f_F5A356(r32(s16(v_2 + v_2) + 0x5A374U));
    tick();
    if (!offscreen(0x5A082U)) return;
    leave();
}

// P1 0x05A3E8..0x05A457, routine
void CampaignActor::f_05A3E8() {
    word(0x6CU, word(0x6CU) + 1U);
    f_05E442();
    if (!bit(0x14U, 0U)) {
        if (word(0x6CU) >= 0x1EU) {
            word(0x6CU, 0x1EU);
            if ((u8(rng()) & 0x3FU) == 0U) word(0x6EU, 6U);
        }
    } else {
        word(0x6EU, 6U);
    }
    if (!bit(0x13U, 6U)) return;
    if (ledge_ahead(u16(!bit(0x13U, 0U) ? 8U : 0xFFF8U))) return;
    word(0x6EU, 0xAU);
}

// P1 0x05A458..0x05A491, routine
void CampaignActor::f_05A458() {
    word(0x6EU, 2U);
    anim(0x5A136U, 0x100U);
    lng(0x30U, 0x38000U);
    lng(0x34U, 0x7000U);
    if (!bit(0x13U, 0U)) {
        collide_surface();
        return;
    }
    lng(0x30U, 0U - lng(0x30U));
    collide_surface();
}

// P1 0x05A492..0x05A4D5, routine
void CampaignActor::f_05A492() {
    collide_surface();
    lng(0x34U, lng(0x34U) - 0x14000U);
    const auto d7 = lng(0x70U);
    if (s32(d7) >= 0) {
        const auto v = lng(0x30U) + d7;
        lng(0x30U, v);
        if (s32(v) >= 0) lng(0x30U, 0U);
    } else {
        const auto v_2 = lng(0x30U) + d7;
        lng(0x30U, v_2);
        if (s32(v_2) < 0) lng(0x30U, 0U);
    }
    if (!bit(0x13U, 6U)) return;
    word(0x6EU, 3U);
}

// P1 0x05A4D6..0x05A4F5, routine
void CampaignActor::f_05A4D6() {
    word(0x6EU, 4U);
    lng(0x60U, 0U);
    anim(0x5A160U, 0x100U);
    f_05E442();
}

// P1 0x05A4F6..0x05A4FB, routine
void CampaignActor::f_05A4F6() {
    f_05E442();
}

// P1 0x05A4FC..0x05A531, routine
void CampaignActor::f_05A4FC() {
    word(0x6EU, 0U);
    lng(0x60U, 0xFFFF0000U);
    if (!bit(0x13U, 0U)) lng(0x60U, 0U - lng(0x60U));
    word(0x6CU, 0U);
    anim(0x5A08AU, 0x100U);
    f_05E442();
}

// P1 0x05A532..0x05A555, routine
void CampaignActor::f_05A532() {
    word(0x6EU, 7U);
    lng(0x60U, 0U);
    word(0x6CU, 0U);
    anim(0x5A1CAU, 0x100U);
    f_05E442();
}

// P1 0x05A556..0x05A55F, routine
void CampaignActor::f_05A556() {
    word(0x6CU, word(0x6CU) + 1U);
    f_05E442();
}

// P1 0x05A560..0x05A57F, routine
void CampaignActor::f_05A560() {
    word(0x6EU, 9U);
    lng(0x60U, 0U);
    anim(0x5A24CU, 0x100U);
    f_05E442();
}

// P1 0x05A580..0x05A585, routine
void CampaignActor::f_05A580() {
    f_05E442();
}

// P1 0x05A586..0x05A5A5, routine
void CampaignActor::f_05A586() {
    word(0x6EU, 0xBU);
    lng(0x60U, 0U);
    anim(0x5A0F4U, 0x100U);
    f_05E442();
}

// P1 0x05A5A6..0x05A5AB, routine
void CampaignActor::f_05A5A6() {
    f_05E442();
}

// P1 0x05ACA8..0x05ACDB, animation callback
void CampaignActor::f_05ACA8() {
    const u32 a0 = f_05E4DE(u16(0U), u16(0U), u16(0x30U), u16(0xFFFFU), u8(0U), u16(word(0x6EU) == 0U ? 0U : 1U));
    lng(0x70U, a0);
    lng(0x74U, r32(a0 + 0xCU));
    byte(0x80U) = 0xFFU;
}

// P1 0x05ACDC..0x05ACE5, animation callback
void CampaignActor::f_05ACDC() {
    w8(lng(0xCU) + 0x7FU, 0xFFU);
}

// P1 0x05ACE6..0x05ACF1, animation callback
void CampaignActor::f_05ACE6() {
    byte(0x7FU) = r8(lng(0xCU) + 0x7FU);
}

// P1 0x05ACF2..0x05AD19, animation callback
void CampaignActor::f_05ACF2() {
    const auto a4 = lng(0xCU);
    const auto v = u16(r16(a4 + 0x3CU) - word(0x3CU));
    if (s16(s16(v) >= 0 ? v : 0U - v) >= 0x28) return;
    w8(a4 + 0x7EU, 0xFFU);
    byte(0x7EU) = 0xFFU;
    lng(0x60U, 0U);
}

// P1 0x05AD1A..0x05AD37, animation callback
void CampaignActor::f_05AD1A() {
    if (word(0x6EU) == 0U) {
        lng(0x60U, 0xFFFC8000U);
        return;
    }
    lng(0x60U, 0x3C000U);
}

// P1 0x05AD38..0x05AD41, animation callback
void CampaignActor::f_05AD38() {
    w8(lng(0xCU) + 0x82U, 0xFFU);
}

// P1 0x05AD42..0x05AD4B, animation callback
void CampaignActor::f_05AD42() {
    w8(lng(0xCU) + 0x82U, 0U);
}

// P1 0x05AD4C..0x05AD5B, animation callback
void CampaignActor::f_05AD4C() {
    byte(0x83U) = u8((u8(rng()) & 3U) == 0U ? 0xFFU : 0U);
}

// P1 0x05AD5C..0x05AD65, animation callback
void CampaignActor::f_05AD5C() {
    w8(lng(0xCU) + 0x84U, 0xFFU);
}

// P1 0x05B166..0x05B17D, animation callback
void CampaignActor::f_05B166() {
    byte(0x86U) = 0U;
    if ((u8(rng()) & 3U) != 0U) return;
    byte(0x86U) = 0xFFU;
}

// P1 0x05B17E..0x05B195, animation callback
void CampaignActor::f_05B17E() {
    lng(0x60U, 0x10000U);
    if (!bit(0x13U, 0U)) return;
    lng(0x60U, 0U - lng(0x60U));
}

// P1 0x05B196..0x05B1E5, animation callback
void CampaignActor::f_05B196() {
    byte(0x85U) = 0U;
    if (sword(0x7CU) >= 3) {
        if (bit(0x13U, 0U)) byte(0x85U) = 0xFFU;
        return;
    }
    if (sword(0x7CU) > -3) {
        if ((u8(rng()) & 3U) != 0U) return;
        byte(0x85U) = 0xFFU;
        return;
    }
    if (!bit(0x13U, 0U)) byte(0x85U) = 0xFFU;
}

// P1 0x05B1E6..0x05B1ED, animation callback
void CampaignActor::f_05B1E6() {
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
}

// P1 0x05B1EE..0x05B203, animation callback
void CampaignActor::f_05B1EE() {
    if (s32(lng(0x60U)) >= 0) {
        word(0x7CU, word(0x7CU) - 1U);
        return;
    }
    word(0x7CU, word(0x7CU) + 1U);
}

// P1 0x05B204..0x05B221, animation callback
void CampaignActor::f_05B204() {
    byte(0x85U) = 0U;
    if ((word(0x6EU) != 0U ? 0xFFU : 0U) == (bit(0x13U, 0U) ? 0xFFU : 0U)) return;
    byte(0x85U) = 0xFFU;
}

// P1 0x05B22A..0x05B283, state
void CampaignActor::f_05B22A() {
    f_090670();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x92U, 0U);
    anim(0x5B044U, 0x100U);
    f_05B3DA();
    word(0x7CU, 0U);
    word(0x6CU, word(0x6CU) + r16(0x10E7A0U));
    if (word(0x6EU) != 0U) byte(0x13U) |= 1U;
    snap_to_floor();
    set(0x5B284U);
    f_05B284();
}

// P1 0x05B284..0x05B2D9, state
void CampaignActor::f_05B284() {
    if (word(0x6CU) == 0xFFFFU) {
        f_05B2DA();
        return;
    }
    if (r16(0x10E7A0U) <= word(0x6CU)) {
        f_05B2DA();
        return;
    }
    const auto a0 = u32(spawn(0x5B340U, 0x1DU).a0);
    place(a0, u16((word(0x6EU) != 0U ? 0xFFC0U : 0x180U) - word(0x3CU)), 0x10U);
    w16(a0 + 0x6CU, word(0x6CU));
    w16(a0 + 0x6EU, word(0x6EU));
    set(0x5B2DAU);
    f_05B2DA();
}

// P1 0x05B2DA..0x05B31D, state
void CampaignActor::f_05B2DA() {
    if (byte(0x7EU) != 0U) {
        anim(0x5AD66U, 0x100U);
        lng(0x60U, 0U);
        set(0x5B31EU);
        f_05B31E();
        return;
    }
    f_05E442();
    tick();
    if (!offscreen(0x5B222U)) return;
    leave();
}

// P1 0x05B31E..0x05B33F, state
void CampaignActor::f_05B31E() {
    stand();
    tick();
    if (!offscreen(0x5B222U)) return;
    leave();
}

// P1 0x05B340..0x05B393, state
void CampaignActor::f_05B340() {
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    palette(0x114U, 0U);
    anim(0x5A5ACU, 0x100U);
    snap_to_floor();
    f_05B3DA();
    lng(0x60U, 0xFFFD8000U);
    if (word(0x6EU) == 0U) {
        set(0x5B394U);
        f_05B394();
        return;
    }
    byte(0x13U) |= 1U;
    lng(0x60U, 0U - lng(0x60U));
    set(0x5B394U);
    f_05B394();
}

// P1 0x05B394..0x05B3B7, state
void CampaignActor::f_05B394() {
    if (byte(0x80U) == 0U) {
        f_05B3B8();
        return;
    }
    if (f_0022B4()) {
        f_05B3B8();
        return;
    }
    byte(0x81U) = 0xFFU;
    w8(lng(0xCU) + 0x81U, 0xFFU);
    set(0x5B3B8U);
    f_05B3B8();
}

// P1 0x05B3B8..0x05B3D9, state
void CampaignActor::f_05B3B8() {
    f_05E442();
    tick();
    if (!offscreen(0x5B222U)) return;
    leave();
}

// P1 0x05B3DA..0x05B403, routine
void CampaignActor::f_05B3DA() {
    byte(0x7EU) = 0U;
    byte(0x7FU) = 0U;
    byte(0x80U) = 0U;
    byte(0x81U) = 0U;
    byte(0x82U) = 0U;
    byte(0x83U) = 0U;
    byte(0x84U) = 0U;
    byte(0x85U) = 0U;
    byte(0x86U) = 0U;
    byte(0x87U) = 0U;
}

// P1 0x068E22..0x068ED9, state
void CampaignActor::f_068E22() {
    palette(0x121U, 0U);
    flash_palette(0x122U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    lng(0x50U, 0x68DAEU);
    word(0x4EU, u16(difficulty(0xF99ECU)));
    snap_to_floor();
    lng(0x60U, 0xFFFD4000U);
    refresh();
    if (sword(0x3CU) < 0xA0) lng(0x60U, 0U - lng(0x60U));
    if (word(0x6CU) == 0U) {
        anim(0x687B0U, 0x100U);
    } else {
        byte(0x13U) |= 1U;
        anim(0x687DEU, 0x100U);
    }
    byte(0x7EU) = 0xFFU;
    byte(0x7FU) = 0U;
    sound(0x105DU);
    spawn(0x69250U, 0x1DU);
    set(0x68EDAU);
    f_068EDA();
}

// P1 0x068EDA..0x068F3D, state
void CampaignActor::f_068EDA() {
    lng(0x78U, lng(0x78U) + lng(0x60U));
    const auto v = word(0x78U);
    if (s16(s16(v) >= 0 ? v : 0U - v) <= sword(0x6EU)) {
        f_05E442();
        tick();
        f_0692CE();
        if (!offscreen(0x68DBAU)) return;
        leave_with_children();
        return;
    }
    lng(0x74U, 0xC000U);
    if (s32(lng(0x60U)) >= 0) lng(0x74U, 0U - lng(0x74U));
    anim(0x6880CU, 0x100U);
    set(0x68F3EU);
    f_068F3E();
}

// P1 0x068F3E..0x068F93, state
void CampaignActor::f_068F3E() {
    u32 d7{};
    u32 v{};
    u32 v_2{};
    d7 = lng(0x74U);
    if (s32(d7) < 0) {
        v = lng(0x60U) + d7;
        lng(0x60U, v);
        if (s32(v) >= 0) goto at_068F7A;
    } else {
        v_2 = lng(0x60U) + d7;
        lng(0x60U, v_2);
        if (s32(v_2) < 0) goto at_068F7A;
    }
    f_05E442();
    tick();
    f_0692CE();
    if (!offscreen(0x68DBAU)) return;
    leave_with_children();
    return;
at_068F7A:
    lng(0x60U, 0U);
    anim(0x68818U, 0x100U);
    set(0x68F94U);
    f_068F94();
}

// P1 0x068F94..0x0690AB, state
void CampaignActor::f_068F94() {
    if (word(0x72U) != 0U) {
        const auto v = u32(word(0x72U));
        word(0x72U, v - 1U);
        if (u16(v) == 1U) {
            word(0x72U, 0U);
            byte(0x7EU) = 0U;
        }
    }
    hurt();
    byte(0x58U) = 0U;
    if (byte(0x7EU) != 0U) {
        byte(0x14U) &= 0x7FU;
        word(0x4EU, u16(difficulty(0xF99ECU)));
    } else if (bit(0x14U, 7U)) {
        word(0x7CU, 0xAU);
        lng(0x60U, 0U);
        anim(0x688CCU, 0x100U);
        free_children();
        f_0062AA();
        auto d7 = u16(5U);
        const auto d6 = u16(word(0x6CU) == 0U ? 0xFFD0U : 0xFFECU);
        const auto d5 = u16(0x20U);
        while (ok) {
            const auto a0 = u32(spawn(0x6918AU, 0x2CU, 0x1013ECU).a0);
            const auto d0 = u8(rng());
            const auto d0_2 = u8(rng());
            place(a0, u16((d0_2 & 0x3FU) + d6), u16((d0 & 0x1FU) + d5));
            const auto v_2 = u16(d7 - 1U);
            if (v_2 == 0xFFFFU) break;
            d7 = v_2;
        }
        emitter(0x68DD0U);
        f_090670();
        sound(0x1035U);
        set(0x690ACU);
        f_0690AC();
        return;
    }
    stand();
    tick();
    f_0692CE();
    if (!offscreen(0x68DBAU)) return;
    leave_with_children();
}

// P1 0x0690AC..0x069115, state
void CampaignActor::f_0690AC() {
    stand();
    tick();
    if (bit(0x13U, 0U)) {
        terrain_slot(0x68CF8U);
    } else {
        terrain_slot(0x68C66U);
    }
    if (word(0x70U) == 0U) {
        const auto v = u32(word(0x7CU));
        word(0x7CU, v - 1U);
        if (u16(v) == 1U) {
            sound(0x1035U);
            f_0062AA();
            leave();
            return;
        }
    }
    if (!offscreen(0x68DBAU)) return;
    leave_with_children();
}

// P1 0x069118..0x06916F, state
void CampaignActor::f_069118() {
    f_003076(u16(0U), u16(8U));
    palette(0x121U, 0U);
    flash_palette(0x122U);
    word(0x64U, 0x8838U);
    word(0x1EU, 0x8838U);
    anim(0x6890EU, 0x100U);
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        set(0x69170U);
        f_069170();
        return;
    }
    byte(0x13U) |= 1U;
    set(0x69170U);
    f_069170();
}

// P1 0x069170..0x069189, state
void CampaignActor::f_069170() {
    refresh();
    f_003094();
    f_002DD6();
    tick();
}

// P1 0x06918A..0x0691EF, state
void CampaignActor::f_06918A() {
    palette(0x123U, 0U);
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    anim(0x6891AU, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0U - ((u16(rng()) & 0x1FFFU) + 0x2000U));
    word(0x6CU, 0U);
    f_06921A();
    word(0x26U, (u8(rng()) & 0x3FU) + 0xE0U);
    set(0x691F0U);
    f_0691F0();
}

// P1 0x0691F0..0x069219, state
void CampaignActor::f_0691F0() {
    word(0x6CU, word(0x6CU) + 1U);
    const u32 v = word(0x6CU) & 7U;
    word(0x6CU, v);
    if (u16(v) == 0U) f_06921A();
    advance();
    if (!tick()) return;
    leave();
}

// P1 0x06921A..0x06924F, routine
void CampaignActor::f_06921A() {
    const auto d0 = u16(rng());
    const auto v = u16(d0 & 0xFFFU);
    if ((u8(rng()) & 1U) != 0U) {
        word(0x32U, 0U - v);
        word(0x30U, 0xFFFFU);
        return;
    }
    word(0x32U, v);
    word(0x30U, 0U);
}

// P1 0x069250..0x069273, state
void CampaignActor::f_069250() {
    f_003076(u16(0U), u16(0U));
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        set(0x69274U);
        f_069274();
        return;
    }
    byte(0x13U) |= 1U;
    set(0x69274U);
    f_069274();
}

// P1 0x069274..0x0692CD, state
void CampaignActor::f_069274() {
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U) {
        free_terrain_slot();
        leave();
        return;
    }
    if (!f_0022C2().carry) {
        free_terrain_slot();
        leave();
        return;
    }
    refresh();
    if (!bit(0x13U, 0U)) {
        terrain_slot(0x68D8AU);
        return;
    }
    terrain_slot(0x68D9CU);
}

// P1 0x0692CE..0x06931F, routine
void CampaignActor::f_0692CE() {
    if (byte(0x7FU) != 0U) {
        if (bit(0x13U, 0U)) {
            terrain_slot(0x68BF8U);
            return;
        }
        terrain_slot(0x68B8AU);
        return;
    }
    if (bit(0x13U, 0U)) {
        terrain_slot(0x68B1CU);
    } else {
        terrain_slot(0x68AAEU);
    }
}

// P1 0x0694EE..0x06957D, state
void CampaignActor::f_0694EE() {
    if (f_05E45E()) {
        leave();
        return;
    }
    f_05E472();
    if (f_05E420()) {
        f_05E416();
        f_05E478();
        leave();
        return;
    }
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x3ACU, 0U);
    anim(0x6933CU, 0x100U);
    lng(0x50U, 0x69328U);
    byte(0x92U) = 0U;
    byte(0x91U) = 0U;
    byte(0x90U) = 0U;
    byte(0x93U) = 0U;
    word(0x4EU, 0xAU);
    word(0x7CU, 0U);
    word(0x7EU, 0U);
    u32 a4 = a + 0x80U;
    auto d7 = u16(3U);
    while (ok) {
        w32(a4, 0xFFFFFFFFU);
        if (u16(d7 - 1U) == 0xFFFFU) break;
        a4 = a4 + 4U;
        d7 = u16(d7 - 1U);
    }
    snap_to_floor();
    set(0x6957EU);
}

// P1 0x06957E..0x0695B5, state
void CampaignActor::f_06957E() {
    refresh();
    const auto got = f_05E39E();
    const u32 a1 = got.a1;
    const auto carry = got.carry;
    if (!carry) {
        f_0698D6();
        return;
    }
    lng(0x6CU, a1);
    lng(0x30U, 0xFFFD0000U);
    byte(0x13U) &= 0xFEU;
    if (f_0699A8()) {
        f_0695B6();
        return;
    }
    lng(0x30U, 0U - lng(0x30U));
    byte(0x13U) |= 1U;
    f_0695B6();
}

// P1 0x0695B6..0x0695D3, state
void CampaignActor::f_0695B6() {
    lng(0x34U, 0U);
    anim(0x6933CU, 0x100U);
    byte(0x93U) = 0U;
    set(0x695D4U);
    f_0695D4();
}

// P1 0x0695D4..0x06967D, state
void CampaignActor::f_0695D4() {
    u32 d2{};
    u32 d3{};
    bool carry{};
    collide_surface();
    if (!bit(0x13U, 6U)) lng(0x34U, lng(0x34U) - 0x8000U);
    tick();
    d2 = u32(kFromElsewhere);
    d3 = u32(kFromElsewhere);
    if (!bit(0x14U, 0U)) {
        carry = f_0699C4();
        if (carry && bit(0x13U, 6U)) {
            if (f_069AC8(d2, d3)) {
                set(0x696A6U);
                goto at_069668;
            }
        }
    } else {
        set(0x69692U);
    }
    if (bit(0x13U, 6U)) {
        if (!ledge_ahead(u16(!bit(0x13U, 0U) ? 0xFFF8U : 8U))) {
            if (f_0699E4()) {
                set(0x6967EU);
            } else {
                set(0x69692U);
            }
        }
    }
at_069668:
    f_069A92();
    if (!f_069A54()) {
        f_069982();
        return;
    }
    set(0x6957EU);
    f_069982();
}

// P1 0x06967E..0x069691, state
void CampaignActor::f_06967E() {
    lng(0x70U, 0xFFFE6000U);
    lng(0x74U, 0x24000U);
    f_0696B6();
}

// P1 0x069692..0x0696A5, state
void CampaignActor::f_069692() {
    lng(0x70U, 0xFFFC4000U);
    lng(0x74U, 0x58000U);
    f_0696B6();
}

// P1 0x0696A6..0x0696B5, state
void CampaignActor::f_0696A6() {
    lng(0x70U, 0xFFFDC000U);
    lng(0x74U, 0x70000U);
    f_0696B6();
}

// P1 0x0696B6..0x0696EB, routine
void CampaignActor::f_0696B6() {
    refresh();
    const auto got = f_05E39E();
    const u32 a1 = got.a1;
    const auto carry = got.carry;
    if (!carry) {
        f_0698D6();
        return;
    }
    lng(0x6CU, a1);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    anim(0x693A6U, 0x100U);
    set(0x696ECU);
    f_0696EC();
}

// P1 0x0696EC..0x06971B, state
void CampaignActor::f_0696EC() {
    collide_surface();
    if (!bit(0x13U, 6U)) lng(0x34U, lng(0x34U) - 0x8000U);
    if (!tick()) {
        f_069982();
        return;
    }
    set(0x6971CU);
    f_069982();
}

// P1 0x06971C..0x0697C1, state
void CampaignActor::f_06971C() {
    const auto d5 = u32(refresh_y_long());
    const auto got = f_05E39E();
    const u32 a1 = got.a1;
    const auto carry = got.carry;
    if (!carry) {
        f_0698D6();
        return;
    }
    lng(0x6CU, a1);
    lng(0x30U, lng(0x70U));
    if (byte(0x93U) != 0U) {
        if (bit(0x13U, 0U)) lng(0x30U, 0U - lng(0x30U));
        const auto v = r16(lng(0x6CU) + 0x3CU);
        const auto v_2 = word(0x3CU);
        const auto d4 = lng(0x30U);
        lng(0x78U, 0x8000U);
        lng(0x34U, u32(s16(s32(lng(0x78U)) >> 12) * s16(divs(((d5 & 0xFFFF0000U) | u16(v - v_2)) << 4, u16(s32(d4) >> 12)))) << 12);
    } else {
        lng(0x34U, lng(0x74U));
        if (bit(0x13U, 0U)) lng(0x30U, 0U - lng(0x30U));
    }
    anim(0x693EEU, 0x100U);
    byte(0x91U) = 0xFFU;
    set(0x697C2U);
    f_0697C2();
}

// P1 0x0697C2..0x0697F7, state
void CampaignActor::f_0697C2() {
    collide_surface();
    if (!bit(0x13U, 6U)) lng(0x34U, lng(0x34U) - 0x8000U);
    tick();
    if (!bit(0x13U, 6U)) {
        f_069982();
        return;
    }
    set(0x697F8U);
    f_069982();
}

// P1 0x0697F8..0x06982D, state
void CampaignActor::f_0697F8() {
    refresh();
    const auto got = f_05E39E();
    const u32 a1 = got.a1;
    const auto carry = got.carry;
    if (!carry) {
        f_0698D6();
        return;
    }
    lng(0x6CU, a1);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    anim(0x6940EU, 0x100U);
    set(0x6982EU);
    f_06982E();
}

// P1 0x06982E..0x06987B, state
void CampaignActor::f_06982E() {
    collide_surface();
    if (!bit(0x13U, 6U)) lng(0x34U, lng(0x34U) - 0x8000U);
    if (!tick()) {
        f_069982();
        return;
    }
    byte(0x91U) = 0U;
    set(0x6957EU);
    if (!bit(0x14U, 0U)) {
        f_069982();
        return;
    }
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    lng(0x30U, 0U - lng(0x30U));
    set(0x695B6U);
    f_069982();
}

// P1 0x06987C..0x06989D, state
void CampaignActor::f_06987C() {
    anim(0x69456U, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    byte(0x92U) = 0xFFU;
    set(0x6989EU);
    f_06989E();
}

// P1 0x06989E..0x0698D5, state
void CampaignActor::f_06989E() {
    collide_surface();
    if (!bit(0x13U, 6U)) lng(0x34U, lng(0x34U) - 0x8000U);
    if (!tick()) {
        f_069982();
        return;
    }
    byte(0x92U) = 0U;
    byte(0x90U) = 0U;
    set(0x6957EU);
    f_069982();
}

// P1 0x0698D6..0x06990B, routine
void CampaignActor::f_0698D6() {
    refresh();
    byte(0x13U) |= 1U;
    if (sword(0x3CU) > 0xA0) {
        lng(0x30U, 0U - lng(0x30U));
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
    }
    anim(0x6933CU, 0x100U);
    set(0x6990CU);
    f_06990C();
}

// P1 0x06990C..0x069981, state
void CampaignActor::f_06990C() {
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0xFFFD0000U);
    } else {
        lng(0x30U, 0x30000U);
    }
    if (bit(0x13U, 6U)) {
        collide_surface();
        lng(0x34U, 0x60000U);
    } else {
        lng(0x34U, lng(0x34U) - 0x8000U);
        collide_surface();
    }
    if (bit(0x14U, 0U)) {
        lng(0x60U, 0U - lng(0x60U));
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
    }
    tick();
    if (!f_05E39E().carry) {
        f_069A6E();
        return;
    }
    set(0x6957EU);
    f_069A6E();
}

// P1 0x069982..0x0699A7, routine
void CampaignActor::f_069982() {
    f_069A04();
    if (byte(0x92U) != 0U || byte(0x90U) == 0U || byte(0x91U) != 0U) {
        f_069A6E();
        return;
    }
    set(0x6987CU);
    f_069A6E();
}

// P1 0x0699A8..0x0699C3, routine
bool CampaignActor::f_0699A8() {
    if (s16(r16(lng(0x6CU) + 0x3CU)) > sword(0x3CU)) return false;
    return true;
}

// P1 0x0699C4..0x0699E3, routine
bool CampaignActor::f_0699C4() {
    if (s16(r16(lng(0x6CU) + 0x40U) - 0x24U) < sword(0x40U)) return false;
    return true;
}

// P1 0x0699E4..0x069A03, routine
bool CampaignActor::f_0699E4() {
    if (s16(r16(lng(0x6CU) + 0x40U) + 0x14U) < sword(0x40U)) return true;
    return false;
}

// P1 0x069A04..0x069A53, routine
void CampaignActor::f_069A04() {
    if (byte(0x90U) != 0U) return;
    if (!f_05E61E(lng(0x6CU), 0x69334U)) return;
    const auto a0 = lng(0x6CU);
    w8(a0 + 0x78U, 0xFFU);
    byte(0x90U) = 0xFFU;
    const auto v = word(0x7EU);
    w16(a + 0x80U + s16(v + v), r16(a0 + 0x6CU));
    word(0x7EU, word(0x7EU) + 1U);
    word(0x7EU, word(0x7EU) & 7U);
    word(0x7CU, word(0x7CU) + 1U);
}

// P1 0x069A54..0x069A6D, routine
bool CampaignActor::f_069A54() {
    const u32 a1 = f_05E39E().a1;
    if (a1 == lng(0x6CU)) return false;
    return true;
}

// P1 0x069A6E..0x069A8F, routine
void CampaignActor::f_069A6E() {
    if (!offscreen(0x69320U)) return;
    f_05E416();
    f_05E478();
    leave();
}

// P1 0x069A92..0x069AC7, routine
void CampaignActor::f_069A92() {
    if (s32(lng(0x30U)) < 0) {
        if (sword(0x3CU) >= 0x10) return;
        lng(0x30U, 0U - lng(0x30U));
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        return;
    }
    if (sword(0x3CU) > 0x130) {
        lng(0x30U, 0U - lng(0x30U));
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
    }
}

// P1 0x069AC8..0x069B4B, routine
bool CampaignActor::f_069AC8(u32 d2, u32 d3) {
    auto d6 = u16(3U);
    auto d0 = u16(0xFFF0U);
    while (ok) {
        auto d7 = u16(3U);
        const u16 d6_2 = d6;
        auto d1 = u16(0x10U);
        const u16 d0_2 = d0;
        while (ok) {
            if (surface_at(d0_2, d1, d2, d3)) return false;
            const auto v = u16(d7 - 1U);
            if (v == 0xFFFFU) break;
            d7 = v;
            d1 = u16(d1 + 0x10U);
        }
        const auto v_2 = u16(d6_2 - 1U);
        if (v_2 == 0xFFFFU) break;
        d6 = v_2;
        d0 = u16(d0_2 + 8U);
    }
    auto d7_2 = u16(5U);
    auto d1_2 = u16(0x20U);
    const auto d0_3 = u16(!bit(0x13U, 0U) ? 0xFFE8U : 0x18U);
    while (ok) {
        if (!surface_at(d0_3, d1_2, d2, d3)) {
            const auto v_3 = u16(d7_2 - 1U);
            if (v_3 == 0xFFFFU) return false;
            d7_2 = v_3;
            d1_2 = u16(d1_2 + 8U);
        } else {
            const auto v_4 = u16(d1_2 + 8U);
            if (!surface_at(d0_3, v_4, d2, d3)) return true;
            const auto v_5 = u16(d7_2 - 1U);
            if (v_5 == 0xFFFFU) break;
            d7_2 = v_5;
            d1_2 = v_4;
        }
    }
    return false;
}

// P1 0x06ACFC..0x06AD61, state
void CampaignActor::f_06ACFC() {
    word(0x64U, 0x8810U);
    word(0x1EU, 0x8810U);
    lng(0x50U, 0x69B60U);
    snap_to_floor();
    word(0x4EU, 0U);
    lng(0x70U, 0x69BFCU);
    word(0x74U, 1U);
    byte(0x81U) = 0U;
    byte(0x76U) = 0xF0U;
    byte(0x87U) = 0U;
    const auto a0 = u32(spawn(0x738F8U, 0xEU).a0);
    w32(a0 + 0x6CU, a + 0x76U);
    w8(a0 + 0x70U, 0U);
    word(0x7AU, 0x380U);
    set(0x6AD62U);
}

// P1 0x06AD62..0x06ADA1, state
void CampaignActor::f_06AD62() {
    byte(0x84U) = 0U;
    byte(0x83U) = 0xFFU;
    release_palettes();
    palette(0x3FFU, 0U);
    f_06B6D2(u16(2U));
    byte(0x14U) &= 0x7FU;
    byte(0x58U) = 0U;
    word(0x4EU, 0U);
    f_06BBBA(u16(0xFFFDU), u16(0x28U));
    set(0x6ADA2U);
    f_06ADA2();
}

// P1 0x06ADA2..0x06AE59, state
void CampaignActor::f_06ADA2() {
    if (bit(0x13U, 6U)) {
        word(0x7AU, word(0x7AU) + 0x80U);
        if (sword(0x7AU) > 0x380) word(0x7AU, 0x380U);
        lng(0x60U, 0U);
        slide_surface();
    } else {
        lng(0x30U, 0U);
        lng(0x34U, lng(0x34U) - 0x5000U);
        collide_surface();
    }
    const auto d7 = u16(byte(0x7AU));
    const auto v = u16(d7 + d7);
    byte(0x80U) = r8(s16(v) + 0x69BD4U);
    byte(0x77U) = r8(s16(v) + 0x69BD5U);
    tick();
    if (offscreen(0x69B9CU)) {
        leave();
        return;
    }
    const auto got = boarding_player(0x69BB4U);
    const auto d0 = u16(u16(got));
    const auto carry = got >= 0;
    if (!carry) return;
    word(0x6CU, d0);
    const auto got_2 = f_0D4070(u8(d0), u16(0U), u16(0x18U));
    const u16 d0_2 = got_2.d0;
    const auto carry_2 = got_2.carry;
    if (!carry_2) return;
    word(0x6EU, d0_2);
    f_0D414A(u8(word(0x6CU)), u8(2U), u8(0U), u8(0U), u16(0U));
    word(0x7CU, 0x1EU);
    set(0x6AE5AU);
}

// P1 0x06AE5A..0x06AEA1, state
void CampaignActor::f_06AE5A() {
    word(0x7EU, 0U);
    byte(0x83U) = 0U;
    const auto a0 = u32(spawn(0x6B594U, 0x1DU).a0);
    w16(a0 + 0x6EU, word(0x6EU));
    release_palettes();
    const auto v = word(0x6EU);
    palette(r16(s16(v + v) + 0x69BBCU), 0U);
    lng(0x60U, 0U);
    byte(0x82U) = 0U;
    f_06B00A();
}

// P1 0x06AEA2..0x06AEB1, state
void CampaignActor::f_06AEA2() {
    lng(0x60U, 0U);
    f_06B6D2(u16(1U));
    set(0x6AEB2U);
    f_06AEB2();
}

// P1 0x06AEB2..0x06AF3D, state
void CampaignActor::f_06AEB2() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = u8(r16(a0));
    const auto got = f_06B76A(v, v);
    const u8 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        f_06AD62();
        return;
    }
    if (f_06B756(d0)) {
        f_06B358();
        return;
    }
    if ((d0 & 2U) != 0U) set(0x6AF3EU);
    if ((d0 & 8U) != 0U) set(0x6B090U);
    if ((d0 & 4U) != 0U) set(0x6B090U);
    if ((d0 & 0x20U) != 0U) set(0x6B176U);
    f_06B6EE(d0);
    const u32 d7 = f_06BC80();
    if (bit(0x13U, 6U) && u16(d7 >> 16) == 5U) {
        water_wake(3U);
        byte(0x88U) = 0U;
        f_06B282();
        return;
    }
    if (bit(0x13U, 6U)) {
        tick();
        f_06B4AA();
        return;
    }
    set(0x6B17EU);
    tick();
    f_06B4AA();
}

// P1 0x06AF3E..0x06AF43, state
void CampaignActor::f_06AF3E() {
    word(0x7AU, 0x80U);
    f_06AF44();
}

// P1 0x06AF44..0x06AF53, state
void CampaignActor::f_06AF44() {
    f_06B6D2(u16(2U));
    lng(0x60U, 0U);
    set(0x6AF54U);
    f_06AF54();
}

// P1 0x06AF54..0x06B009, state
void CampaignActor::f_06AF54() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = u8(r16(a0));
    const auto got = f_06B76A(v, v);
    const u8 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        f_06AD62();
        return;
    }
    if (f_06B756(d0)) {
        f_06B358();
        return;
    }
    if ((d0 & 2U) == 0U) {
        const auto v_2 = u32(word(0x7AU));
        word(0x7AU, v_2 - 0x80U);
        if (u16(v_2) < 0x80U) {
            word(0x7AU, 0U);
            set(0x6AEA2U);
        }
    } else {
        word(0x7AU, word(0x7AU) + 0x80U);
        word(0x7AU, word(0x7AU) & 0x3FFU);
        if (word(0x7AU) >= 0x380U) set(0x6B00AU);
    }
    if ((d0 & 0x20U) != 0U) set(0x6B176U);
    f_06B6EE(d0);
    const u32 d7 = f_06BC80();
    if (bit(0x13U, 6U) && u16(d7 >> 16) == 5U) {
        water_wake(3U);
        byte(0x88U) = 0U;
        f_06B282();
        return;
    }
    if (!bit(0x13U, 6U)) set(0x6B17EU);
    const auto d7_2 = u16(byte(0x7AU));
    const auto v_3 = u16(d7_2 + d7_2);
    byte(0x80U) = r8(s16(v_3) + 0x69BD4U);
    byte(0x77U) = r8(s16(v_3) + 0x69BD5U);
    tick();
    f_06B4AA();
}

// P1 0x06B00A..0x06B01F, state
void CampaignActor::f_06B00A() {
    f_06B6D2(u16(3U));
    word(0x7AU, 0x380U);
    lng(0x60U, 0U);
    set(0x6B020U);
    f_06B020();
}

// P1 0x06B020..0x06B08F, state
void CampaignActor::f_06B020() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = u8(r16(a0));
    const auto got = f_06B76A(v, v);
    const u8 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        f_06AD62();
        return;
    }
    if (f_06B756(d0)) {
        f_06B358();
        return;
    }
    if ((d0 & 2U) == 0U) set(0x6AF44U);
    if ((d0 & 0x20U) != 0U) set(0x6B176U);
    f_06B6EE(d0);
    const u32 d7 = f_06BC80();
    if (bit(0x13U, 6U) && u16(d7 >> 16) == 5U) {
        water_wake(3U);
        byte(0x88U) = 0U;
        f_06B282();
        return;
    }
    if (bit(0x13U, 6U)) {
        tick();
        f_06B4AA();
        return;
    }
    set(0x6B17EU);
    tick();
    f_06B4AA();
}

// P1 0x06B090..0x06B0A7, state
void CampaignActor::f_06B090() {
    byte(0x12U) = byte(0x17U);
    f_06B6D2(u16(0U));
    lng(0x60U, lng(0x30U));
    set(0x6B0A8U);
    f_06B0A8();
}

// P1 0x06B0A8..0x06B175, state
void CampaignActor::f_06B0A8() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = u8(r16(a0));
    const auto d7 = lng(0x60U);
    u32 d7_2{};
    if ((v & 8U) == 0U) {
        if ((v & 4U) == 0U) {
            set(0x6AEA2U);
            d7_2 = d7;
        } else {
            d7_2 = 0xFFFD0000U;
        }
    } else {
        d7_2 = 0x30000U;
    }
    lng(0x60U, d7_2);
    const auto got = f_06B76A(v, v);
    const u8 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        f_06AD62();
        return;
    }
    if (f_06B756(d0)) {
        f_06B358();
        return;
    }
    if ((d0 & 2U) != 0U) set(0x6AF3EU);
    if ((d0 & 0x20U) != 0U) set(0x6B176U);
    f_06B6EE(d0);
    if (s32(lng(0x60U)) >= 0) {
        if (word(0x74U) != 0U) f_06B6D2(u16(0U));
    } else {
        if (word(0x74U) != 7U) f_06B6D2(u16(7U));
    }
    const u32 d7_3 = f_06BC80();
    if (bit(0x13U, 6U) && u16(d7_3 >> 16) == 5U) {
        water_wake(3U);
        byte(0x88U) = 0U;
        f_06B282();
        return;
    }
    if (bit(0x13U, 6U)) {
        tick();
        f_06B4AA();
        return;
    }
    set(0x6B17EU);
    tick();
    f_06B4AA();
}

// P1 0x06B176..0x06B17D, state
void CampaignActor::f_06B176() {
    lng(0x34U, 0x66666U);
    f_06B17E();
}

// P1 0x06B17E..0x06B18F, state
void CampaignActor::f_06B17E() {
    f_06B6D2(u16(6U));
    lng(0x30U, lng(0x60U));
    set(0x6B190U);
    f_06B190();
}

// P1 0x06B190..0x06B281, state
void CampaignActor::f_06B190() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto v = u8(r16(a0));
    const auto d7 = lng(0x30U);
    lng(0x30U, (v & 8U) == 0U ? ((v & 4U) == 0U ? d7 : (s32(d7 - 0x9555U) >= -0x38000 ? d7 - 0x9555U : 0xFFFC8000U)) : (s32(d7 + 0x9555U) <= 0x38000 ? d7 + 0x9555U : 0x38000U));
    lng(0x34U, lng(0x34U) - 0x8312U);
    f_06B6EE(v);
    const u32 d7_2 = f_06BC94();
    if (bit(0x13U, 6U) && u16(d7_2 >> 16) == 5U) {
        water_wake(3U);
        byte(0x88U) = 0U;
        f_06B282();
        return;
    }
    if (bit(0x13U, 6U) && s32(lng(0x34U)) <= 0) {
        set(0x6AF3EU);
        const u32 a0_2 = f_09F192(u8(word(0x6CU)));
        const auto v_2 = u8(r16(a0_2));
        if ((v_2 & 8U) != 0U) set(0x6B090U);
        if ((v_2 & 4U) != 0U) set(0x6B090U);
        if ((v_2 & 2U) != 0U) set(0x6AF3EU);
    }
    const u32 a0_3 = f_09F192(u8(word(0x6CU)));
    if (f_06B76A(0U, u8(r16(a0_3))).carry) {
        f_06AD62();
        return;
    }
    tick();
    f_06B4AA();
}

// P1 0x06B282..0x06B2B1, state
void CampaignActor::f_06B282() {
    f_06B6D2(u16(5U));
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x78U, 0U);
    byte(0x86U) = 0U;
    byte(0x85U) = 0U;
    byte(0x85U) = u8((u8(rng()) & 3U) == 0U ? 0xFFU : 0U);
    set(0x6B2B2U);
    f_06B2B2();
}

// P1 0x06B2B2..0x06B2DF, state
void CampaignActor::f_06B2B2() {
    if (byte(0x81U) == 0U) {
        f_06B2E0();
        return;
    }
    byte(0x83U) = 0xFFU;
    f_0D4070(u8(word(0x6CU)), u16(0x30U), u16(0U));
    f_0D410C(u8(word(0x6CU)), u8(2U));
    set(0x6B2E0U);
    f_06B2E0();
}

// P1 0x06B2E0..0x06B357, state
void CampaignActor::f_06B2E0() {
    f_06BC9C();
    tick();
    if (byte(0x86U) != 0U) {
        const auto v = u16(word(0x78U) + 1U);
        word(0x78U, v);
        if (v > 0x1EU) set(0x6B282U);
        if (v >= 0xAU) {
            if ((u8(rng()) & 0xFU) == 0U) set(0x6B282U);
        }
    }
    if (byte(0x88U) != 0U || byte(0x87U) == 0U) {
        f_06B4AA();
        return;
    }
    byte(0x88U) = 0xFFU;
    const auto a0 = u32(spawn(0x6BC30U, 0x1DU).a0);
    place(a0, 0x24U, 0x10U);
    f_06B4AA();
}

// P1 0x06B358..0x06B38D, state
void CampaignActor::f_06B358() {
    f_0D410C(u8(word(0x6CU)), u8(1U));
    byte(0x83U) = 0xFFU;
    byte(0x14U) |= 0x80U;
    anim(0x69C1CU, 0x100U);
    lng(0x60U, 0U);
    set(0x6B38EU);
    f_06B38E();
}

// P1 0x06B38E..0x06B41F, state
void CampaignActor::f_06B38E() {
    const auto d7 = lng(0x60U);
    lng(0x60U, s32(d7 + 0xB000U) <= 0x60000 ? d7 + 0xB000U : 0x60000U);
    byte(0x89U) = u8(u16(f_05E442() >> 16) == 5U ? 0xFFU : 0U);
    strike(0x69BDCU);
    if (bit(0x14U, 0U)) {
        lng(0x60U, 6U);
        byte(0x1CU) = 0xC0U;
        word(0x26U, 0U);
        strike(0x69BECU);
        set(0x6B420U);
        f_06B420();
        return;
    }
    const auto d7_2 = lng(0x60U);
    word(0x26U, ((s32(d7_2) >= 0 ? d7_2 : 0U - d7_2) >> 8) >> 1);
    tick();
    if (!offscreen(0x69B9CU)) return;
    leave();
}

// P1 0x06B420..0x06B46B, state
void CampaignActor::f_06B420() {
    const auto v = lng(0x60U);
    lng(0x60U, v - 1U);
    if (v < 1U) {
        lng(0x60U, 0xFFF60000U);
        byte(0x1CU) = 0xFFU;
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        set(0x6B46CU);
        f_06B46C();
        return;
    }
    byte(0x89U) = u8(u16(f_05E442() >> 16) == 5U ? 0xFFU : 0U);
    tick();
    if (!offscreen(0x69B9CU)) return;
    leave();
}

// P1 0x06B46C..0x06B4A9, state
void CampaignActor::f_06B46C() {
    byte(0x89U) = u8(u16(f_05E442() >> 16) == 5U ? 0xFFU : 0U);
    const auto d7 = lng(0x60U);
    word(0x26U, ((s32(d7) >= 0 ? d7 : 0U - d7) >> 8) >> 1);
    tick();
    if (!offscreen(0x69B9CU)) return;
    leave();
}

// P1 0x06B4AA..0x06B53D, routine
void CampaignActor::f_06B4AA() {
    if (byte(0x81U) != 0U) return;
    lng(0x50U, r32(((byte(0x80U) - 0x29U) & 0x1CU) + 0x69B4CU));
    if (word(0x7CU) != 0U) {
        word(0x7CU, word(0x7CU) - 1U);
        f_0D4294(u8(word(0x6CU)));
        byte(0x14U) &= 0x7FU;
        word(0x4EU, 0U);
        byte(0x58U) = 0U;
    } else {
        f_0D4294(u8(word(0x6CU)));
        if (bit(0x14U, 7U)) byte(0x14U) &= 0x7FU;
        byte(0x58U) = 0U;
    }
    if (bit(0x13U, 6U)) f_06BCCC();
    if (!f_0D4070(u8(word(0x6CU)), u16(0U), u16(0x18U)).carry) set(0x6AD62U);
    word(0x7EU, word(0x7EU) + 1U);
}

// P1 0x06B53E..0x06B547, animation callback
void CampaignActor::f_06B53E() {
    w8(lng(0xCU) + 0x81U, 0xFFU);
}

// P1 0x06B548..0x06B571, animation callback
void CampaignActor::f_06B548() {
    if (byte(0x84U) != 0U) return;
    byte(0x84U) = 0xFFU;
    if (!bit(0x13U, 6U) || byte(0x89U) != 0U) return;
    f_0CE61C(u16(0xFFE6U), u16(0U));
}

// P1 0x06B572..0x06B593, animation callback
void CampaignActor::f_06B572() {
    if (byte(0x84U) == 0U) return;
    byte(0x84U) = 0U;
    if (!bit(0x13U, 6U) || byte(0x89U) != 0U) return;
    f_0CE61C(u16(0xFFF8U), u16(0U));
}

// P1 0x06B594..0x06B60D, state
void CampaignActor::f_06B594() {
    f_003076(u16(0U), u16(0U));
    const auto v = word(0x6EU);
    const auto v_2 = u16(v + v);
    lng(0x70U, r32(s16(v_2 + v_2) + 0x6A0E4U));
    const auto v_3 = word(0x6EU);
    palette(r16(s16(v_3 + v_3) + 0x69BC4U), 1U);
    const auto v_4 = word(0x6EU);
    palette(r16(s16(v_4 + v_4) + 0x69BCCU), 1U);
    fade_palette_slot(byte(0x18U), 0U, 8U);
    byte(0x12U) = byte(0x17U);
    f_06B6D2(u16(0U));
    set(0x6B60EU);
    f_06B60E();
}

// P1 0x06B60E..0x06B649, state
void CampaignActor::f_06B60E() {
    refresh();
    const auto a4 = lng(0xCU);
    if (r8(a4 + 0x83U) != 0U) {
        leave();
        return;
    }
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x7AU, r16(a4 + 0x7AU));
    const auto v = u32(r16(a4 + 0x74U));
    if (u16(v) == word(0x74U)) {
        tick();
        return;
    }
    f_06B6D2(u16(v));
    tick();
}

// P1 0x06B64A..0x06B68B, state
void CampaignActor::f_06B64A() {
    f_003076(u16(0U), u16(0U));
    const auto v = word(0x6EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x6A0F4U), 0x100U);
    const auto v_3 = word(0x6EU);
    palette(r16(s16(v_3 + v_3) + 0x69BC4U), 0U);
    set(0x6B68CU);
    f_06B68C();
}

// P1 0x06B68C..0x06B6D1, state
void CampaignActor::f_06B68C() {
    refresh();
    const auto a4 = lng(0xCU);
    if (r8(a4 + 0x83U) != 0U) {
        leave();
        return;
    }
    word(0x40U, word(0x40U) + r8(a4 + 0x80U));
    word(0x1EU, r16(a4 + 0x1EU));
    word(0x1EU, word(0x1EU) - 1U);
    if (!tick()) return;
    w8(lng(0xCU) + 0x82U, 0U);
    leave();
}

// P1 0x06B6D2..0x06B6ED, routine
void CampaignActor::f_06B6D2(u16 d0) {
    word(0x74U, d0);
    const auto v = u16(d0 + d0);
    anim(r32(lng(0x70U) + s16(v + v)), 0x100U);
}

// P1 0x06B6EE..0x06B755, routine
void CampaignActor::f_06B6EE(u8 d0) {
    u8 d0_2{};
    u16 d7{};
    u32 a0{};
    if ((d0 & 0x40U) == 0U || byte(0x82U) != 0U) return;
    const auto got = f_0923B0(u8(word(0x6CU)));
    d0_2 = u8(got.d0);
    d7 = got.d7;
    if (d0_2 != 0U) {
        if (!f_0923C8(d7)) goto at_06B752;
        f_0923D8(u8(word(0x6CU)), u16(4U), u16(u8(byte(0x80U) + 4U)));
    }
    a0 = u32(spawn(0x6B64AU, 0U).a0);
    w16(a0 + 0x6EU, word(0x6EU));
    byte(0x82U) = 0xFFU;
at_06B752:;
}

// P1 0x06B756..0x06B769, routine
bool CampaignActor::f_06B756(u8 d0) {
    if ((d0 & 0x80U) == 0U) return false;
    return true;
}

// P1 0x06B76A..0x06B783, routine
auto CampaignActor::f_06B76A(u8 d0, u8 d1) -> R06B76A {
    if (f_08F13E()) return {u8(0U), true};
    if ((r8(0x10F000U) & 0x80U) == 0U && word(0x7CU) == 0U && bit(0x14U, 7U)) {
        const u8 d0_3 = f_0D410C(u8(word(0x6CU)), u8(0U));
        return {d0_3, true};
    }
    if (!bit(0x13U, 6U) || (d1 & 0x22U) != 0x22U) return {d0, false};
    const u8 d0_2 = f_0D410C(u8(word(0x6CU)), u8(1U));
    return {d0_2, true};
}

// P1 0x06BC30..0x06BC47, state
void CampaignActor::f_06BC30() {
    snap_to_floor();
    stand();
    water_wake(0U);
    set(0x6BC48U);
    f_06BC48();
}

// P1 0x06BC48..0x06BC65, state
void CampaignActor::f_06BC48() {
    stand();
    const auto a4 = lng(0xCU);
    if (r8(a4 + 0x87U) != 0U) return;
    w8(a4 + 0x88U, 0U);
    leave_with_children();
}

// P1 0x06BC80..0x06BC93, routine
u32 CampaignActor::f_06BC80() {
    const auto d7 = u32(ground_move_surface());
    const u32 d7_2 = (d7 << 16) | (d7 >> 16);
    byte(0x89U) = u8(u16(d7_2) == 5U ? 0xFFU : 0U);
    return (d7_2 << 16) | (d7_2 >> 16);
}

// P1 0x06BC94..0x06BC9B, routine
u32 CampaignActor::f_06BC94() {
    const auto d7 = u32(air_move_surface());
    const u32 d7_2 = (d7 << 16) | (d7 >> 16);
    byte(0x89U) = u8(u16(d7_2) == 5U ? 0xFFU : 0U);
    return (d7_2 << 16) | (d7_2 >> 16);
}

// P1 0x06BC9C..0x06BCA3, routine
void CampaignActor::f_06BC9C() {
    byte(0x89U) = u8(u16(u32(collide_surface()) >> 16) == 5U ? 0xFFU : 0U);
}

// P1 0x06BCCC..0x06BD05, routine
void CampaignActor::f_06BCCC() {
    const u32 a0 = f_09F192(u8(word(0x6CU)));
    const auto d0 = u8(r16(a0));
    u8 d0_2{};
    if ((d0 & 4U) == 0U) {
        d0_2 = d0;
    } else {
        strike(0x6BCACU);
        d0_2 = d0;
    }
    if ((d0_2 & 8U) == 0U) return;
    strike(0x6BCBCU);
}

// P1 0x06BE2C..0x06BE7B, state
void CampaignActor::f_06BE2C() {
    f_090670();
    palette(0x3E4U, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    anim(0x6BD06U, 0x100U);
    snap_to_floor();
    spawn(0x6BEE2U, 0x1DU);
    word(0x6CU, 0U);
    set(0x6BE7CU);
    f_06BE7C();
}

// P1 0x071198..0x0711A3, state
void CampaignActor::f_071198() {
    f_0717EC();
    set(0x711A4U);
}

// P1 0x0711A4..0x0711BD, state
void CampaignActor::f_0711A4() {
    f_0717B8();
    if ((shr(r8(0x105BCEU), word(0x72U) & 7U) & 1U) == 0U) {
        f_071666();
        return;
    }
    set(0x71230U);
    f_071666();
}

// P1 0x0711BE..0x0711E5, state
void CampaignActor::f_0711BE() {
    f_0717EC();
    word(0x84U, 0x200U);
    byte(0x8EU) = 0U;
    f_07192A();
    f_0712F0();
    word(0x64U, 0x8837U);
    word(0x1EU, 0x8837U);
    set(0x711E6U);
    f_0711E6();
}

// P1 0x0711E6..0x071211, state
void CampaignActor::f_0711E6() {
    const auto kept = word(0x28U);
    f_0717B8();
    const auto v = u16(kept - word(0x28U));
    const auto v_2 = u16(word(0x72U) - (s16(v) >= 0 ? v : 0U - v));
    if (s16(v_2) >= 0) {
        word(0x72U, v_2);
        f_071666();
        return;
    }
    set(0x71212U);
    word(0x72U, v_2);
    f_071666();
}

// P1 0x071212..0x07122F, state
void CampaignActor::f_071212() {
    f_0718A6();
    stop();
    word(0x84U, u16(difficulty(0xF8950U)));
    f_0711A4();
}

// P1 0x07817E..0x078185, routine
void CampaignActor::f_07817E() {
    byte(0x5BU) = u8(byte(0x5BU) | 0x80U);
}

// P1 0x096AD2..0x096AE9, routine
u16 CampaignActor::f_096AD2(u16 d0, u32 a0) {
    return u16(s16((d0 + r16(a0 + 0x30U)) << 4) >> 4);
}

// P1 0x096B12..0x096B3D, routine
void CampaignActor::f_096B12(u32 d0, u32 d1, u32 a0) {
    w32(a0, d0);
    w32(a0 + 4U, d1);
    w32(a0 + 8U, 0U);
    w32(a0 + 0xCU, 0U);
    w8(a0 + 0x24U, 0U);
    refresh_node(a0);
}

// P1 0x09AC9C..0x09ACBD, routine
auto CampaignActor::f_09AC9C() -> R09AC9C {
    const auto d0 = r32(0x10E7BEU);
    if (d0 == 0xFFFFFFFFU || d0 > r32(0x10E7A0U)) return {u16(d0), false};
    return {u16(d0), true};
}

// P1 0x0C1526..0x0C15DD, state
void CampaignActor::f_0C1526() {
    byte(0x92U) = byte(0x67U);
    byte(0x67U) = 0xFFU;
    w16(u32(spawn(0xC1866U, 0x1DU).a0) + 0x6EU, 2U);
    w16(u32(spawn(0xC1866U, 0x1DU).a0) + 0x6EU, 1U);
    w16(u32(spawn(0xC1866U, 0x1DU).a0) + 0x6EU, 0U);
    const auto a0 = u32(spawn(0xC1756U, 0U).a0);
    w16(a0 + 0x28U, 0x7C0U);
    w8(a0 + 0x8AU, 5U);
    const auto a0_2 = u32(spawn(0xC1756U, 0U).a0);
    w16(a0_2 + 0x28U, 0x870U);
    w8(a0_2 + 0x8AU, 0xAU);
    byte(0x5FU) = 0U;
    byte(0x8FU) = 0U;
    byte(0x91U) = 0U;
    byte(0x90U) = 0U;
    byte(0x5EU) = 7U;
    byte(0x74U) = 0U;
    byte(0x75U) = 0xFFU;
    byte(0x93U) = u8(u8(rng()) & 3U);
    set(0xC15DEU);
    f_0C15DE();
}

// P1 0x0C15DE..0x0C15F5, state
void CampaignActor::f_0C15DE() {
    if (s16(r16(0x10E7A0U)) < sword(0x6CU)) {
        refresh();
        return;
    }
    byte(0x67U) = byte(0x92U);
    set(0xC15F6U);
    f_0C15F6();
}

// P1 0x0C15F6..0x0C1615, state
void CampaignActor::f_0C15F6() {
    if (!f_09AC9C().carry) {
        refresh();
        return;
    }
    f_09ACBE(u8(2U));
    byte(0x8AU) = 0x14U;
    set(0xC1616U);
    f_0C1616();
}

// P1 0x0C1616..0x0C162D, state
void CampaignActor::f_0C1616() {
    const auto v = byte(0x8AU);
    byte(0x8AU) = u8(v - 1U);
    if (s8(v - 1U) >= 0) {
        refresh();
        return;
    }
    byte(0x5FU) = 0xFFU;
    byte(0x90U) = 0U;
    set(0xC162EU);
    f_0C162E();
}

// P1 0x0C162E..0x0C1645, state
void CampaignActor::f_0C162E() {
    if (byte(0x5EU) == 0U) {
        byte(0x14U) |= 0x80U;
        byte(0x8AU) = 0x1EU;
        set(0xC1668U);
        f_0C1668();
        return;
    }
    if (byte(0x90U) != 7U) {
        refresh();
        return;
    }
    set(0xC1646U);
    f_0C1646();
}

// P1 0x0C1646..0x0C1667, state
void CampaignActor::f_0C1646() {
    if (byte(0x5EU) != 0U) {
        refresh();
        return;
    }
    byte(0x14U) |= 0x80U;
    byte(0x8AU) = 0x1EU;
    set(0xC1668U);
    f_0C1668();
}

// P1 0x0C1668..0x0C16AF, state
void CampaignActor::f_0C1668() {
    const auto v = u32(byte(0x8AU));
    byte(0x8AU) = u8(v - 1U);
    if (u8(v) >= 1U) {
        refresh();
        return;
    }
    f_098C14();
    f_09F1A4(u8(0U), 0xC1752U);
    f_09F1A4(u8(1U), 0xC1752U);
    emitter(0xC147AU);
    sound(0x1026U);
    byte(0x8AU) = 0x32U;
    set(0xC16B0U);
    f_0C16B0();
}

// P1 0x0C16B0..0x0C16F7, state
void CampaignActor::f_0C16B0() {
    const auto v = u32(byte(0x8AU));
    byte(0x8AU) = u8(v - 1U);
    if (u8(v) >= 1U) {
        refresh();
        return;
    }
    spawn(0xC1D0AU, 0x1DU);
    f_09B132();
    f_078160();
    byte(0x91U) = 0xFFU;
    const auto a0 = u32(emitter(0xC14CCU));
    w16(a0 + 0x64U, 0xFFEDU);
    w16(a0 + 0x1EU, 0xFFEDU);
    byte(0x8AU) = 0x32U;
    set(0xC16F8U);
    f_0C16F8();
}

// P1 0x0C16F8..0x0C16FF, state
void CampaignActor::f_0C16F8() {
    const auto v = u32(byte(0x8AU));
    byte(0x8AU) = u8(v - 1U);
    if (u8(v) >= 1U) {
        refresh();
        return;
    }
    f_0C1700();
}

// P1 0x0C1700..0x0C1743, state
void CampaignActor::f_0C1700() {
    if (!f_0C1D6E()) {
        set(0xC1700U);
        refresh();
        return;
    }
    f_090670();
    f_09ACBE(u8(0U));
    f_09F1B6(u8(0U));
    f_09F1B6(u8(1U));
    f_098C24();
    byte(0x8AU) = 0x64U;
    set(0xC1744U);
    f_0C1744();
}

// P1 0x0C1744..0x0C1751, state
void CampaignActor::f_0C1744() {
    const auto v = byte(0x8AU);
    byte(0x8AU) = u8(v - 1U);
    if (s8(v - 1U) >= 0) {
        refresh();
        return;
    }
    leave_with_children();
}

// P1 0x0C1756..0x0C179F, state
void CampaignActor::f_0C1756() {
    palette(0x472U, 0U);
    f_002EA6(word(0x28U), u16(0x40U), 0x10C538U);
    front_layer();
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0xC13C6U, 0x100U);
    set(0xC17A0U);
    f_0C17A0();
}

// P1 0x0C17A0..0x0C17BF, state
void CampaignActor::f_0C17A0() {
    if (r8(lng(0xCU) + 0x91U) != 0U) {
        set(0xC17C0U);
        f_0C17C0();
        return;
    }
    refresh();
    tick();
}

// P1 0x0C17C0..0x0C1829, state
void CampaignActor::f_0C17C0() {
    const auto v = u32(byte(0x8AU));
    byte(0x8AU) = u8(v - 1U);
    if (u8(v) != 1U) {
        refresh();
        tick();
        return;
    }
    release_palettes();
    palette(0x4B9U, 0U);
    anim(0xC1334U, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0x80000U);
    byte(0x1CU) = 0x48U;
    byte(0x1DU) = 0x48U;
    word(0x2CU, word(0x2CU) + 8U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    set(0xC182AU);
    f_0C182A();
}

// P1 0x0C182A..0x0C1865, state
void CampaignActor::f_0C182A() {
    if (byte(0x1DU) == 0xFFU) {
        leave();
        return;
    }
    const auto v = byte(0x1CU);
    byte(0x1CU) = u8(v + 5U);
    if (carries<8>(v, 5U)) byte(0x1CU) = 0xFFU;
    byte(0x1DU) = byte(0x1CU);
    lng(0x34U, lng(0x34U) - 0x5000U);
    advance();
    tick();
}

// P1 0x0C1866..0x0C18D9, state
void CampaignActor::f_0C1866() {
    byte(0x13U) |= 4U;
    palette(0x475U, 0U);
    flash_palette(0x475U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    word(0x4EU, u16(difficulty(0xF83C8U)));
    f_0C1D7A();
    const auto v = word(0x6EU);
    f_003076(r16(s16(v + v) + 0xC13D0U), u16(0x3FU));
    const auto v_2 = word(0x6EU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xC0AD0U), 0x100U);
    set(0xC18DAU);
    f_0C18DA();
}

// P1 0x0C18DA..0x0C1943, state
void CampaignActor::f_0C18DA() {
    if (r8(lng(0xCU) + 0x5FU) == 0U) {
        refresh();
        tick();
        return;
    }
    const auto v = word(0x6EU);
    const auto d0 = u8(heading(u16(r16(s16(v + v) + 0xC13D6U) - word(0x28U)), u16(0x5FU - word(0x2CU))));
    const auto got = polar(0xC000U, d0);
    const auto d0_2 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    word(0x84U, 0U);
    word(0x86U, word(0x2CU));
    sound(0x1074U);
    set(0xC1944U);
    f_0C1944();
}

// P1 0x0C1944..0x0C1A39, state
void CampaignActor::f_0C1944() {
    if (s16(word(0x2CU) - word(0x86U)) < 0x20) {
        if (word(0x2CU) < 0x5FU) advance();
        if (word(0x6EU) != 0U) {
            tick();
            return;
        }
        const auto v_4 = u16(u16(u16(word(0x2CU) - 0x3FU) * 0x80U) >> 8);
        const auto v_5 = word(0x84U);
        word(0x84U, v_4);
        w32(0x10E762U, u32(v_4 - v_5) << 16);
        tick();
        return;
    }
    const auto a0 = lng(0xCU);
    w8(a0 + 0x90U, r8(a0 + 0x90U) | shl(1U, word(0x6EU) & 7U));
    if (word(0x6EU) == 0U) w32(0x10E762U, 0U);
    const auto v = word(0x6EU);
    word(0x28U, r16(s16(v + v) + 0xC13D6U));
    word(0x2CU, 0x5FU);
    f_0C1FC8();
    const auto v_2 = word(0x6EU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xC0AE8U), 0x100U);
    const auto got = spawn(0xC1B9AU, 0x1DU);
    const auto a0_2 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0_2, 0U, 0U);
    byte(0x8BU) = 0U;
    byte(0x5EU) = 0U;
    word(0x70U, r8(s16(((r8(lng(0xCU) + 0x93U) & 3U) << 2) + word(0x6EU)) + 0xC13DCU) & 0x7FU);
    set(0xC1A3AU);
    f_0C1A3A();
}

// P1 0x0C1A3A..0x0C1A47, state
void CampaignActor::f_0C1A3A() {
    refresh();
    tick();
}

// P1 0x0C1A48..0x0C1A61, state
void CampaignActor::f_0C1A48() {
    f_0C1D8A();
    f_0C1F4A();
    f_0C1FC8();
    word(0x82U, 0U);
    f_0C1DB0();
    set(0xC1A62U);
    f_0C1A62();
}

// P1 0x0C1A62..0x0C1A9B, state
void CampaignActor::f_0C1A62() {
    const auto v = word(0x70U);
    word(0x70U, v - 1U);
    if (s16(v - 1U) < 0) {
        word(0x7CU, word(0x78U));
        set(0xC1A9CU);
        f_0C1A9C();
        return;
    }
    if (bit(0x14U, 7U)) {
        f_0C1AE2();
        return;
    }
    if (hurt()) byte(0x58U) = 0U;
    refresh();
    tick();
}

// P1 0x0C1A9C..0x0C1AE1, state
void CampaignActor::f_0C1A9C() {
    if (bit(0x14U, 7U)) {
        f_0C1AE2();
        return;
    }
    const auto v = word(0x7CU);
    word(0x7CU, v - 1U);
    if (s16(v - 1U) < 0) {
        word(0x82U, word(0x82U) + 1U);
        const auto v_2 = u32(word(0x7AU));
        word(0x7AU, v_2 - 1U);
        if (u16(v_2) == 1U) set(0xC1A48U);
        word(0x7CU, word(0x76U));
    }
    if (hurt()) byte(0x58U) = 0U;
    refresh();
    tick();
}

// P1 0x0C1AE2..0x0C1B79, routine
void CampaignActor::f_0C1AE2() {
    const auto a0 = lng(0xCU);
    const auto v = u8(word(0x6EU));
    w8(a0 + 0x5EU, r8(a0 + 0x5EU) & ~shl(1U, v & 7U));
    w8(a0 + 0x74U, r8(a0 + 0x74U) & ~shl(1U, v & 7U));
    byte(0x13U) &= 0xFBU;
    sound(0x1021U);
    const auto got = spawn(0x8B87AU, 0x1DU);
    const auto a0_2 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0_2, 0U, 0U);
    const auto got_2 = spawn(0x5096U, 0x2CU);
    const auto a0_3 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_3, 0U, 0xFFF0U);
    emitter(0xC1420U);
    byte(0x13U) |= 4U;
    const auto v_2 = word(0x6EU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xC0ADCU), 0x100U);
    set(0xC1B7AU);
    f_0C1B7A();
}

// P1 0x0C1B7A..0x0C1B99, state
void CampaignActor::f_0C1B7A() {
    if (r8(lng(0xCU) + 0x8FU) != 0U) {
        leave_with_children();
        return;
    }
    refresh();
    tick();
}

// P1 0x0C1B9A..0x0C1BD7, state
void CampaignActor::f_0C1B9A() {
    palette(0x475U, 0U);
    byte(0x13U) &= 0xFBU;
    f_003076(u16(0U), u16(0U));
    anim(0xC0D94U, 0x100U);
    sound(0x1075U);
    set(0xC1BD8U);
    f_0C1BD8();
}

// P1 0x0C1BD8..0x0C1C07, state
void CampaignActor::f_0C1BD8() {
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U || r8(lng(0xCU) + 0x8BU) != 0U) {
        leave();
        return;
    }
    refresh();
    tick();
}

// P1 0x0C1C08..0x0C1C4F, state
void CampaignActor::f_0C1C08() {
    palette(0x478U, 0U);
    flash_palette(0x38AU);
    byte(0x13U) &= 0xFBU;
    f_003076(u16(0U), u16(0U));
    anim(0xC0E76U, 0x100U);
    word(0x7AU, r16(lng(0xCU) + 0x7AU));
    set(0xC1C50U);
    f_0C1C50();
}

// P1 0x0C1C50..0x0C1CB3, state
void CampaignActor::f_0C1C50() {
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U) {
        leave();
        return;
    }
    word(0x82U, r16(lng(0xCU) + 0x82U));
    const auto v = u32(r16(lng(0xCU) + 0x7AU));
    if (s16(v) >= 0 && u16(v) != word(0x7AU)) {
        word(0x7AU, v);
        anim(0xC0EC6U, 0x100U);
    }
    refresh();
    f_002DD6();
    if (!tick()) return;
    leave();
}

// P1 0x0C1CB4..0x0C1CE7, state
void CampaignActor::f_0C1CB4() {
    palette(0x476U, 0U);
    byte(0x13U) &= 0xFBU;
    f_003076(u16(0U), u16(0U));
    anim(0xC0F52U, 0x100U);
    set(0xC1CE8U);
    f_0C1CE8();
}

// P1 0x0C1CE8..0x0C1D09, state
void CampaignActor::f_0C1CE8() {
    refresh();
    if (!tick()) return;
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave();
}

// P1 0x0C1D0A..0x0C1D29, state
void CampaignActor::f_0C1D0A() {
    byte(0x8CU) = 4U;
    byte(0x8DU) = 0xBU;
    byte(0x8EU) = 0U;
    sound(0x1030U);
    set(0xC1D2AU);
    f_0C1D2A();
}

// P1 0x0C1D2A..0x0C1D6D, state
void CampaignActor::f_0C1D2A() {
    if (byte(0x8EU) != 0U) {
        byte(0x8EU) = 0U;
        f_085E4A(u8(0U));
        const auto v = u32(byte(0x8DU));
        byte(0x8DU) = u8(v - 1U);
        if (u8(v) == 1U) {
            leave();
            return;
        }
    }
    const auto v_2 = u32(byte(0x8CU));
    byte(0x8CU) = u8(v_2 - 1U);
    if (u8(v_2) != 1U) return;
    byte(0x8EU) = 1U;
    f_085E4A(u8(1U));
    byte(0x8CU) = 4U;
}

// P1 0x0C1D6E..0x0C1D79, routine
bool CampaignActor::f_0C1D6E() {
    byte(0x8FU) = 1U;
    const auto carry = spawn(0x5368AU, 0U, 0x10114CU).made;
    bool carry_2{};
    if (!carry) {
        carry_2 = carry;
    } else {
        f_085E4A(u8(1U));
        carry_2 = true;
    }
    return carry_2;
}

// P1 0x0C1D7A..0x0C1D89, routine
void CampaignActor::f_0C1D7A() {
    byte(0x14U) |= 0x40U;
    lng(0x50U, 0xC13F8U);
}

// P1 0x0C1D8A..0x0C1D99, routine
void CampaignActor::f_0C1D8A() {
    byte(0x14U) &= 0xBFU;
    lng(0x50U, 0xC13ECU);
}

// P1 0x0C1D9A..0x0C1DAF, routine
u16 CampaignActor::f_0C1D9A(u32 a0) {
    const auto v = u32(r8(a0 + 0x5EU));
    const u32 v_2 = v >> 1;
    return u16(u8(((v & 1U) != 0U ? 1U : 0U) + ((v_2 & 1U) != 0U ? 1U : 0U) + (((v_2 >> 1) & 1U) != 0U ? 1U : 0U)));
}

// P1 0x0C1DB0..0x0C1E05, routine
void CampaignActor::f_0C1DB0() {
    if (sword(0x70U) >= 0) return;
    const u16 d0 = f_0C1D9A(lng(0xCU));
    if (d0 == 3U) {
        word(0x70U, u16(difficulty(0xF840CU)));
        return;
    }
    if (d0 != 2U) {
        word(0x70U, u16(difficulty(0xF8430U)));
        return;
    }
    word(0x70U, u16(difficulty(0xF841EU)));
}

// P1 0x0C1E06..0x0C1E29, animation callback
void CampaignActor::f_0C1E06() {
    const auto got = spawn(0xC1C08U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0U, 0U);
}

// P1 0x0C1E2A..0x0C1E53, animation callback
void CampaignActor::f_0C1E2A() {
    const auto got = spawn(0xC1CB4U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        byte(0x5EU) = 0U;
        return;
    }
    inherit(a0, 0U, 0U);
    byte(0x5EU) = 0U;
}

// P1 0x0C1E74..0x0C1EE9, animation callback
void CampaignActor::f_0C1E74() {
    const auto a0 = u32(spawn(0xC20DAU, 0x1DU, lng(0xCU)).a0);
    inherit(a0, 0U, 0U);
    const auto v = u16((word(0x82U) - 1U) & 7U);
    const auto v_2 = u16(v + v);
    const auto v_3 = u32(s16(v_2 + v_2));
    w16(a0 + 0x28U, r16(a0 + 0x28U) + r16(v_3 + 0xC1E54U));
    w16(a0 + 0x2CU, r16(a0 + 0x2CU) + r16(v_3 + 0xC1E56U));
    if ((word(0x82U) & 1U) == 0U) w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
    const auto a1 = lng(0xCU);
    if (r16(a1 + 0x6EU) == 2U) w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
    if (r16(a1 + 0x6EU) != 1U) return;
    w8(a0 + 0x13U, r8(a0 + 0x13U) & 0xFEU);
}

// P1 0x0C1EEA..0x0C1EF5, animation callback
void CampaignActor::f_0C1EEA() {
    w8(lng(0xCU) + 0x5EU, 0xFFU);
}

// P1 0x0C1EF6..0x0C1EFD, animation callback
void CampaignActor::f_0C1EF6() {
    set(0xC1A48U);
}

// P1 0x0C1F1A..0x0C1F49, routine
void CampaignActor::f_0C1F1A(u16 d0) {
    const auto v = u16(divu(d0 <= 0xC000U ? u32(d0) : 0xC000U, 0xEC4U) & 0xFU);
    const auto v_2 = u32(s16(v + v));
    byte(0x5EU) = r8(v_2 + 0xC1EFEU);
    const auto v_3 = r8(v_2 + 0xC1EFFU);
    byte(0x1CU) = v_3;
    byte(0x1DU) = v_3;
}

// P1 0x0C1F4A..0x0C1FC7, routine
void CampaignActor::f_0C1F4A() {
    const u16 d0 = f_0C1D9A(lng(0xCU));
    if (d0 == 3U) {
        word(0x78U, u16(difficulty(0xF8534U)));
        word(0x76U, u16(difficulty(0xF84DEU)));
        return;
    }
    if (d0 != 2U) {
        word(0x78U, u16(difficulty(0xF8558U)));
        word(0x76U, u16(difficulty(0xF8512U)));
        return;
    }
    word(0x78U, u16(difficulty(0xF8546U)));
    word(0x76U, u16(difficulty(0xF84F0U)));
}

// P1 0x0C1FC8..0x0C2015, routine
void CampaignActor::f_0C1FC8() {
    const u16 d0 = f_0C1D9A(lng(0xCU));
    if (d0 == 3U) {
        word(0x7AU, u16(difficulty(0xF8478U)));
        return;
    }
    if (d0 != 2U) {
        word(0x7AU, u16(difficulty(0xF84BCU)));
        return;
    }
    word(0x7AU, u16(difficulty(0xF849AU)));
}

// P1 0x0C2016..0x0C2087, routine
void CampaignActor::f_0C2016() {
    const u16 d0 = f_0C1D9A(r32(lng(0xCU) + 0xCU));
    if (d0 == 3U) word(0x80U, u16(difficulty(0xF85A0U)));
    if (d0 == 2U) {
        const auto d0_2 = u16(difficulty(0xF85B2U));
        word(0x80U, d0_2);
    }
    if (s16(d0) <= 1) {
        const auto d0_3 = u16(difficulty(0xF85C4U));
        word(0x80U, d0_3);
    }
    if (u16(u32(random(5U))) != 0U) return;
    word(0x80U, word(0x80U) << 1);
}

// P1 0x0C2088..0x0C20D9, routine
void CampaignActor::f_0C2088() {
    const u16 d0 = f_0C1D9A(r32(lng(0xCU) + 0xCU));
    if (d0 == 3U) {
        word(0x88U, u16(difficulty(0xF85D6U)));
        return;
    }
    if (d0 != 2U) {
        word(0x88U, u16(difficulty(0xF85FAU)));
        return;
    }
    word(0x88U, u16(difficulty(0xF85E8U)));
}

// P1 0x0C20DA..0x0C2121, state
void CampaignActor::f_0C20DA() {
    palette(0x477U, 0U);
    flash_palette(0x38AU);
    byte(0x13U) &= 0xFBU;
    byte(0x13U) |= 0x20U;
    word(0x1EU, word(0x1EU) + 1U);
    anim(0xC1094U, 0x100U);
    sound(0x10A3U);
    set(0xC2122U);
    f_0C2122();
}

// P1 0x0C2122..0x0C220D, state
void CampaignActor::f_0C2122() {
    byte(0x72U) = u8(byte(0x72U) + 6U);
    if (byte(0x72U) < 0xC0U) {
        f_0C1F1A(u16(byte(0x72U) << 8));
        const auto d0_2 = u32(polar(0x20000U, u8(0xC0U + byte(0x72U))).x);
        const u32 d0_3 = s32(d0_2) >= 0 ? d0_2 : 0U - d0_2;
        lng(0x30U, !bit(0x13U, 0U) ? d0_3 : 0U - d0_3);
        lng(0x34U, 0xFFFFF000U);
        advance();
        tick();
        return;
    }
    anim(0xC119CU, 0x100U);
    word(0x64U, 0x1110U);
    word(0x1EU, 0x1110U);
    word(0x4EU, u16(difficulty(0xF83DAU)));
    lng(0x50U, 0xC1404U);
    f_0C2384();
    f_0C2016();
    u8 d0{};
    if (!bit(0x13U, 0U)) {
        d0 = u8(0U);
    } else {
        byte(0x13U) &= 0xFEU;
        d0 = u8(0x80U);
    }
    byte(0x72U) = d0;
    byte(0x1CU) = 0xFFU;
    byte(0x1DU) = 0xFFU;
    word(0x70U, u8(random(8U)) & 7U);
    byte(0x73U) = 0U;
    byte(0x74U) = f_06D818().d0;
    byte(0x58U) = 0U;
    f_0C2088();
    set(0xC220EU);
    f_0C220E();
}

// P1 0x0C220E..0x0C22BB, state
void CampaignActor::f_0C220E() {
    if ((r8(r32(lng(0xCU) + 0xCU) + 0x14U) & 0x80U) == 0U) {
        const auto v = word(0x88U);
        word(0x88U, v - 1U);
        if (s16(v - 1U) >= 0 && !bit(0x13U, 6U)) {
            f_0C22BC();
            byte(0x5EU) = u8(u8(byte(0x72U) + 8U) >> 4);
            if (offscreen(0xC151EU)) {
                leave();
                return;
            }
            if (u16(u32(strike(0xC1410U).hit_class)) == 0U) {
                if (hurt()) byte(0x58U) = 0U;
                if (!bit(0x14U, 7U)) {
                    collide_surface();
                    tick();
                    return;
                }
            }
        }
    }
    sound(0x1022U);
    const auto got = spawn(0x5066U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        leave();
        return;
    }
    inherit(a0, 0U, 0U);
    leave();
}

// P1 0x0C22BC..0x0C2327, routine
void CampaignActor::f_0C22BC() {
    word(0x70U, word(0x70U) + 1U);
    if (sword(0x70U) <= 0x320) {
        word(0x80U, word(0x80U) - 1U);
        if (sword(0x80U) <= 0) {
            f_0C2016();
            if (f_0C2328()) {
                byte(0x74U) = 0x40U;
            } else {
                byte(0x74U) = f_06D818().d0;
            }
        }
    }
    if ((word(0x70U) & 7U) == 0U) byte(0x73U) = u8(s8(byte(0x74U) - byte(0x72U)) >= 0 ? 6U : u32(u8(0U - 6U)));
    byte(0x72U) = u8(byte(0x72U) + byte(0x73U));
    f_0C233E();
}

// P1 0x0C2328..0x0C233D, routine
bool CampaignActor::f_0C2328() {
    if (sword(0x40U) >= 0x140) return false;
    return true;
}

// P1 0x0C233E..0x0C2383, routine
void CampaignActor::f_0C233E() {
    const auto carry = f_0C2328();
    const auto got = polar(!carry ? lng(0x6CU) : (s8(byte(0x72U)) >= 0 ? lng(0x6CU) : lng(0x6CU) >> 1), byte(0x72U));
    const auto d0 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0);
    lng(0x34U, d1);
    if (s8(byte(0x72U)) >= 0) return;
    lng(0x34U, lng(0x34U) - 0x5000U);
}

// P1 0x0C2384..0x0C23E1, routine
void CampaignActor::f_0C2384() {
    const u16 d0 = f_0C1D9A(r32(lng(0xCU) + 0xCU));
    if (d0 == 3U) {
        lng(0x6CU, u32(s16(u16(difficulty(0xF856AU)))) << 8);
        return;
    }
    if (d0 != 2U) {
        lng(0x6CU, u32(s16(u16(difficulty(0xF858EU)))) << 8);
        return;
    }
    lng(0x6CU, u32(s16(u16(difficulty(0xF857CU)))) << 8);
}

// P1 0x0C24D6..0x0C24DD, animation callback
void CampaignActor::f_0C24D6() {
    f_0C24E2(u16(0xFFF6U));
}

// P1 0x0C24DE..0x0C24E1, animation callback
void CampaignActor::f_0C24DE() {
    f_0C24E2(u16(0xFFF7U));
}

// P1 0x0C24E2..0x0C24F9, routine
void CampaignActor::f_0C24E2(u16 d0) {
    word(0x28U, word(0x28U) + (!bit(0x13U, 0U) ? d0 : 0U - d0));
    refresh();
}

// P1 0x0C24FA..0x0C250F, animation callback
void CampaignActor::f_0C24FA() {
    lng(0x60U, lng(0x7EU));
    if (bit(0x13U, 0U)) return;
    lng(0x60U, 0U - lng(0x60U));
}

// P1 0x0C2510..0x0C2517, animation callback
void CampaignActor::f_0C2510() {
    byte(0x14U) |= 0x40U;
}

// P1 0x0C2518..0x0C251F, animation callback
void CampaignActor::f_0C2518() {
    byte(0x14U) &= 0xBFU;
}

// P1 0x0C2520..0x0C2529, animation callback
void CampaignActor::f_0C2520() {
    byte(0x95U) = u8(sword(0x34U) < 0 ? 0xFFU : 0U);
}

// P1 0x0C252A..0x0C2535, animation callback
void CampaignActor::f_0C252A() {
    byte(0x94U) = u8(bit(0x13U, 6U) ? 0xFFU : 0U);
}

// P1 0x0C2536..0x0C2547, animation callback
void CampaignActor::f_0C2536() {
    byte(0x99U) = u8((bit(0x13U, 0U) ? 0xFFU : 0U) & 1U);
}

// P1 0x0C2548..0x0C2551, animation callback
void CampaignActor::f_0C2548() {
    strike(0xC24C6U);
}

// P1 0x0C9C02..0x0C9C19, routine
void CampaignActor::f_0C9C02() {
    w8(0x10E848U, 0xFFU);
    f_0C9D04(u16(8U), u16(5U), 0xCAE92U);
}

// P1 0x0C9C1A..0x0C9C4B, routine
void CampaignActor::f_0C9C1A() {
    if (r8(0x10E849U) != 0U) {
        if (r8(0x10E849U) != 1U) return;
        w8(0x10E849U, r8(0x10E849U) + 1U);
        f_0C9D04(u16(0x10U), u16(5U), 0xCAE9EU);
        return;
    }
    w8(0x10E849U, r8(0x10E849U) + 1U);
    word(0x4EU, r16(lng(0x6EU)));
    byte(0x58U) = 0U;
    byte(0x14U) &= 0x7FU;
    f_0C9D04(u16(0x10U), u16(5U), 0xCAE02U);
}

// P1 0x0C9C6E..0x0C9CA1, routine
void CampaignActor::f_0C9C6E() {
    w8(0x10E84AU, 0xFFU);
    f_0C9D04(u16(4U), u16(9U), 0xCAE0EU);
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 3U);
    const auto v_2 = u16(v + v);
    f_0C9CEC(r32(s16(v_2 + v_2) + 0xCB7A0U));
}

// P1 0x0C9CA2..0x0C9CEB, routine
void CampaignActor::f_0C9CA2() {
    w8(0x10E84BU, 0xFFU);
    layer_rect(0x10C538U, 0xCAC82U, 0x5AU, 0x1FU, 4U, 4U, word(0x72U), word(0x74U));
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 3U);
    const auto v_2 = u16(v + v);
    f_0C9CEC(r32(s16(v_2 + v_2) + 0xCB838U));
}

// P1 0x0C9CEC..0x0C9D03, routine
void CampaignActor::f_0C9CEC(u32 a1) {
    const auto v = u8(word(0x72U));
    const auto v_2 = u8(word(0x74U));
    f_09B7F0(u8(v + v), u8(v_2 + v_2), 0x10C538U, a1);
}

// P1 0x0C9D04..0x0C9D0B, routine
void CampaignActor::f_0C9D04(u16 d2, u16 d3, u32 a1) {
    f_0C9D0C(d2, d3, word(0x72U), word(0x74U), a1);
}

// P1 0x0C9D0C..0x0C9D1B, routine
void CampaignActor::f_0C9D0C(u16 d2, u16 d3, u16 d4, u16 d5, u32 a1) {
    layer_rect(0x10C538U, a1, 0U, 0U, d2, d3, d4, d5);
}

// P1 0x0C9D1C..0x0C9D4B, stage hook
void CampaignActor::f_0C9D1C() {
    const auto a0 = u32(spawn(0xC9164U, 0x1DU, 0x1013ECU).a0);
    w32(a0 + 0x28U, 0xB600000U);
    w32(a0 + 0x2CU, 0xFFA80000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0C9D4C..0x0C9D7B, stage hook
void CampaignActor::f_0C9D4C() {
    const auto a0 = u32(spawn(0xC9212U, 0x1DU, 0x1013ECU).a0);
    w32(a0 + 0x28U, 0x5000000U);
    w32(a0 + 0x2CU, 0xE00000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0C9D7C..0x0C9DAB, stage hook
void CampaignActor::f_0C9D7C() {
    const auto a0 = u32(spawn(0xC92E0U, 0x1DU, 0x1013ECU).a0);
    w32(a0 + 0x28U, 0x7300000U);
    w32(a0 + 0x2CU, 0x280000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0C9DAC..0x0C9DB1, stage hook
void CampaignActor::f_0C9DAC() {
    f_0C9E4E(u16(0U));
}

// P1 0x0C9DB2..0x0C9DB7, stage hook
void CampaignActor::f_0C9DB2() {
    f_0C9E4E(u16(1U));
}

// P1 0x0C9DB8..0x0C9DBD, stage hook
void CampaignActor::f_0C9DB8() {
    f_0C9E4E(u16(2U));
}

// P1 0x0C9DBE..0x0C9DC3, stage hook
void CampaignActor::f_0C9DBE() {
    f_0C9E4E(u16(3U));
}

// P1 0x0C9DC4..0x0C9DC9, stage hook
void CampaignActor::f_0C9DC4() {
    f_0C9E4E(u16(4U));
}

// P1 0x0C9DCA..0x0C9DCF, stage hook
void CampaignActor::f_0C9DCA() {
    f_0C9E4E(u16(5U));
}

// P1 0x0C9DD0..0x0C9DD5, stage hook
void CampaignActor::f_0C9DD0() {
    f_0C9E4E(u16(6U));
}

// P1 0x0C9DD6..0x0C9DDB, stage hook
void CampaignActor::f_0C9DD6() {
    f_0C9E4E(u16(7U));
}

// P1 0x0C9DDC..0x0C9DE1, stage hook
void CampaignActor::f_0C9DDC() {
    f_0C9E4E(u16(8U));
}

// P1 0x0C9DE2..0x0C9DE7, stage hook
void CampaignActor::f_0C9DE2() {
    f_0C9E4E(u16(9U));
}

// P1 0x0C9DE8..0x0C9DED, stage hook
void CampaignActor::f_0C9DE8() {
    f_0C9E4E(u16(0xAU));
}

// P1 0x0C9DEE..0x0C9DF3, stage hook
void CampaignActor::f_0C9DEE() {
    f_0C9E4E(u16(0xBU));
}

// P1 0x0C9DF4..0x0C9DF9, stage hook
void CampaignActor::f_0C9DF4() {
    f_0C9E4E(u16(0xCU));
}

// P1 0x0C9DFA..0x0C9DFF, stage hook
void CampaignActor::f_0C9DFA() {
    f_0C9E4E(u16(0xDU));
}

// P1 0x0C9E00..0x0C9E05, stage hook
void CampaignActor::f_0C9E00() {
    f_0C9E4E(u16(0xEU));
}

// P1 0x0C9E06..0x0C9E0B, stage hook
void CampaignActor::f_0C9E06() {
    f_0C9E4E(u16(0xFU));
}

// P1 0x0C9E0C..0x0C9E11, stage hook
void CampaignActor::f_0C9E0C() {
    f_0C9E4E(u16(0x10U));
}

// P1 0x0C9E12..0x0C9E17, stage hook
void CampaignActor::f_0C9E12() {
    f_0C9E4E(u16(0x11U));
}

// P1 0x0C9E18..0x0C9E1D, stage hook
void CampaignActor::f_0C9E18() {
    f_0C9E4E(u16(0x12U));
}

// P1 0x0C9E1E..0x0C9E23, stage hook
void CampaignActor::f_0C9E1E() {
    f_0C9E4E(u16(0x13U));
}

// P1 0x0C9E24..0x0C9E29, stage hook
void CampaignActor::f_0C9E24() {
    f_0C9E4E(u16(0x14U));
}

// P1 0x0C9E2A..0x0C9E2F, stage hook
void CampaignActor::f_0C9E2A() {
    f_0C9E4E(u16(0x15U));
}

// P1 0x0C9E4E..0x0C9E97, routine
void CampaignActor::f_0C9E4E(u16 d7) {
    const auto a0 = u32(spawn(0xC9366U, 0x1DU, 0x1013ECU).a0);
    w16(a0 + 0x6EU, d7);
    const auto v = u16(d7 + d7);
    const auto v_2 = u16(v + v);
    w16(a0 + 0x28U, r16(s16(v_2) + 0xCB734U));
    w16(a0 + 0x2AU, 0U);
    w16(a0 + 0x6CU, r16(s16(v_2) + 0xCB736U));
    w32(a0 + 0x2CU, 0x280000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0C9E98..0x0C9EC7, stage hook
void CampaignActor::f_0C9E98() {
    const auto a0 = u32(spawn(0xC91C4U, 0x1DU, 0x1013ECU).a0);
    w32(a0 + 0x28U, 0x6A00000U);
    w32(a0 + 0x2CU, 0xFF800000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0C9EEA..0x0C9EEF, stage hook
void CampaignActor::f_0C9EEA() {
    f_0C9FAA(u16(0U));
}

// P1 0x0C9EF0..0x0C9EF5, stage hook
void CampaignActor::f_0C9EF0() {
    f_0C9FAA(u16(1U));
}

// P1 0x0C9EF6..0x0C9EFB, stage hook
void CampaignActor::f_0C9EF6() {
    f_0C9FAA(u16(2U));
}

// P1 0x0C9EFC..0x0C9F01, stage hook
void CampaignActor::f_0C9EFC() {
    f_0C9FAA(u16(3U));
}

// P1 0x0C9F02..0x0C9F07, stage hook
void CampaignActor::f_0C9F02() {
    f_0C9FAA(u16(4U));
}

// P1 0x0C9F08..0x0C9F0D, stage hook
void CampaignActor::f_0C9F08() {
    f_0C9FAA(u16(5U));
}

// P1 0x0C9F0E..0x0C9F13, stage hook
void CampaignActor::f_0C9F0E() {
    f_0C9FAA(u16(6U));
}

// P1 0x0C9F14..0x0C9F19, stage hook
void CampaignActor::f_0C9F14() {
    f_0C9FAA(u16(7U));
}

// P1 0x0C9F1A..0x0C9F1F, stage hook
void CampaignActor::f_0C9F1A() {
    f_0C9FAA(u16(8U));
}

// P1 0x0C9F20..0x0C9F25, stage hook
void CampaignActor::f_0C9F20() {
    f_0C9FAA(u16(9U));
}

// P1 0x0C9F26..0x0C9F2B, stage hook
void CampaignActor::f_0C9F26() {
    f_0C9FAA(u16(0xAU));
}

// P1 0x0C9F2C..0x0C9F31, stage hook
void CampaignActor::f_0C9F2C() {
    f_0C9FAA(u16(0xBU));
}

// P1 0x0C9F32..0x0C9F37, stage hook
void CampaignActor::f_0C9F32() {
    f_0C9FAA(u16(0xCU));
}

// P1 0x0C9F38..0x0C9F3D, stage hook
void CampaignActor::f_0C9F38() {
    f_0C9FAA(u16(0xDU));
}

// P1 0x0C9F3E..0x0C9F43, stage hook
void CampaignActor::f_0C9F3E() {
    f_0C9FAA(u16(0xEU));
}

// P1 0x0C9F44..0x0C9F49, stage hook
void CampaignActor::f_0C9F44() {
    f_0C9FAA(u16(0xFU));
}

// P1 0x0C9F4A..0x0C9F4F, stage hook
void CampaignActor::f_0C9F4A() {
    f_0C9FAA(u16(0x10U));
}

// P1 0x0C9F50..0x0C9F55, stage hook
void CampaignActor::f_0C9F50() {
    f_0C9FAA(u16(0x11U));
}

// P1 0x0C9F56..0x0C9F5B, stage hook
void CampaignActor::f_0C9F56() {
    f_0C9FAA(u16(0x12U));
}

// P1 0x0C9F5C..0x0C9F61, stage hook
void CampaignActor::f_0C9F5C() {
    f_0C9FAA(u16(0x13U));
}

// P1 0x0C9F62..0x0C9F67, stage hook
void CampaignActor::f_0C9F62() {
    f_0C9FAA(u16(0x14U));
}

// P1 0x0C9F68..0x0C9F6D, stage hook
void CampaignActor::f_0C9F68() {
    f_0C9FAA(u16(0x15U));
}

// P1 0x0C9F6E..0x0C9F73, stage hook
void CampaignActor::f_0C9F6E() {
    f_0C9FAA(u16(0x16U));
}

// P1 0x0C9F74..0x0C9F79, stage hook
void CampaignActor::f_0C9F74() {
    f_0C9FAA(u16(0x17U));
}

// P1 0x0C9F7A..0x0C9F7F, stage hook
void CampaignActor::f_0C9F7A() {
    f_0C9FAA(u16(0x18U));
}

// P1 0x0C9F80..0x0C9F85, stage hook
void CampaignActor::f_0C9F80() {
    f_0C9FAA(u16(0x19U));
}

// P1 0x0C9F86..0x0C9F8B, stage hook
void CampaignActor::f_0C9F86() {
    f_0C9FAA(u16(0x1AU));
}

// P1 0x0C9F8C..0x0C9F91, stage hook
void CampaignActor::f_0C9F8C() {
    f_0C9FAA(u16(0x1BU));
}

// P1 0x0C9F92..0x0C9F97, stage hook
void CampaignActor::f_0C9F92() {
    f_0C9FAA(u16(0x1CU));
}

// P1 0x0C9F98..0x0C9F9D, stage hook
void CampaignActor::f_0C9F98() {
    f_0C9FAA(u16(0x1DU));
}

// P1 0x0C9F9E..0x0C9FA3, stage hook
void CampaignActor::f_0C9F9E() {
    f_0C9FAA(u16(0x1EU));
}

// P1 0x0C9FA4..0x0C9FA9, stage hook
void CampaignActor::f_0C9FA4() {
    f_0C9FAA(u16(0x1FU));
}

// P1 0x0C9FAA..0x0C9FED, routine
void CampaignActor::f_0C9FAA(u16 d7) {
    const auto a0 = u32(spawn(0xC94A6U, 0xEU, 0x1013ECU).a0);
    w16(a0 + 0x6CU, d7);
    const auto v = u16(d7 + d7);
    const auto v_2 = u16(v + v);
    w16(a0 + 0x28U, r16(s16(v_2) + 0xC9FEEU));
    w16(a0 + 0x2AU, 0U);
    w16(a0 + 0x2CU, r16(s16(v_2) + 0xC9FF0U));
    w16(a0 + 0x2EU, 0U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x0CA5AE..0x0CA5B9, stage hook
void CampaignActor::f_0CA5AE() {
    f_08FE44(0x8000U);
}

// P1 0x0CA5BA..0x0CA63B, routine
void CampaignActor::f_0CA5BA(u32 a1) {
    u32 a1_2 = a1;
    auto d7 = u16(7U);
    while (ok) {
        const auto d0 = u8(rng());
        const auto v = r16(a1_2 + 0xCU);
        const auto d0_2 = u8(rng());
        const u32 a0 = f_05E4C6(u16((d0_2 & 0x1FU) + r16(a1_2 + 0xAU)), u16((d0 & 0x1FU) + v), r16(a1_2), r16(a1_2 + 0xEU), u8(0U), r16(a1_2 + 0x10U));
        const auto d0_3 = u32(rng());
        const u32 d2 = d0_3 + d0_3;
        w32(a0 + 0x30U, ((d0_3 & 1U) != 0U ? d2 : 0U - d2) + r32(a1_2 + 2U));
        const auto d0_4 = u32(rng());
        w32(a0 + 0x34U, d0_4 + d0_4 + r32(a1_2 + 6U));
        if (u16(d7 - 1U) == 0xFFFFU) break;
        a1_2 = a1_2 + 0x12U;
        d7 = u16(d7 - 1U);
    }
}

// P1 0x0CA68C..0x0CA6E1, state
void CampaignActor::f_0CA68C() {
    const auto v = word(0x6CU);
    palette(r16(lng(0x72U) + s16(v + v)), 0U);
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(lng(0x6EU) + s16(v_3 + v_3)), 0x100U);
    word(0x26U, u8(rng()) + 0xC0U);
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    set(0xCA6E2U);
    f_0CA6E2();
}

// P1 0x0CA6E2..0x0CA70B, state
void CampaignActor::f_0CA6E2() {
    lng(0x34U, lng(0x34U) - 0xA000U);
    advance();
    tick();
    if (!offscreen(0xCA684U)) return;
    leave();
}

// The computed jump at P1 0x0462A6, routine
void CampaignActor::f_F462A6(u32 a0) {
    switch (a0) {
    case 0x462B8U: {
        f_0462B8();
        return;
    }
    case 0x462F0U: {
        f_0462F0();
        return;
    }
    case 0x46348U: {
        f_046348();
        return;
    }
    default: fail();
    }
}

}  // namespace mslug2::recomp
