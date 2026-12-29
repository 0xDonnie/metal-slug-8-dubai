// Generated from the original code by the drafting tool described in docs/reconstruction.md ("Later missions"), then
// compared with MAME state by state.
// Routines that belong to Mission 5.
#include "campaign_actor.h"

namespace mslug2::recomp {

// P1 0x003756..0x003793, routine
bool CampaignActor::f_003756(u32 a1) {
    if (f_0032A8(u8(0U)).carry) {
        if (f_0033A2(0U, 0U, 0x101494U, a1).carry) return false;
    }
    if (!f_0032A8(u8(1U)).carry) return true;
    if (f_0033A2(0U, 0U, 0x10153CU, a1).carry) return false;
    return true;
}

// P1 0x006450..0x00648F, routine
void CampaignActor::f_006450(u16 d0, u16 d1, u16 d2, u16 d3) {
    const auto got = spawn(0x5F6CU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w8(a0 + 0x92U, 0U);
    w16(a0 + 0x6CU, d0);
    w16(a0 + 0x6EU, d1);
    w16(a0 + 0x70U, d2);
    w16(a0 + 0x72U, d3);
}

// P1 0x023114..0x0231AD, state
void CampaignActor::f_023114() {
    f_0D7A80(u16(0x2CU));
    byte(0x85U) = 2U;
    f_024AAC();
    f_0246F0();
    byte(0x5AU) = 0U;
    word(0x4EU, u16(difficulty(0xF216AU)));
    word(0x7CU, u16(difficulty(0xF21ACU)));
    lng(0x6CU, f_0034B0().a0);
    palette(0x107U, 0U);
    flash_palette(0x149U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    byte(0x90U) |= 1U;
    f_006450(u16(0x40U), u16(0x48U), u16(0x3FU), u16(0x1FU));
    byte(0x8FU) = 0U;
    f_024DBC();
    word(0x80U, 0x3CU);
    set(0x231AEU);
    f_0231AE();
}

// P1 0x0231AE..0x0231D7, state
void CampaignActor::f_0231AE() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_024A5E(u16(0x3FU));
        return;
    }
    byte(0x8FU) = 1U;
    set(0x231D8U);
    f_024A5E(u16(0x3FU));
}

// P1 0x0231D8..0x0231EB, state
void CampaignActor::f_0231D8() {
    byte(0x8FU) = 0U;
    f_024ED6();
    word(0x80U, 0x74U);
    set(0x231ECU);
    f_0231EC();
}

// P1 0x0231EC..0x02320F, state
void CampaignActor::f_0231EC() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_024A5E(u16(0x3FU));
        return;
    }
    set(0x23210U);
    f_024A5E(u16(0x3FU));
}

// P1 0x023210..0x02322F, state
void CampaignActor::f_023210() {
    auto d0 = u16(0U);
    while (ok) {
        f_024EF6(u8(d0));
        if (s16(d0 + 1U) >= 5) break;
        d0 = u16(d0 + 1U);
    }
    lng(0x34U, 0x10000U);
    set(0x23230U);
    f_023230();
}

// P1 0x023230..0x023267, state
void CampaignActor::f_023230() {
    refresh();
    advance();
    if (sword(0x2CU) < -0x28) {
        f_024A5E(u16(0x1FU));
        f_023746();
        return;
    }
    lng(0x34U, 0U);
    set(0x232A6U);
    byte(0x8FU) = 1U;
    byte(0x90U) &= 0xFEU;
    f_024A5E(u16(0x1FU));
    f_023746();
}

// P1 0x023268..0x02326D, state
void CampaignActor::f_023268() {
    set(0x2326EU);
    f_02326E();
}

// P1 0x02326E..0x023289, state
void CampaignActor::f_02326E() {
    refresh();
    if (f_02493E()) {
        f_0248A4();
        f_023704();
        return;
    }
    set(0x2328AU);
    f_0248A4();
    f_023704();
}

// P1 0x02328A..0x02328F, state
void CampaignActor::f_02328A() {
    set(0x23290U);
    f_023290();
}

// P1 0x023290..0x0232A5, state
void CampaignActor::f_023290() {
    if (!f_02493E()) {
        f_0248A4();
        f_0236EC();
        return;
    }
    set(0x23268U);
    f_0248A4();
    f_0236EC();
}

// P1 0x0232A6..0x0232AF, state
void CampaignActor::f_0232A6() {
    f_0246F0();
    f_024A92();
    f_023268();
}

// P1 0x0232B0..0x0232C5, state
void CampaignActor::f_0232B0() {
    byte(0x90U) &= 0x7FU;
    byte(0x5EU) = 1U;
    byte(0x5FU) = 0U;
    set(0x232C6U);
    f_0232C6();
}

// P1 0x0232C6..0x0232EB, state
void CampaignActor::f_0232C6() {
    if (byte(0x5FU) == 0U) {
        f_0236EC();
        return;
    }
    sound(0x1074U);
    byte(0x5EU) = 4U;
    byte(0x5FU) = 0U;
    set(0x232ECU);
    f_0232EC();
}

// P1 0x0232EC..0x023317, state
void CampaignActor::f_0232EC() {
    if (byte(0x5FU) == 0U) {
        f_0236EC();
        return;
    }
    sound(0x10D0U);
    f_024B9A();
    word(0x80U, f_0246DA(0x25000U));
    set(0x23318U);
    f_023318();
}

// P1 0x023318..0x023335, state
void CampaignActor::f_023318() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_0236FA();
        return;
    }
    set(0x23336U);
    f_0236FA();
}

// P1 0x023336..0x02335D, state
void CampaignActor::f_023336() {
    sound(0x1098U);
    f_024A44();
    f_024C76();
    byte(0x5EU) = 5U;
    byte(0x5FU) = 0U;
    word(0x80U, 0x3CU);
    set(0x2335EU);
    f_02335E();
}

// P1 0x02335E..0x02337B, state
void CampaignActor::f_02335E() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_0236FA();
        return;
    }
    set(0x2337CU);
    f_0236FA();
}

// P1 0x02337C..0x02339B, state
void CampaignActor::f_02337C() {
    byte(0x86U) = 0x20U;
    sound(0x1074U);
    byte(0x5EU) = 4U;
    byte(0x5FU) = 0U;
    set(0x2339CU);
    f_02339C();
}

// P1 0x02339C..0x0233BD, state
void CampaignActor::f_02339C() {
    if (byte(0x5FU) == 0U) {
        refresh();
        f_0236FA();
        return;
    }
    byte(0x5EU) = 2U;
    byte(0x5FU) = 0U;
    set(0x233BEU);
    f_0233BE();
}

// P1 0x0233BE..0x0233CF, state
void CampaignActor::f_0233BE() {
    if (byte(0x5FU) != 0U) {
        f_0232A6();
        return;
    }
    refresh();
    f_0236FA();
}

// P1 0x0233D0..0x0233EB, state
void CampaignActor::f_0233D0() {
    byte(0x90U) &= 0x7FU;
    byte(0x90U) &= 0xBFU;
    byte(0x5EU) = 8U;
    byte(0x5FU) = 0U;
    set(0x233ECU);
    f_0233EC();
}

// P1 0x0233EC..0x02340F, state
void CampaignActor::f_0233EC() {
    if (byte(0x5FU) == 0U) {
        f_0236EC();
        return;
    }
    byte(0x82U) = u8(f_0246DA(0x25010U));
    word(0x74U, f_0246DA(0x25030U));
    f_023410();
}

// P1 0x023410..0x02344D, state
void CampaignActor::f_023410() {
    if (bit(0x82U, 0U)) {
        byte(0x5EU) = 0xBU;
        byte(0x5FU) = 0U;
    } else {
        byte(0x5EU) = 0xAU;
        byte(0x5FU) = 0U;
    }
    sound(0x1097U);
    word(0x80U, f_0246DA(0x25020U));
    set(0x2344EU);
    f_02344E();
}

// P1 0x02344E..0x02348B, state
void CampaignActor::f_02344E() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) >= 0 || byte(0x5FU) == 0U) {
        f_0236FA();
        return;
    }
    set(0x2348CU);
    byte(0x82U) = u8(byte(0x82U) - 1U);
    if (s8(byte(0x82U)) > 0) set(0x23410U);
    f_0247F8();
    f_0236FA();
}

// P1 0x02348C..0x02349B, state
void CampaignActor::f_02348C() {
    byte(0x5EU) = 9U;
    byte(0x5FU) = 0U;
    set(0x2349CU);
    f_02349C();
}

// P1 0x02349C..0x0234AD, state
void CampaignActor::f_02349C() {
    if (byte(0x5FU) != 0U) {
        f_0232A6();
        return;
    }
    refresh();
    f_0236FA();
}

// P1 0x0234AE..0x0234C3, state
void CampaignActor::f_0234AE() {
    byte(0x90U) |= 0x80U;
    byte(0x5EU) = 8U;
    byte(0x5FU) = 0U;
    set(0x234C4U);
    f_0234C4();
}

// P1 0x0234C4..0x0234E7, state
void CampaignActor::f_0234C4() {
    if (byte(0x5FU) == 0U) {
        f_0236EC();
        return;
    }
    byte(0x82U) = u8(f_0246DA(0x25090U));
    word(0x74U, f_0246DA(0x250B0U));
    f_0234E8();
}

// P1 0x0234E8..0x0234F5, state
void CampaignActor::f_0234E8() {
    const auto a0 = lng(0x78U);
    if (a0 != 0U) {
        f_02350E(a0);
        return;
    }
    f_0234F6();
}

// P1 0x0234F6..0x02350D, routine
void CampaignActor::f_0234F6() {
    const auto d0 = u8(f_0246DA(0x250C0U));
    f_02350E(s16((d0 & 3U) << 2) + 0xF31C0U);
}

// P1 0x02350E..0x023567, routine
void CampaignActor::f_02350E(u32 a0) {
    const auto v = u32(r8(a0));
    if (s8(v) < 0) {
        f_0234F6();
        return;
    }
    if (u8(v) != 0U) {
        byte(0x90U) |= 0x40U;
    } else {
        byte(0x90U) &= 0xBFU;
    }
    lng(0x78U, a0 + 1U);
    if (bit(0x82U, 0U)) {
        byte(0x5EU) = 0xBU;
        byte(0x5FU) = 0U;
    } else {
        byte(0x5EU) = 0xAU;
        byte(0x5FU) = 0U;
    }
    sound(0x1097U);
    word(0x80U, f_0246DA(0x250A0U));
    set(0x23568U);
    f_023568();
}

// P1 0x023568..0x0235A5, state
void CampaignActor::f_023568() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) >= 0 || byte(0x5FU) == 0U) {
        f_0236FA();
        return;
    }
    set(0x235A6U);
    byte(0x82U) = u8(byte(0x82U) - 1U);
    if (s8(byte(0x82U)) > 0) set(0x234E8U);
    f_0247F8();
    f_0236FA();
}

// P1 0x0235A6..0x0235B5, state
void CampaignActor::f_0235A6() {
    byte(0x5EU) = 9U;
    byte(0x5FU) = 0U;
    set(0x235B6U);
    f_0235B6();
}

// P1 0x0235B6..0x0235C7, state
void CampaignActor::f_0235B6() {
    if (byte(0x5FU) != 0U) {
        f_0232A6();
        return;
    }
    refresh();
    f_0236FA();
}

// P1 0x0235C8..0x0235E3, state
void CampaignActor::f_0235C8() {
    byte(0x90U) &= 0x7FU;
    byte(0x90U) &= 0xBFU;
    byte(0x5EU) = 8U;
    byte(0x5FU) = 0U;
    set(0x235E4U);
    f_0235E4();
}

// P1 0x0235E4..0x02360F, state
void CampaignActor::f_0235E4() {
    if (byte(0x5FU) == 0U) {
        f_0236EC();
        return;
    }
    sound(0x10D0U);
    f_024B76();
    word(0x80U, f_0246DA(0x25070U));
    set(0x23610U);
    f_023610();
}

// P1 0x023610..0x02362D, state
void CampaignActor::f_023610() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_0236EC();
        return;
    }
    set(0x2362EU);
    f_0236EC();
}

// P1 0x02362E..0x023651, state
void CampaignActor::f_02362E() {
    byte(0x82U) = u8(f_0246DA(0x25040U));
    byte(0x89U) = u8(f_0246DA(0x25080U));
    word(0x74U, f_0246DA(0x25060U));
    f_023652();
}

// P1 0x023652..0x02368F, state
void CampaignActor::f_023652() {
    if (bit(0x82U, 0U)) {
        byte(0x5EU) = 0xDU;
        byte(0x5FU) = 0U;
    } else {
        byte(0x5EU) = 0xCU;
        byte(0x5FU) = 0U;
    }
    sound(0x1097U);
    word(0x80U, f_0246DA(0x25050U));
    set(0x23690U);
    f_023690();
}

// P1 0x023690..0x0236C9, state
void CampaignActor::f_023690() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) >= 0 || byte(0x5FU) == 0U) {
        f_0236EC();
        return;
    }
    set(0x236CAU);
    byte(0x82U) = u8(byte(0x82U) - 1U);
    if (s8(byte(0x82U)) <= 0) {
        f_0236EC();
        return;
    }
    set(0x23652U);
    f_0236EC();
}

// P1 0x0236CA..0x0236D9, state
void CampaignActor::f_0236CA() {
    byte(0x5EU) = 9U;
    byte(0x5FU) = 0U;
    set(0x236DAU);
    f_0236DA();
}

// P1 0x0236DA..0x0236EB, state
void CampaignActor::f_0236DA() {
    if (byte(0x5FU) != 0U) {
        f_0232A6();
        return;
    }
    refresh();
    f_0236FA();
}

// P1 0x0236EC..0x0236F9, routine
void CampaignActor::f_0236EC() {
    refresh();
    f_0247F8();
    f_023704();
}

// P1 0x0236FA..0x023703, routine
void CampaignActor::f_0236FA() {
    refresh();
    f_02482A();
    f_023704();
}

// P1 0x023704..0x023745, routine
void CampaignActor::f_023704() {
    advance();
    if (word(0x7EU) != 0U) {
        word(0x4EU, word(0x4EU) - word(0x7EU));
        word(0x7EU, 0U);
    }
    if (sword(0x4EU) < 0) {
        byte(0x14U) |= 0x80U;
        byte(0x5BU) = byte(0x8EU);
    }
    if (!bit(0x14U, 7U)) {
        byte(0x85U) = u8(byte(0x85U) + 4U);
        f_023746();
        return;
    }
    set(0x237CAU);
    byte(0x85U) = u8(byte(0x85U) + 4U);
    f_023746();
}

// P1 0x023746..0x0237C9, routine
void CampaignActor::f_023746() {
    if (byte(0x8AU) != 0U) {
        byte(0x5AU) = byte(0x8AU);
        byte(0x8AU) = 0U;
        if (byte(0x8BU) == 0x30U) byte(0x85U) = 0xC2U;
    }
    if (s8(byte(0x5AU)) > 0) byte(0x5AU) = u8(byte(0x5AU) - 1U);
    if (byte(0x8BU) != 0U) byte(0x8BU) = u8(byte(0x8BU) - 1U);
    if (sword(0x7CU) >= sword(0x4EU)) {
        if (byte(0x87U) != 0U) {
            word(0x7CU, 0xFF00U);
            f_024D14();
        } else {
            word(0x7CU, u16(difficulty(0xF21EEU)));
        }
        byte(0x87U) = u8(byte(0x87U) + 1U);
        f_0246F0();
        f_024A92();
    }
    byte(0x8EU) = 0U;
    f_024A52();
}

// P1 0x0237CA..0x0238B5, state
void CampaignActor::f_0237CA() {
    free_terrain_slot();
    mission_complete();
    sound(0x1020U);
    stop_sound(0x10D0U);
    stop_sound(0x1098U);
    stop_sound(0x10D0U);
    stop_sound(0x1097U);
    const auto got = spawn(0x23D5AU, 0xEU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto got_2 = spawn(0x23BD8U, 0xEU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0x78U);
    w8(a0_2 + 0x5EU, byte(0x5EU));
    byte(0x5EU) = 0xFDU;
    byte(0x5FU) = 0U;
    byte(0x8FU) = 0U;
    f_024ED6();
    f_024D46();
    emitter(0x251ACU);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x80U, 0x78U);
    lng(0x34U, 0xFFFFF000U);
    byte(0x14U) |= 0x80U;
    anim(0x252E2U, 0x100U);
    f_085E4A(u8(1U));
    set(0x238B6U);
    f_0238D6();
}

// P1 0x0238B6..0x0238BF, state
void CampaignActor::f_0238B6() {
    set(0x238C0U);
    f_0238D6();
}

// P1 0x0238C0..0x0238D5, state
void CampaignActor::f_0238C0() {
    f_085E4A(u8(0U));
    f_09B13C();
    set(0x238D6U);
    f_0238D6();
}

// P1 0x0238D6..0x023901, state
void CampaignActor::f_0238D6() {
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) {
        f_023902();
        return;
    }
    sound(0x1026U);
    f_09B13C();
    lng(0x34U, 0xFFFF0000U);
    set(0x23902U);
    f_023902();
}

// P1 0x023902..0x023933, state
void CampaignActor::f_023902() {
    refresh();
    advance();
    tick();
    if (sword(0x40U) > 0x70) {
        f_024A5E(u16(0x1FU));
        return;
    }
    byte(0x8FU) = 1U;
    set(0x23934U);
    f_024A5E(u16(0x1FU));
}

// P1 0x023934..0x023947, state
void CampaignActor::f_023934() {
    byte(0x8FU) = 0U;
    f_024DBC();
    word(0x80U, 0x1EU);
    set(0x23948U);
    f_023948();
}

// P1 0x023948..0x02396F, state
void CampaignActor::f_023948() {
    refresh();
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) return;
    byte(0x8FU) = 1U;
    f_08FB18();
    set(0x23970U);
}

// P1 0x023970..0x023975, state
void CampaignActor::f_023970() {
    leave();
}

// P1 0x023978..0x02397D, state
void CampaignActor::f_023978() {
    leave_with_children();
}

// P1 0x023980..0x0239F9, state
void CampaignActor::f_023980() {
    f_003076(u16(0U), u16(0U));
    byte(0x5AU) = 0U;
    const auto d0 = u16(difficulty(0xF2230U));
    word(0x4EU, d0);
    word(0x7EU, d0);
    word(0x7CU, u16(difficulty(0xF2272U)));
    palette(0x107U, 0U);
    flash_palette(0x149U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    const auto v = u16(byte(0x83U) & 7U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x25144U), 0x100U);
    set(0x239FAU);
    f_0239FA();
}

// P1 0x0239FA..0x023AFD, state
void CampaignActor::f_0239FA() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    const auto a0 = lng(0xCU);
    if (r8(a0 + 0x5EU) == 0xFEU) byte(0x84U) = 3U;
    if ((r8(a0 + 0x90U) & 1U) == 0U) {
        if (hurt()) {
            byte(0x58U) = 0U;
            const auto a0_2 = lng(0xCU);
            w8(a0_2 + 0x8AU, byte(0x5AU));
            w8(a0_2 + 0x8EU, r8(a0_2 + 0x8EU) | byte(0x5BU));
            byte(0x5BU) = 0U;
            const auto v = word(0x7EU);
            const auto v_2 = word(0x4EU);
            word(0x7EU, v_2);
            const auto v_3 = u16(v - v_2);
            if (s16(v_3) > s16(r16(a0_2 + 0x7EU))) w16(a0_2 + 0x7EU, v_3);
            if (s8(byte(0x84U)) < 3 && s16(v_2) <= sword(0x7CU)) {
                byte(0x84U) = u8(byte(0x84U) + 1U);
                u16 d0_2{};
                if (byte(0x84U) != 1U) {
                    const auto d0 = u16(difficulty(0xF22D6U));
                    d0_2 = d0;
                } else {
                    const auto d0_3 = u16(difficulty(0xF22B4U));
                    d0_2 = d0_3;
                }
                word(0x7CU, d0_2);
                w8(lng(0xCU) + 0x8BU, 0x30U);
                if (s8(byte(0x8BU)) <= 0x24) {
                    byte(0x8BU) = 0x30U;
                    f_024AF6();
                }
                sound(0x1021U);
            }
            if (bit(0x14U, 7U)) {
                word(0x4EU, 0x64U);
                word(0x7EU, 0x64U);
                byte(0x14U) &= 0x7FU;
            }
        }
    }
    if (byte(0x8BU) != 0U) byte(0x8BU) = u8(byte(0x8BU) - 1U);
    refresh();
    f_0249BE();
}

// P1 0x023AFE..0x023B41, state
void CampaignActor::f_023AFE() {
    f_003076(u16(0U), u16(0x68U));
    palette(0x107U, 0U);
    flash_palette(0x149U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    word(0x1EU, word(0x1EU) - 1U);
    anim(0x253FCU, 0x100U);
    f_023B42();
}

// P1 0x023B42..0x023B47, state
void CampaignActor::f_023B42() {
    set(0x23B48U);
    f_023B48();
}

// P1 0x023B48..0x023B73, state
void CampaignActor::f_023B48() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    refresh();
    f_024962();
    f_0249BE();
    f_024702();
    if (byte(0x5EU) != 4U) return;
    set(0x23B74U);
}

// P1 0x023B74..0x023B79, state
void CampaignActor::f_023B74() {
    set(0x23B7AU);
    f_023B7A();
}

// P1 0x023B7A..0x023BD7, state
void CampaignActor::f_023B7A() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    refresh();
    if (!f_0248F2()) {
        byte(0x5FU) = 0U;
        f_024702();
    } else {
        byte(0x5FU) = 0xFFU;
        f_024702();
    }
    const auto v = u8(u8(byte(0x86U) - 0x20U) >> 2);
    byte(0x84U) = v;
    w8(lng(0xCU) + 0x84U, v);
    f_024962();
    f_0249BE();
    if (byte(0x5EU) == 4U) return;
    set(0x23B42U);
}

// P1 0x023BD8..0x023C63, state
void CampaignActor::f_023BD8() {
    palette(0x107U, 0U);
    flash_palette(0x149U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    lng(0x34U, 0x44444U);
    lng(0x74U, 0xFFFFB72FU);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0xFFFDDDDEU);
    } else {
        lng(0x30U, 0x22222U);
    }
    if (s8(byte(0x5EU)) >= 8) {
        anim(0x25804U, 0x100U);
        set(0x23C64U);
        f_023C64();
        return;
    }
    anim(0x257F8U, 0x100U);
    set(0x23C64U);
    f_023C64();
}

// P1 0x023C64..0x023CB1, state
void CampaignActor::f_023C64() {
    lng(0x34U, lng(0x34U) + lng(0x74U));
    refresh();
    advance();
    tick();
    if (sword(0x2CU) <= 0x20) {
        release_palettes();
        word(0x64U, 0xE0EFU);
        word(0x1EU, 0xE0EFU);
        set(0x5096U);
    }
    if (sword(0x40U) > 0x80) return;
    set(0x23970U);
}

// P1 0x023CB2..0x023CEB, state
void CampaignActor::f_023CB2() {
    f_003076(u16(0U), u16(0U));
    palette(0x108U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    anim(0x26448U, 0x100U);
    set(0x23CECU);
    f_023CEC();
}

// P1 0x023CEC..0x023D59, state
void CampaignActor::f_023CEC() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    refresh();
    if (r8(lng(0xCU) + 0x8BU) == 0U) {
        if (byte(0x8BU) != 0U) {
            anim(0x26448U, 0x100U);
            byte(0x8BU) = 0U;
        }
    } else {
        if (byte(0x8BU) == 0U) {
            anim(0x26476U, 0x100U);
            byte(0x8BU) = 1U;
        }
    }
    if (s16(r16(lng(0xCU) + 0x2CU)) < -0x28) return;
    tick();
}

// P1 0x023D5A..0x023D93, state
void CampaignActor::f_023D5A() {
    f_003076(u16(0U), u16(0U));
    palette(0x108U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    anim(0x26476U, 0x100U);
    set(0x23D94U);
    f_023D94();
}

// P1 0x023D94..0x023DAF, state
void CampaignActor::f_023D94() {
    refresh();
    if (s16(r16(lng(0xCU) + 0x2CU)) <= -0x30) return;
    tick();
}

// P1 0x023DB0..0x023DCD, state
void CampaignActor::f_023DB0() {
    if (s8(byte(0x87U)) < 1) {
        f_023DCE();
        return;
    }
    const u32 a0 = f_003400().a0;
    byte(0x86U) = u8(f_0035B0(a0) & 0xF8U);
    f_023DCE();
}

// P1 0x023DCE..0x023E5F, state
void CampaignActor::f_023DCE() {
    if (bit(0x90U, 7U)) byte(0x86U) = 0x40U;
    const auto v = u16(byte(0x86U) << 1);
    const auto v_2 = r16(s16(v) + 0x2E0106U);
    const auto v_3 = r16(s16(v) + 0x2E0086U);
    const auto v_4 = r16(r32(lng(0xCU) + 0xCU) + 0x74U);
    lng(0x30U, u32(s16(v_2) * s16(v_4)));
    lng(0x34U, u32(s16(v_3) * s16(v_4)));
    lng(0x60U, u32(s16(v_4)) << 8);
    word(0x28U, word(0x28U) + (s16(v_2) >> 7));
    word(0x2CU, word(0x2CU) + (s16(v_3) >> 7));
    byte(0x13U) |= 0x20U;
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    f_024670();
    word(0x80U, 0U);
    anim(0x26390U, 0x100U);
    set(0x23E60U);
    f_023E60();
}

// P1 0x023E60..0x023F89, state
void CampaignActor::f_023E60() {
    refresh();
    if (word(0x80U) != 0U) {
        const auto v = u32(word(0x80U));
        word(0x80U, v - 1U);
        if (u16(v) == 1U) anim(0x26390U, 0x100U);
    } else {
        advance();
    }
    tick();
    byte(0x8DU) = u8(byte(0x8DU) + 1U);
    if (s8(byte(0x8DU)) >= 3) byte(0x8DU) = 0U;
    byte(0x12U) = r8(a + 0x17U + (byte(0x8DU) & 3U));
    const auto d0 = word(0x2CU);
    const auto zero = !bit(0x90U, 6U);
    if (bit(0x90U, 7U) && !((zero ? s16(d0 - 0x98U) < 0 : s16(d0 - 0xB0U) < 0) != (zero ? overflows_sub<16>(d0, 0x98U) : overflows_sub<16>(d0, 0xB0U)))) {
        byte(0x90U) &= 0x7FU;
        anim(0x263E6U, 0x100U);
        word(0x80U, f_0246DA(0x250D0U));
        lng(0x34U, 0U);
        const auto got = f_003400();
        const u32 a0 = got.a0;
        const auto carry = got.carry;
        const auto d0_2 = lng(0x60U);
        const auto d0_3 = lng(0x60U);
        lng(0x30U, carry ? (sword(0x30U) >= 0 ? d0_2 : 0U - d0_2) : (s16(r16(a0 + 0x3CU) - word(0x3CU)) >= 0 ? d0_3 : 0U - d0_3));
    }
    if (u16(u32(strike(0x24FA8U).hit_class)) != 0U) set(0x23F8AU);
    if (sword(0x40U) >= 0x1E8) set(0x23F94U);
    if (f_08F14C()) set(0x23F94U);
    if (!offscreen(0x24FC8U, false)) return;
    set(0x23978U);
}

// P1 0x023F8A..0x023F93, state
void CampaignActor::f_023F8A() {
    sound(0x1022U);
    f_023F94();
}

// P1 0x023F94..0x023FAF, state
void CampaignActor::f_023F94() {
    release_palettes();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    lng(0x50U, 0U);
    f_00507E();
}

// P1 0x023FB0..0x023FCB, state
void CampaignActor::f_023FB0() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x25CECU, 0x100U);
    f_023FCC();
}

// P1 0x023FCC..0x023FD1, routine
void CampaignActor::f_023FCC() {
    f_023FD2(u16(0U), u16(0x68U));
}

// P1 0x023FD2..0x024013, routine
void CampaignActor::f_023FD2(u16 d0, u16 d1) {
    f_003076(d0, d1);
    palette(0x11EU, 0U);
    palette(0x11FU, 0U);
    palette(0x120U, 0U);
    byte(0x12U) = byte(0x17U);
    byte(0x13U) &= 0xFEU;
    set(0x24014U);
    f_024014();
}

// P1 0x024014..0x024061, state
void CampaignActor::f_024014() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    const auto a0 = lng(0xCU);
    byte(0x84U) = u8(r8(a0 + 0x84U) >> 2);
    if (s16(r16(a0 + 0x80U)) <= 0) {
        f_023970();
        return;
    }
    refresh();
    f_0249C8();
    byte(0x8DU) = u8(byte(0x8DU) + 1U);
    if (s8(byte(0x8DU)) < 3) {
        byte(0x12U) = r8(a + 0x17U + (byte(0x8DU) & 3U));
        return;
    }
    byte(0x8DU) = 0U;
    byte(0x12U) = r8(a + 0x17U + (byte(0x8DU) & 3U));
}

// P1 0x024062..0x024081, state
void CampaignActor::f_024062() {
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    anim(0x25FD2U, 0x100U);
    f_023FCC();
}

// P1 0x024082..0x0240C1, state
void CampaignActor::f_024082() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x260ECU, 0x100U);
    const auto v = u16(((r8(lng(0xCU) + 0x84U) >> 2) & 7U) << 3);
    f_023FD2(r16(s16(v) + 0x25206U), u16(r16(s16(v) + 0x25208U) + 0x68U));
}

// P1 0x0240C2..0x024101, state
void CampaignActor::f_0240C2() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x26114U, 0x100U);
    const auto v = u16(((r8(lng(0xCU) + 0x84U) >> 2) & 7U) << 3);
    f_023FD2(r16(s16(v) + 0x2520AU), u16(r16(s16(v) + 0x2520CU) + 0x68U));
}

// P1 0x024102..0x024169, state
void CampaignActor::f_024102() {
    palette(0x204U, 0U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x6758U, 0x100U);
    const auto v = u16(((r8(lng(0xCU) + 0x84U) >> 2) & 7U) << 3);
    f_003076(u16(s16(r16(s16(v) + 0x25206U) + r16(s16(v) + 0x2520AU)) >> 1), u16((s16(r16(s16(v) + 0x25208U) + r16(s16(v) + 0x2520CU)) >> 1) + 0x60U));
    byte(0x13U) &= 0xFEU;
    set(0x2416AU);
    f_02416A();
}

// P1 0x02416A..0x024195, state
void CampaignActor::f_02416A() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    if (s16(r16(lng(0xCU) + 0x80U)) <= 0) {
        f_023970();
        return;
    }
    refresh();
    if (!f_0249C8()) return;
    set(0x23970U);
}

// P1 0x024196..0x0241AB, state
void CampaignActor::f_024196() {
    anim(0x2643CU, 0x100U);
    set(0x241ACU);
    f_0241AC();
}

// P1 0x0241AC..0x024241, state
void CampaignActor::f_0241AC() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    if (s16(r16(lng(0xCU) + 0x80U)) <= 0) {
        f_023970();
        return;
    }
    f_003076(u16(0U), u16(0x68U));
    refresh();
    const auto v = r8(lng(0xCU) + 0x86U);
    const u32 v_2 = v & 0xFCU;
    if (u8(v_2) != byte(0x86U)) {
        byte(0x86U) = u8(v_2);
        const auto v_3 = u16((v & 0xFCU) << 1);
        const auto v_4 = r16(s16(v_3) + 0x2E0086U);
        lng(0x70U, u32(s16(r16(s16(v_3) + 0x2E0106U)) * 0x1000));
        lng(0x74U, u32(s16(v_4) * 0x1000));
    }
    lng(0x30U, lng(0x70U));
    lng(0x34U, lng(0x74U));
    while (ok) {
        strike(0x24FB8U);
        advance();
        tick();
        if (sword(0x40U) >= 0x200) break;
    }
}

// P1 0x024254..0x024263, state
void CampaignActor::f_024254() {
    f_085E4A(u8(0U));
    leave();
}

// P1 0x024266..0x024275, state
void CampaignActor::f_024266() {
    anim(0x25852U, 0x100U);
    f_024276();
}

// P1 0x024276..0x0242C9, routine
void CampaignActor::f_024276() {
    f_003076(u16(0U), u16(0x68U));
    palette(0x11EU, 0U);
    palette(0x11FU, 0U);
    palette(0x120U, 0U);
    byte(0x12U) = byte(0x17U);
    byte(0x13U) &= 0xFEU;
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    set(0x242CAU);
    f_0242CA();
}

// P1 0x0242CA..0x0242F1, state
void CampaignActor::f_0242CA() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    const auto a0 = lng(0xCU);
    byte(0x84U) = r8(a0 + 0x84U);
    if (s16(r16(a0 + 0x80U)) <= 0) {
        f_023970();
        return;
    }
    refresh();
    f_0249C8();
}

// P1 0x0242F2..0x024305, state
void CampaignActor::f_0242F2() {
    anim(0x25810U, 0x100U);
    f_024276();
}

// P1 0x024306..0x024319, state
void CampaignActor::f_024306() {
    anim(0x26142U, 0x100U);
    f_02432A();
}

// P1 0x02431A..0x024329, state
void CampaignActor::f_02431A() {
    anim(0x261BCU, 0x100U);
    f_02432A();
}

// P1 0x02432A..0x024363, routine
void CampaignActor::f_02432A() {
    palette(0x135U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    f_003076(u16(0U), u16(0U));
    lng(0xCU, r32(lng(0xCU) + 0xCU));
    byte(0x13U) &= 0xFEU;
    set(0x24364U);
    f_024364();
}

// P1 0x024364..0x024381, state
void CampaignActor::f_024364() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    refresh();
    if (!f_0249C8()) return;
    set(0x23970U);
}

// P1 0x024382..0x0243C5, state
void CampaignActor::f_024382() {
    f_003076(u16(0U), u16(0U));
    f_024670();
    lng(0xCU, r32(lng(0xCU) + 0xCU));
    byte(0x8DU) = 0U;
    byte(0x13U) &= 0xFEU;
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    anim(0x26272U, 0x100U);
    set(0x243C6U);
    f_0243C6();
}

// P1 0x0243C6..0x02440B, state
void CampaignActor::f_0243C6() {
    if (f_0248D6()) {
        f_023970();
        return;
    }
    refresh();
    byte(0x8DU) = u8(byte(0x8DU) + 1U);
    if (s8(byte(0x8DU)) >= 3) byte(0x8DU) = 0U;
    byte(0x12U) = r8(a + s16((byte(0x8DU) & 3U) + 0x17U));
    if (!f_0249C8()) return;
    set(0x23970U);
}

// P1 0x02440C..0x024423, state
void CampaignActor::f_02440C() {
    if ((r8(r32(lng(0xCU) + 0xCU) + 0x14U) & 0x80U) == 0U) {
        f_024426();
        return;
    }
    leave();
}

// P1 0x024426..0x024497, state
void CampaignActor::f_024426() {
    snap_to_floor();
    stop();
    word(0x6CU, u8(rng()) & 0xFU);
    const auto d0 = u8(rng());
    u32 d1{};
    if (s8(d0) >= 0) {
        d1 = 0x10000U;
    } else {
        byte(0x13U) |= 1U;
        d1 = 0xFFFF0000U;
    }
    lng(0x60U, d1);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    palette(0x4C2U, 0U);
    anim(0x6E22EU, 0x100U);
    refresh();
    set(0x24498U);
    f_024498();
}

// P1 0x024498..0x0244F1, state
void CampaignActor::f_024498() {
    if (sword(0x2CU) <= sword(0x6CU)) {
        lng(0x34U, 0U);
        lng(0x30U, lng(0x60U));
        anim(0x6E1ECU, 0x100U);
        set(0x244F2U);
        f_0244F2();
        return;
    }
    if (!bit(0x13U, 6U)) {
        fall_surface();
        f_0244FE();
        return;
    }
    if (u16(u32(slide_surface()) >> 16) == 5U) word(0x6CU, word(0x2CU));
    f_0244FE();
}

// P1 0x0244F2..0x0244FD, state
void CampaignActor::f_0244F2() {
    refresh();
    advance();
    f_0244FE();
}

// P1 0x0244FE..0x02451F, routine
void CampaignActor::f_0244FE() {
    f_003094();
    tick();
    if (!offscreen(0x24FC8U, false)) return;
    set(0x23978U);
}

// P1 0x024520..0x024585, state
void CampaignActor::f_024520() {
    byte(0x14U) |= 0x40U;
    refresh();
    const auto d0 = u8(rng());
    const auto v = r16(lng(0xCU) + 0x3CU);
    const auto v_2 = word(0x3CU);
    word(0x6CU, 0xFFFFU);
    word(0x6EU, s16(v) <= s16(v_2) ? 0x100U : 0U - 0x100U);
    word(0x70U, 0xFFFFU);
    word(0x72U, 0U);
    word(0x74U, 1U);
    word(0x76U, (d0 & 0x1FU) - 4U);
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    set(0x47C36U);
}

// P1 0x024586..0x0245AB, state
void CampaignActor::f_024586() {
    front_layer();
    word(0x64U, 0xFFFFU);
    word(0x1EU, 0xFFFFU);
    f_003094();
    byte(0x8FU) = 0U;
    f_0245E4(0x78DEU);
}

// P1 0x0245AC..0x0245CD, state
void CampaignActor::f_0245AC() {
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    f_003094();
    byte(0x8FU) = 1U;
    f_0245E4(0x7B7CU);
}

// P1 0x0245CE..0x0245E3, state
void CampaignActor::f_0245CE() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    byte(0x8FU) = 0U;
    f_0245E4(0x80DCU);
}

// P1 0x0245E4..0x02461D, routine
void CampaignActor::f_0245E4(u32 a1) {
    if (sword(0x80U) < 0) word(0x80U, u8(rng()) & 0xFU);
    lng(0x6CU, a1);
    anim(a1, 0x100U);
    const u16 d1 = f_08FD76().d1;
    palette(d1, 0U);
    set(0x2461EU);
    f_02461E();
}

// P1 0x02461E..0x02466F, state
void CampaignActor::f_02461E() {
    const auto v = u32(r8(lng(0xCU) + 0x8FU));
    if (u8(v) != 0U) byte(0x8FU) = u8(v);
    refresh();
    if (sword(0x80U) >= 0) {
        word(0x80U, word(0x80U) - 1U);
        return;
    }
    if (tick()) {
        if (byte(0x8FU) != 0U) {
            leave();
            return;
        }
        anim(lng(0x6CU), 0x100U);
    }
}

// P1 0x024670..0x0246D9, routine
void CampaignActor::f_024670() {
    if (bit(0x90U, 7U)) {
        palette(0x18CU, 0U);
        palette(0x18DU, 0U);
        palette(0x18EU, 0U);
        byte(0x12U) = byte(0x17U);
        return;
    }
    palette(0x11EU, 0U);
    palette(0x11FU, 0U);
    palette(0x120U, 0U);
    byte(0x12U) = byte(0x17U);
}

// P1 0x0246DA..0x0246EF, routine
u16 CampaignActor::f_0246DA(u32 a0) {
    return u16(difficulty(r32(a0 + s16((byte(0x87U) & 3U) << 2))));
}

// P1 0x0246F0..0x024701, routine
void CampaignActor::f_0246F0() {
    lng(0x60U, u32(s16(f_0246DA(0x24FD0U))) << 8);
}

// P1 0x024702..0x02470D, routine
void CampaignActor::f_024702() {
    w8(lng(0xCU) + 0x5FU, byte(0x5FU));
}

// P1 0x02470E..0x024731, routine
u8 CampaignActor::f_02470E() {
    const auto a0 = lng(0x6CU);
    const auto d0 = u8(heading(u16(r16(a0 + 0x3CU) - word(0x3CU)), u16(r16(a0 + 0x40U) - 0x58U - word(0x40U))));
    byte(0x86U) = d0;
    return d0;
}

// P1 0x024732..0x0247F7, routine
u8 CampaignActor::f_024732() {
    const auto v = u16(byte(0x86U));
    const u32 v_2 = byte(0x88U) & 3U;
    const auto v_3 = u32(peek16(peek32(s16(v_2 << 2) + 0x250E0U) + s16((byte(0x87U) & 3U) << 1)));
    const auto d1 = u8(u16(v_2) == 3U ? u32(u8(v)) : (u16(v_3) != 0U ? (u16(v_3) != 1U ? (s16(v) >= 0x24 ? (s16(v) <= 0x5C ? u32(u8(((v - 0x24U) & 0xF8U) + 0x28U)) : 0x60U) : 0x20U) : (s16(v) >= 0x28 ? (s16(v) <= 0x58 ? u32(u8(((v - 0x28U) & 0xF0U) + 0x30U)) : 0x60U) : 0x20U)) : (s16(v) >= 0x38 ? (s16(v) <= 0x48 ? 0x40U : 0x50U) : 0x30U)));
    byte(0x86U) = d1;
    return d1;
}

// P1 0x0247F8..0x024829, routine
void CampaignActor::f_0247F8() {
    const auto v = word(0x3CU);
    if (s16(v) < 0x20) {
        f_024886();
        return;
    }
    if (s16(v) > 0x100) {
        f_024866();
        return;
    }
    const u8 d0 = f_02470E();
    const u8 d1 = f_024732();
    const auto v_2 = u16(d1 & 0x7FU);
    const auto v_3 = u16(d0 & 0x7FU);
    if (s16(v_2) > s16(v_3)) {
        f_024886();
        return;
    }
    if (s16(v_2) < s16(v_3)) {
        f_024866();
        return;
    }
    f_02483E();
}

// P1 0x02482A..0x02483D, routine
void CampaignActor::f_02482A() {
    const auto v = word(0x3CU);
    if (s16(v) < 0x20) {
        f_024886();
        return;
    }
    if (s16(v) > 0x100) {
        f_024866();
        return;
    }
    f_02483E();
}

// P1 0x02483E..0x024865, routine
void CampaignActor::f_02483E() {
    const auto d0 = lng(0x30U);
    if (s32(lng(0x60U) >> 4) > s32(s32(d0) >= 0 ? d0 : 0U - d0)) {
        lng(0x30U, 0U);
        return;
    }
    if (s32(lng(0x30U)) < 0) {
        f_024886();
        return;
    }
    f_024866();
}

// P1 0x024866..0x024885, routine
void CampaignActor::f_024866() {
    const auto d0 = lng(0x60U);
    lng(0x30U, lng(0x30U) - (d0 >> 4));
    const u32 d0_2 = 0U - d0;
    if (s32(d0_2) <= s32(lng(0x30U))) return;
    lng(0x30U, d0_2);
}

// P1 0x024886..0x0248A3, routine
void CampaignActor::f_024886() {
    const auto d0 = lng(0x60U);
    lng(0x30U, lng(0x30U) + (d0 >> 4));
    if (s32(d0) >= s32(lng(0x30U))) return;
    lng(0x30U, d0);
}

// P1 0x0248A4..0x0248D5, routine
void CampaignActor::f_0248A4() {
    word(0x80U, word(0x80U) - 1U);
    if (sword(0x80U) > 0) return;
    word(0x80U, 0U);
    if (f_003400().carry) return;
    lng(0U, r32(s16((byte(0x88U) & 3U) << 2) + 0x25134U));
}

// P1 0x0248D6..0x0248F1, routine
bool CampaignActor::f_0248D6() {
    return r8(lng(0xCU) + 0x5EU) != 0xFDU ? false : true;
}

// P1 0x0248F2..0x02493D, routine
bool CampaignActor::f_0248F2() {
    const auto v = u32(r8(lng(0xCU) + 0x86U));
    if (u8(v) == byte(0x86U)) return true;
    const auto v_2 = u16(v & 0x7FU);
    const auto d0 = u16(s16(v_2) >= 0x20 ? u32(v_2) : 0x20U);
    if (s8(s16(d0) <= 0x60 ? d0 : 0x60U) >= s8(byte(0x86U))) {
        byte(0x86U) = u8(byte(0x86U) + 1U);
        return false;
    }
    byte(0x86U) = u8(byte(0x86U) - 1U);
    return false;
}

// P1 0x02493E..0x024961, routine
bool CampaignActor::f_02493E() {
    const auto carry = f_0032BC(lng(0x6CU)).carry;
    if (carry) return !carry;
    const auto got = f_0034B0();
    const u32 a0 = got.a0;
    const auto carry_2 = got.carry;
    bool carry_3{};
    if (carry_2) {
        carry_3 = carry_2;
    } else {
        lng(0x6CU, a0);
        carry_3 = false;
    }
    return carry_3;
}

// P1 0x024962..0x0249BD, routine
void CampaignActor::f_024962() {
    const auto a0 = lng(0xCU);
    byte(0x90U) = r8(a0 + 0x90U);
    const auto v = u32(r8(a0 + 0x5EU));
    if (s8(v) < 0 || u8(v) == byte(0x5EU)) return;
    byte(0x5EU) = u8(v);
    const u32 v_2 = v & 0xFU;
    if (u16(v_2) != 5U && u16(v_2) != 4U) {
        byte(0x84U) = 0U;
        byte(0x86U) = 0x20U;
    }
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x25158U), 0x100U);
    byte(0x5FU) = 0U;
}

// P1 0x0249BE..0x0249C7, routine
void CampaignActor::f_0249BE() {
    byte(0x5AU) = r8(lng(0xCU) + 0x5AU);
    f_0249C8();
}

// P1 0x0249C8..0x024A2B, routine
bool CampaignActor::f_0249C8() {
    const auto a0 = lng(0xCU);
    const auto v = u16(r8(a0 + 0x85U));
    byte(0x85U) = u8(v);
    const auto v_2 = u16(r16(s16(v + v) + 0x2E0086U) - 8U);
    const auto v_3 = u32(r8(a0 + 0x8BU));
    byte(0x8BU) = u8(v_3);
    const u16 d0 = u8(v_3) != 0U ? u16(s16(v_2) >> 6) : u16(s16(v_2) >> 7);
    word(0x40U, word(0x40U) + d0);
    if (!tick()) {
        word(0x40U, word(0x40U) - d0);
        return byte(0x5FU) != 0xFFU ? false : true;
    }
    byte(0x5FU) = 0xFFU;
    word(0x40U, word(0x40U) - d0);
    return byte(0x5FU) != 0xFFU ? false : true;
}

// P1 0x024A2C..0x024A33, animation callback
void CampaignActor::f_024A2C() {
    byte(0x12U) = byte(0x17U);
}

// P1 0x024A34..0x024A3B, animation callback
void CampaignActor::f_024A34() {
    byte(0x12U) = byte(0x18U);
}

// P1 0x024A3C..0x024A43, animation callback
void CampaignActor::f_024A3C() {
    byte(0x12U) = byte(0x19U);
}

// P1 0x024A44..0x024A51, routine
void CampaignActor::f_024A44() {
    byte(0x8BU) = 0x30U;
    byte(0x85U) = 0xC2U;
}

// P1 0x024A52..0x024A5D, routine
void CampaignActor::f_024A52() {
    terrain_slot(0x2522EU);
}

// P1 0x024A5E..0x024A91, routine
void CampaignActor::f_024A5E(u16 d0) {
    if ((r16(0x10000EU) & d0) != 0U) return;
    if ((u8(rng()) & 1U) != 0U) {
        sound(0x1052U);
        return;
    }
    sound(0x1051U);
}

// P1 0x024A92..0x024AAB, routine
void CampaignActor::f_024A92() {
    byte(0x88U) = u8(f_0246DA(0x24FE0U));
    word(0x80U, f_0246DA(0x24FF0U));
}

// P1 0x024AAC..0x024AF5, routine
void CampaignActor::f_024AAC() {
    spawn(0x23CB2U, 0xEU);
    byte(0x83U) = 0xFFU;
    auto d0 = u8(0xFFU);
    while (ok) {
        w8(u32(spawn(0x23980U, 0xEU).a0) + 0x83U, d0 + 1U);
        if (s8(d0 + 1U) >= 4) break;
        d0 = u8(d0 + 1U);
    }
    spawn(0x23AFEU, 0xEU);
}

// P1 0x024AF6..0x024B75, routine
void CampaignActor::f_024AF6() {
    const auto v = u16((byte(0x83U) & 7U) << 2);
    const auto v_2 = r16(s16(v) + 0x25198U);
    const auto v_3 = r16(s16(v) + 0x2519AU);
    word(0x28U, word(0x28U) + v_2);
    word(0x2CU, word(0x2CU) + v_3);
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    refresh();
    f_0062AE(u16(3U));
    const auto got = spawn(0x5096U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    word(0x28U, word(0x28U) - v_2);
    word(0x2CU, word(0x2CU) - v_3);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    refresh();
}

// P1 0x024B76..0x024B99, routine
void CampaignActor::f_024B76() {
    const auto got = spawn(0x242F2U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0U, 0U);
}

// P1 0x024B9A..0x024BBD, routine
void CampaignActor::f_024B9A() {
    const auto got = spawn(0x24266U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0U, 0U);
}

// P1 0x024BBE..0x024BFB, animation callback
void CampaignActor::f_024BBE() {
    const auto got = spawn(0x23DB0U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 8U, 0x10U);
    const auto a1 = lng(0xCU);
    w8(a0 + 0x87U, r8(a1 + 0x87U));
    w8(a0 + 0x86U, r8(a1 + 0x86U));
    w8(a0 + 0x90U, byte(0x90U));
}

// P1 0x024BFC..0x024C33, routine
u32 CampaignActor::f_024BFC() {
    const auto got = spawn(0x23DCEU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 8U, 0x10U);
    w8(a0 + 0x86U, r8(lng(0xCU) + 0x86U));
    w8(a0 + 0x90U, byte(0x90U));
    return a0;
}

// P1 0x024C34..0x024C75, animation callback
void CampaignActor::f_024C34() {
    const auto v = byte(0x89U);
    byte(0x89U) = u8(byte(0x89U) + 1U);
    u8 d0{};
    if (s8(v) < 3) {
        d0 = v;
    } else {
        byte(0x89U) = 0U;
        d0 = u8(0U);
    }
    const auto a1 = r32(s16((d0 & 3U) << 2) + 0x25108U);
    u32 a1_2 = a1 + 2U;
    auto d0_2 = r16(a1);
    while (ok) {
        const u32 a0 = f_024BFC();
        w8(a0 + 0x86U, r16(a1_2));
        if (s16(d0_2 - 1U) <= 0) break;
        a1_2 = a1_2 + 2U;
        d0_2 = u16(d0_2 - 1U);
    }
}

// P1 0x024C76..0x024CD7, routine
void CampaignActor::f_024C76() {
    spawn(0x24102U, 0x1DU);
    spawn(0x24082U, 0x1DU);
    spawn(0x240C2U, 0x1DU);
    spawn(0x23FB0U, 0xEU);
    spawn(0x24196U, 0xEU);
    spawn(0x24062U, 0x1DU);
}

// P1 0x024CD8..0x024CE9, animation callback
void CampaignActor::f_024CD8() {
    spawn(0x24306U, 0x2CU);
}

// P1 0x024CEA..0x024CFB, animation callback
void CampaignActor::f_024CEA() {
    spawn(0x2431AU, 0x2CU);
}

// P1 0x024CFC..0x024D13, animation callback
void CampaignActor::f_024CFC() {
    const auto a0 = u32(spawn(0x24382U, 0x1DU).a0);
    w8(a0 + 0x90U, byte(0x90U));
}

// P1 0x024D14..0x024D45, routine
void CampaignActor::f_024D14() {
    const auto got = spawn(0x24426U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        emitter(0x251D0U);
        return;
    }
    inherit(a0, 0U, 0x96U);
    emitter(0x251D0U);
}

// P1 0x024D46..0x024DBB, routine
void CampaignActor::f_024D46() {
    if (sword(0x3CU) <= 0xC0) {
        const auto got = spawn(0x24520U, 0xEU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 0x40U, 0x3CU);
    }
    if (sword(0x3CU) >= 0x80) {
        const auto got_2 = spawn(0x24520U, 0xEU);
        const auto a0_2 = u32(got_2.a0);
        const auto carry_2 = got_2.made;
        if (carry_2) inherit(a0_2, 0xFFA0U, 0x60U);
    }
    emitter(0x251E2U);
    emitter(0x251F4U);
}

// P1 0x024DBC..0x024E45, routine
void CampaignActor::f_024DBC() {
    const auto got = spawn(0x245CEU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w16(a0 + 0x2CU, 0U);
    const auto got_2 = spawn(0x245CEU, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0xFFE0U, 0U);
    w16(a0_2 + 0x2CU, 0xFFF8U);
    w16(a0_2 + 0x80U, 5U);
    const auto got_3 = spawn(0x245CEU, 0x2CU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 0x18U, 0U);
    w16(a0_3 + 0x2CU, 0xFFFCU);
    w16(a0_3 + 0x80U, 0xAU);
}

// P1 0x024E46..0x024ED5, routine
void CampaignActor::f_024E46(u8 d0, u16 d1) {
    const auto v = u16(d0 & 0x7FU);
    const auto got = spawn(0x24586U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto v_2 = u16(v << 4);
    const auto d1_2 = u16((v & 1U) != 0U ? 0xFFF0U : 0xFFF4U);
    w16(a0 + 0x28U, r16(a0 + 0x28U) + v_2);
    w16(a0 + 0x2CU, d1_2);
    w16(a0 + 0x80U, d1);
    if (v_2 == 0U) return;
    const auto got_2 = spawn(0x24586U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    w16(a0_2 + 0x28U, r16(a0_2 + 0x28U) - v_2);
    w16(a0_2 + 0x2CU, d1_2);
    w16(a0_2 + 0x80U, d1);
}

// P1 0x024ED6..0x024EF5, routine
void CampaignActor::f_024ED6() {
    auto d2 = u16(8U);
    auto d0 = u8(0U);
    while (ok) {
        f_024E46(d0, u16(0xFFFFU));
        if (s16(d2 - 1U) < 0) break;
        d2 = u16(d2 - 1U);
        d0 = u8(d0 + 1U);
    }
}

// P1 0x024EF6..0x024F6B, routine
void CampaignActor::f_024EF6(u8 d0) {
    const auto got = spawn(0x245ACU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto v = u16((d0 & 0x7FU) << 2);
    const auto v_2 = u16(v << 3);
    const auto v_3 = u16(0xFFF0U - v);
    w16(a0 + 0x28U, r16(a0 + 0x28U) + v_2);
    w16(a0 + 0x2CU, v_3);
    if (v_2 == 0U) return;
    const auto got_2 = spawn(0x245ACU, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    w16(a0_2 + 0x28U, r16(a0_2 + 0x28U) - v_2);
    w16(a0_2 + 0x2CU, v_3);
}

// P1 0x03B1F8..0x03B205, state
void CampaignActor::f_03B1F8() {
    f_03BB82();
    snap_to_floor();
    f_03BABE();
    f_03B206();
}

// P1 0x03B206..0x03B25B, state
void CampaignActor::f_03B206() {
    const auto d0 = u8(difficulty(0xF6FE8U));
    const auto d0_2 = u16((d0 & 3U) * 0xCU);
    lng(0x34U, r32(s16(d0_2) + 0xF6FFAU));
    lng(0x74U, r32(s16(d0_2) + 0xF6FFEU));
    const auto d0_3 = r32(s16(d0_2) + 0xF7002U);
    lng(0x30U, bit(0x13U, 0U) ? d0_3 : 0U - d0_3);
    anim(0x3C93EU, 0x100U);
    set(0x3B25CU);
    f_03B25C();
}

// P1 0x03B25C..0x03B283, state
void CampaignActor::f_03B25C() {
    collide_surface();
    lng(0x34U, lng(0x34U) + lng(0x74U));
    tick();
    if (!bit(0x13U, 6U)) {
        f_03B542();
        return;
    }
    set(0x3B284U);
    f_03B542();
}

// P1 0x03B284..0x03B29F, state
void CampaignActor::f_03B284() {
    stop();
    anim(0x3C97CU, 0x100U);
    set(0x3B2A0U);
    f_03B2A0();
}

// P1 0x03B2A0..0x03B2CB, state
void CampaignActor::f_03B2A0() {
    f_03BC3A();
    if (tick()) set(0x3B2CCU);
    if (!f_03BC4A()) {
        f_03B542();
        return;
    }
    set(0x3B206U);
    f_03B542();
}

// P1 0x03B2CC..0x03B327, state
void CampaignActor::f_03B2CC() {
    stop();
    word(0x78U, u16(difficulty(0xF703CU)));
    if (f_03BCEA()) {
        const auto d0 = u16(rng());
        if (s16(word(0x78U) & 0xFFU) > s16(d0 & 0xFFU)) {
            stop();
            byte(0x87U) = u8(bit(0x13U, 0U) ? 0U : 8U);
            f_03C20E();
            anim(0x3CD10U, 0x100U);
            set(0x3B38CU);
            f_03B38C();
            return;
        }
    }
    const auto d0_2 = u16(difficulty(0xF702AU));
    word(0x78U, d0_2);
    anim(0x3C54EU, 0x100U);
    set(0x3B328U);
    f_03B328();
}

// P1 0x03B328..0x03B357, state
void CampaignActor::f_03B328() {
    f_03BC3A();
    tick();
    word(0x78U, word(0x78U) - 1U);
    if (sword(0x78U) <= 0) set(0x3B206U);
    if (!f_03BC4A()) {
        f_03B542();
        return;
    }
    set(0x3B206U);
    f_03B542();
}

// P1 0x03B38C..0x03B3A3, state
void CampaignActor::f_03B38C() {
    f_03BC3A();
    if (!tick()) {
        f_03B542();
        return;
    }
    set(0x3B206U);
    f_03B542();
}

// P1 0x03BB82..0x03BB8B, routine
void CampaignActor::f_03BB82() {
    if (bit(0x91U, 7U)) {
        f_03BB68();
        return;
    }
    f_03BB2C();
}

// P1 0x04746C..0x04747F, routine
void CampaignActor::f_04746C() {
    if (word(0x6EU) == 0U) {
        set(0x47480U);
        f_047480();
        return;
    }
    byte(0x13U) |= 1U;
    set(0x47480U);
    f_047480();
}

// P1 0x047480..0x0474A1, state
void CampaignActor::f_047480() {
    refresh();
    tick();
    if (!offscreen(0x4799EU)) return;
    set(0x474A2U);
}

// P1 0x0474A2..0x0474A7, state
void CampaignActor::f_0474A2() {
    leave_with_children();
}

// P1 0x0474AA..0x0474C9, state
void CampaignActor::f_0474AA() {
    palette(0x24FU, 0U);
    anim(0x47A36U, 0x100U);
    f_04746C();
}

// P1 0x0474CA..0x0474E9, state
void CampaignActor::f_0474CA() {
    palette(0x2F2U, 0U);
    anim(0x47B28U, 0x100U);
    f_04746C();
}

// P1 0x0474EA..0x04750B, state
void CampaignActor::f_0474EA() {
    palette(0x21BU, 0U);
    anim(0x47B34U, 0x100U);
    f_04746C();
}

// P1 0x04750C..0x04752D, state
void CampaignActor::f_04750C() {
    palette(0x21BU, 0U);
    anim(0x47B40U, 0x100U);
    f_04746C();
}

// P1 0x04752E..0x04754F, state
void CampaignActor::f_04752E() {
    palette(0x22CU, 0U);
    anim(0x47B4CU, 0x100U);
    f_04746C();
}

// P1 0x047550..0x04755F, state
void CampaignActor::f_047550() {
    anim(0x47B58U, 0x100U);
    f_047560();
}

// P1 0x047560..0x047571, routine
void CampaignActor::f_047560() {
    palette(0x22BU, 0U);
    f_04746C();
}

// P1 0x047572..0x047583, state
void CampaignActor::f_047572() {
    anim(0x47B64U, 0x100U);
    f_047560();
}

// P1 0x047584..0x047595, state
void CampaignActor::f_047584() {
    anim(0x47B70U, 0x100U);
    f_047560();
}

// P1 0x047596..0x0475D5, state
void CampaignActor::f_047596() {
    if (word(0x6CU) != 0U) {
        palette(0x32FU, 0U);
        anim(0x47B7CU, 0x100U);
        f_04746C();
        return;
    }
    palette(0x23AU, 0U);
    anim(0x47B7CU, 0x100U);
    f_04746C();
}

// P1 0x0475D6..0x04766B, state
void CampaignActor::f_0475D6() {
    const auto v = u32(word(0x6CU));
    u8 d0{};
    if (u16(v) != 0U) {
        d0 = u8(v);
    } else {
        word(0x6EU, u8(rng()) & 1U);
        const auto d0_2 = u8(rng());
        d0 = u8((d0_2 & 7U) + 1U);
    }
    const auto v_2 = u16((d0 - 1U) & 0xFU);
    word(0x6CU, v_2);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x479A6U), 0x100U);
    const auto v_4 = u32(word(0x70U));
    if (u16(v_4) == 0U) {
        const auto v_5 = word(0x6CU);
        palette(r16(s16(v_5 + v_5) + 0x479F6U), 0U);
        f_04746C();
        return;
    }
    if (u16(v_4) != 1U) {
        palette(0x33BU, 0U);
        f_04746C();
        return;
    }
    palette(0x33AU, 0U);
    f_04746C();
}

// P1 0x04766C..0x04767F, state
void CampaignActor::f_04766C() {
    anim(0x47A42U, 0x100U);
    f_047690();
}

// P1 0x047680..0x04768F, state
void CampaignActor::f_047680() {
    anim(0x47A4EU, 0x100U);
    f_047690();
}

// P1 0x047690..0x0476E1, routine
void CampaignActor::f_047690() {
    if (word(0x74U) != 0U) f_00638E(u16(0U));
    const auto v = u8(word(0x72U));
    const auto d0 = u8(v != 0U ? u32(v) : 0xFFU);
    byte(0x1CU) = d0;
    byte(0x1DU) = d0;
    const auto v_2 = u16(((word(0x6CU) & 3U) << 2) + (word(0x70U) & 3U));
    palette(r16(s16(v_2 + v_2) + 0x47A16U), 0U);
    f_04746C();
}

// P1 0x0476E2..0x04775D, state
void CampaignActor::f_0476E2() {
    const u32 d0 = u32(sword(0x6EU)) << 8;
    lng(0x30U, d0);
    if (s32(d0) < 0) byte(0x13U) |= 1U;
    const auto v = u16(((byte(0x6CU) & 3U) << 2) + (byte(0x70U) & 3U));
    palette(r16(s16(v + v) + 0x47A16U), 0U);
    const auto v_2 = u32(byte(0x72U));
    const auto d0_2 = u8(u8(v_2) != 0U ? u32(u8(v_2)) : 0xFFU);
    byte(0x1CU) = d0_2;
    byte(0x1DU) = d0_2;
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    anim(0x47A5AU, 0x100U);
    set(0x4775EU);
    f_04775E();
}

// P1 0x04775E..0x04777F, state
void CampaignActor::f_04775E() {
    advance();
    tick();
    if (!offscreen(0x4799EU)) return;
    set(0x474A2U);
}

// P1 0x047780..0x0477EB, state
void CampaignActor::f_047780() {
    snap_to_floor();
    if (word(0x70U) != 0xFFFFU) {
        palette(0x39FU, 0U);
    } else {
        palette(0x21AU, 0U);
    }
    if (word(0x6EU) != 0U) byte(0x13U) |= 1U;
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    if (word(0x74U) == 0U) {
        f_04781A();
        return;
    }
    anim(0x75904U, 0x100U);
    set(0x477ECU);
    f_0477EC();
}

// P1 0x0477EC..0x047819, state
void CampaignActor::f_0477EC() {
    if (!bit(0x13U, 6U)) {
        fall_surface();
    } else {
        stand();
    }
    if (!tick()) {
        f_047878();
        return;
    }
    set(0x4781AU);
    f_047878();
}

// P1 0x04781A..0x047847, state
void CampaignActor::f_04781A() {
    const u32 d0 = u32(sword(0x6CU)) << 8;
    lng(0x60U, bit(0x13U, 0U) ? d0 : 0U - d0);
    anim(0x73CF4U, 0x100U);
    set(0x47848U);
    f_047848();
}

// P1 0x047848..0x047877, state
void CampaignActor::f_047848() {
    if (!bit(0x13U, 6U)) {
        fall_surface();
        tick();
        f_047878();
        return;
    }
    slide_surface();
    if (bit(0x14U, 0U)) set(0x478B6U);
    tick();
    f_047878();
}

// P1 0x047878..0x0478B5, routine
void CampaignActor::f_047878() {
    if (hurt()) {
        f_04797A();
        if (word(0x70U) != 0xFFFFU) {
            set(0x3DDB6U);
        } else {
            react();
            if (gone) return;
        }
    }
    if (!offscreen(0x4799EU)) return;
    set(0x474A2U);
}

// P1 0x0478B6..0x0478CB, state
void CampaignActor::f_0478B6() {
    anim(0x73D78U, 0x100U);
    set(0x478CCU);
    f_0478CC();
}

// P1 0x0478CC..0x0478E3, state
void CampaignActor::f_0478CC() {
    stand();
    if (!tick()) {
        f_047878();
        return;
    }
    set(0x478E4U);
    f_047878();
}

// P1 0x0478E4..0x0478FD, state
void CampaignActor::f_0478E4() {
    word(0x78U, word(0x78U) + 1U);
    anim(0x7455EU, 0x100U);
    set(0x478FEU);
    f_0478FE();
}

// P1 0x0478FE..0x04791D, state
void CampaignActor::f_0478FE() {
    stand();
    if (!tick()) {
        f_047878();
        return;
    }
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    set(0x4791EU);
    f_047878();
}

// P1 0x04791E..0x047955, state
void CampaignActor::f_04791E() {
    word(0x76U, (u8(rng()) & 0x1FU) + 0x14U);
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 3U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x479E6U), 0x100U);
    set(0x47956U);
    f_047956();
}

// P1 0x047956..0x047979, state
void CampaignActor::f_047956() {
    stand();
    tick();
    word(0x76U, word(0x76U) - 1U);
    if (sword(0x76U) > 0) {
        f_047878();
        return;
    }
    set(0x4781AU);
    f_047878();
}

// P1 0x04797A..0x04799D, routine
void CampaignActor::f_04797A() {
    if (word(0x70U) == 0xFFFFU) return;
    f_05E520(u16(0U), u16(8U), word(0x70U), word(0x72U), u8(0U));
}

// P1 0x047C36..0x047CA5, state
void CampaignActor::f_047C36() {
    palette(0x360U, 0U);
    const u16 d1 = f_08FD76().d1;
    palette(d1, 0U);
    byte(0x12U) = byte(0x17U);
    if (sword(0x6EU) >= 0) byte(0x13U) |= 1U;
    const auto v = word(0x70U);
    u8 d0{};
    if (s16(v) >= 0) {
        d0 = u8(v);
    } else {
        const auto d0_2 = u8(rng());
        d0 = d0_2;
    }
    word(0x70U, d0 & 1U);
    if (word(0x74U) != 0U) {
        f_047CC0();
        return;
    }
    const auto v_2 = word(0x70U);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x47F36U), 0x100U);
    set(0x47CA6U);
    f_047CA6();
}

// P1 0x047CA6..0x047CBF, state
void CampaignActor::f_047CA6() {
    stand();
    if (!tick()) {
        f_047E60();
        return;
    }
    set(0x47CC0U);
    f_047E60();
}

// P1 0x047CC0..0x047CE3, state
void CampaignActor::f_047CC0() {
    f_047EAA();
    const auto v = word(0x70U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x47F3EU), 0x100U);
    set(0x47CE4U);
    f_047CE4();
}

// P1 0x047CE4..0x047D05, state
void CampaignActor::f_047CE4() {
    if (word(0x72U) == 0U) {
        f_047D06();
        return;
    }
    if (sword(0x34U) >= 0) {
        f_047D06();
        return;
    }
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    set(0x47D06U);
    f_047D06();
}

// P1 0x047D06..0x047D2D, state
void CampaignActor::f_047D06() {
    lng(0x34U, lng(0x34U) + lng(0x76U));
    collide_surface();
    tick();
    if (!bit(0x13U, 6U)) {
        f_047E60();
        return;
    }
    set(0x47D2EU);
    f_047E60();
}

// P1 0x047D2E..0x047D49, state
void CampaignActor::f_047D2E() {
    byte(0x12U) = byte(0x18U);
    anim(0x480E4U, 0x100U);
    set(0x47D4AU);
    f_047D4A();
}

// P1 0x047D4A..0x047D69, state
void CampaignActor::f_047D4A() {
    stand();
    f_003094();
    if (!tick()) {
        f_047E82();
        return;
    }
    set(0x47D6AU);
    f_047E82();
}

// P1 0x047D6A..0x047D85, state
void CampaignActor::f_047D6A() {
    byte(0x12U) = byte(0x17U);
    anim(0x47FBEU, 0x100U);
    set(0x47D86U);
    f_047D86();
}

// P1 0x047D86..0x047DA5, state
void CampaignActor::f_047D86() {
    stand();
    f_003094();
    if (!tick()) {
        f_047E82();
        return;
    }
    set(0x47DA6U);
    f_047E82();
}

// P1 0x047DA6..0x047DCB, state
void CampaignActor::f_047DA6() {
    lng(0x30U, u32(sword(0x6EU)) << 8);
    lng(0x34U, 0U);
    anim(0x47F46U, 0x100U);
    set(0x47DCCU);
    f_047DCC();
}

// P1 0x047DCC..0x047DEB, state
void CampaignActor::f_047DCC() {
    collide_surface();
    tick();
    if (!hurt()) {
        f_047E82();
        return;
    }
    set(0x47DECU);
    f_047E82();
}

// P1 0x047DEC..0x047E01, state
void CampaignActor::f_047DEC() {
    anim(0x47F8EU, 0x100U);
    set(0x47E02U);
    f_047E02();
}

// P1 0x047E02..0x047E1B, state
void CampaignActor::f_047E02() {
    stand();
    if (!tick()) {
        f_047E82();
        return;
    }
    set(0x47E1CU);
    f_047E82();
}

// P1 0x047E1C..0x047E45, state
void CampaignActor::f_047E1C() {
    release_palettes();
    palette(0x20CU, 0U);
    anim(0x80DCU, 0x100U);
    set(0x47E46U);
    f_047E46();
}

// P1 0x047E46..0x047E5F, state
void CampaignActor::f_047E46() {
    stand();
    if (!tick()) {
        f_047E82();
        return;
    }
    set(0x47E98U);
    f_047E82();
}

// P1 0x047E60..0x047E81, routine
void CampaignActor::f_047E60() {
    if (bit(0x14U, 6U)) {
        byte(0x58U) = 0U;
        f_047E82();
        return;
    }
    if (!hurt()) {
        f_047E82();
        return;
    }
    react();
    if (gone) return;
    f_047E82();
}

// P1 0x047E82..0x047E97, routine
void CampaignActor::f_047E82() {
    if (!offscreen(0x47EFEU)) return;
    set(0x47E98U);
}

// P1 0x047E98..0x047E9D, state
void CampaignActor::f_047E98() {
    leave();
}

// P1 0x047EAA..0x047EE5, routine
void CampaignActor::f_047EAA() {
    const auto v = word(0x6CU);
    u8 d0{};
    if (s16(v) >= 0) {
        d0 = u8(v);
    } else {
        const auto d0_2 = u8(rng());
        d0 = d0_2;
    }
    const auto d0_3 = u16((d0 & 3U) * 0xCU);
    lng(0x34U, r32(s16(d0_3) + 0x47F06U));
    lng(0x76U, r32(s16(d0_3) + 0x47F0AU));
    const auto d0_4 = r32(s16(d0_3) + 0x47F0EU);
    lng(0x30U, bit(0x13U, 0U) ? d0_4 : 0U - d0_4);
}

// P1 0x054850..0x054895, state
void CampaignActor::f_054850() {
    if (!f_08FEBA()) return;
    f_09253E();
    f_098C14();
    w8(0x10C35DU, 0xFFU);
    f_09F204(u16(0U), word(0x70U));
    f_09F204(u16(1U), word(0x70U));
    set(0x54896U);
    f_054896();
}

// P1 0x054896..0x0548B7, state
void CampaignActor::f_054896() {
    refresh();
    if (!f_003756(lng(0x6CU))) return;
    f_08FB18();
}

// P1 0x055AA0..0x055AB1, animation callback
void CampaignActor::f_055AA0() {
    spawn(0x56254U, 0x1DU);
}

// P1 0x055AB2..0x055B09, animation callback
void CampaignActor::f_055AB2() {
    sound(0x1027U);
    const auto got = spawn(0x5066U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFECU, 0x40U);
    const auto got_2 = spawn(0x5066U, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) return;
    inherit(a0_2, 0xFFE8U, 0x10U);
}

// P1 0x055B0A..0x055B13, animation callback
void CampaignActor::f_055B0A() {
    emitter(0x55BE2U);
}

// P1 0x055B14..0x055B6B, animation callback
void CampaignActor::f_055B14() {
    sound(0x1027U);
    const auto got = spawn(0x507EU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFECU, 0x30U);
    const auto got_2 = spawn(0x507EU, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) return;
    inherit(a0_2, 0xFFE8U, 0U);
}

// P1 0x055ED8..0x055EE3, state
void CampaignActor::f_055ED8() {
    byte(0x79U) = 0x3CU;
    set(0x55EE4U);
    f_055EE4();
}

// P1 0x055EE4..0x055F1F, state
void CampaignActor::f_055EE4() {
    refresh();
    const auto v = u32(byte(0x79U));
    byte(0x79U) = u8(v - 1U);
    if (u8(v) != 1U) return;
    lng(0x38U, 0x10E76AU);
    lng(0x28U, 0x7A00000U);
    lng(0x2CU, 0xFFD80000U);
    lng(0x6CU, 0x55920U);
    word(0x70U, 0x7A8U);
    f_054850();
}

// P1 0x055F20..0x055F71, state
void CampaignActor::f_055F20() {
    palette(0x5BBU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    if (word(0x6CU) != 0U) {
        anim(0x55C3EU, 0x100U);
    } else {
        anim(0x55C34U, 0x100U);
    }
    word(0x76U, 0xFFD0U);
    set(0x55F72U);
    f_055F72();
}

// P1 0x055F72..0x055F91, state
void CampaignActor::f_055F72() {
    refresh();
    tick();
    if (sword(0x3CU) >= sword(0x76U)) return;
    leave();
}

// P1 0x055F92..0x055FC1, state
void CampaignActor::f_055F92() {
    palette(0x5DCU, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    anim(0x55E18U, 0x100U);
    set(0x55FC2U);
    f_055FC2();
}

// P1 0x055FC2..0x055FCF, state
void CampaignActor::f_055FC2() {
    refresh();
    tick();
}

// P1 0x055FD4..0x05602D, state
void CampaignActor::f_055FD4() {
    f_002EA6(u16(0x768U), u16(0x40U), 0x10C538U);
    word(0x4EU, 0U);
    word(0x74U, 0xFFFFU);
    lng(0x50U, 0x55914U);
    palette(0x58EU, 0U);
    flash_palette(0x58DU);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    f_09B664(0x55928U);
    set(0x5602EU);
    f_05602E();
}

// P1 0x05602E..0x056129, state
void CampaignActor::f_05602E() {
    if (sword(0x4EU) <= 0) {
        byte(0x14U) &= 0x7FU;
        word(0x4EU, u16(difficulty(0xF9A6CU)));
        word(0x74U, word(0x74U) + 1U);
        const auto v = word(0x74U);
        const auto v_2 = u16(v + v);
        anim(r32(s16(v_2 + v_2) + 0x55D24U), 0x100U);
        if (word(0x74U) >= 3U) {
            byte(0x5AU) = 0xFFU;
            const auto got = spawn(0x561C2U, 0x2CU);
            const auto a0 = u32(got.a0);
            const auto carry = got.made;
            if (carry) inherit(a0, 0xFFE8U, 8U);
            const auto got_2 = spawn(0x5096U, 0x2CU);
            const auto a0_2 = u32(got_2.a0);
            const auto carry_2 = got_2.made;
            if (carry_2) inherit(a0_2, 0xFFE8U, 0U);
            sound(0x102DU);
            const auto a0_3 = u32(emitter(0x55BD0U));
            w16(a0_3 + 0x64U, 0xFFF2U);
            w16(a0_3 + 0x1EU, 0xFFF2U);
            f_09F1A4(u8(0U), 0x55FD0U);
            f_09F1A4(u8(1U), 0x55FD0U);
            byte(0x79U) = 0x32U;
            set(0x5612AU);
            f_05612A();
            return;
        }
    }
    refresh();
    tick();
    if (!hurt()) return;
    byte(0x58U) = 0U;
}

// P1 0x05612A..0x0561AF, state
void CampaignActor::f_05612A() {
    const auto v = byte(0x79U);
    byte(0x79U) = u8(v - 1U);
    if (s8(v - 1U) >= 0) {
        refresh();
        return;
    }
    release_palettes();
    palette(0x587U, 0U);
    anim(0x55D1AU, 0x100U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    f_09B664(0x559E4U);
    const auto a0 = u32(spawn(0x54850U, 0U).a0);
    w32(a0 + 0x38U, 0x10E76AU);
    w32(a0 + 0x28U, 0x7800000U);
    w32(a0 + 0x2CU, 0x280000U);
    w32(a0 + 0x6CU, 0x55920U);
    w16(a0 + 0x70U, 0x788U);
    set(0x561B0U);
    f_0561B0();
}

// P1 0x0561B0..0x0561C1, state
void CampaignActor::f_0561B0() {
    byte(0x5AU) = 0xFFU;
    refresh();
    tick();
}

// P1 0x0561C2..0x05620B, state
void CampaignActor::f_0561C2() {
    byte(0x13U) |= 0x20U;
    palette(0x58EU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x55D9AU, 0x100U);
    lng(0x30U, 0xFFFE4000U);
    lng(0x34U, 0x70000U);
    byte(0x7AU) = 0U;
    set(0x5620CU);
    f_05620C();
}

// P1 0x05620C..0x056253, state
void CampaignActor::f_05620C() {
    lng(0x70U, lng(0x34U));
    fall_surface();
    if (!bit(0x13U, 6U)) {
        tick();
        return;
    }
    byte(0x7AU) = u8(byte(0x7AU) + 1U);
    if (byte(0x7AU) >= 2U) {
        leave();
        return;
    }
    const auto d0 = lng(0x70U);
    lng(0x34U, u32(s32(s32(d0) >= 0 ? d0 : 0U - d0) >> 1));
    byte(0x14U) |= 8U;
    tick();
}

// P1 0x056254..0x05628F, state
void CampaignActor::f_056254() {
    f_003076(u16(0U), u16(0xFFC0U));
    palette(0x58EU, 0U);
    anim(0x55D34U, 0x100U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    set(0x56290U);
    f_056290();
}

// P1 0x056290..0x0562A7, state
void CampaignActor::f_056290() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0562A8..0x0562ED, state
void CampaignActor::f_0562A8() {
    front_layer();
    palette(0x58FU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x55E54U, 0x100U);
    if (word(0x6CU) < 9U) {
        set(0x562EEU);
        f_0562EE();
        return;
    }
    word(0x6CU, 8U);
    set(0x562EEU);
    f_0562EE();
}

// P1 0x0562EE..0x056313, state
void CampaignActor::f_0562EE() {
    if (f_09063E(u8(word(0x6CU))) == 0U) {
        f_05633A();
        return;
    }
    anim(0x55E22U, 0x100U);
    set(0x56314U);
    f_056314();
}

// P1 0x056314..0x056339, state
void CampaignActor::f_056314() {
    if (f_09063E(u8(word(0x6CU))) != 0U) {
        f_05633A();
        return;
    }
    anim(0x55E54U, 0x100U);
    set(0x562EEU);
    f_05633A();
}

// P1 0x05633A..0x056357, routine
void CampaignActor::f_05633A() {
    refresh();
    tick();
    if (sword(0x3CU) >= -0x30) return;
    leave();
}

// P1 0x056358..0x0563CB, state
void CampaignActor::f_056358() {
    f_002EA6(u16(0x120U), u16(0x30U), 0x10C538U);
    word(0x4EU, u16(difficulty(0xF9A7EU)));
    lng(0x50U, 0x55908U);
    byte(0x78U) = 0U;
    palette(0x59CU, 0U);
    flash_palette(0x59DU);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x55E5EU, 0x100U);
    f_09B664(0x5595CU);
    set(0x563CCU);
    f_0563CC();
}

// P1 0x0563CC..0x05644F, state
void CampaignActor::f_0563CC() {
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        byte(0x78U) = u8(byte(0x78U) + 1U);
        if (byte(0x78U) >= 3U) {
            f_09B664(0x55A18U);
            emitter(0x55BACU);
            sound(0x102DU);
            f_090670();
            leave();
            return;
        }
        word(0x4EU, u16(difficulty(0xF9A7EU)));
        byte(0x14U) &= 0x7FU;
        sound(0x1027U);
    }
    refresh();
    f_003094();
    tick();
}

// P1 0x056450..0x056467, routine
void CampaignActor::f_056450(u32 a1) {
    f_09B7F0(u8(word(0x28U) >> 3), u8(word(0x2CU) >> 3), 0x10C538U, a1);
}

// P1 0x056468..0x0564ED, state
void CampaignActor::f_056468() {
    f_002EA6(u16(word(0x6CU) != 2U ? (word(0x6CU) != 1U ? 0x320U : 0x520U) : 0x720U), u16(0x30U), 0x10C538U);
    word(0x4EU, u16(difficulty(0xF9AC0U)));
    lng(0x50U, 0x558FCU);
    byte(0x78U) = 0U;
    palette(0x59FU, 0U);
    flash_palette(0x59EU);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    anim(0x55E7CU, 0x100U);
    set(0x564EEU);
    f_0564EE();
}

// P1 0x0564EE..0x056579, state
void CampaignActor::f_0564EE() {
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        byte(0x78U) = u8(byte(0x78U) + 1U);
        if (byte(0x78U) >= 5U) {
            f_056450(0x55A18U);
            emitter(0x55BBEU);
            sound(0x102DU);
            f_090670();
            f_056602();
            leave();
            return;
        }
        word(0x4EU, u16(difficulty(0xF9AC0U)));
        byte(0x14U) &= 0x7FU;
        sound(0x1027U);
    }
    refresh();
    f_003094();
    tick();
    w16(0x105C42U, word(0x3CU));
}

// P1 0x05657A..0x0565B3, state
void CampaignActor::f_05657A() {
    front_layer();
    palette(0x591U, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    anim(0x55EAAU, 0x100U);
    word(0x76U, 0xFFC0U);
    set(0x55F72U);
    f_055F72();
}

// P1 0x0565B4..0x0565FF, state
void CampaignActor::f_0565B4() {
    front_layer();
    const auto v = word(0x6CU);
    palette(r16(s16(v + v) + 0x55ED2U), 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    anim(0x55EB4U, 0x100U);
    byte(0x78U) = u8(word(0x6CU));
    word(0x76U, 0xFEF0U);
    set(0x55F72U);
    f_055F72();
}

// P1 0x056602..0x056609, stage hook
void CampaignActor::f_056602() {
    w16(0x105C42U, 0x200U);
}

// P1 0x056BF6..0x056BFF, stage hook
void CampaignActor::f_056BF6() {
    w8(0x105C4CU, 1U);
}

// P1 0x056C00..0x056C69, state
void CampaignActor::f_056C00() {
    const auto d0 = r32(0x10E772U);
    const auto d1 = r32(0x105C48U);
    u32 d3{};
    u32 d1_2{};
    u32 d0_2{};
    if (r8(0x105C4CU) != 1U) {
        if (r8(0x105C4CU) != 2U) {
            d3 = 0U;
            d1_2 = 0U;
            d0_2 = d0;
        } else {
            const auto d0_3 = u32(s32(d0) >> 2);
            d3 = 0xFFF80000U;
            d1_2 = d1 - 0x2000U;
            d0_2 = d0_3 + d0_3 + d0_3;
        }
    } else {
        d3 = 0xFFFE0000U;
        d1_2 = d1 - 0x4000U;
        d0_2 = d0;
    }
    u32 d1_3{};
    if (s32(d1_2) <= s32(d3)) {
        d1_3 = r32(0x105C48U);
    } else {
        w32(0x105C48U, d1_2);
        d1_3 = d1_2;
    }
    w32(0x10E750U, d0_2 + d1_3);
    if (r16(0x105C46U) == 0U) return;
    const u16 d4 = f_096AD2(r16(s16(r16(0x105C44U)) + 0x56C6AU), 0x10D5BEU);
    const auto v = u16((r16(0x10D5F2U) << 4) + 0x1F0U - (d4 << 4));
    if (s16(v) < 0) return;
    f_096AAA(u16(s16((r16(s16(r16(0x105C44U)) + 0x56C6EU) << 4) + v) >> 4), u16(0U), 0x10D5BEU);
    if (r16(0x105C46U) != 0xFFFFU) w16(0x105C46U, r16(0x105C46U) - 1U);
    w16(0x105C4EU, r16(0x105C4EU) & r16(s16(r16(0x105C44U)) + 0x56C70U));
}

// P1 0x056D24..0x056D35, routine
void CampaignActor::f_056D24(u16 d0) {
    if (r16(s16(d0) + 0x56C6AU) == 0xFFFFU) {
        fail("trap");
        return;
    }
    const auto v = r16(s16(d0) + 0x56C6CU);
    w16(0x105C44U, d0);
    w16(0x105C46U, v);
}

// P1 0x056D60..0x056D67, stage hook
void CampaignActor::f_056D60() {
    f_056D24(u16(1U << 3));
}

// P1 0x056D68..0x056D6F, stage hook
void CampaignActor::f_056D68() {
    f_056D24(u16(2U << 3));
}

// P1 0x056D78..0x056D97, state
void CampaignActor::f_056D78() {
    word(0x64U, 0xFFF0U);
    word(0x1EU, 0xFFF0U);
    anim(0x56F62U, 0x100U);
    f_056DF8();
}

// P1 0x056D98..0x056DB7, state
void CampaignActor::f_056D98() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x56FEEU, 0x100U);
    f_056DF8();
}

// P1 0x056DB8..0x056DD7, state
void CampaignActor::f_056DB8() {
    word(0x64U, 0xFFF0U);
    word(0x1EU, 0xFFF0U);
    anim(0x5707AU, 0x100U);
    f_056DF8();
}

// P1 0x056DD8..0x056DF7, state
void CampaignActor::f_056DD8() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x57106U, 0x100U);
    f_056DF8();
}

// P1 0x056DF8..0x056E17, routine
void CampaignActor::f_056DF8() {
    palette(0x4E1U, 0U);
    byte(0x13U) &= 0xFEU;
    set(0x56E18U);
    f_056E18();
}

// P1 0x056E18..0x056E6D, state
void CampaignActor::f_056E18() {
    byte(0x6CU) = r8(0x105C56U);
    refresh();
    if (offscreen(0x56D70U)) {
        leave();
        return;
    }
    tick();
    if (r16(0x10E7A0U) >= 0x8B0U) {
        leave();
        return;
    }
    if (lng(0x28U) >= 0x4F00000U) return;
    leave();
}

// P1 0x057192..0x0571BB, state
void CampaignActor::f_057192() {
    w8(0x105C54U, 0U);
    w8(0x105C55U, 0U);
    w8(0x105C56U, 0U);
    w32(0x105C50U, r32(0x10D5BEU));
    set(0x571BCU);
    f_0571BC();
}

// P1 0x0571BC..0x057205, state
void CampaignActor::f_0571BC() {
    const auto v = u8((r16(0x10D5BEU) - r16(0x105C50U)) & 3U);
    w8(0x105C54U, v);
    const auto v_2 = u8(r8(0x105C55U) + 2U);
    w8(0x105C55U, v_2 & 7U);
    w8(0x105C56U, (v + ((v_2 & 6U) << 1)) & 0xFU);
    w32(0x105C50U, r32(0x10D5BEU));
}

// P1 0x057212..0x057237, state
void CampaignActor::f_057212() {
    const auto v = u32(r16(sword(0x6CU) + 0x572ACU));
    if (u16(v) == 0xFFFFU) {
        leave();
        return;
    }
    const u16 d4 = f_096AD2(u16(v), 0x10D5BEU);
    const auto v_2 = u16((r16(0x10D5F2U) + 0x1FU - d4) << 4);
    u16 d3{};
    if (s16(v_2) < 0 || r8(lng(0x70U)) != 0U || v_2 == word(0x6EU)) {
        d3 = v_2;
    } else {
        const auto a0 = r32(s16(word(0x6CU) << 1) + 0x572B2U);
        if (a0 == 0xFFFFFFFFU) {
            fail("trap");
            return;
        }
        const u16 d3_2 = f_F5729C(a0);
        w8(lng(0x70U), 1U);
        d3 = d3_2;
    }
    word(0x6EU, d3);
}

// P1 0x0572BE..0x0572D1, state
void CampaignActor::f_0572BE() {
    word(0x6CU, 0U);
    lng(0x70U, 0x105C4EU);
    word(0x6EU, 0U);
    set(0x57212U);
    f_057212();
}

// P1 0x0572D2..0x0572E5, state
void CampaignActor::f_0572D2() {
    word(0x6CU, 2U);
    lng(0x70U, 0x105C4FU);
    word(0x6EU, 0U);
    set(0x57212U);
    f_057212();
}

// P1 0x0572E6..0x0572FD, stage hook
void CampaignActor::f_0572E6() {
    w16(u32(spawn(0x72E86U, 0x1DU).a0) + 0x6CU, 0x768U);
}

// P1 0x0572FE..0x05739F, stage hook
void CampaignActor::f_0572FE() {
    const auto a0 = u32(spawn(0x57400U, 0x1DU).a0);
    w32(a0 + 0x28U, 0x5600000U);
    w32(a0 + 0x2CU, 0x800000U);
    w32(a0 + 0x38U, 0x10E76AU);
    const auto a0_2 = u32(spawn(0x5742EU, 0x1DU).a0);
    w32(a0_2 + 0x28U, 0x5600000U);
    w32(a0_2 + 0x2CU, 0x800000U);
    w32(a0_2 + 0x38U, 0x10E76AU);
    const auto a0_3 = u32(spawn(0x5745CU, 0x1DU).a0);
    w32(a0_3 + 0x28U, 0x6A00000U);
    w32(a0_3 + 0x2CU, 0x800000U);
    w32(a0_3 + 0x38U, 0x10E76AU);
    const auto a0_4 = u32(spawn(0x57490U, 0x1DU).a0);
    w32(a0_4 + 0x28U, 0x8800000U);
    w32(a0_4 + 0x2CU, 0x800000U);
    w32(a0_4 + 0x38U, 0x10E76AU);
}

// P1 0x0573A0..0x0573CF, stage hook
void CampaignActor::f_0573A0() {
    const auto a0 = u32(spawn(0x574BEU, 0x1DU).a0);
    w32(a0 + 0x28U, 0x5600000U);
    w32(a0 + 0x2CU, 0xBC0000U);
    w32(a0 + 0x38U, 0x10E76AU);
    w16(a0 + 0x6CU, 0x600U);
}

// P1 0x0573D0..0x0573FF, stage hook
void CampaignActor::f_0573D0() {
    const auto a0 = u32(spawn(0x574BEU, 0x1DU).a0);
    w32(a0 + 0x28U, 0x8A80000U);
    w32(a0 + 0x2CU, 0xE80000U);
    w32(a0 + 0x38U, 0x10E76AU);
    w16(a0 + 0x6CU, 0x960U);
}

// P1 0x057400..0x05742D, state
void CampaignActor::f_057400() {
    anim(0x5752CU, 0x100U);
    palette(0x4D4U, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    byte(0x13U) &= 0xFEU;
    word(0x6CU, 0x92FU);
    set(0x57504U);
    f_057504();
}

// P1 0x05742E..0x05745B, state
void CampaignActor::f_05742E() {
    anim(0x5753CU, 0x100U);
    palette(0x4D5U, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    byte(0x13U) &= 0xFEU;
    word(0x6CU, 0x92FU);
    set(0x57504U);
    f_057504();
}

// P1 0x05745C..0x05748F, state
void CampaignActor::f_05745C() {
    anim(0x5754CU, 0x100U);
    palette(0x50BU, 0U);
    word(0x64U, 0x1111U);
    word(0x1EU, 0x1111U);
    front_layer();
    byte(0x13U) &= 0xFEU;
    word(0x6CU, 0x92FU);
    set(0x57504U);
    f_057504();
}

// P1 0x057490..0x0574BD, state
void CampaignActor::f_057490() {
    anim(0x5755CU, 0x100U);
    palette(0x4DFU, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    byte(0x13U) &= 0xFEU;
    word(0x6CU, 0x92FU);
    set(0x57504U);
    f_057504();
}

// P1 0x0574BE..0x0574F1, state
void CampaignActor::f_0574BE() {
    anim(0x57574U, 0x100U);
    palette(0x11DU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    byte(0x13U) &= 0xFEU;
    set(0x57504U);
    f_057504();
}

// P1 0x057504..0x05752B, state
void CampaignActor::f_057504() {
    refresh();
    tick();
    if (r16(0x10E7A0U) < word(0x6CU)) return;
    leave();
}

// P1 0x0575BE..0x05760F, stage hook
void CampaignActor::f_0575BE() {
    const auto a0 = u32(spawn(0x57610U, 0x1DU).a0);
    w32(a0 + 0x28U, 0xEF00000U);
    w32(a0 + 0x2CU, 0xA00000U);
    w32(a0 + 0x38U, 0x10E76AU);
    const auto a0_2 = u32(spawn(0x5764AU, 0x1DU).a0);
    w32(a0_2 + 0x28U, 0xEE00000U);
    w32(a0_2 + 0x2CU, 0xA00000U);
    w32(a0_2 + 0x38U, 0x10E76AU);
}

// P1 0x057610..0x057649, state
void CampaignActor::f_057610() {
    palette(0x4E6U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0x5773AU, 0x100U);
    word(0x6CU, 0xE70U);
    set(0x57504U);
    f_057504();
}

// P1 0x05764A..0x057685, state
void CampaignActor::f_05764A() {
    palette(0x4EFU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    byte(0x13U) &= 0xFEU;
    anim(0x57746U, 0x100U);
    w8(0x105C4DU, 0U);
    set(0x57686U);
    f_057686();
}

// P1 0x057686..0x0576A3, state
void CampaignActor::f_057686() {
    if (r8(0x105C4DU) != 0U) set(0x576A4U);
    refresh();
    tick();
}

// P1 0x0576A4..0x0576D5, state
void CampaignActor::f_0576A4() {
    anim(0x57752U, 0x100U);
    word(0x6CU, word(0x2CU));
    lng(0x30U, 0U);
    lng(0x34U, 0x10000U);
    sound(0x1074U);
    set(0x576D6U);
    f_0576D6();
}

// P1 0x0576D6..0x0576F9, state
void CampaignActor::f_0576D6() {
    advance();
    tick();
    if (s16(word(0x2CU) - word(0x6CU)) < 0x90) return;
    leave();
}

// P1 0x0576FA..0x057739, stage hook
void CampaignActor::f_0576FA() {
    w8(0x105C4DU, 1U);
    const auto a0 = u32(spawn(0x54850U, 0x1DU).a0);
    w32(a0 + 0x38U, 0x10E76AU);
    w32(a0 + 0x28U, 0xF000000U);
    w32(a0 + 0x2CU, 0xA80000U);
    w32(a0 + 0x6CU, 0x575B6U);
    w16(a0 + 0x70U, 0xF20U);
}

// P1 0x057772..0x05779B, stage hook
void CampaignActor::f_057772() {
    const auto a0 = u32(spawn(0x5779CU, 0x1DU).a0);
    w32(a0 + 0x28U, 0xDB00000U);
    w32(a0 + 0x2CU, 0x1200000U);
    w32(a0 + 0x38U, 0x10E76AU);
}

// P1 0x05779C..0x0577D5, state
void CampaignActor::f_05779C() {
    palette(0x4EAU, 0U);
    word(0x64U, 0x8821U);
    word(0x1EU, 0x8821U);
    byte(0x13U) &= 0xFEU;
    anim(0x577D6U, 0x100U);
    word(0x6CU, 0xE70U);
    set(0x57504U);
    f_057504();
}

// P1 0x05BDD4..0x05BDE7, state
void CampaignActor::f_05BDD4() {
    anim(0x5BDA8U, 0x100U);
    f_05BE10();
}

// P1 0x05BDE8..0x05BDFB, state
void CampaignActor::f_05BDE8() {
    anim(0x5BDB4U, 0x100U);
    f_05BE10();
}

// P1 0x05BDFC..0x05BE0F, state
void CampaignActor::f_05BDFC() {
    anim(0x5BDC0U, 0x100U);
    f_05BE10();
}

// P1 0x05BE10..0x05BE51, routine
void CampaignActor::f_05BE10() {
    f_090670();
    word(0x64U, 0U);
    word(0x1EU, 0U);
    if (r8(0x10FD8FU) == 0U) {
        palette(0x17DU, 0U);
        set(0x5BE52U);
        f_05BE52();
        return;
    }
    palette(0x158U, 0U);
    set(0x5BE52U);
    f_05BE52();
}

// P1 0x05BE52..0x05BE73, state
void CampaignActor::f_05BE52() {
    refresh();
    tick();
    if (!offscreen(0x5BDCCU)) return;
    leave();
}

// P1 0x08CE32..0x08CE3F, state
void CampaignActor::f_08CE32() {
    f_08CBE6();
    byte(0x7FU) = 0x12U;
    f_08CE86();
}

// P1 0x08CE40..0x08CE4D, state
void CampaignActor::f_08CE40() {
    f_08CBE6();
    byte(0x7FU) = 0xE0U;
    f_08CE86();
}

// P1 0x08FE7C..0x08FEB9, routine
bool CampaignActor::f_08FE7C() {
    const auto carry = f_0022D4(0x101494U);
    if (carry && (r8(0x1014A8U) & 0x80U) == 0U) return true;
    const auto carry_2 = f_0022D4(0x10153CU);
    if (!carry_2 || (r8(0x101550U) & 0x80U) != 0U) return false;
    return true;
}

// P1 0x08FEBA..0x08FED5, routine
bool CampaignActor::f_08FEBA() {
    if (f_08FE7C()) return true;
    if (f_098C4A()) return true;
    return false;
}

// P1 0x08FEE4..0x08FEFB, routine
void CampaignActor::f_08FEE4(u32 a0) {
    w32(0x10C328U, a0 != 0U ? a0 : 0x8FED6U);
    w8(0x10C32CU, 0U);
}

// P1 0x08FF8A..0x090005, routine
auto CampaignActor::f_08FF8A() -> R08FF8A {
    w8(0x10C32CU, 0xFFU);
    const auto a4 = r32(0x10C328U);
    const auto d0 = r16(a4 + 4U);
    const auto d1 = r16(a4 + 6U);
    f_002EAA(r8(a4 + 2U) == 0U ? d0 : u16(d0 - r16(0x10E76AU)), r8(a4 + 3U) == 0U ? d1 : u16(d1 + 0x100U - r16(0x10E76EU)), a + 0x28U, 0x10E76AU);
    const u32 d0_2 = u32(s8(r8(a4 + 0xAU))) << 16;
    lng(0x30U, word(0x6EU) == 0U ? d0_2 : 0U - d0_2);
    lng(0x34U, 0U);
    collide_surface();
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    return {u16(r8(a4 + 0xBU)), u16(r8(a4 + 9U))};
}

// P1 0x09253E..0x09253F, routine
void CampaignActor::f_09253E() {
    f_092540(u16(0xFFFFU));
}

// P1 0x098C4A..0x098C8B, routine
bool CampaignActor::f_098C4A() {
    const auto carry = f_0022D4(0x1011F4U);
    if (carry && r8(0x10127FU) == 0U) return false;
    const auto carry_2 = f_0022D4(0x1011F4U);
    if (!carry_2 || r8(0x10127FU) != 0U) return true;
    return false;
}

// P1 0x098C92..0x098CD3, routine
auto CampaignActor::f_098C92(u16 d0) -> R098C92 {
    const u32 a0 = d0 != 0U ? 0x10129CU : 0x1011F4U;
    const auto carry = f_0022D4(a0);
    const auto flag = !carry || peek8(a0 + 0x86U) != 1U;
    return {u16(flag ? 0xFFFFU : (r8(a0 + 0x85U) == 0U ? 0U : 1U)), u16(flag ? 0U : u32(r8(a0 + 0x80U)))};
}

// P1 0x098D22..0x098D2B, routine
auto CampaignActor::f_098D22() -> R098D22 {
    return {r8(0x10C51CU), 0x10C51AU};
}

// P1 0x098D2C..0x098D79, routine
bool CampaignActor::f_098D2C() {
    if (r8(0x10FDB6U) == 2U || r8(0x10FDB7U) == 2U) return false;
    const auto v = u32(r8(0x10127AU));
    if (u8(v) != 0U && u8(v) != 3U) return false;
    const auto v_2 = u32(r8(0x101322U));
    if (u8(v_2) == 0U || u8(v_2) == 3U) return true;
    return false;
}

// P1 0x098D7A..0x098D8D, routine
void CampaignActor::f_098D7A() {
    w8(0x10C51FU, 0xFFU);
    w8(0x101278U, 0U);
    w8(0x101320U, 0U);
}

// P1 0x098D8E..0x098D95, routine
void CampaignActor::f_098D8E() {
    w8(0x10C51FU, 0U);
}

// P1 0x098DAA..0x098E0D, routine
void CampaignActor::f_098DAA(u8 d0) {
    if (r8(0x10C51FU) == 0U) return;
    if (d0 == 0xFFU) {
        f_078B98(u16(0x7243U), u16(0x5904U), u16(4U), u16(2U));
        return;
    }
    const u32 d0_2 = divu(d0, 0xAU);
    const auto v = u16(d0_2 + d0_2);
    const auto v_2 = u16(0U);
    const auto d0_3 = u16(((d0_2 & 0xFFFF0000U) | v) >> 16);
    f_078B98(u16(0x7243U), r16(s16(v) + 0x98D96U), u16(2U), u16(2U));
    f_078B98(u16(0x7283U), r16(s16(d0_3 + d0_3) + 0x98D96U), u16(2U), u16(2U));
}

// P1 0x098E0E..0x098E1F, routine
void CampaignActor::f_098E0E() {
    w8(0x10C51AU, r8(0x10C520U));
    w8(0x10C51BU, 0xFFU);
    w8(0x10C51CU, r8(0x10C51CU) + 1U);
}

// P1 0x098E50..0x098E5B, routine
void CampaignActor::f_098E50() {
    const auto v = u32(r8(0x10C51CU));
    w8(0x10C51CU, v - 1U);
    if (u8(v) >= 1U) return;
    fail("trap");
}

// P1 0x098F58..0x098F6F, routine
u16 CampaignActor::f_098F58() {
    const u32 a0 = sword(0x6CU) + 0x10C518U;
    const auto v = r8(a0);
    w8(a0, r8(a0) + 1U);
    const u32 v_2 = v & 0x3FU;
    if (u16(v_2) == 0U) return u16(1U);
    if (u16(v_2) != 0x30U) return u16(0U);
    return u16(0xFFFFU);
}

// P1 0x098F84..0x098FA9, routine
void CampaignActor::f_098F84() {
    if (r8(0x10C51FU) == 0U) return;
    byte(0x84U) = 0U;
    f_078B4A(word(0x72U), u16(0x320U), u16(0x10U), u16(3U), 0U);
}

// P1 0x098FAA..0x098FE5, routine
void CampaignActor::f_098FAA() {
    if (r8(0x10C51FU) == 0U) return;
    byte(0x84U) = 0U;
    const auto v = word(0x72U);
    f_078B4A(word(0x6CU) != 0U ? u16(v + 0x80U) : u16(v + 0x20U), u16(0x320U), u16(0xBU), u16(2U), 0U);
}

// P1 0x098FE6..0x099031, state
void CampaignActor::f_098FE6() {
    const auto v = u32(word(0x6CU));
    if (u16(v) >= 2U) {
        fail("trap");
        return;
    }
    if (u16(v) != 0U) {
        lng(0x6EU, 0x10153CU);
        word(0x72U, 0x72C3U);
        word(0x74U, 0x73C3U);
        word(0x76U, 0x72C3U);
        f_099032();
        return;
    }
    lng(0x6EU, 0x101494U);
    word(0x72U, 0x7043U);
    word(0x74U, 0x7043U);
    word(0x76U, 0x7143U);
    f_099032();
}

// P1 0x099032..0x099061, state
void CampaignActor::f_099032() {
    byte(0x85U) = 0U;
    f_086FD4(u8(word(0x6CU)));
    f_0CBAA6(u8(word(0x6CU)));
    byte(0x86U) = 0U;
    f_098F84();
    w16(0x10C518U, 0U);
    set(0x99062U);
    f_099062();
}

// P1 0x099062..0x099127, state
void CampaignActor::f_099062() {
    const u8 d0 = f_000B64(u8(0U), sword(0x6CU) + 0x10FDB6U);
    if (d0 == 1U) {
        f_099128();
        return;
    }
    if (d0 == 2U) {
        f_0994E0();
        return;
    }
    if (d0 == 3U) {
        f_09966A();
        return;
    }
    if (r8(0x10C51FU) != 0U) {
        if ((shr(r8(0x10F003U), word(0x6CU) & 7U) & 1U) == 0U) {
            f_0997B0();
            return;
        }
        const auto zero = !can_start(word(0x6CU));
        const u32 v = !zero ? 0xFFU : 0U;
        const auto v_2 = u32(byte(0x83U));
        byte(0x83U) = u8(v);
        if (u8(v_2) != u8(v)) w16(0x10C518U, 0U);
        const u16 d0_2 = f_098F58();
        if (d0_2 != 0U) {
            if (s16(d0_2) < 0) {
                f_098FAA();
            } else {
                const auto v_3 = word(0x72U);
                f_078E92(word(0x6CU) != 0U ? u16(v_3 + 0x80U) : u16(v_3 + 0x20U), u16(0U), byte(0x83U) == 0U ? (r8(0x10FD82U) != 0U ? 0x98E5CU : 0x98E92U) : 0x98E80U, 0x798FEU);
            }
        }
    }
    byte(0x84U) = r8(0x10C51FU);
    byte(0x8BU) = 0U;
}

// P1 0x099128..0x099141, state
void CampaignActor::f_099128() {
    f_0CBAA6(u8(word(0x6CU)));
    byte(0x81U) = u8(word(0x6CU) == 0U ? 0U : 3U);
    f_099142();
}

// P1 0x099142..0x0991A9, state
void CampaignActor::f_099142() {
    f_098E0E();
    byte(0x85U) = 0U;
    f_098F84();
    const auto v = word(0x6CU);
    const auto v_2 = u32(r8(0x10FD88U));
    byte(0x82U) = u8(v_2);
    if (u8(v_2) == 0U) byte(0x82U) = 1U;
    w16(0x10C518U, 0U);
    const auto v_3 = byte(0x81U);
    auto zero = (shr(r8(0x10C51EU), v_3 & 7U) & 1U) == 0U;
    auto d0 = u16((v & 0xFF00U) | v_3);
    while (ok) {
        if (zero) break;
        zero = (shr(r8(0x10C51EU), (d0 + 1U) & 3U) & 1U) == 0U;
        d0 = u16((d0 + 1U) & 3U);
    }
    byte(0x81U) = u8(d0);
    w8(0x10C51EU, r8(0x10C51EU) | shl(1U, d0 & 7U));
    byte(0x80U) = r8(s16(d0) + 0x98C10U);
    byte(0x85U) = 0U;
    byte(0x86U) = 1U;
    set(0x991C4U);
    f_0991C4();
}

// P1 0x0991BA..0x0991C3, state
void CampaignActor::f_0991BA() {
    if (r8(0x10C521U) != 0U) {
        f_0997B0();
        return;
    }
    f_0991C4();
}

// P1 0x0991C4..0x0991DD, state
void CampaignActor::f_0991C4() {
    f_098F84();
    spawn(0x99B3AU, 0U);
    set(0x991DEU);
    f_0991DE();
}

// P1 0x0991DE..0x099283, state
void CampaignActor::f_0991DE() {
    if (r8(0x10C521U) != 0U) {
        f_098F84();
        free_children();
        set(0x991BAU);
        f_0991BA();
        return;
    }
    if (r8(0x10C51AU) != 0U) {
        join_clock();
        const auto v = r8((word(0x6CU) == 0U ? 0x10651CU : 0x106522U) + 4U);
        if ((v & 0x10U) == 0U) {
            const auto v_2 = byte(0x81U);
            w8(0x10C51EU, r8(0x10C51EU) & ~shl(1U, v_2 & 7U));
            u8 d0 = v_2;
            u8 v_3{};
            u16 v_4{};
            while (ok) {
                v_3 = u8(d0 + ((v & 4U) == 0U ? ((v & 8U) == 0U ? 0U : 1U) : 0xFFU));
                v_4 = u16(v_3 & 3U);
                if ((shr(r8(0x10C51EU), v_3 & 3U) & 1U) == 0U) break;
                d0 = u8(v_4);
            }
            byte(0x81U) = u8(v_4);
            w8(0x10C51EU, r8(0x10C51EU) | shl(1U, v_3 & 3U));
            byte(0x80U) = r8(s16((v_4 & 0xFF00U) | (v_3 & 3U)) + 0x98C10U);
            byte(0x84U) = r8(0x10C51FU);
            byte(0x8BU) = 0U;
            return;
        }
    }
    f_098E50();
    byte(0x85U) = 0xFFU;
    f_098F84();
    w16(0x10C518U, 0U);
    set(0x99284U);
    f_099284();
}

// P1 0x099284..0x099305, state
void CampaignActor::f_099284() {
    const u32 a0 = word(0x6CU) != 0U ? 0x10E878U : 0x10E86EU;
    w8(a0 + 8U, r8(0x10C31FU));
    w8(a0 + 7U, byte(0x80U));
    f_04A418(u8(word(0x6CU)));
    f_098F84();
    const auto v = u32(byte(0x82U));
    byte(0x82U) = u8(v - 1U);
    if (u8(v) < 1U) {
        w8(0x10C51EU, r8(0x10C51EU) & ~shl(1U, byte(0x81U) & 7U));
        drop_last_life_item(word(0x6CU));
        f_0994E0();
        return;
    }
    f_08FCEE();
    const auto a0_2 = lng(0x6EU);
    restart(a0_2, 0x92C12U);
    const auto d0 = u16(byte(0x80U));
    w8(a0_2 + 0x14U, r8(a0_2 + 0x14U) | 0x80U);
    w16(a0_2 + 0x6CU, d0);
    w16(a0_2 + 0x6EU, word(0x6CU));
    set(0x99306U);
    f_099306(a0_2);
}

// P1 0x099306..0x09931D, state
void CampaignActor::f_099306(u32 a0) {
    if (f_092882(a0)) {
        f_098F84();
        set(0x9931EU);
        f_09931E(a0);
        return;
    }
    if (!f_0022D4(lng(0x6EU))) {
        f_099284();
        return;
    }
    if (r8(0x10C51FU) != 0U) {
        if (byte(0x84U) == 0U) {
            f_098F84();
            f_078E7C(word(0x74U), u16(0U), word(0x6CU) == 0U ? 0x98ECAU : 0x98EE8U);
            f_078E7C(word(0x76U), u16(0U), 0x98F06U);
            byte(0x87U) |= 4U;
            byte(0x89U) = 0xFFU;
            word(0x7AU, 0U);
        }
        f_078D08(u16(word(0x74U) + 0xA2U), u16(0x103U), u8(0U), u16(2U), u16(byte(0x82U)));
        const auto v = word(0x74U);
        const auto flag = word(0x6CU) != 0U;
        const u32 a0_2 = flag ? 0x10E878U : 0x10E86EU;
        f_078C3C(flag ? v : u16(v + 0x20U), u16(3U), u8(r8(a0_2) & 0xF0U), u16(7U), a0_2);
        const u16 d7 = f_092324(word(0x6CU));
        if (d7 != 0xFFFFU) {
            const auto v_2 = word(0x76U);
            u16 d1{};
            if (d7 == word(0x78U)) {
                byte(0x87U) &= 0xFEU;
                d1 = u16(0x203U);
            } else {
                word(0x78U, d7);
                const auto v_3 = byte(0x87U);
                byte(0x87U) = u8(v_3 ^ 1U);
                d1 = u16((v_3 & 1U) != 0U ? 0x203U : 0x303U);
            }
            f_078CA0(u16(v_2 + 0x21U), d1, u8(0U), u16(3U), d7);
        } else {
            f_078E7C(u16(word(0x76U) + 0x21U), u16(0U), 0x98F2AU);
        }
        const auto got = f_09234C(u8(word(0x6CU)));
        const u16 d0 = got.d0;
        const auto d1_2 = u8(got.d1);
        if (d1_2 >= 3U) {
            const auto v_4 = byte(0x87U);
            byte(0x87U) &= 0xFBU;
            if ((v_4 & 4U) != 0U) f_078E7C(u16(word(0x76U) + 0x80U), u16(0U), d1_2 != 5U ? 0x98F34U : 0x98F4CU);
        } else {
            const auto v_5 = byte(0x87U);
            byte(0x87U) |= 4U;
            if ((v_5 & 4U) == 0U) f_078E7C(u16(word(0x76U) + 0x80U), u16(0U), 0x98F40U);
        }
        const auto v_6 = word(0x76U);
        u16 d1_3{};
        if (u8(d0) == byte(0x88U)) {
            byte(0x87U) &= 0xFEU;
            d1_3 = u16(0x203U);
        } else {
            byte(0x88U) = u8(d0);
            const auto v_7 = byte(0x87U);
            byte(0x87U) = u8(v_7 ^ 1U);
            d1_3 = u16((v_7 & 1U) != 0U ? 0x203U : 0x303U);
        }
        f_078CA0(u16(v_6 + 0xA1U), d1_3, u8(0U), u16(2U), d0);
        f_099800();
        f_099974();
    }
    byte(0x84U) = r8(0x10C51FU);
    byte(0x8BU) = 0U;
}

// P1 0x09931E..0x099329, state
void CampaignActor::f_09931E(u32 a0) {
    if (!f_092882(a0)) {
        f_099306(a0);
        return;
    }
    f_0997B0();
}

// P1 0x0994E0..0x09954D, state
void CampaignActor::f_0994E0() {
    if (r8(0x10FD8AU) == 0U) {
        f_09966A();
        return;
    }
    byte(0x8AU) = u8(u16(credits(word(0x6CU))));
    const auto zero = !can_start(word(0x6CU));
    if (!zero || r8(0x10FD82U) != 0U) {
        f_098F84();
        f_08FBDA();
        const auto v = word(0x6CU);
        set(0x9954EU);
        f_09959C(s16(v) + 0x10FDB6U);
        return;
    }
    if (f_002584() == 0U) {
        f_08FBE2();
        f_09966A();
        return;
    }
    f_08FBDA();
    f_09966A();
}

// P1 0x09954E..0x09959B, state
void CampaignActor::f_09954E() {
    const u32 a0 = sword(0x6CU) + 0x10FDB6U;
    if (r8(a0) != 1U) {
        f_09959C(a0);
        return;
    }
    const u32 a0_2 = word(0x6CU) == 0U ? 0x10E871U : 0x10E87BU;
    const auto v = r8(a0_2);
    const auto v_2 = u8((v & 0xFU) + 1U);
    w8(a0_2, (v & 0xF0U) | (v_2 < 0xAU ? v_2 : 9U));
    f_086FFE(u8(word(0x6CU)));
    f_099142();
}

// P1 0x09959C..0x099669, routine
void CampaignActor::f_09959C(u32 a0) {
    const u8 d0 = f_000B64(u8(2U), a0);
    if (d0 == 0U) {
        f_099032();
        return;
    }
    if (d0 == 3U) {
        f_09966A();
        return;
    }
    byte(0x86U) = d0;
    const auto d0_2 = u8(u16(credits(word(0x6CU))));
    if (d0_2 > byte(0x8AU)) {
        byte(0x8AU) = d0_2;
        f_08FBDA();
    }
    if (f_08FBEA() == 0U) {
        f_09966A();
        return;
    }
    if ((shr(r8(0x10F003U), word(0x6CU) & 7U) & 1U) == 0U) {
        f_0997B0();
        return;
    }
    if (r8(0x10C51FU) != 0U) {
        if (byte(0x84U) == 0U) {
            const auto v = word(0x72U);
            f_078E92(word(0x6CU) != 0U ? u16(v + 0x80U) : u16(v + 0x20U), u16(0U), 0x98EA4U, 0x798FEU);
        }
        const u16 d0_3 = f_08FBEA();
        const auto v_2 = u16(s16(d0_3) >> 8);
        const auto v_3 = word(0x72U);
        f_078B98(u16((word(0x6CU) != 0U ? v_3 + 0x80U : v_3 + 0x20U) + 0x140U), r16(s16(v_2 + v_2) + 0x98EB6U), u16(1U), u16(2U));
    }
    byte(0x84U) = r8(0x10C51FU);
    byte(0x8BU) = 0U;
}

// P1 0x09B7F0..0x09B86F, routine
void CampaignActor::f_09B7F0(u8 d0, u8 d1, u32 a0, u32 a1) {
    const auto d5 = u16(r8(a1 + 3U));
    auto d0_2 = u8(d0 + r8(a1));
    u32 a1_2 = a1 + 0xAU;
    const auto d1_2 = u8(0U - (d1 + r8(a1 + 1U) + d5));
    const u16 d5_2 = d5;
    auto d4 = u16(r8(a1 + 2U));
    while (ok) {
        u8 d1_3 = d1_2;
        u32 a2 = a1_2;
        u16 d5_3 = d5_2;
        while (ok) {
            const auto v = u32(r8(a2));
            if (u8(v) >= 0x10U) {
                fail("trap");
                return;
            }
            w8(a0 + s16(((d0_2 & 0x3FU) << 6) + (d1_3 & 0x3FU) + 0x86U), (r8(a1 + 4U) == 0U ? v : v | 0x10U) | (r8(a1 + 5U) << 5));
            if (d5_3 == 1U) break;
            d1_3 = u8(d1_3 + 1U);
            a2 = a2 + r8(a1 + 2U);
            d5_3 = u16(d5_3 - 1U);
        }
        if (d4 == 1U) break;
        d0_2 = u8(d0_2 + 1U);
        a1_2 = a1_2 + 1U;
        d4 = u16(d4 - 1U);
    }
}

// P1 0x09B92E..0x09B93D, animation callback
void CampaignActor::f_09B92E() {
    palette(0x2DU, 0U);
}

// P1 0x09F204..0x09F21F, routine
void CampaignActor::f_09F204(u16 d0, u16 d1) {
    if (d0 != 0U) {
        w16(0x10E7ECU, d1);
        f_09F1A4(u8(d0), 0x9F2B0U);
        return;
    }
    w16(0x10E7EAU, d1);
    f_09F1A4(u8(d0), 0x9F2B0U);
}

// P1 0x0A2BFC..0x0A2C23, state
void CampaignActor::f_0A2BFC() {
    f_0A2CC8();
    u16 d0{};
    if (sword(0x3CU) < 0xA0) {
        d0 = u16(0x80U);
    } else {
        byte(0x13U) |= 1U;
        d0 = u16(0U - 0x80U);
    }
    lng(0x30U, u32(s16(d0)) << 8);
    set(0xA2C24U);
    f_0A2C24();
}

// P1 0x0A2C24..0x0A2C33, state
void CampaignActor::f_0A2C24() {
    advance();
    tick();
    f_0A2D24();
}

// P1 0x0A2C34..0x0A2C4D, state
void CampaignActor::f_0A2C34() {
    f_0A2CC8();
    if (sword(0x3CU) < 0xA0) {
        set(0xA2C4EU);
        f_0A2C4E();
        return;
    }
    byte(0x13U) |= 1U;
    set(0xA2C4EU);
    f_0A2C4E();
}

// P1 0x0A2C4E..0x0A2C91, state
void CampaignActor::f_0A2C4E() {
    refresh();
    tick();
    if ((r16(0x10000EU) & 3U) != 0U) {
        f_0A2D24();
        return;
    }
    if ((u8(rng()) & 0xFU) != 0U) {
        f_0A2D24();
        return;
    }
    const auto d0 = u16(random(0x50U));
    word(0x28U, word(0x28U) + (!bit(0x13U, 0U) ? d0 : 0U - d0));
    f_0A2D24();
}

// P1 0x0A2C92..0x0A2CB9, state
void CampaignActor::f_0A2C92() {
    f_0A2CC8();
    u16 d0{};
    if (sword(0x3CU) < 0xA0) {
        d0 = u16(0x80U);
    } else {
        byte(0x13U) |= 1U;
        d0 = u16(0U - 0x80U);
    }
    lng(0x30U, u32(s16(d0)) << 8);
    set(0xA2CBAU);
    f_0A2CBA();
}

// P1 0x0A2CBA..0x0A2CC7, state
void CampaignActor::f_0A2CBA() {
    f_0A2D3C();
    tick();
    f_0A2D24();
}

// P1 0x0A2CC8..0x0A2D23, routine
void CampaignActor::f_0A2CC8() {
    const auto v = u32(word(0x6CU));
    const auto d0 = u8(u16(v) <= 0xFFU ? u32(u8(v)) : 0xFFU);
    byte(0x1CU) = d0;
    byte(0x1DU) = d0;
    refresh();
    anim(0xA2D66U, 0x100U);
    byte(0x13U) &= 0xFEU;
    palette(0xFDU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    stop();
    byte(0x13U) |= 4U;
}

// P1 0x0A2D24..0x0A2D3B, routine
void CampaignActor::f_0A2D24() {
    if (!offscreen(0xA2E0CU)) return;
    leave();
}

// P1 0x0A2D3C..0x0A2D65, routine
void CampaignActor::f_0A2D3C() {
    byte(0x6EU) = u8(byte(0x6EU) + 8U);
    byte(0x6EU) = byte(0x6EU);
    lng(0x34U, u32(polar(0x8000U, byte(0x6EU)).y));
    advance();
}

// P1 0x0ABA4A..0x0ABAED, state
void CampaignActor::f_0ABA4A() {
    refresh();
    f_0ADF8A();
    release_palettes();
    word(0x64U, 0x8600U);
    word(0x1EU, 0x8600U);
    lng(0x50U, 0xAE4D8U);
    palette(0x20U, 0U);
    flash_palette(0x15CU);
    word(0x4EU, u16(difficulty(0xF7DE0U)));
    word(0x74U, u16(difficulty(0xF81B2U)));
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    byte(0x94U) = 0U;
    if (sword(0x3CU) < 0xA0) byte(0x13U) |= 1U;
    w8(u32(spawn(0xABE08U, 0x1DU).a0) + 0x5EU, 0U);
    anim(0xAE668U, 0x100U);
    set(0xABAEEU);
}

// P1 0x0ABAEE..0x0ABAFD, state
void CampaignActor::f_0ABAEE() {
    sound(0x10E8U);
    set(0xABAFEU);
    f_0ABAFE();
}

// P1 0x0ABAFE..0x0ABB2B, state
void CampaignActor::f_0ABAFE() {
    f_0AD3F0();
    f_0ADA70();
    f_0ADB5E();
    collide_surface();
    tick();
    if (!f_0ADF12(u16(0x10U))) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABB2CU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ABB2C..0x0ABB61, state
void CampaignActor::f_0ABB2C() {
    const auto v = u16(byte(0x94U) & 3U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x72U, 0U);
    word(0x80U, 0U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xAE658U), 0x100U);
    set(0xABB62U);
    f_0ABB62();
}

// P1 0x0ABB62..0x0ABB81, state
void CampaignActor::f_0ABB62() {
    f_0ADF6A();
    collide_surface();
    if (!tick()) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABB82U);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ABB82..0x0ABB9B, state
void CampaignActor::f_0ABB82() {
    word(0x82U, u16(difficulty(0xF7EA6U)));
    lng(0x7AU, f_0034B0().a0);
    f_0ABB9C();
}

// P1 0x0ABB9C..0x0ABBC3, state
void CampaignActor::f_0ABB9C() {
    byte(0x13U) &= 0xFEU;
    byte(0x99U) = 0U;
    byte(0xA0U) = 0U;
    word(0x8EU, 0U);
    anim(0xAE694U, 0x100U);
    set(0xABBC4U);
    f_0ABBC4();
}

// P1 0x0ABBC4..0x0ABC21, state
void CampaignActor::f_0ABBC4() {
    f_0ADF6A();
    f_0AD438();
    f_0AE06A(u16(0x10U));
    collide_surface();
    f_0ADBEC();
    tick();
    if (f_0ADF40(u16(2U))) set(0xABC22U);
    if (word(0x82U) != 0U) {
        word(0x82U, word(0x82U) - 1U);
    } else {
        set(0xABC22U);
    }
    if (f_0ADF9A()) set(0xABDCEU);
    byte(0x94U) = u8(byte(0x94U) + 3U);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ABC22..0x0ABC2F, state
void CampaignActor::f_0ABC22() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    set(0xABC30U);
    f_0ABC30();
}

// P1 0x0ABC30..0x0ABCAD, state
void CampaignActor::f_0ABC30() {
    f_0ADF6A();
    f_0AD438();
    collide_surface();
    f_0ADBEC();
    tick();
    byte(0x94U) = u8(byte(0x94U) + 3U);
    if (!f_0034B0().carry) {
        if (byte(0x99U) == 0U) {
            if (word(0x82U) != 0U) {
                if (!f_0ADF40(u16(0xEU))) set(0xABB9CU);
                word(0x82U, word(0x82U) - 1U);
            } else {
                if (lng(0x30U) == 0U) set(0xABCAEU);
            }
        } else {
            byte(0x99U) = 0U;
            set(0xABB9CU);
        }
    }
    if (!f_0ADF9A()) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABDCEU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ABCAE..0x0ABCB3, state
void CampaignActor::f_0ABCAE() {
    set(0xABCB4U);
    f_0ABCB4();
}

// P1 0x0ABCB4..0x0ABD21, state
void CampaignActor::f_0ABCB4() {
    f_0ADF6A();
    const auto v = u32(r8((word(0x7EU) >> 4) + 0xAE41AU));
    const auto v_2 = u32(byte(0x94U));
    if (u8(v) != u8(v_2)) {
        if (s8(v) <= s8(v_2)) {
            byte(0x94U) = u8(byte(0x94U) - 1U);
        } else {
            byte(0x94U) = u8(byte(0x94U) + 1U);
        }
    } else {
        set(0xABD22U);
    }
    if (s8(byte(0x94U)) <= 7) {
        byte(0x13U) &= 0xFEU;
    } else {
        byte(0x13U) |= 1U;
    }
    byte(0x94U) = u8(byte(0x94U) - 3U);
    collide_surface();
    tick();
    byte(0x94U) = u8(byte(0x94U) + 3U);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ABD22..0x0ABD51, state
void CampaignActor::f_0ABD22() {
    byte(0x96U) = u8(difficulty(0xF7FF0U));
    byte(0x95U) = u8(difficulty(0xF80B6U));
    byte(0x92U) = byte(0x95U);
    byte(0x5EU) = 0U;
    set(0xABD52U);
    f_0ABD52();
}

// P1 0x0ABD52..0x0ABDCD, state
void CampaignActor::f_0ABD52() {
    f_0ADF6A();
    if (byte(0x92U) != 0U) {
        byte(0x92U) = u8(byte(0x92U) - 1U);
    } else {
        if (byte(0x96U) == 0U) {
            set(0xABB82U);
        } else {
            byte(0x96U) = u8(byte(0x96U) - 1U);
            byte(0x92U) = byte(0x95U);
            w8(u32(spawn(0xABEC4U, 0x2CU).a0) + 0x5EU, 0U);
        }
    }
    if (s8(byte(0x94U)) <= 7) {
        byte(0x13U) &= 0xFEU;
    } else {
        byte(0x13U) |= 1U;
    }
    byte(0x94U) = u8(byte(0x94U) - 3U);
    collide_surface();
    tick();
    byte(0x94U) = u8(byte(0x94U) + 3U);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ABDCE..0x0ABDE9, state
void CampaignActor::f_0ABDCE() {
    word(0x78U, 0x2FFU);
    anim(0xAE694U, 0x100U);
    set(0xABDEAU);
    f_0ABDEA();
}

// P1 0x0ABDEA..0x0ABE07, state
void CampaignActor::f_0ABDEA() {
    f_0ADAEA();
    collide_surface();
    f_0ADBEC();
    tick();
    byte(0x94U) = u8(byte(0x94U) + 3U);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ABEC4..0x0ABF1D, state
void CampaignActor::f_0ABEC4() {
    if ((r8(lng(0xCU) + 0x13U) & 1U) != 0U) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    const auto a0 = lng(0xCU);
    word(0x7EU, r16(a0 + 0x7EU));
    byte(0x94U) = r8(a0 + 0x94U);
    if (s8(byte(0x94U)) <= 7) {
        anim(0xAEA70U, 0x100U);
        f_0ABFB6();
        return;
    }
    byte(0x94U) = u8(0U - (byte(0x94U) - 0xEU));
    anim(0xAEA70U, 0x100U);
    f_0ABFB6();
}

// P1 0x0ABF1E..0x0ABF77, state
void CampaignActor::f_0ABF1E() {
    if ((r8(lng(0xCU) + 0x13U) & 1U) != 0U) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    const auto a0 = lng(0xCU);
    word(0x7EU, r16(a0 + 0x7EU));
    byte(0x94U) = r8(a0 + 0x94U);
    if (s8(byte(0x94U)) <= 7) {
        anim(0xAEB08U, 0x100U);
        f_0ABFB6();
        return;
    }
    byte(0x94U) = u8(0U - (byte(0x94U) - 0xEU));
    anim(0xAEB08U, 0x100U);
    f_0ABFB6();
}

// P1 0x0AC19C..0x0AC1DB, state
void CampaignActor::f_0AC19C() {
    refresh();
    if (tick()) {
        leave();
        return;
    }
    if (word(0x3CU) >= 0x140U) {
        leave();
        return;
    }
    if (u16(word(0x40U) - 0x100U) < 0x100U) return;
    leave();
}

// P1 0x0AC1DC..0x0AC28D, state
void CampaignActor::f_0AC1DC() {
    release_palettes();
    palette(0x23U, 0U);
    word(0x64U, 0x1110U);
    word(0x1EU, 0x1110U);
    anim(0xAEC38U, 0x100U);
    const auto d1 = u16(byte(0x94U));
    const auto v = r16(s16(d1 + d1) + 0xAE434U);
    word(0x28U, word(0x28U) + (!bit(0x13U, 0U) ? v : 0U - v));
    const auto d0 = u16(rng());
    const auto d0_2 = u8(rng());
    const auto v_2 = u8(d0_2 & 7U);
    const auto got = polar((d0 & 0x7FFFU) + 0x18000U, bit(0x13U, 0U) ? u8(0xFCU - v_2) : u8(v_2 - 0x7CU));
    const auto d0_3 = u32(got.x);
    const auto d1_2 = u32(got.y);
    lng(0x30U, d0_3);
    lng(0x34U, d1_2);
    lng(0x8EU, lng(0x34U));
    byte(0x5FU) = 0U;
    word(0x92U, 0x12U);
    set(0xAC28EU);
}

// P1 0x0AC28E..0x0AC2B1, state
void CampaignActor::f_0AC28E() {
    fall_surface();
    tick();
    if (!bit(0x13U, 6U)) {
        lng(0x8EU, lng(0x34U));
    } else {
        if (byte(0x5FU) != 0U) {
            leave();
            return;
        }
        byte(0x13U) &= 0xBFU;
        byte(0x14U) |= 8U;
        byte(0x5FU) = 0xFFU;
        lng(0x34U, u32(s32(0U - lng(0x8EU)) >> 2));
    }
    const auto v = u32(word(0x92U));
    word(0x92U, v - 1U);
    if (u16(v) == 1U) {
        leave();
        return;
    }
    f_0AD38A();
    if (gone) return;
}

// P1 0x0AC2F2..0x0AC375, state
void CampaignActor::f_0AC2F2() {
    f_0ADF8A();
    release_palettes();
    word(0x64U, 0x8600U);
    word(0x1EU, 0x8600U);
    lng(0x50U, 0xAE4D8U);
    palette(0x20U, 0U);
    flash_palette(0x15CU);
    word(0x4EU, u16(difficulty(0xF7E22U)));
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    byte(0x94U) = 0U;
    if (sword(0x3CU) < 0xA0) byte(0x13U) |= 1U;
    const auto a0 = u32(spawn(0xABE08U, 0x1DU).a0);
    w8(a0 + 0x5EU, 1U);
    lng(0x7AU, a0);
    set(0xAC376U);
}

// P1 0x0AC376..0x0AC3A1, state
void CampaignActor::f_0AC376() {
    sound(0x10E8U);
    anim(0xAE668U, 0x100U);
    word(0x76U, 0xA0U);
    word(0x78U, 0x1A0U);
    set(0xAC3A2U);
    f_0AC3A2();
}

// P1 0x0AC3A2..0x0AC3D3, state
void CampaignActor::f_0AC3A2() {
    f_0AD4D8();
    f_0ADA70();
    f_0ADB5E();
    collide_surface();
    tick();
    if (!f_0ADF12(u16(0x10U))) {
        f_0AD270();
        if (gone) return;
        return;
    }
    word(0x80U, 0U);
    set(0xAC3DAU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC3D4..0x0AC3D9, state
void CampaignActor::f_0AC3D4() {
    byte(0x94U) = 3U;
    f_0AC3DA();
}

// P1 0x0AC3DA..0x0AC3FD, state
void CampaignActor::f_0AC3DA() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x72U, 0U);
    byte(0x99U) = 0U;
    word(0x82U, u16(difficulty(0xF7EE8U)));
    f_0AC40A();
}

// P1 0x0AC3FE..0x0AC409, state
void CampaignActor::f_0AC3FE() {
    byte(0x94U) = 3U;
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    f_0AC40A();
}

// P1 0x0AC40A..0x0AC429, state
void CampaignActor::f_0AC40A() {
    anim(0xAE668U, 0x100U);
    w8(lng(0x7AU) + 0x5EU, 0xFFU);
    set(0xAC42AU);
    f_0AC42A();
}

// P1 0x0AC42A..0x0AC489, state
void CampaignActor::f_0AC42A() {
    f_0ADF6A();
    if (f_0AD4D8()) set(0xAC48AU);
    f_0ADA70();
    collide_surface();
    f_0ADB5E();
    tick();
    if (f_0ADF40(u16(6U))) set(0xAC4E4U);
    if (word(0x82U) != 0U) {
        word(0x82U, word(0x82U) - 1U);
    } else {
        set(0xAC554U);
    }
    if (!f_0ADF9A()) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABDCEU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC48A..0x0AC4B5, state
void CampaignActor::f_0AC48A() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    const auto d0 = u16(byte(0x94U));
    const auto v = u16(d0 + d0);
    anim(r32(s16(v + v) + 0xAEC8EU), 0x100U);
    set(0xAC4B6U);
    f_0AC4B6();
}

// P1 0x0AC4B6..0x0AC4E3, state
void CampaignActor::f_0AC4B6() {
    f_0ADF6A();
    collide_surface();
    if (tick()) set(0xAC3FEU);
    if (!f_0ADF9A()) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABDCEU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC4E4..0x0AC501, state
void CampaignActor::f_0AC4E4() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    anim(0xAE668U, 0x100U);
    set(0xAC502U);
    f_0AC502();
}

// P1 0x0AC502..0x0AC553, state
void CampaignActor::f_0AC502() {
    f_0ADF6A();
    f_0AD4D8();
    collide_surface();
    f_0ADB5E();
    tick();
    if (!f_0ADF40(u16(6U))) set(0xAC40AU);
    if (word(0x82U) != 0U) {
        word(0x82U, word(0x82U) - 1U);
    } else {
        set(0xAC554U);
    }
    if (!f_0ADF9A()) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABDCEU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC554..0x0AC571, state
void CampaignActor::f_0AC554() {
    if (!f_0AD92E()) {
        anim(0xAE668U, 0x100U);
        set(0xAC572U);
        f_0AC572();
        return;
    }
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    const auto d0 = u16(byte(0x94U));
    const auto v = u16(d0 + d0);
    anim(r32(s16(v + v) + 0xAEC8EU), 0x100U);
    set(0xAC5C8U);
    f_0AC5C8();
}

// P1 0x0AC572..0x0AC59B, state
void CampaignActor::f_0AC572() {
    f_0ADA70();
    collide_surface();
    f_0ADB5E();
    tick();
    if (!f_0ADF40(u16(4U))) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xAC602U);
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC5C8..0x0AC601, state
void CampaignActor::f_0AC5C8() {
    f_0ADF6A();
    collide_surface();
    if (tick()) {
        byte(0x94U) = 3U;
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        set(0xAC554U);
    }
    if (!f_0ADF9A()) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABDCEU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC602..0x0AC62D, state
void CampaignActor::f_0AC602() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    const auto d0 = u16(byte(0x94U));
    const auto v = u16(d0 + d0);
    anim(r32(s16(v + v) + 0xAED2CU), 0x100U);
    set(0xAC62EU);
    f_0AC62E();
}

// P1 0x0AC62E..0x0AC661, state
void CampaignActor::f_0AC62E() {
    f_0ADF6A();
    collide_surface();
    if (tick()) {
        byte(0x13U) &= 0xFEU;
        set(0xAC662U);
    }
    if (!f_0ADF9A()) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xABDCEU);
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC662..0x0AC6B5, state
void CampaignActor::f_0AC662() {
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    byte(0x96U) = u8(difficulty(0xF8032U));
    byte(0x95U) = u8(difficulty(0xF80C8U));
    byte(0x92U) = byte(0x95U);
    byte(0x97U) = u8(difficulty(0xF7F6CU));
    byte(0x98U) = u8(difficulty(0xF7FAEU));
    set(0xAC6B6U);
    f_0AC6B6();
}

// P1 0x0AC6B6..0x0AC753, state
void CampaignActor::f_0AC6B6() {
    if (byte(0x98U) != 0U) {
        byte(0x98U) = u8(byte(0x98U) - 1U);
    } else {
        if (byte(0x95U) != 0U) {
            byte(0x95U) = u8(byte(0x95U) - 1U);
        } else {
            byte(0x95U) = u8(difficulty(0xF80C8U));
            w8(u32(spawn(0xABF1EU, 0x2CU).a0) + 0x5EU, 0U);
            word(0x7EU, 0xC0U);
            const auto v = u32(byte(0x96U));
            byte(0x96U) = u8(v - 1U);
            if (u8(v) == 1U) {
                byte(0x96U) = u8(difficulty(0xF8032U));
                byte(0x98U) = u8(difficulty(0xF7FAEU));
            }
        }
    }
    if (byte(0x97U) != 0U) {
        byte(0x97U) = u8(byte(0x97U) - 1U);
    } else {
        set(0xAC754U);
    }
    f_0ADF6A();
    collide_surface();
    tick();
    f_0AD270();
    if (gone) return;
}

// P1 0x0AC754..0x0AC77B, state
void CampaignActor::f_0AC754() {
    if (sword(0x76U) > 0xA0) {
        word(0x76U, 0x20U);
    } else {
        word(0x76U, 0x120U);
    }
    const auto v = u32(word(0x6CU));
    if (u16(v) > 0x13U) {
        fail("trap");
        return;
    }
    word(0x78U, v * 0x10U + 0x100U);
    byte(0x94U) = 7U;
    anim(0xAE694U, 0x100U);
    w8(lng(0x7AU) + 0x5EU, 0U);
    word(0x74U, u16(difficulty(0xF81B2U)));
    byte(0xA0U) = 0U;
    word(0x8EU, 0U);
    set(0xAC7D6U);
    f_0AC7D6();
}

// P1 0x0AC7D6..0x0AC883, state
void CampaignActor::f_0AC7D6() {
    f_0AE06A(u16(0xEU));
    collide_surface();
    f_0ADBEC();
    tick();
    if (byte(0x98U) != 0U) {
        byte(0x98U) = u8(byte(0x98U) - 1U);
    } else {
        if (byte(0x95U) != 0U) {
            byte(0x95U) = u8(byte(0x95U) - 1U);
        } else {
            byte(0x95U) = u8(difficulty(0xF80C8U));
            word(0x7EU, (byte(0x94U) << 3) + 0xA0U);
            w8(u32(spawn(0xABF1EU, 0x2CU).a0) + 0x5EU, 0U);
            const auto v = u32(byte(0x96U));
            byte(0x96U) = u8(v - 1U);
            if (u8(v) == 1U) {
                byte(0x96U) = u8(difficulty(0xF8032U));
                byte(0x98U) = u8(difficulty(0xF7FAEU));
            }
        }
    }
    byte(0x94U) = u8(byte(0x94U) + 3U);
    if (!f_0ADF40(u16(6U))) {
        f_0AD270();
        if (gone) return;
        return;
    }
    set(0xAC3D4U);
    f_0AD270();
    if (gone) return;
}

// P1 0x0ACDF2..0x0ACDFB, state
void CampaignActor::f_0ACDF2() {
    byte(0x5AU) = 0xFFU;
    byte(0x5EU) = 0U;
    f_0ACDFC();
}

// P1 0x0AD270..0x0AD293, routine
void CampaignActor::f_0AD270() {
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_0AD342();
        if (gone) return;
        return;
    }
    set(0xACDF2U);
    f_0AD342();
    if (gone) return;
}

// P1 0x0AD342..0x0AD35F, routine
void CampaignActor::f_0AD342() {
    if (!offscreen(0xAE4C8U)) return;
    byte(0x5FU) = 0xFFU;
    leave();
}

// P1 0x0AD3F0..0x0AD3FD, routine
void CampaignActor::f_0AD3F0() {
    const auto v = u32(word(0x6CU));
    if (u16(v) > 0x13U) {
        fail("trap");
        return;
    }
    word(0x78U, v * 0x10U + 0x100U);
    word(0x76U, 0xA0U);
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) {
        lng(0x7AU, a0);
        return;
    }
    word(0x76U, r16(a0 + 0x3CU));
    lng(0x7AU, a0);
}

// P1 0x0AD438..0x0AD445, routine
void CampaignActor::f_0AD438() {
    const auto v = u32(word(0x6CU));
    if (u16(v) > 0x13U) {
        fail("trap");
        return;
    }
    word(0x78U, v * 0x10U + 0x100U);
    if (byte(0x99U) != 0U) return;
    if (!f_0032BC(lng(0x7AU)).carry) lng(0x7AU, f_003400().a0);
    if (f_0ADD7E()) word(0x76U, r16(lng(0x7AU) + 0x3CU));
    if (sword(0x3CU) < 0x18) {
        word(0x76U, r16(lng(0x7AU) + 0x3CU));
        word(0x7EU, 0xC0U);
        byte(0x99U) = 0xFFU;
    }
    if (sword(0x3CU) <= 0x128) return;
    word(0x76U, r16(lng(0x7AU) + 0x3CU));
    word(0x7EU, 0xC0U);
    byte(0x99U) = 0xFFU;
}

// P1 0x0AD4D8..0x0AD4E5, routine
bool CampaignActor::f_0AD4D8() {
    const auto v = u32(word(0x6CU));
    if (u16(v) > 0x13U) {
        fail("trap");
        return {};
    }
    word(0x78U, v * 0x10U + 0x100U);
    const auto got = f_003360();
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) return false;
    if (d0 != 3U) {
        if (d0 != 1U) {
            if (f_0033A2(0U, 0U, 0x10153CU, 0xAD82EU).carry) return false;
            return f_0AD836(0x10153CU);
        }
        if (f_0033A2(0U, 0U, 0x101494U, 0xAD82EU).carry) return false;
        return f_0AD836(0x101494U);
    }
    if (!f_0033A2(0U, 0U, 0x101494U, 0xAD82EU).carry) {
        const auto v_5 = u16(r16(0x1014D0U) - r16(0x101578U));
        if (s16(v_5) >= 0) {
            const u16 d0_8 = bit(0x13U, 0U) ? u16(r16(0x1014D0U) + 0x30U) : u16(r16(0x1014D0U) - 0x30U);
            const u16 d0_9 = s16(d0_8) >= 0x20 ? d0_8 : u16(r16(0x1014D0U) + 0x30U);
            const auto v_6 = u16(r16(0x1014D0U) + 0x30U);
            const u16 d0_10 = s16(v_5) >= 0x60 ? (s16(d0_9) <= 0x120 ? d0_9 : u16(r16(0x1014D0U) - 0x30U)) : (s16(v_6) <= 0x120 ? v_6 : u16(r16(0x101578U) - 0x30U));
            word(0x76U, d0_10);
            if (bit(0x13U, 0U)) {
                if (s16(d0_10) >= sword(0x3CU)) return false;
                return true;
            }
            if (s16(d0_10) <= sword(0x3CU)) return false;
            return true;
        }
        const u16 d0_11 = bit(0x13U, 0U) ? u16(r16(0x1014D0U) + 0x30U) : u16(r16(0x1014D0U) - 0x30U);
        const u16 d0_12 = s16(d0_11) >= 0x20 ? d0_11 : u16(r16(0x1014D0U) + 0x30U);
        const auto v_7 = u16(r16(0x1014D0U) - 0x30U);
        const u16 d0_13 = s16(0U - v_5) >= 0x60 ? (s16(d0_12) <= 0x120 ? d0_12 : u16(r16(0x1014D0U) - 0x30U)) : (s16(v_7) >= 0x20 ? v_7 : u16(r16(0x101578U) + 0x30U));
        word(0x76U, d0_13);
        if (bit(0x13U, 0U)) {
            if (s16(d0_13) >= sword(0x3CU)) return false;
            return true;
        }
        if (s16(d0_13) <= sword(0x3CU)) return false;
        return true;
    }
    if (f_0033A2(0U, 0U, 0x10153CU, 0xAD82EU).carry) return false;
    const auto v_2 = u16(r16(0x101578U) - r16(0x1014D0U));
    if (s16(v_2) >= 0) {
        const u16 d0_2 = bit(0x13U, 0U) ? u16(r16(0x101578U) + 0x30U) : u16(r16(0x101578U) - 0x30U);
        const u16 d0_3 = s16(d0_2) >= 0x20 ? d0_2 : u16(r16(0x101578U) + 0x30U);
        const auto v_3 = u16(r16(0x101578U) + 0x30U);
        const u16 d0_4 = s16(v_2) >= 0x60 ? (s16(d0_3) <= 0x120 ? d0_3 : u16(r16(0x101578U) - 0x30U)) : (s16(v_3) <= 0x120 ? v_3 : u16(r16(0x1014D0U) - 0x30U));
        word(0x76U, d0_4);
        if (bit(0x13U, 0U)) {
            if (s16(d0_4) >= sword(0x3CU)) return false;
            return true;
        }
        if (s16(d0_4) <= sword(0x3CU)) return false;
        return true;
    }
    const u16 d0_5 = bit(0x13U, 0U) ? u16(r16(0x101578U) + 0x30U) : u16(r16(0x101578U) - 0x30U);
    const u16 d0_6 = s16(d0_5) >= 0x20 ? d0_5 : u16(r16(0x101578U) + 0x30U);
    const auto v_4 = u16(r16(0x101578U) - 0x30U);
    const u16 d0_7 = s16(0U - v_2) >= 0x60 ? (s16(d0_6) <= 0x120 ? d0_6 : u16(r16(0x101578U) - 0x30U)) : (s16(v_4) >= 0x20 ? v_4 : u16(r16(0x1014D0U) + 0x30U));
    word(0x76U, d0_7);
    if (bit(0x13U, 0U)) {
        if (s16(d0_7) >= sword(0x3CU)) return false;
        return true;
    }
    if (s16(d0_7) <= sword(0x3CU)) return false;
    return true;
}

// P1 0x0AD836..0x0AD8F5, routine
bool CampaignActor::f_0AD836(u32 a0) {
    u16 d1{};
    if (bit(0x13U, 0U)) {
        const auto v = r16(a0 + 0x3CU);
        if (s16(v) <= sword(0x3CU)) {
            word(0x76U, v + 0x50U);
            d1 = u16(0U);
        } else {
            word(0x76U, v - 0x50U);
            d1 = u16(0xFFFFU);
        }
    } else {
        const auto v_2 = r16(a0 + 0x3CU);
        u16 d1_2{};
        if (s16(v_2) >= sword(0x3CU)) {
            word(0x76U, v_2 - 0x50U);
            d1_2 = u16(0U);
        } else {
            word(0x76U, v_2 + 0x50U);
            d1_2 = u16(0xFFFFU);
        }
        d1 = d1_2;
    }
    if (sword(0x76U) < 0x20) {
        word(0x76U, r16(a0 + 0x3CU) + 0x50U);
        return d1 != 0U ? false : true;
    }
    if (sword(0x76U) <= 0x120) return d1 != 0U ? true : false;
    word(0x76U, r16(a0 + 0x3CU) - 0x50U);
    return d1 != 0U ? false : true;
}

// P1 0x0AD92E..0x0AD93B, routine
bool CampaignActor::f_0AD92E() {
    const auto v = u32(word(0x6CU));
    if (u16(v) > 0x13U) {
        fail("trap");
        return {};
    }
    word(0x78U, v * 0x10U + 0x100U);
    const auto got = f_003360();
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) {
        word(0x76U, 0x20U);
        return sword(0x76U) >= sword(0x3CU) ? (!bit(0x13U, 0U) ? true : false) : (!bit(0x13U, 0U) ? false : true);
    }
    if (d0 != 3U) {
        if (d0 != 1U) {
            if (s16(r16(0x101578U)) < 0xA0) {
                word(0x76U, 0x120U);
                return sword(0x76U) >= sword(0x3CU) ? (!bit(0x13U, 0U) ? true : false) : (!bit(0x13U, 0U) ? false : true);
            }
            word(0x76U, 0x20U);
            return sword(0x76U) >= sword(0x3CU) ? (!bit(0x13U, 0U) ? true : false) : (!bit(0x13U, 0U) ? false : true);
        }
        if (s16(r16(0x1014D0U)) < 0xA0) {
            word(0x76U, 0x120U);
        } else {
            word(0x76U, 0x20U);
        }
        return sword(0x76U) >= sword(0x3CU) ? (!bit(0x13U, 0U) ? true : false) : (!bit(0x13U, 0U) ? false : true);
    }
    const auto v_2 = u16(r16(0x1014D0U) - 0xA0U);
    const auto flag = s16(v_2) >= 0;
    const auto v_3 = u16(r16(0x101578U) - 0xA0U);
    const auto flag_2 = s16(v_3) >= 0;
    const auto d2 = u8(flag ? 0U : 1U);
    const u8 d2_2 = flag_2 ? d2 : u8(d2 | 2U);
    if (s16(flag ? v_2 : 0U - v_2) < s16(flag_2 ? v_3 : 0U - v_3)) {
        if ((d2_2 & 2U) != 0U) {
            word(0x76U, 0x120U);
        } else {
            word(0x76U, 0x20U);
        }
    } else {
        if ((d2_2 & 1U) != 0U) {
            word(0x76U, 0x120U);
        } else {
            word(0x76U, 0x20U);
        }
    }
    return sword(0x76U) >= sword(0x3CU) ? (!bit(0x13U, 0U) ? true : false) : (!bit(0x13U, 0U) ? false : true);
}

// P1 0x0ADAEA..0x0ADB5D, routine
void CampaignActor::f_0ADAEA() {
    const auto d0 = u8(heading(u16(s16(word(0x76U) - word(0x3CU)) >> 1), u16(s16(word(0x78U) - word(0x40U)) >> 1)));
    const auto v = u8(word(0x72U) & 0x1FU);
    word(0x80U, u8(d0 + (!bit(0x13U, 0U) ? v : 0U - v)));
    const u16 d0_2 = f_00371C(word(0x3CU), word(0x40U), word(0x76U), word(0x78U));
    const auto got = polar((u32(d0_2) << 16) >> 4, u8(word(0x80U)));
    const auto d0_3 = u32(got.x);
    const auto d1 = u32(got.y);
    const auto v_2 = lng(0x30U);
    lng(0x34U, lng(0x34U) + (s32(d1 - lng(0x34U)) >> 4));
    lng(0x30U, lng(0x30U) + (s32(d0_3 - v_2) >> 3));
}

// P1 0x0ADBEC..0x0ADD1D, routine
void CampaignActor::f_0ADBEC() {
    byte(0x94U) = u8(byte(0x94U) - 3U);
    const auto d0 = lng(0x30U);
    const auto v = u32(byte(0x94U));
    const u32 v_2 = s32(d0) >= -0x10000 ? (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? (s32(d0) >= 0x10000 ? 8U : 7U) : 6U) : 5U) : 4U) : 3U) : 2U) : 1U) : 0U;
    bool carry{};
    if ((s32(d0) >= -0x10000 ? (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? (s32(d0) >= 0x10000 ? 8U : 7U) : 6U) : 5U) : 4U) : 3U) : 2U) : 1U) : 0U) <= u8(v)) {
        carry = (s32(d0) >= -0x10000 ? (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? (s32(d0) >= 0x10000 ? 8U : 7U) : 6U) : 5U) : 4U) : 3U) : 2U) : 1U) : 0U) < u8(v);
    } else if (byte(0x99U) != 0U) {
        const auto v_3 = byte(0x94U);
        byte(0x94U) = u8(v_3 + 1U);
        carry = carries<8>(v_3, 1U);
    } else {
        const auto v_4 = u8(r8((word(0x7EU) >> 4) + 0xAE41AU) - 3U);
        bool carry_2{};
        if (s8(v_4) >= 4) {
            const auto v_5 = byte(0x94U);
            byte(0x94U) = u8(v_5 + 1U);
            carry_2 = carries<8>(v_5, 1U);
        } else {
            const auto v_6 = u32(byte(0x94U));
            bool carry_3{};
            if (s8(v_4) >= s8(v_6)) {
                carry_3 = v_4 < u8(v_6);
            } else {
                const auto v_7 = byte(0x94U);
                byte(0x94U) = u8(v_7 + 1U);
                carry_3 = carries<8>(v_7, 1U);
            }
            carry_2 = carry_3;
        }
        carry = carry_2;
    }
    if (carry) {
        if (byte(0x99U) != 0U) {
            byte(0x94U) = u8(byte(0x94U) - 1U);
        } else {
            const auto v_8 = u8(r8((word(0x7EU) >> 4) + 0xAE41AU) - 3U);
            if (s8(v_8) <= 4) {
                byte(0x94U) = u8(byte(0x94U) - 1U);
            } else {
                if (s8(v_8) > s8(byte(0x94U))) byte(0x94U) = u8(byte(0x94U) - 1U);
            }
        }
    }
    if (s8(byte(0x94U)) < 5) {
        byte(0x13U) &= 0xFEU;
        return;
    }
    byte(0x13U) |= 1U;
}

// P1 0x0ADD7E..0x0ADE6D, routine
bool CampaignActor::f_0ADD7E() {
    const auto a0 = lng(0x7AU);
    const auto kept = r32(a0 + 0x40U);
    w16(a0 + 0x40U, r16(a0 + 0x40U) + 0x10U);
    const u16 d0 = f_003594(a0);
    w32(a0 + 0x40U, kept);
    const auto a1 = r32(s16(word(0x6EU) << 2) + 0xAE388U);
    auto d1 = u16(0U);
    while (ok) {
        if (s16(d0) < s16(r16(a1 + s16(d1)))) break;
        if (r16(a1 + s16(d1 + 4U)) == 0xFFFFU) {
            fail("trap");
            return {};
        }
        d1 = u16(d1 + 4U);
    }
    const auto d5 = u8(r16(a1 + 2U + s16(d1)) == 0U ? 0U : 1U);
    const auto v = r16(a1 + s16(d1));
    const u8 d5_2 = r16(a1 + 2U + s16(d1 - 4U)) == 0U ? d5 : u8(d5 | 2U);
    const auto v_2 = r16(a1 + s16(d1 - 4U));
    if (d5_2 == 0U) {
        const auto v_3 = u16(v_2 - d0);
        const auto v_4 = u16(v - d0);
        const u16 d1_2 = s16(s16(v_3) >= 0 ? v_3 : 0U - v_3) > s16(s16(v_4) >= 0 ? v_4 : 0U - v_4) ? v : v_2;
        if (s16(d1_2) >= 0x80) {
            word(0x7EU, d1_2);
        } else {
            word(0x7EU, u8(0U - d1_2));
        }
        if (s16(d1_2) >= 0x80) {
            const auto v_5 = u16(d1_2 - d0);
            if (s16(v_5) < 0) {
                word(0x76U, word(0x3CU) + (0U - v_5));
                return false;
            }
            word(0x76U, word(0x3CU) - v_5);
            return false;
        }
        const auto v_6 = u16(d1_2 - d0);
        if (s16(v_6) >= 0) {
            word(0x76U, word(0x3CU) + v_6);
        } else {
            word(0x76U, word(0x3CU) - (0U - v_6));
        }
        return false;
    }
    if (d5_2 == 3U) {
        word(0x7EU, 0xFFFFU);
        return true;
    }
    const u16 d1_3 = (d5_2 & 2U) == 0U ? v_2 : v;
    if (s16(d1_3) >= 0x80) {
        word(0x7EU, d1_3);
    } else {
        word(0x7EU, u8(0U - d1_3));
    }
    if (s16(d1_3) >= 0x80) {
        const auto v_7 = u16(d1_3 - d0);
        if (s16(v_7) < 0) {
            word(0x76U, word(0x3CU) + (0U - v_7));
            return false;
        }
        word(0x76U, word(0x3CU) - v_7);
        return false;
    }
    const auto v_8 = u16(d1_3 - d0);
    if (s16(v_8) >= 0) {
        word(0x76U, word(0x3CU) + v_8);
    } else {
        word(0x76U, word(0x3CU) - (0U - v_8));
    }
    return false;
}

// P1 0x0ADF40..0x0ADF69, routine
bool CampaignActor::f_0ADF40(u16 d0) {
    return s16(f_00371C(word(0x3CU), u16(0U), word(0x76U), u16(0U))) > s16(d0) ? false : true;
}

// P1 0x0ADF6A..0x0ADF89, routine
void CampaignActor::f_0ADF6A() {
    word(0x80U, word(0x80U) - 4U);
    word(0x80U, u8(word(0x80U)));
    lng(0x34U, u32(polar(0x4000U, u8(word(0x80U))).y));
}

// P1 0x0ADF9A..0x0ADFC5, routine
bool CampaignActor::f_0ADF9A() {
    bool carry{};
    if (word(0x84U) == 0U) {
        carry = false;
    } else {
        const auto v = u32(word(0x84U));
        word(0x84U, v - 1U);
        bool carry_2{};
        if (u16(v) != 1U) {
            carry_2 = false;
        } else {
            word(0x84U, 1U);
            carry_2 = true;
        }
        carry = carry_2;
    }
    return carry;
}

// P1 0x0AE06A..0x0AE07D, routine
void CampaignActor::f_0AE06A(u16 d0) {
    const auto v = word(0x76U);
    const auto v_2 = u32(word(0x6CU));
    if (u16(v_2) > 0x13U) {
        fail("trap");
        return;
    }
    const u16 d0_2 = f_00371C(v, u16(v_2 * 0x10U + 0x100U), word(0x3CU), word(0x40U));
    if (s32(u32(d0_2) << 16) <= s32(u32(word(0x8EU)) << 8)) {
        lng(0x30U, 0U);
        lng(0x30U, 0U);
        const u32 d0_5 = u32(word(0x76U)) << 16;
        lng(0x3CU, d0_5);
        lng(0x40U, u32(word(0x78U)) << 16);
        word(0x8EU, 0U);
        return;
    }
    word(0x8EU, word(0x8EU) + d0);
    const auto v_3 = word(0x74U);
    if (s16(v_3) < sword(0x8EU)) word(0x8EU, v_3);
    const auto d0_3 = u8(heading(u16(word(0x76U) - word(0x3CU)), u16(word(0x78U) - word(0x40U))));
    byte(0xA2U) = d0_3;
    const auto got = polar(u32(word(0x8EU)) << 8, d0_3);
    const auto d0_4 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_4);
    lng(0x34U, d1);
}

// P1 0x0BB250..0x0BB25D, routine
void CampaignActor::f_0BB250() {
    word(0x64U, 0x8600U);
    word(0x1EU, 0x8600U);
}

// P1 0x0BB25E..0x0BB2ED, routine
bool CampaignActor::f_0BB25E() {
    byte(0x79U) = f_0BB2EE(u8(0U));
    byte(0x7AU) = f_0BB2EE(u8(1U));
    const auto d0 = u8(byte(0x79U) == 0U ? 0U : 1U);
    const auto v = u8(byte(0x79U) + byte(0x7AU));
    const auto d1 = u8((byte(0x7AU) == 0U ? d0 : u8(d0 + 1U)) != 2U ? u32(v) : u32(v >> 1));
    if (byte(0x78U) == 0U && d1 > 3U) {
        byte(0x78U) = 5U;
        return false;
    }
    if (byte(0x78U) != 0U && d1 == 0U) {
        byte(0x78U) = 0U;
        return true;
    }
    const auto v_2 = u32(byte(0x78U));
    if (d1 == u8(v_2)) return false;
    if (d1 <= u8(v_2)) {
        byte(0x78U) = u8(byte(0x78U) - 1U);
        return false;
    }
    byte(0x78U) = u8(byte(0x78U) + 1U);
    return false;
}

// P1 0x0BB2EE..0x0BB375, routine
u8 CampaignActor::f_0BB2EE(u8 d0) {
    u32 a0{};
    bool carry{};
    bool carry_2{};
    u16 v{};
    u16 d0_2{};
    u16 v_2{};
    u32 a1{};
    u8 d7{};
    const auto got = f_0032A8(d0);
    a0 = got.a0;
    carry = got.carry;
    if (carry) {
        carry_2 = f_0032A0(a0);
        v = u16(peek16(a0 + 0x40U) - word(0x40U));
        if (!carry_2 && s16(v) >= 0 && v <= r16(s16(word(0x6CU) << 1) + 0xBB244U)) {
            d0_2 = u16((r32(a0 + 0x3CU) - lng(0x3CU)) >> 16);
            v_2 = u16(word(0x6CU) << 3);
            a1 = r32(s16(s16(v) < 0x2C ? v_2 : v_2 + 4U) + 0xBB1FCU);
            if (s16(d0_2) < s16(r16(a1))) {
                d7 = u8(0U);
                goto at_0BB374;
            }
            if (s16(d0_2) < s16(r16(a1 + 2U))) {
                d7 = u8(1U);
                goto at_0BB374;
            }
            if (s16(d0_2) < s16(r16(a1 + 4U))) {
                d7 = u8(2U);
                goto at_0BB374;
            }
            if (s16(d0_2) < s16(r16(a1 + 6U))) {
                d7 = u8(3U);
                goto at_0BB374;
            }
            if (s16(d0_2) < s16(r16(a1 + 8U))) {
                d7 = u8(4U);
                goto at_0BB374;
            }
            if (s16(d0_2) < s16(r16(a1 + 0xAU))) {
                d7 = u8(5U);
                goto at_0BB374;
            }
        }
    }
    d7 = u8(0U);
at_0BB374:
    return d7;
}

// P1 0x0BB376..0x0BB38F, animation callback
void CampaignActor::f_0BB376() {
    f_05E520(u16(0U), u16(8U), word(0x70U), u16(0U), u8(0U));
}

// P1 0x0BB390..0x0BB423, animation callback
void CampaignActor::f_0BB390() {
    const auto v = u32(word(0x6EU));
    auto zero = u16(v) == 0U;
    auto d7 = u16(v);
    while (ok) {
        if (zero) break;
        const auto d0 = u16(random(0x31U));
        const auto d0_2 = u16(rng());
        const auto d5 = u16(s16(d0_2) < 0 ? 4U : 8U);
        const u32 a0 = f_05E4C6(u16(d0 - 0x18U), u16(8U), word(0x70U), u16(0U), u8(0U), d5);
        w32(a0 + 0x34U, (u32(s16(u16(random(0x400U)))) << 8) + 0x50000U);
        const auto d0_3 = u16(random(0x200U));
        const u32 d0_4 = u32(s16(d0_3)) << 8;
        w32(a0 + 0x30U, d5 != 8U ? d0_4 : 0U - d0_4);
        zero = d7 == 1U;
        d7 = u16(d7 - 1U);
    }
}

// P1 0x0BB424..0x0BB483, routine
void CampaignActor::f_0BB424() {
    terrain_slot(r32(s16(word(0x6CU) << 2) + 0xBB178U), 0U, u16(byte(0x78U) != 5U ? (byte(0x78U) != 3U ? (byte(0x78U) != 2U || word(0x6CU) != 5U ? (byte(0x78U) != 1U ? 0U : 0xFFFEU) : 0xFFFFU) : 0xFFFEU) : 0xFFFEU));
}

// P1 0x0BB484..0x0BB4A1, routine
void CampaignActor::f_0BB484() {
    terrain_slot(r32(s16(word(0x6CU) << 2) + 0xBB190U), 0U, 0U);
}

// P1 0x0BB4C6..0x0BB52F, state
void CampaignActor::f_0BB4C6() {
    const auto v = word(0x6CU);
    palette(r16(s16(v + v) + 0xBB154U), 0U);
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xB9F54U), 0x100U);
    lng(0x50U, r32(s16(word(0x6CU) << 2) + 0xBB1A8U));
    snap_to_floor();
    word(0x4EU, 0x64U);
    byte(0x78U) = 0U;
    f_0BB250();
    set(0xBB530U);
    f_0BB552();
}

// P1 0x0BB530..0x0BB551, state
void CampaignActor::f_0BB530() {
    if (!f_0BB25E()) {
        f_0BB552();
        return;
    }
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xBA560U), 0x100U);
    f_0BB552();
}

// P1 0x0BB552..0x0BB783, routine
void CampaignActor::f_0BB552() {
    u32 v{};
    u16 v_2{};
    u16 v_3{};
    u16 v_4{};
    u16 v_5{};
    u16 v_6{};
    u32 a0{};
    bool carry{};
    u32 a0_2{};
    bool carry_2{};
    u32 a0_3{};
    bool carry_3{};
    u32 a0_4{};
    bool carry_4{};
    u32 a0_5{};
    bool carry_5{};
    u32 a0_6{};
    bool carry_6{};
    u32 a0_7{};
    bool carry_7{};
    u32 a0_8{};
    bool carry_8{};
    u32 a0_9{};
    bool carry_9{};
    u16 v_7{};
    u16 v_8{};
    refresh();
    if (!bit(0x14U, 7U)) {
        if (hurt()) {
            v = u32(byte(0x58U));
            byte(0x58U) = 0U;
            if (u8(v) == 5U) goto at_0BB5E0;
            v_2 = word(0x6CU);
            if (s8(byte(0x59U)) < 0) {
                v_3 = u16(v_2 + v_2);
                anim(r32(s16(v_3 + v_3) + 0xBA41CU), 0x100U);
            } else {
                v_4 = u16(v_2 + v_2);
                anim(r32(s16(v_4 + v_4) + 0xBA434U), 0x100U);
            }
        }
        if (tick()) {
            v_5 = word(0x6CU);
            v_6 = u16(v_5 + v_5);
            anim(r32(s16(v_6 + v_6) + 0xB9F54U), 0x100U);
        }
        if (!offscreen(r32(s16(word(0x6CU) << 2) + 0xBB160U))) {
            f_0BB424();
            return;
        }
        leave();
        return;
    }
at_0BB5E0:
    if (word(0x6CU) >= 3U) {
        const auto got = spawn(0xBB888U, 0x1DU);
        a0 = u32(got.a0);
        carry = got.made;
        if (carry) inherit(a0, 0xFFBCU, 0U);
        const auto got_2 = spawn(0xBB8AAU, 0x1DU);
        a0_2 = u32(got_2.a0);
        carry_2 = got_2.made;
        if (carry_2) inherit(a0_2, 0xFFDAU, 0xFFF6U);
        byte(0x13U) |= 1U;
        const auto got_3 = spawn(0xBB888U, 0x1DU);
        a0_3 = u32(got_3.a0);
        carry_3 = got_3.made;
        if (carry_3) inherit(a0_3, 0xFFCDU, 0U);
        const auto got_4 = spawn(0xBB8AAU, 0x1DU);
        a0_4 = u32(got_4.a0);
        carry_4 = got_4.made;
        if (carry_4) inherit(a0_4, 0xFFEBU, 0xFFF6U);
        byte(0x13U) &= 0xFEU;
    } else {
        const auto got_5 = spawn(0xBB888U, 0x1DU);
        a0_5 = u32(got_5.a0);
        carry_5 = got_5.made;
        if (carry_5) inherit(a0_5, 0xFFC4U, 0U);
        const auto got_6 = spawn(0xBB8AAU, 0x1DU);
        a0_6 = u32(got_6.a0);
        carry_6 = got_6.made;
        if (carry_6) inherit(a0_6, 0xFFE2U, 0xFFF6U);
        byte(0x13U) |= 1U;
        const auto got_7 = spawn(0xBB888U, 0x1DU);
        a0_7 = u32(got_7.a0);
        carry_7 = got_7.made;
        if (carry_7) inherit(a0_7, 0xFFC5U, 0U);
        const auto got_8 = spawn(0xBB8AAU, 0x1DU);
        a0_8 = u32(got_8.a0);
        carry_8 = got_8.made;
        if (carry_8) inherit(a0_8, 0xFFE3U, 0xFFF6U);
        byte(0x13U) &= 0xFEU;
    }
    const auto got_9 = spawn(0xBB8CCU, 0x1DU);
    a0_9 = u32(got_9.a0);
    carry_9 = got_9.made;
    if (carry_9) inherit(a0_9, 0U, 0U);
    v_7 = word(0x6CU);
    v_8 = u16(v_7 + v_7);
    anim(r32(s16(v_8 + v_8) + 0xBADDEU), 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    byte(0x78U) = 0U;
    set(0xBB784U);
    f_0BB784();
}

// P1 0x0BB784..0x0BB7A9, state
void CampaignActor::f_0BB784() {
    refresh();
    if (word(0x6CU) < 4U) f_0BB424();
    if (!tick()) return;
    set(0xBB7AAU);
}

// P1 0x0BB7AA..0x0BB7F3, state
void CampaignActor::f_0BB7AA() {
    if (word(0x6CU) >= 4U) {
        free_terrain_slot();
        sound(0x1021U);
        release_palettes();
        f_005096();
        return;
    }
    byte(0x13U) |= 0x20U;
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xBADF6U), 0x100U);
    word(0x64U, 0x1002U);
    word(0x1EU, 0x1002U);
    lng(0x34U, 0xF0000U);
    word(0x2CU, word(0x2CU) + 8U);
    set(0xBB7F4U);
    f_0BB7F4();
}

// P1 0x0BB7F4..0x0BB859, state
void CampaignActor::f_0BB7F4() {
    collide_surface();
    if (s32(lng(0x34U)) < 0) {
        free_terrain_slot();
        lng(0x34U, lng(0x34U) - 0x5000U);
    } else {
        f_0BB484();
        lng(0x34U, lng(0x34U) - 0x14000U);
    }
    if (s32(lng(0x34U)) >= 0) {
        f_0BB860();
        return;
    }
    if (!bit(0x13U, 6U)) {
        f_0BB860();
        return;
    }
    const auto v = word(0x6CU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xBAE0EU), 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    set(0xBB85AU);
    f_0BB85A();
}

// P1 0x0BB85A..0x0BB85F, state
void CampaignActor::f_0BB85A() {
    refresh();
    f_0BB860();
}

// P1 0x0BB860..0x0BB887, routine
void CampaignActor::f_0BB860() {
    if (!tick()) return;
    free_terrain_slot();
    sound(0x1021U);
    release_palettes();
    f_005096();
}

// P1 0x0BB888..0x0BB8A9, state
void CampaignActor::f_0BB888() {
    palette(0x37CU, 0U);
    anim(0x803AU, 0x100U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    set(0xBB90EU);
    f_0BB90E();
}

// P1 0x0BB8AA..0x0BB8CB, state
void CampaignActor::f_0BB8AA() {
    palette(0x37CU, 0U);
    anim(0xB8E44U, 0x100U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    set(0xBB90EU);
    f_0BB90E();
}

// P1 0x0BB8CC..0x0BB90D, state
void CampaignActor::f_0BB8CC() {
    palette(0x113U, 0U);
    anim(0xBA578U, 0x100U);
    if (r16(lng(0xCU) + 0x6CU) >= 3U) word(0x28U, word(0x28U) - 8U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    set(0xBB90EU);
    f_0BB90E();
}

// P1 0x0BB90E..0x0BB925, state
void CampaignActor::f_0BB90E() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0BB926..0x0BB9E3, state
void CampaignActor::f_0BB926() {
    byte(0x13U) |= 0x20U;
    word(0x6CU, r16(lng(0xCU) + 0x6CU));
    const auto v = word(0x6CU);
    palette(r16(s16(v + v) + 0xBB154U), 0U);
    if (byte(0x7BU) != 0U) {
        word(0x64U, 0x1002U);
        word(0x1EU, 0x1002U);
    }
    const auto v_2 = word(0x6CU);
    if (byte(0x7BU) != 0U) {
        const auto v_3 = u16(v_2 + v_2);
        anim(r32(s16(v_3 + v_3) + 0xBAE3EU), 0x100U);
    } else {
        const auto v_4 = u16(v_2 + v_2);
        anim(r32(s16(v_4 + v_4) + 0xBAE26U), 0x100U);
    }
    const u32 d0 = byte(0x7BU) == 0U ? 0xC000U : 0x18000U;
    lng(0x30U, !bit(0x13U, 0U) ? d0 : 0U - d0);
    lng(0x34U, 0x50000U);
    const auto d0_2 = u16(random(0xC00U));
    lng(0x34U, lng(0x34U) + (u32(s16(d0_2)) << 4));
    word(0x76U, 0x3CU);
    set(0xBB9E4U);
    f_0BB9E4();
}

// P1 0x0BB9E4..0x0BBA47, state
void CampaignActor::f_0BB9E4() {
    const auto v = word(0x76U);
    word(0x76U, v - 1U);
    if (s16(v - 1U) < 0) {
        leave();
        return;
    }
    lng(0x72U, lng(0x34U));
    if (word(0x76U) >= 0x38U) {
        lng(0x34U, lng(0x34U) - 0x5000U);
        advance();
    } else {
        fall_surface();
    }
    if (!bit(0x13U, 6U)) {
        tick();
        return;
    }
    const auto d0 = lng(0x72U);
    const u32 d0_2 = s32(d0) >= 0 ? d0 : 0U - d0;
    lng(0x34U, u32(s32(d0_2 + d0_2 + d0_2) >> 2));
    byte(0x14U) |= 8U;
    tick();
}

// P1 0x0BBA48..0x0BBAC5, state
void CampaignActor::f_0BBA48() {
    byte(0x13U) |= 0x20U;
    word(0x6CU, r16(lng(0xCU) + 0x6CU));
    const auto v = word(0x6CU);
    palette(r16(s16(v + v) + 0xBB154U), 0U);
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xBAE56U), 0x100U);
    lng(0x30U, !bit(0x13U, 0U) ? 0x10000U : 0xFFFF0000U);
    lng(0x34U, 0x24000U);
    const auto d0 = u16(random(0xC00U));
    lng(0x34U, lng(0x34U) + (u32(s16(d0)) << 4));
    word(0x76U, 0x1EU);
    set(0xBBAC6U);
    f_0BBAC6();
}

// P1 0x0BBAC6..0x0BBB27, state
void CampaignActor::f_0BBAC6() {
    const auto v = word(0x76U);
    word(0x76U, v - 1U);
    if (s16(v - 1U) < 0) {
        leave();
        return;
    }
    lng(0x72U, lng(0x34U));
    fall_surface();
    if (!bit(0x13U, 6U)) {
        tick();
        return;
    }
    const auto d0 = lng(0x72U);
    const u32 d0_2 = s32(d0) >= 0 ? d0 : 0U - d0;
    lng(0x34U, u32(s32(d0_2 + d0_2 + d0_2) >> 2));
    byte(0x14U) |= 8U;
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xBAE6EU), 0x100U);
    tick();
}

// P1 0x0BBB28..0x0BBC07, animation callback
void CampaignActor::f_0BBB28() {
    const auto got = spawn(0xBB926U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0x10U, 8U);
    w8(a0 + 0x7BU, 0U);
    if (word(0x6CU) >= 4U) return;
    const auto got_2 = spawn(0xBB926U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0xFFF0U, 8U);
    w8(a0_2 + 0x7BU, 0U);
    w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) | 1U);
    if (word(0x6CU) != 1U && word(0x6CU) != 2U) return;
    const auto got_3 = spawn(0xBB926U, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 0x10U, 8U);
    w8(a0_3 + 0x7BU, 1U);
    const auto got_4 = spawn(0xBB926U, 0x1DU);
    const auto a0_4 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_4, 0xFFF0U, 8U);
    w8(a0_4 + 0x7BU, 1U);
    w8(a0_4 + 0x13U, r8(a0_4 + 0x13U) | 1U);
}

// P1 0x0BBC08..0x0BBC5B, animation callback
void CampaignActor::f_0BBC08() {
    const auto got = spawn(0xBBA48U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0x10U, 0U);
    const auto got_2 = spawn(0xBBA48U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) {
        w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) | 1U);
        return;
    }
    inherit(a0_2, 0xFFF0U, 0U);
    w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) | 1U);
}

// P1 0x0BBC5C..0x0BBC65, animation callback
void CampaignActor::f_0BBC5C() {
    emitter(0xBB102U);
}

// P1 0x0BC70A..0x0BC721, routine
void CampaignActor::f_0BC70A(u16 d0) {
    const auto a0 = lng(0xCU);
    word(0x1EU, d0 + r16(a0 + 0x1EU));
    word(0x64U, d0 + r16(a0 + 0x64U));
}

// P1 0x0BC722..0x0BC761, routine
void CampaignActor::f_0BC722() {
    palette(0x10FU, 0U);
    palette(0x116U, 0U);
    palette(0x115U, 0U);
    palette(0x110U, 0U);
    byte(0x12U) = byte(0x17U);
}

// P1 0x0BC762..0x0BC787, routine
void CampaignActor::f_0BC762() {
    if (lng(0x78U) != 0U) return;
    lng(0x78U, sword(0x8CU) < 3 ? 0xBC65AU : 0xBC678U);
    byte(0x96U) = 1U;
}

// P1 0x0BC788..0x0BC7D7, animation callback
void CampaignActor::f_0BC788() {
    lng(0x78U, 0U);
    release_palettes();
    palette(0x110U, 0U);
    palette(0x111U, 0U);
    palette(0x116U, 0U);
    palette(0x10FU, 0U);
    byte(0x12U) = byte(0x17U);
    byte(0x9DU) = 1U;
}

// P1 0x0BC7D8..0x0BC829, animation callback
void CampaignActor::f_0BC7D8() {
    release_palettes();
    palette(0x110U, 0U);
    palette(0x115U, 0U);
    palette(0x116U, 0U);
    palette(0x10FU, 0U);
    byte(0x12U) = byte(0x17U);
    byte(0x9EU) = 0U;
    byte(0x9DU) = 2U;
}

// P1 0x0BC82A..0x0BC87B, animation callback
void CampaignActor::f_0BC82A() {
    release_palettes();
    palette(0x116U, 0U);
    palette(0x115U, 0U);
    palette(0x10FU, 0U);
    palette(0x111U, 0U);
    byte(0x12U) = byte(0x17U);
    byte(0x9EU) = 0U;
    byte(0x9DU) = 4U;
}

// P1 0x0BC884..0x0BC8CF, routine
void CampaignActor::f_0BC884() {
    if (byte(0x9DU) == 4U) {
        byte(0x9EU) = u8(byte(0x9EU) + 1U);
        byte(0x12U) = r8(a + 0x17U + (byte(0x9EU) & 3U));
        return;
    }
    if (byte(0x9DU) != 2U) return;
    byte(0x9EU) = u8(byte(0x9EU) + 1U);
    const auto v = byte(0x9EU);
    u8 d0{};
    if (s8(v) >= 0) {
        d0 = v;
    } else {
        byte(0x9EU) = 0U;
        d0 = u8(0U);
    }
    const u32 v_2 = d0 & 3U;
    byte(0x12U) = r8(a + 0x17U + s16((v_2 & 0xFF00U) | r8(v_2 + 0xBC87CU)));
}

// P1 0x0BC8D0..0x0BC927, routine
void CampaignActor::f_0BC8D0() {
    if (word(0x8CU) >= 5U) return;
    if (byte(0x9DU) != 0U) return;
    if (lng(0x78U) == 0U) return;
    const auto v = u32(byte(0x96U));
    byte(0x96U) = u8(v - 1U);
    if (u8(v) != 1U) return;
    const auto a0 = lng(0x78U);
    const auto v_2 = r8(a0);
    if (s8(v_2) < 0) {
        lng(0x78U, 0U);
        byte(0x12U) = byte(0x17U);
        return;
    }
    byte(0x12U) = r8(a + 0x17U + ((v_2 - 1U) & 3U));
    byte(0x96U) = u8(r8(a0 + 1U) >> 1);
    lng(0x78U, a0 + 2U);
}

// P1 0x0BC928..0x0BC975, routine
void CampaignActor::f_0BC928() {
    if (word(0x8CU) >= 5U) return;
    const auto v = u32(word(0x88U));
    if (u16(v) < word(0x4EU)) return;
    word(0x88U, v - word(0x8AU));
    word(0x8CU, word(0x8CU) + 1U);
    const auto v_2 = word(0x8CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xBBFF0U), 0x100U);
    if (word(0x8CU) < 4U) return;
    word(0x88U, 0U);
}

// P1 0x0BC976..0x0BCA7F, routine
void CampaignActor::f_0BC976() {
    if (s8(byte(0x9BU)) < 0) return;
    if (bit(0x14U, 7U)) return;
    const auto v = u32(word(0x4EU));
    const auto v_2 = u32(word(0x8EU));
    word(0x8EU, v);
    if (u16(v_2) == u16(v)) return;
    if (sword(0x3CU) < 0x180) {
        const auto d0 = u16(difficulty(0xF9664U));
        u32 d0_2{};
        if (byte(0x9AU) != 1U) {
            d0_2 = u32(s16(d0)) << 8;
        } else {
            const auto d0_3 = u16(difficulty(0xF9676U));
            d0_2 = u32(s16(d0_3)) << 8;
        }
        u32 d0_4{};
        if (byte(0x9AU) != 7U) {
            d0_4 = d0_2;
        } else {
            const auto d0_5 = u16(difficulty(0xF9688U));
            d0_4 = u32(s16(d0_5)) << 8;
        }
        u32 d0_6{};
        if (byte(0x9AU) != 9U) {
            d0_6 = d0_4;
        } else {
            const auto d0_7 = u16(difficulty(0xF969AU));
            d0_6 = u32(s16(d0_7)) << 8;
        }
        u32 d0_8{};
        if (byte(0x9AU) != 0xAU) {
            d0_8 = d0_6;
        } else {
            const auto d0_9 = u16(difficulty(0xF96ACU));
            d0_8 = u32(s16(d0_9)) << 8;
        }
        u32 d0_10{};
        if (byte(0x9AU) != 0xBU) {
            d0_10 = d0_8;
        } else {
            const auto d0_11 = u16(difficulty(0xF96ACU));
            d0_10 = u32(s16(d0_11)) << 8;
        }
        u32 d0_12{};
        if (byte(0x9AU) != 0xEU) {
            d0_12 = d0_10;
        } else {
            const auto d0_13 = u16(difficulty(0xF96BEU));
            d0_12 = u32(s16(d0_13)) << 8;
        }
        lng(0x28U, lng(0x28U) + d0_12);
        byte(0x9AU) = 0U;
    } else {
        word(0x28U, word(0x28U) + 2U);
    }
    if (byte(0xA0U) != 0U) return;
    sound(0x107CU);
    byte(0xA0U) = 3U;
}

// P1 0x0BCA80..0x0BCB6B, state
void CampaignActor::f_0BCA80() {
    const auto v = word(0x6EU);
    word(0x6EU, v - 1U);
    if (s16(v - 1U) >= 0) {
        stand();
        return;
    }
    f_0BC722();
    anim(0xBBDBCU, 0x100U);
    word(0x64U, 5U);
    word(0x1EU, 5U);
    snap_to_floor();
    word(0x8CU, 0U);
    lng(0x78U, 0U);
    byte(0x99U) = 0U;
    byte(0x9DU) = 0U;
    byte(0x9FU) = 0U;
    byte(0xA0U) = 0U;
    spawn(0xBCC82U, 0x1DU);
    spawn(0xBCD3CU, 0x1DU);
    spawn(0xBCD44U, 0x1DU);
    word(0x4EU, u16(difficulty(0xF9610U)));
    word(0x8AU, divu(word(0x4EU) & 0x3FFFU, 5U));
    word(0x88U, word(0x4EU) - word(0x8AU));
    lng(0x70U, u32(s16(u16(difficulty(0xF9652U)))) << 8);
    lng(0x70U, 0U - lng(0x70U));
    lng(0x30U, lng(0x70U));
    lng(0x34U, 0U);
    lng(0x50U, 0xBBC66U);
    word(0x8EU, word(0x4EU));
    sound(0x1078U);
    set(0xBCB6CU);
    f_0BCB6C();
}

// P1 0x0BCB6C..0x0BCC6B, state
void CampaignActor::f_0BCB6C() {
    if (byte(0xA0U) != 0U) byte(0xA0U) = u8(byte(0xA0U) - 1U);
    if (hurt()) {
        f_0BC762();
        byte(0x9AU) = byte(0x58U);
        byte(0x9BU) = byte(0x59U);
        byte(0x58U) = 0U;
    }
    f_0BC8D0();
    f_0BC884();
    const auto v = u32(byte(0x9FU));
    if (u8(v) != 0U) {
        byte(0x12U) = u8(v);
        byte(0x9FU) = 0U;
    }
    if (word(0x8CU) < 5U) f_0BC976();
    f_0BC928();
    if (word(0x8CU) < 5U) terrain_slot(0xBBC72U, 0xFF88U, 0U);
    if (word(0x8CU) == 6U) lng(0x34U, lng(0x34U) - 0x5000U);
    advance();
    if (!tick()) {
        if (sword(0x3CU) >= -0x80) return;
        free_terrain_slot();
        f_090670();
        stop_sound(0x1078U);
        leave_with_children();
        return;
    }
    f_085E4A(u8(1U));
    sound(0x1034U);
    f_0BDA80();
    emitter(0xBC6B8U);
    byte(0x99U) = 0xFFU;
    f_05E520(u16(0xFFE0U), u16(0x58U), word(0x6CU), u16(0U), u8(0U));
    set(0xBCC6CU);
}

// P1 0x0BCC6C..0x0BCC81, state
void CampaignActor::f_0BCC6C() {
    f_085E4A(u8(0U));
    f_090670();
    leave();
}

// P1 0x0BCC82..0x0BCCAB, state
void CampaignActor::f_0BCC82() {
    f_003076(u16(0U), u16(0U));
    f_0BC722();
    f_0BC70A(u16(0x1EU));
    byte(0x9DU) = 0U;
    word(0x8CU, 0xFFFFU);
    set(0xBCCACU);
    f_0BCCAC();
}

// P1 0x0BCCAC..0x0BCD3B, state
void CampaignActor::f_0BCCAC() {
    if (r8(lng(0xCU) + 0x99U) != 0U) {
        leave();
        return;
    }
    const auto v = u32(r16(lng(0xCU) + 0x8CU));
    if (u16(v) != word(0x8CU)) {
        word(0x8CU, v);
        const auto v_2 = u16(v + v);
        anim(r32(s16(v_2 + v_2) + 0xBC00CU), 0x100U);
    }
    const auto v_3 = u32(r8(lng(0xCU) + 0x9DU));
    if (u8(v_3) != byte(0x9DU)) {
        const u32 v_4 = v_3 & 0xFU;
        if (u16(v_4) == 4U) f_0BC82A();
        if (u16(v_4) == 2U) f_0BC7D8();
        if (u16(v_4) == 1U) f_0BC788();
    }
    byte(0x12U) = r8(lng(0xCU) + 0x12U);
    refresh();
    tick();
}

// P1 0x0BCD3C..0x0BCD43, state
void CampaignActor::f_0BCD3C() {
    f_0BCD48(u16(0xFFB7U));
}

// P1 0x0BCD44..0x0BCD47, state
void CampaignActor::f_0BCD44() {
    f_0BCD48(u16(0x49U));
}

// P1 0x0BCD48..0x0BCD7B, routine
void CampaignActor::f_0BCD48(u16 d0) {
    f_003076(d0, u16(9U));
    f_0BC70A(u16(0xFFFFU));
    palette(0x112U, 0U);
    anim(0xBC028U, 0x100U);
    set(0xBCD7CU);
    f_0BCD7C();
}

// P1 0x0BCD7C..0x0BCD9D, state
void CampaignActor::f_0BCD7C() {
    if (r16(lng(0xCU) + 0x8CU) >= 6U) {
        leave();
        return;
    }
    refresh();
    tick();
}

// P1 0x0BCD9E..0x0BCDE1, state
void CampaignActor::f_0BCD9E() {
    f_003076(word(0x90U), word(0x92U));
    palette(0x10FU, 0U);
    f_0BC70A(u16(0x3CU));
    const auto v = word(0x94U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xBC34AU), 0x100U);
    set(0xBCDE2U);
    f_0BCDE2();
}

// P1 0x0BCDE2..0x0BCDF9, state
void CampaignActor::f_0BCDE2() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0BCDFA..0x0BCEED, animation callback
void CampaignActor::f_0BCDFA() {
    sound(0x1030U);
    const auto a0 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0 + 0x90U, 0xFF97U);
    w16(a0 + 0x92U, 0x30U);
    w16(a0 + 0x94U, 1U);
    const auto a0_2 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_2 + 0x90U, 0xFF97U);
    w16(a0_2 + 0x92U, 0x30U);
    w16(a0_2 + 0x94U, 2U);
    const auto a0_3 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_3 + 0x90U, 0xFF97U);
    w16(a0_3 + 0x92U, 0x30U);
    w16(a0_3 + 0x94U, 3U);
    const auto a0_4 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_4 + 0x90U, 0xFF97U);
    w16(a0_4 + 0x92U, 0x30U);
    w16(a0_4 + 0x94U, 4U);
    const auto a0_5 = u32(spawn(0x507EU, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 0xFFB8U, 0xEU);
    w16(a0_5 + 0x64U, 0x28U);
    w16(a0_5 + 0x1EU, 0x28U);
    const auto a0_6 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_6, 0xFFD7U, 0x43U);
    w16(a0_6 + 0x64U, 0x28U);
    w16(a0_6 + 0x1EU, 0x28U);
}

// P1 0x0BCEEE..0x0BD047, animation callback
void CampaignActor::f_0BCEEE() {
    sound(0x1030U);
    const auto a0 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0 + 0x90U, 0xFF97U);
    w16(a0 + 0x92U, 0x30U);
    w16(a0 + 0x94U, 0U);
    const auto a0_2 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_2 + 0x90U, 0xFFA7U);
    w16(a0_2 + 0x92U, 0x28U);
    w16(a0_2 + 0x94U, 7U);
    const auto a0_3 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_3 + 0x90U, 0xFFA8U);
    w16(a0_3 + 0x92U, 0x2BU);
    w16(a0_3 + 0x94U, 4U);
    const auto a0_4 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_4 + 0x90U, 0xFFC8U);
    w16(a0_4 + 0x92U, 0x40U);
    w16(a0_4 + 0x94U, 5U);
    const auto a0_5 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_5 + 0x90U, 0xFFC8U);
    w16(a0_5 + 0x92U, 0x33U);
    w16(a0_5 + 0x94U, 5U);
    const auto a0_6 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_6 + 0x90U, 0xFFE0U);
    w16(a0_6 + 0x92U, 0x30U);
    w16(a0_6 + 0x94U, 6U);
    const auto a0_7 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_7 + 0x90U, 0xFFEEU);
    w16(a0_7 + 0x92U, 0x30U);
    w16(a0_7 + 0x94U, 6U);
    const auto a0_8 = u32(spawn(0x507EU, 0x2CU, 0x1013ECU).a0);
    place(a0_8, 0xFFA0U, 0x46U);
    w16(a0_8 + 0x64U, 0x28U);
    w16(a0_8 + 0x1EU, 0x28U);
    const auto a0_9 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_9, 0xFFF7U, 0x4BU);
    w16(a0_9 + 0x64U, 0x28U);
    w16(a0_9 + 0x1EU, 0x28U);
}

// P1 0x0BD048..0x0BD149, animation callback
void CampaignActor::f_0BD048() {
    sound(0x1030U);
    const auto a0 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0 + 0x90U, 9U);
    w16(a0 + 0x92U, 0x40U);
    w16(a0 + 0x94U, 5U);
    const auto a0_2 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_2 + 0x90U, 9U);
    w16(a0_2 + 0x92U, 0x34U);
    w16(a0_2 + 0x94U, 5U);
    const auto a0_3 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_3 + 0x90U, 0x24U);
    w16(a0_3 + 0x92U, 0x40U);
    w16(a0_3 + 0x94U, 5U);
    const auto a0_4 = u32(spawn(0x507EU, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 0xFF98U, 0x2EU);
    w16(a0_4 + 0x64U, 0x28U);
    w16(a0_4 + 0x1EU, 0x28U);
    const auto a0_5 = u32(spawn(0x507EU, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 0xFFD0U, 0x3EU);
    w16(a0_5 + 0x64U, 0x28U);
    w16(a0_5 + 0x1EU, 0x28U);
    const auto a0_6 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_6, 0xFFE7U, 0x13U);
    w16(a0_6 + 0x64U, 0x28U);
    w16(a0_6 + 0x1EU, 0x28U);
}

// P1 0x0BD14A..0x0BD229, animation callback
void CampaignActor::f_0BD14A() {
    sound(0x1030U);
    const auto a0 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0 + 0x90U, 0x24U);
    w16(a0 + 0x92U, 0x34U);
    w16(a0 + 0x94U, 5U);
    const auto a0_2 = u32(spawn(0xBCD9EU, 0x2CU).a0);
    w16(a0_2 + 0x90U, 0x3FU);
    w16(a0_2 + 0x92U, 0x2EU);
    w16(a0_2 + 0x94U, 6U);
    const auto a0_3 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_3, 0xFFD0U, 0x2BU);
    w16(a0_3 + 0x64U, 0x28U);
    w16(a0_3 + 0x1EU, 0x28U);
    const auto a0_4 = u32(spawn(0x507EU, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 0xFFF0U, 0x1AU);
    w16(a0_4 + 0x64U, 0x28U);
    w16(a0_4 + 0x1EU, 0x28U);
    const auto a0_5 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 0x40U, 0x3BU);
    w16(a0_5 + 0x64U, 0x28U);
    w16(a0_5 + 0x1EU, 0x28U);
}

// P1 0x0BD22A..0x0BD253, state
void CampaignActor::f_0BD22A() {
    lng(0x74U, 0xBC6A6U);
    byte(0x98U) = 0xFFU;
    f_003076(u16(0U), u16(0U));
    f_0BC70A(u16(0x14U));
    set(0xBD254U);
    f_0BD254();
}

// P1 0x0BD254..0x0BD311, state
void CampaignActor::f_0BD254() {
    refresh();
    byte(0x98U) = u8(byte(0x98U) + 1U);
    if (byte(0x98U) == 0U) {
        const auto a0 = lng(0xCU);
        w8(a0 + 0x9FU, r8(a0 + 0x18U));
    }
    if (byte(0x98U) == 1U) {
        const auto a0_2 = lng(0xCU);
        w8(a0_2 + 0x9FU, r8(a0_2 + 0x17U));
    }
    if (byte(0x98U) == 8U) {
        const auto a0_3 = lng(0xCU);
        w8(a0_3 + 0x9FU, r8(a0_3 + 0x18U));
    }
    if (byte(0x98U) == 9U) {
        const auto a0_4 = lng(0xCU);
        w8(a0_4 + 0x9FU, r8(a0_4 + 0x17U));
    }
    if (!bit(0x98U, 0U)) return;
    const auto a0_5 = lng(0x74U);
    const auto v = r8(a0_5);
    const auto v_2 = r8(a0_5 + 1U);
    if (s8(v_2) < 0) {
        w8(lng(0xCU) + 0x97U, 0xFFU);
        leave();
        return;
    }
    lng(0x74U, a0_5 + 2U);
    const auto a0_6 = u32(spawn(0x507EU, 0x2CU).a0);
    place(a0_6, u16(s8(v)), u16(s8(v_2)));
    w16(a0_6 + 0x1EU, word(0x1EU));
    w16(a0_6 + 0x64U, word(0x64U));
    sound(0x1022U);
}

// P1 0x0BD312..0x0BD35D, state
void CampaignActor::f_0BD312() {
    f_003076(word(0x90U), word(0x92U));
    palette(0x1DU, 0U);
    anim(0xCD192U, 0x100U);
    byte(0x98U) = 0U;
    const auto a0 = r32(lng(0xCU) + 0xCU);
    w16(a0 + 0x2CU, r16(a0 + 0x2CU) - 8U);
    w8(a0 + 0x9FU, r8(a0 + 0x18U));
    set(0xBD35EU);
}

// P1 0x0BD35E..0x0BD393, state
void CampaignActor::f_0BD35E() {
    if (byte(0x98U) == 0U) {
        byte(0x98U) = 0xFFU;
        const auto a0 = r32(lng(0xCU) + 0xCU);
        w16(a0 + 0x2CU, r16(a0 + 0x2CU) + 8U);
        w8(a0 + 0x9FU, r8(a0 + 0x17U));
    }
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0BD394..0x0BD3BD, state
void CampaignActor::f_0BD394() {
    f_003076(u16(0U), u16(0U));
    f_0BC70A(u16(0x14U));
    lng(0x74U, 0xBC696U);
    byte(0x98U) = 1U;
    set(0xBD3BEU);
    f_0BD3BE();
}

// P1 0x0BD3BE..0x0BD41F, state
void CampaignActor::f_0BD3BE() {
    refresh();
    const auto v = u32(byte(0x98U));
    byte(0x98U) = u8(v - 1U);
    if (u8(v) != 1U) return;
    byte(0x98U) = 2U;
    const auto a0 = lng(0x74U);
    const auto v_2 = r8(a0);
    const auto v_3 = r8(a0 + 1U);
    if (s8(v_3) < 0) {
        byte(0x98U) = 0xFU;
        set(0xBD420U);
        f_0BD420();
        return;
    }
    lng(0x74U, a0 + 2U);
    const auto a0_2 = u32(spawn(0xBD312U, 0x2CU).a0);
    w16(a0_2 + 0x90U, s8(v_2));
    w16(a0_2 + 0x92U, s8(v_3));
    w16(a0_2 + 0x1EU, word(0x1EU));
    w16(a0_2 + 0x64U, word(0x64U));
}

// P1 0x0BD420..0x0BD44B, state
void CampaignActor::f_0BD420() {
    refresh();
    const auto v = u32(byte(0x98U));
    byte(0x98U) = u8(v - 1U);
    if (u8(v) != 1U) return;
    f_0BC70A(u16(0x28U));
    lng(0x74U, 0xBC69EU);
    byte(0x98U) = 0xFFU;
    set(0xBD44CU);
    f_0BD44C();
}

// P1 0x0BD44C..0x0BD4B1, state
void CampaignActor::f_0BD44C() {
    const auto a0 = lng(0x74U);
    const auto v = r8(a0);
    const auto v_2 = r8(a0 + 1U);
    if (s8(v_2) < 0) {
        set(0xBD4B2U);
        f_0BD4B2();
        return;
    }
    lng(0x74U, a0 + 2U);
    const auto a0_2 = u32(spawn(0x5096U, 0x2CU).a0);
    place(a0_2, u16(s8(v)), u16(s8(v_2)));
    w16(a0_2 + 0x1EU, word(0x1EU));
    w16(a0_2 + 0x64U, word(0x64U));
    sound(0x1022U);
    if (byte(0x98U) != 0U) {
        f_0BD4B2();
        return;
    }
    const auto a0_3 = lng(0xCU);
    w8(a0_3 + 0x9FU, r8(a0_3 + 0x18U));
    f_0BD4B2();
}

// P1 0x0BD4B2..0x0BD50D, state
void CampaignActor::f_0BD4B2() {
    refresh();
    byte(0x98U) = u8(byte(0x98U) + 1U);
    if (byte(0x98U) == 0U) {
        const auto a0 = lng(0xCU);
        w16(a0 + 0x2CU, r16(a0 + 0x2CU) - 6U);
    }
    if (byte(0x98U) == 1U) {
        const auto a0_2 = lng(0xCU);
        w16(a0_2 + 0x2CU, r16(a0_2 + 0x2CU) - 2U);
    }
    if (byte(0x98U) == 2U) {
        const auto a0_3 = lng(0xCU);
        w16(a0_3 + 0x2CU, r16(a0_3 + 0x2CU) + 4U);
    }
    if (byte(0x98U) != 3U) return;
    w8(lng(0xCU) + 0x97U, 0xFFU);
    leave();
}

// P1 0x0BD50E..0x0BD517, state
void CampaignActor::f_0BD50E() {
    byte(0x9CU) = 1U;
    f_0BD51E();
}

// P1 0x0BD518..0x0BD51D, state
void CampaignActor::f_0BD518() {
    byte(0x9CU) = 0U;
    f_0BD51E();
}

// P1 0x0BD51E..0x0BD54D, routine
void CampaignActor::f_0BD51E() {
    palette(0x110U, 0U);
    anim(lng(0x80U), 0x100U);
    f_0BC70A(u16(0x32U));
    byte(0x98U) = 0x64U;
    set(0xBD54EU);
    f_0BD54E();
}

// P1 0x0BD54E..0x0BD5B9, state
void CampaignActor::f_0BD54E() {
    const auto v = u32(byte(0x98U));
    byte(0x98U) = u8(v - 1U);
    if (u8(v) == 1U) {
        leave();
        return;
    }
    lng(0x84U, lng(0x34U));
    if (byte(0x9CU) != 0U) {
        if (sword(0x40U) < 0xE0) {
            leave();
            return;
        }
        lng(0x34U, lng(0x34U) - 0x5000U);
        advance();
        tick();
        return;
    }
    fall_surface();
    if (bit(0x13U, 6U)) {
        const auto d0 = lng(0x84U);
        lng(0x34U, u32(s32(s32(d0) >= 0 ? d0 : 0U - d0) >> 1));
        byte(0x14U) |= 8U;
    }
    tick();
}

// P1 0x0BD5BA..0x0BD5FB, state
void CampaignActor::f_0BD5BA() {
    palette(0x110U, 0U);
    anim(0xBC36AU, 0x100U);
    f_0BC70A(u16(0x32U));
    byte(0x98U) = 0x3CU;
    lng(0x30U, 0xFFFE0000U);
    lng(0x34U, 0x58000U);
    set(0xBD5FCU);
    f_0BD5FC();
}

// P1 0x0BD5FC..0x0BD645, state
void CampaignActor::f_0BD5FC() {
    const auto v = u32(byte(0x98U));
    byte(0x98U) = u8(v - 1U);
    if (u8(v) == 1U) {
        leave();
        return;
    }
    lng(0x84U, lng(0x34U));
    lng(0x34U, lng(0x34U) - 0x5000U);
    advance();
    tick();
    if (sword(0x40U) > 0x130) return;
    const auto d0 = lng(0x84U);
    lng(0x34U, u32(s32(s32(d0) >= 0 ? d0 : 0U - d0) >> 1));
    byte(0x14U) |= 8U;
}

// P1 0x0BD646..0x0BD661, animation callback
void CampaignActor::f_0BD646() {
    if (spawn(0xBD394U, 0U).made) return;
    byte(0x97U) = 0xFFU;
}

// P1 0x0BD662..0x0BD683, animation callback
void CampaignActor::f_0BD662() {
    word(0x8CU, 6U);
    stop_sound(0x1078U);
    lng(0x30U, 0xFFFEC000U);
    lng(0x34U, 0x6C000U);
}

// P1 0x0BD684..0x0BD775, animation callback
void CampaignActor::f_0BD684() {
    const auto a0 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0xFF89U, 0x48U);
    w16(a0 + 0x64U, 0x28U);
    w16(a0 + 0x1EU, 0x28U);
    const auto a0_2 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_2, 0xFF9CU, 0x40U);
    w16(a0_2 + 0x64U, 0x28U);
    w16(a0_2 + 0x1EU, 0x28U);
    const auto a0_3 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_3, 0xFFC2U, 0x48U);
    w16(a0_3 + 0x64U, 0x28U);
    w16(a0_3 + 0x1EU, 0x28U);
    const auto a0_4 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 1U, 0x55U);
    w16(a0_4 + 0x64U, 0x28U);
    w16(a0_4 + 0x1EU, 0x28U);
    const auto a0_5 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 0x1DU, 0x53U);
    w16(a0_5 + 0x64U, 0x28U);
    w16(a0_5 + 0x1EU, 0x28U);
}

// P1 0x0BD776..0x0BD867, animation callback
void CampaignActor::f_0BD776() {
    const auto a0 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0xFF8BU, 0x2DU);
    w16(a0 + 0x64U, 0x28U);
    w16(a0 + 0x1EU, 0x28U);
    const auto a0_2 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_2, 0xFFA6U, 0x3AU);
    w16(a0_2 + 0x64U, 0x28U);
    w16(a0_2 + 0x1EU, 0x28U);
    const auto a0_3 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_3, 0xFFC7U, 0x73U);
    w16(a0_3 + 0x64U, 0x28U);
    w16(a0_3 + 0x1EU, 0x28U);
    const auto a0_4 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 0x18U, 0x94U);
    w16(a0_4 + 0x64U, 0x28U);
    w16(a0_4 + 0x1EU, 0x28U);
    const auto a0_5 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 0x26U, 0x7BU);
    w16(a0_5 + 0x64U, 0x28U);
    w16(a0_5 + 0x1EU, 0x28U);
}

// P1 0x0BD868..0x0BD959, animation callback
void CampaignActor::f_0BD868() {
    const auto a0 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0xFF7DU, 0x3EU);
    w16(a0 + 0x64U, 0x28U);
    w16(a0 + 0x1EU, 0x28U);
    const auto a0_2 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_2, 0xFF91U, 0x3CU);
    w16(a0_2 + 0x64U, 0x28U);
    w16(a0_2 + 0x1EU, 0x28U);
    const auto a0_3 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_3, 0xFFB4U, 0x4FU);
    w16(a0_3 + 0x64U, 0x28U);
    w16(a0_3 + 0x1EU, 0x28U);
    const auto a0_4 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_4, 0xFFE9U, 0x72U);
    w16(a0_4 + 0x64U, 0x28U);
    w16(a0_4 + 0x1EU, 0x28U);
    const auto a0_5 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0_5, 7U, 0x74U);
    w16(a0_5 + 0x64U, 0x28U);
    w16(a0_5 + 0x1EU, 0x28U);
}

// P1 0x0BD95A..0x0BD971, animation callback
void CampaignActor::f_0BD95A() {
    spawn(0xBD22AU, 0U);
    byte(0x9DU) = 3U;
}

// P1 0x0BD972..0x0BDA57, animation callback
void CampaignActor::f_0BD972() {
    const auto got = spawn(0x5096U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFABU, 0x1DU);
    const auto got_2 = spawn(0x5096U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0xFFC5U, 0x56U);
    const auto got_3 = spawn(0x5096U, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 4U, 0x56U);
    const auto got_4 = spawn(0x5096U, 0x1DU);
    const auto a0_4 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_4, 0x29U, 0x87U);
    const auto got_5 = spawn(0x5096U, 0x1DU);
    const auto a0_5 = u32(got_5.a0);
    const auto carry_5 = got_5.made;
    if (carry_5) inherit(a0_5, 0xFF8CU, 0x26U);
    const auto got_6 = spawn(0x5096U, 0x1DU);
    const auto a0_6 = u32(got_6.a0);
    const auto carry_6 = got_6.made;
    if (!carry_6) return;
    inherit(a0_6, 0xAU, 0x5EU);
}

// P1 0x0BDA58..0x0BDA7F, animation callback
void CampaignActor::f_0BDA58() {
    const auto got = spawn(0xBD5BAU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0xFFB8U, 0x28U);
}

// P1 0x0BDA80..0x0BDC33, routine
void CampaignActor::f_0BDA80() {
    const auto got = spawn(0xBD518U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFD4U, 0x55U);
    w32(a0 + 0x80U, 0xBC410U);
    w32(a0 + 0x30U, 0xFFFF8000U);
    w32(a0 + 0x34U, 0x40000U);
    const auto got_2 = spawn(0xBD518U, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0xFF85U, 0x27U);
    w32(a0_2 + 0x80U, 0xBC4B6U);
    w32(a0_2 + 0x30U, 0xFFFF0000U);
    w32(a0_2 + 0x34U, 0x74000U);
    const auto got_3 = spawn(0xBD518U, 0x1DU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 0x34U, 0x71U);
    w32(a0_3 + 0x80U, 0xBC53EU);
    w32(a0_3 + 0x30U, 0x8000U);
    w32(a0_3 + 0x34U, 0x74000U);
    const auto got_4 = spawn(0xBD50EU, 0x1DU);
    const auto a0_4 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_4, 0xFFB7U, 0x19U);
    w32(a0_4 + 0x80U, 0xBC5D0U);
    w32(a0_4 + 0x30U, 0xFFFFA000U);
    w32(a0_4 + 0x34U, 0x60000U);
    const auto got_5 = spawn(0xBD50EU, 0x1DU);
    const auto a0_5 = u32(got_5.a0);
    const auto carry_5 = got_5.made;
    if (carry_5) inherit(a0_5, 0x27U, 0x69U);
    w32(a0_5 + 0x80U, 0xBC5D0U);
    w32(a0_5 + 0x30U, 0x2000U);
    w32(a0_5 + 0x34U, 0x40000U);
    const auto got_6 = spawn(0xBD518U, 0x1DU);
    const auto a0_6 = u32(got_6.a0);
    const auto carry_6 = got_6.made;
    if (carry_6) inherit(a0_6, 0xFFD7U, 0x2FU);
    w32(a0_6 + 0x80U, 0xBC612U);
    w32(a0_6 + 0x30U, 0xFFFEC000U);
    w32(a0_6 + 0x34U, 0x48000U);
    const auto got_7 = spawn(0xBD518U, 0x1DU);
    const auto a0_7 = u32(got_7.a0);
    const auto carry_7 = got_7.made;
    if (carry_7) inherit(a0_7, 0x49U, 0x79U);
    w32(a0_7 + 0x80U, 0xBC636U);
    w32(a0_7 + 0x30U, 0x10000U);
    w32(a0_7 + 0x34U, 0x70000U);
}

// P1 0x0BDC34..0x0BDC3B, state
void CampaignActor::f_0BDC34() {
    set(0xBDC3CU);
}

// P1 0x0BDC3C..0x0BDC49, state
void CampaignActor::f_0BDC3C() {
    const auto a0 = lng(0xCU);
    w16(a0 + 0x2CU, r16(a0 + 0x2CU) + 4U);
    leave();
}

// P1 0x0BDC4A..0x0BDC5F, animation callback
void CampaignActor::f_0BDC4A() {
    word(0x2CU, word(0x2CU) - 4U);
    spawn(0xBDC34U, 0U);
}

// P1 0x0D4486..0x0D4497, state
void CampaignActor::f_0D4486() {
    f_0D4A88(u16(0U));
    snap_to_floor();
    f_0D4ACE();
    f_0D4FDA(word(0x70U), 0xD5B06U);
}

// P1 0x0D4498..0x0D44A7, state
void CampaignActor::f_0D4498() {
    f_0D4A88(u16(1U));
    f_0D48D0();
    f_0D4ACE();
    f_0D4FDA(word(0x70U), 0xD5B06U);
}

// P1 0x0D44A8..0x0D44BF, state
void CampaignActor::f_0D44A8() {
    f_0D4A88(u16(2U));
    byte(0x13U) |= 2U;
    if (!f_0D4F44()) {
        fail("trap");
        return;
    }
    f_0D4ACE();
    f_0D4FDA(word(0x70U), 0xD5B06U);
}

// P1 0x0D44E4..0x0D44FD, state
void CampaignActor::f_0D44E4() {
    anim(0xD5140U, 0x100U);
    f_0D4F26();
    set(0xD44FEU);
    f_0D44FE();
}

// P1 0x0D44FE..0x0D4535, state
void CampaignActor::f_0D44FE() {
    f_0D45A6();
    const u16 d0 = f_0D4E7E();
    if (d0 == 0U) set(0xD4536U);
    if (s16(d0) < 0) f_0D4EF4(0xD46EEU);
    lng(0x60U, lng(0x6CU));
    slide_surface();
    tick();
    f_0D46E6();
}

// P1 0x0D4536..0x0D4551, state
void CampaignActor::f_0D4536() {
    anim(0xD51DAU, 0x100U);
    stop();
    set(0xD4552U);
    f_0D4552();
}

// P1 0x0D4552..0x0D4575, state
void CampaignActor::f_0D4552() {
    stand();
    tick();
    f_0D45A6();
    if (f_0D4E7E() == 0U) {
        f_0D46E6();
        return;
    }
    set(0xD44E4U);
    f_0D46E6();
}

// P1 0x0D4576..0x0D458B, state
void CampaignActor::f_0D4576() {
    anim(0xD525EU, 0x100U);
    set(0xD458CU);
    f_0D458C();
}

// P1 0x0D458C..0x0D45A5, state
void CampaignActor::f_0D458C() {
    stand();
    if (!tick()) {
        f_0D46E6();
        return;
    }
    set(0xD44E4U);
    f_0D46E6();
}

// P1 0x0D45A6..0x0D45C9, routine
void CampaignActor::f_0D45A6() {
    const auto v = u32(word(0x74U));
    if (byte(0x82U) != 0U || u16(v) == 0U) return;
    if (u16(u32(random(u16(v)))) != 0U) return;
    set(0xD4576U);
}

// P1 0x0D45CA..0x0D45E3, state
void CampaignActor::f_0D45CA() {
    anim(0xD5318U, 0x100U);
    f_0D4F26();
    set(0xD45E4U);
    f_0D45E4();
}

// P1 0x0D45E4..0x0D4617, state
void CampaignActor::f_0D45E4() {
    const u16 d0 = f_0D4E7E();
    if (d0 == 0U) set(0xD4618U);
    if (s16(d0) < 0) f_0D4EF4(0xD46EEU);
    lng(0x30U, lng(0x6CU));
    collide_surface();
    tick();
    f_0D46E6();
}

// P1 0x0D4618..0x0D4633, state
void CampaignActor::f_0D4618() {
    anim(0xD53A4U, 0x100U);
    stop();
    set(0xD4634U);
    f_0D4634();
}

// P1 0x0D4634..0x0D4653, state
void CampaignActor::f_0D4634() {
    stand();
    tick();
    if (f_0D4E7E() == 0U) {
        f_0D46E6();
        return;
    }
    set(0xD45CAU);
    f_0D46E6();
}

// P1 0x0D4654..0x0D466D, state
void CampaignActor::f_0D4654() {
    anim(0xD514EU, 0x100U);
    f_0D4F26();
    set(0xD466EU);
    f_0D466E();
}

// P1 0x0D466E..0x0D46A9, state
void CampaignActor::f_0D466E() {
    const u16 d0 = f_0D4E7E();
    if (d0 == 0U) set(0xD46AAU);
    if (s16(d0) < 0) f_0D4EF4(0xD46EEU);
    lng(0x30U, lng(0x6CU));
    if (f_0D4F8E()) {
        tick();
        f_0D46E6();
        return;
    }
    set(0xD473CU);
    tick();
    f_0D46E6();
}

// P1 0x0D46AA..0x0D46C5, state
void CampaignActor::f_0D46AA() {
    anim(0xD51DAU, 0x100U);
    stop();
    set(0xD46C6U);
    f_0D46C6();
}

// P1 0x0D46C6..0x0D46E5, state
void CampaignActor::f_0D46C6() {
    stand();
    tick();
    if (f_0D4E7E() == 0U) {
        f_0D46E6();
        return;
    }
    set(0xD4654U);
    f_0D46E6();
}

// P1 0x0D46E6..0x0D46ED, routine
void CampaignActor::f_0D46E6() {
    f_0D4D7A();
    f_0D4BC8();
}

// P1 0x0D46EE..0x0D470F, state
void CampaignActor::f_0D46EE() {
    const auto v = word(0x70U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xD5A3EU), 0x100U);
    set(0xD4710U);
    f_0D4710();
}

// P1 0x0D4710..0x0D473B, state
void CampaignActor::f_0D4710() {
    stand();
    if (!tick()) {
        f_0D46E6();
        return;
    }
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    byte(0x7FU) = 0xFU;
    f_0D4FDA(word(0x70U), 0xD5B06U);
    f_0D46E6();
}

// P1 0x0D473C..0x0D474F, state
void CampaignActor::f_0D473C() {
    anim(0xD5430U, 0x100U);
    byte(0x85U) = 0U;
    byte(0x13U) |= 0x20U;
    set(0xD4774U);
    f_0D4774();
}

// P1 0x0D4750..0x0D4773, state
void CampaignActor::f_0D4750() {
    anim(0xD5490U, 0x100U);
    byte(0x85U) = 0U;
    byte(0x13U) |= 0x20U;
    set(0xD4774U);
    f_0D4774();
}

// P1 0x0D4774..0x0D47AB, state
void CampaignActor::f_0D4774() {
    if (byte(0x85U) != 0U) {
        f_0D505A();
    } else {
        stand();
    }
    if (!tick()) {
        f_0D4BC8();
        return;
    }
    byte(0x13U) &= 0xDFU;
    f_0D4FDA(word(0x70U), 0xD5B06U);
    f_0D4BC8();
}

// P1 0x0D47AC..0x0D47F3, state
void CampaignActor::f_0D47AC() {
    anim(0xD55B0U, 0x100U);
    if (bit(0x13U, 0U)) {
        lng(0x30U, 0U);
    } else {
        lng(0x30U, 0U);
    }
    lng(0x34U, 0U);
    word(0x7AU, 0x8820U);
    byte(0x13U) |= 0x20U;
    set(0xD47F4U);
    f_0D47F4();
}

// P1 0x0D47F4..0x0D4817, state
void CampaignActor::f_0D47F4() {
    f_0D505A();
    tick();
    if (!bit(0x13U, 6U)) {
        f_0D4BC8();
        return;
    }
    byte(0x13U) &= 0xDFU;
    set(0xD4818U);
    f_0D4BC8();
}

// P1 0x0D4818..0x0D4839, state
void CampaignActor::f_0D4818() {
    stop();
    anim(0xD554EU, 0x100U);
    word(0x70U, 0U);
    set(0xD483AU);
    f_0D483A();
}

// P1 0x0D483A..0x0D485B, state
void CampaignActor::f_0D483A() {
    stand();
    if (!tick()) {
        f_0D4BC8();
        return;
    }
    f_0D4FDA(word(0x70U), 0xD5B06U);
    f_0D4BC8();
}

// P1 0x0D485C..0x0D4867, state
void CampaignActor::f_0D485C() {
    lng(0x34U, 0x40000U);
    f_0D4874();
}

// P1 0x0D4868..0x0D4873, state
void CampaignActor::f_0D4868() {
    lng(0x34U, 0xFFFC0000U);
    f_0D4874();
}

// P1 0x0D4874..0x0D4893, routine
void CampaignActor::f_0D4874() {
    anim(0xD5318U, 0x100U);
    f_0D4F26();
    byte(0x7EU) = 6U;
    set(0xD4894U);
    f_0D4894();
}

// P1 0x0D4894..0x0D48CF, state
void CampaignActor::f_0D4894() {
    lng(0x30U, lng(0x6CU));
    collide_surface();
    f_0D48D0();
    refresh();
    tick();
    const auto v = byte(0x7EU);
    byte(0x7EU) = u8(v - 1U);
    if (s8(v - 1U) >= 0) {
        f_0D4BC8();
        return;
    }
    stop();
    f_0D4FDA(word(0x70U), 0xD5B06U);
    f_0D4BC8();
}

// P1 0x0D48D0..0x0D48F1, routine
void CampaignActor::f_0D48D0() {
    if (sword(0x2CU) > 0xA0) word(0x2CU, 0xA0U);
    if (sword(0x2CU) >= 0x40) return;
    word(0x2CU, 0x40U);
}

// P1 0x0D48F2..0x0D491D, state
void CampaignActor::f_0D48F2() {
    const auto v = word(0x70U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xD5A26U), 0x100U);
    byte(0x82U) = 1U;
    word(0x72U, 0U);
    set(0xD491EU);
    f_0D491E();
}

// P1 0x0D491E..0x0D4971, state
void CampaignActor::f_0D491E() {
    stand();
    tick();
    const auto d0 = word(0x72U);
    word(0x72U, d0 + 1U);
    const auto v = u8(divu(u16(d0 + 1U), 6U) + 1U);
    if (v <= 5U) {
        byte(0x86U) = v;
        f_0D5016();
        f_0D4BC8();
        return;
    }
    word(0x72U, u16(difficulty(0xF8CBEU)));
    f_0D4FDA(word(0x70U), 0xD5B06U);
    f_0D4BC8();
}

// P1 0x0D4972..0x0D49D7, state
void CampaignActor::f_0D4972() {
    sound(0x1144U);
    if (byte(0x85U) != 0U) {
        anim(0xD58B2U, 0x100U);
    } else {
        const auto v = word(0x70U);
        const auto v_2 = u16(v + v);
        anim(r32(s16(v_2 + v_2) + 0xD5A1AU), 0x100U);
    }
    if (!f_00373E()) {
        set(0xD49D8U);
        f_0D49D8();
        return;
    }
    release_palettes();
    palette(0x17CU, 0U);
    set(0xD49D8U);
    f_0D49D8();
}

// P1 0x0D49D8..0x0D4A11, state
void CampaignActor::f_0D49D8() {
    stand();
    if (tick()) {
        leave_with_children();
        return;
    }
    if (f_00373E()) return;
    if (byte(0x86U) != 0U) byte(0x86U) = u8(byte(0x86U) - (r16(0x10000EU) & 1U));
    f_0D5016();
}

// P1 0x0D4A12..0x0D4A47, state
void CampaignActor::f_0D4A12() {
    sound(0x10F1U);
    sound(0x1144U);
    const auto v = word(0x70U);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xD5A32U), 0x100U);
    set(0xD4A48U);
    f_0D4A48();
}

// P1 0x0D4A48..0x0D4A87, state
void CampaignActor::f_0D4A48() {
    stand();
    if (tick()) {
        leave_with_children();
        return;
    }
    const auto v = word(0x3CU);
    if (byte(0x81U) == 0U || s16(v) < -4 || s16(v) > 0x144) return;
    strike(0xD5AB6U);
}

// P1 0x0D4A88..0x0D4ACD, routine
void CampaignActor::f_0D4A88(u16 d0) {
    const auto v = u32(word(0x6CU));
    word(0x70U, d0);
    if (u16(v) == 0U) return;
    w8(u32(spawn(0xD4C62U, 0xEU).a0) + 0x6EU, 0U);
    if (word(0x70U) != 1U) return;
    w8(u32(spawn(0xD4C62U, 0xEU).a0) + 0x6EU, 1U);
}

// P1 0x0D4ACE..0x0D4BC7, routine
void CampaignActor::f_0D4ACE() {
    word(0x4EU, u16(difficulty(0xF8BB6U)));
    stop();
    byte(0x81U) = 0U;
    byte(0x7FU) = 0U;
    byte(0x82U) = 0U;
    byte(0x83U) = 0U;
    byte(0x84U) = 0U;
    byte(0x85U) = 0U;
    byte(0x88U) = u8(f_0D5068() ? 0xFFU : 0U);
    word(0x76U, u16(random(8U)) - 4U);
    palette(0xC4U, 0U);
    byte(0x13U) &= 0xFEU;
    word(0x74U, u16(difficulty(0xF8D00U)));
    const auto d0 = u8(difficulty(0xF8BF8U));
    const auto v = u8(d0 + d0);
    byte(0x80U) = u8(v + v);
    f_0D500C();
    if (sword(0x3CU) < 0xA0) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    if (word(0x70U) != 1U) {
        word(0x7AU, 0x8820U);
    } else {
        word(0x7AU, 0x1110U);
    }
    word(0x64U, 0U);
    word(0x1EU, 0U);
    const u16 d0_2 = f_0D4F00();
    word(0x78U, u16(random(u16(d0_2 >> 2))));
    word(0x7CU, 0x7FFFU);
    if (r16(0x10C31EU) != 4U || r16(0x10C320U) != 2U) return;
    word(0x7CU, 0x8C0U);
}

// P1 0x0D4BC8..0x0D4C61, routine
void CampaignActor::f_0D4BC8() {
    byte(0x83U) = 0U;
    if (offscreen(0xD5AC6U)) {
        leave_with_children();
        return;
    }
    const auto carry = f_0D5068();
    byte(0x88U) = u8(carry ? 0xFFU : 0U);
    if (!carry) {
        word(0x64U, word(0x7AU));
        word(0x1EU, word(0x7AU));
    } else {
        byte(0x84U) = 1U;
        word(0x64U, 0U);
        word(0x1EU, 0U);
    }
    f_003094();
    if (byte(0x84U) != 0U) {
        byte(0x84U) = u8(byte(0x84U) - 1U);
    } else {
        hurt();
    }
    if (bit(0x14U, 7U)) set(0xD4972U);
    byte(0x58U) = 0U;
    if (byte(0x7FU) != 0U) byte(0x7FU) = u8(byte(0x7FU) - 1U);
    if (sword(0x28U) <= sword(0x7CU)) {
        f_0D5016();
        return;
    }
    set(0xD4A12U);
    f_0D5016();
}

// P1 0x0D4C62..0x0D4C77, state
void CampaignActor::f_0D4C62() {
    word(0x6CU, 0xFFFFU);
    f_003076(u16(0U), u16(0U));
    set(0xD4C78U);
    f_0D4C78();
}

// P1 0x0D4C78..0x0D4D3D, state
void CampaignActor::f_0D4C78() {
    const auto a0 = lng(0xCU);
    if (r8(a0 + 0x88U) != 0U) return;
    byte(0x13U) = r8(a0 + 0x13U);
    const auto v = u32(r16(a0 + 0x70U));
    if (u16(v) != word(0x6CU)) {
        word(0x6CU, v);
        const auto v_2 = u16(v + v);
        const auto v_3 = u16(byte(0x6EU) & 1U);
        const auto v_4 = u16(v_3 + v_3);
        lng(0x50U, r32(r32(s16(v_2 + v_2) + 0xD5A62U) + s16(v_4 + v_4)));
    }
    refresh();
    if (!hurt()) return;
    byte(0x58U) = 0U;
    const auto got = f_0032A8(u8(((byte(0x5BU) >> 2) - 1U) & 1U));
    const u32 a0_2 = got.a0;
    const auto carry = got.carry;
    const auto v_5 = u16(peek16(a0_2 + 0x3CU) - word(0x3CU));
    if (!carry || (r16(lng(0xCU) + 0x70U) != 2U && s16((r8(a0_2 + 0x13U) & 1U) != 0U ? v_5 : 0U - v_5) < 0x10)) {
        return;
    }
    const auto v_6 = r16(lng(0xCU) + 0x70U);
    const auto v_7 = u16(v_6 + v_6);
    if (!((((byte(0x59U) + (u16(v_7 + v_7) == 8U ? 5U : 1U)) & 7U) < 3U))) return;
    w8(lng(0xCU) + 0x83U, byte(0x6EU) == 0U ? 1U : 2U);
}

// P1 0x0D4D7A..0x0D4DD1, routine
void CampaignActor::f_0D4D7A() {
    if (byte(0x88U) != 0U) return;
    if (byte(0x82U) != 0U) {
        f_0D4DF4();
    } else {
        f_0D4DD2();
    }
    const auto v = u32(byte(0x83U));
    if (u8(v) == 0U) return;
    const auto kept = lng(0U);
    f_0D4FDA(u16(u8(v) == 2U ? 3U : u32(word(0x70U))), 0xD5B1EU);
    if (kept == lng(0U)) return;
    byte(0x84U) = 3U;
}

// P1 0x0D4DD2..0x0D4DF3, routine
void CampaignActor::f_0D4DD2() {
    if (f_003462(0U, 0U, r32(byte(0x80U) + 0xD5ACEU)).carry) return;
    set(0xD48F2U);
}

// P1 0x0D4DF4..0x0D4E7D, routine
void CampaignActor::f_0D4DF4() {
    const auto v = word(0x72U);
    word(0x72U, v - 1U);
    if (s16(v - 1U) < 0) f_0D4FDA(word(0x70U), 0xD5B12U);
    if (word(0x70U) == 2U) return;
    const auto v_2 = word(0x3CU);
    const auto v_3 = u16(r16(0x1014D0U) - v_2);
    const auto v_4 = u16(r16(0x101578U) - v_2);
    if ((s16(v_3) >= 0 ? v_3 : u16(0U - v_3)) > 0x10U && (s16(v_4) >= 0 ? v_4 : u16(0U - v_4)) > 0x10U) return;
    if (f_003462(0U, 0U, 0xD5AFEU).carry) return;
    const auto v_5 = word(0x3CU);
    if (s16(v_5) < 0x18 || s16(v_5) > 0x128) return;
    set(0xD4A12U);
}

// P1 0x0D4E7E..0x0D4EF3, routine
u16 CampaignActor::f_0D4E7E() {
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    const u16 v = peek16(a0 + 0x3CU);
    const auto v_2 = u16((carry ? word(0x3CU) : (word(0x70U) != 2U ? v : ((peek8(a0 + 0x13U) & 1U) != 0U ? v + 0x10U : v - 0x10U))) + word(0x76U));
    const auto d0 = u16(s16(v_2) >= 0x20 ? u32(v_2) : 0x20U);
    const auto v_3 = u16((s16(d0) <= 0x120 ? d0 : 0x120U) - word(0x3CU));
    const u16 d0_2 = bit(0x13U, 0U) ? v_3 : u16(0U - v_3);
    return u16((s16(d0_2) >= 0 ? d0_2 : u16(0U - d0_2)) >= 0xCU ? u32(d0_2) : 0U);
}

// P1 0x0D4EF4..0x0D4EFF, routine
void CampaignActor::f_0D4EF4(u32 a0) {
    if (byte(0x7FU) != 0U) return;
    lng(0U, a0);
}

// P1 0x0D4F00..0x0D4F25, routine
u16 CampaignActor::f_0D4F00() {
    u16 d0_2{};
    if (byte(0x82U) != 0U) {
        const auto d0 = u16(difficulty(0xF8C7CU));
        d0_2 = d0;
    } else {
        const auto d0_3 = u16(difficulty(0xF8C3AU));
        d0_2 = d0_3;
    }
    return d0_2;
}

// P1 0x0D4F26..0x0D4F43, routine
void CampaignActor::f_0D4F26() {
    const u16 d0 = f_0D4F00();
    const auto v = u16(d0 + word(0x78U));
    lng(0x6CU, u32(s16(bit(0x13U, 0U) ? v : 0U - v)) << 8);
}

// P1 0x0D4F44..0x0D4F8D, routine
bool CampaignActor::f_0D4F44() {
    lng(0x30U, 0U);
    lng(0x34U, 0x4000000U);
    const auto kept = lng(0x28U);
    const auto kept_2 = lng(0x2CU);
    const auto kept_3 = lng(0x38U);
    collide_surface();
    if (bit(0x14U, 1U)) return true;
    lng(0x38U, kept_3);
    lng(0x2CU, kept_2);
    lng(0x28U, kept);
    refresh();
    return false;
}

// P1 0x0D4F8E..0x0D4FD1, routine
bool CampaignActor::f_0D4F8E() {
    word(0x34U, 8U);
    const auto kept = lng(0x28U);
    const auto kept_2 = lng(0x2CU);
    const auto kept_3 = lng(0x38U);
    collide_surface();
    if (bit(0x14U, 1U)) return true;
    lng(0x38U, kept_3);
    lng(0x2CU, kept_2);
    lng(0x28U, kept);
    refresh();
    return false;
}

// P1 0x0D4FD2..0x0D4FD9, routine
u32 CampaignActor::f_0D4FD2() {
    return 0xA80000U;
}

// P1 0x0D4FDA..0x0D500B, routine
void CampaignActor::f_0D4FDA(u16 d0, u32 a0) {
    const auto v = u16(d0 + d0);
    const auto a0_2 = r32(a0 + s16(v + v));
    if (a0_2 != 0xD473CU && a0_2 != 0xD4750U) {
        lng(0U, a0_2);
        return;
    }
    if (f_0D4FD2() == 0U) return;
    lng(0U, a0_2);
}

// P1 0x0D500C..0x0D5015, routine
void CampaignActor::f_0D500C() {
    byte(0x86U) = 0U;
    byte(0x87U) = 0xFFU;
    f_0D5016();
}

// P1 0x0D5016..0x0D504B, routine
void CampaignActor::f_0D5016() {
    const auto v = u32(byte(0x86U));
    if (u8(v) == byte(0x87U)) return;
    byte(0x87U) = u8(v);
    release_palettes();
    const auto v_2 = u16(byte(0x86U));
    palette(r16(s16(v_2 + v_2) + 0xD5B2EU), 0U);
}

// P1 0x0D505A..0x0D5067, routine
void CampaignActor::f_0D505A() {
    lng(0x34U, lng(0x34U) - 0x8000U);
    collide_surface();
}

// P1 0x0D5068..0x0D507F, routine
bool CampaignActor::f_0D5068() {
    if (s16(r16(0x105C42U)) > sword(0x3CU)) return false;
    return true;
}

// P1 0x0D5080..0x0D5087, animation callback
void CampaignActor::f_0D5080(u32 a0) {
    byte(0x86U) = r8(a0);
    f_0D5016();
}

// P1 0x0D5088..0x0D50B3, animation callback
void CampaignActor::f_0D5088() {
    release_palettes();
    palette(0xC5U, 0U);
    byte(0x13U) &= 0xFDU;
    if (word(0x70U) != 2U) return;
    word(0x2CU, word(0x2CU) - 0x20U);
}

// P1 0x0D50B4..0x0D50BB, animation callback
void CampaignActor::f_0D50B4() {
    byte(0x13U) &= 0xFDU;
}

// P1 0x0D50BC..0x0D50C3, animation callback
void CampaignActor::f_0D50BC() {
    byte(0x13U) |= 2U;
}

// P1 0x0D50C4..0x0D50D9, animation callback
void CampaignActor::f_0D50C4(u32 a0) {
    const auto d0 = r32(a + s16(r16(a0)));
    word(0x26U, ((s32(d0) >= 0 ? d0 : 0U - d0) << 7) >> 16);
}

// P1 0x0D50DA..0x0D50FB, animation callback
void CampaignActor::f_0D50DA() {
    byte(0x13U) = u8(byte(0x13U) ^ 2U);
    if (word(0x70U) != 0U) {
        word(0x70U, 0U);
        return;
    }
    word(0x70U, 2U);
}

// P1 0x0D50FC..0x0D510B, animation callback
void CampaignActor::f_0D50FC() {
    const u32 d0 = f_0D4FD2();
    if (d0 == 0U) {
        fail("trap");
        return;
    }
    lng(0x34U, u32(s32((!bit(0x13U, 1U) ? d0 : 0U - d0) + 0x400000U) >> 4));
    lng(0x30U, 0U);
}

}  // namespace mslug2::recomp
