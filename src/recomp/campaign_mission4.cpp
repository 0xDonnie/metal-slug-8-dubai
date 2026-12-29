// Generated from the original code by the drafting tool described in docs/reconstruction.md ("Later missions"), then
// compared with MAME state by state.
// Routines that belong to Mission 4.
#include "campaign_actor.h"

namespace mslug2::recomp {

// P1 0x015854..0x015A47, state
void CampaignActor::f_015854() {
    f_0D7A80(u16(0x2CU));
    f_017B12();
    refresh();
    const auto a0 = u32(spawn(0x166FCU, 0xEU).a0);
    w16(a0 + 0x8EU, 0U);
    w8(a0 + 0x89U, 0U);
    w16(a0 + 0x64U, 0x200U);
    w16(a0 + 0x1EU, 0x200U);
    const auto a0_2 = u32(spawn(0x166FCU, 0xEU).a0);
    w16(a0_2 + 0x8EU, 1U);
    w8(a0_2 + 0x89U, 1U);
    w16(a0_2 + 0x64U, 0x1F0U);
    w16(a0_2 + 0x1EU, 0x1F0U);
    const auto a0_3 = u32(spawn(0x166FCU, 0xEU).a0);
    w16(a0_3 + 0x8EU, 2U);
    w8(a0_3 + 0x89U, 2U);
    w16(a0_3 + 0x64U, 0x1E0U);
    w16(a0_3 + 0x1EU, 0x1E0U);
    const auto a0_4 = u32(spawn(0x16AF4U, 0xEU).a0);
    w16(a0_4 + 0x8EU, 3U);
    w8(a0_4 + 0x89U, 3U);
    w16(a0_4 + 0x64U, 0x200U);
    w16(a0_4 + 0x1EU, 0x200U);
    const auto a0_5 = u32(spawn(0x16AF4U, 0xEU).a0);
    w16(a0_5 + 0x8EU, 4U);
    w8(a0_5 + 0x89U, 4U);
    w16(a0_5 + 0x64U, 0x1F0U);
    w16(a0_5 + 0x1EU, 0x1F0U);
    const auto a0_6 = u32(spawn(0x16AF4U, 0xEU).a0);
    w16(a0_6 + 0x8EU, 5U);
    w8(a0_6 + 0x89U, 5U);
    w16(a0_6 + 0x64U, 0x1D0U);
    w16(a0_6 + 0x1EU, 0x1D0U);
    const auto a0_7 = u32(spawn(0x16AF4U, 0xEU).a0);
    w16(a0_7 + 0x8EU, 6U);
    w8(a0_7 + 0x89U, 6U);
    w16(a0_7 + 0x64U, 0x1E0U);
    w16(a0_7 + 0x1EU, 0x1E0U);
    const auto a0_8 = u32(spawn(0x172ECU, 0xEU).a0);
    w16(a0_8 + 0x8EU, 7U);
    w8(a0_8 + 0x89U, 7U);
    w16(a0_8 + 0x64U, 0x200U);
    w16(a0_8 + 0x1EU, 0x200U);
    const auto a0_9 = u32(spawn(0x17796U, 0xEU).a0);
    w16(a0_9 + 0x8EU, 8U);
    w16(a0_9 + 0x64U, 0x100U);
    w16(a0_9 + 0x1EU, 0x100U);
    const auto a0_10 = u32(spawn(0x15E8CU, 0xEU).a0);
    w16(a0_10 + 0x8EU, 9U);
    w16(a0_10 + 0x64U, 0x100U);
    w16(a0_10 + 0x1EU, 0x100U);
    word(0x90U, 0U);
    byte(0x88U) = 0U;
    byte(0x89U) = 0xFFU;
    byte(0x8AU) = 0U;
    byte(0x8BU) = 0U;
    byte(0x8BU) |= 8U;
    byte(0x8CU) = 0U;
    word(0x98U, 0U);
    byte(0x8DU) = 0U;
    byte(0x5FU) = 0U;
    byte(0x5EU) = 0U;
    lng(0x7AU, 0U);
    word(0x4EU, u16(difficulty(0xF1E0CU)));
    word(0x6CU, 0x10CCU);
    word(0x6EU, 0xBB8U);
    set(0x15A48U);
}

// P1 0x015A48..0x015B7D, state
void CampaignActor::f_015A48() {
    u32 v{};
    u16 d0{};
    u32 a0{};
    bool carry{};
    u16 d0_2{};
    u16 d0_3{};
    u16 d0_4{};
    u16 d0_5{};
    u16 d0_6{};
    u8 d0_8{};
    u16 d0_7{};
    u16 d0_9{};
    u16 d7{};
    refresh();
    if (bit(0x8BU, 3U)) {
        byte(0x8AU) = 2U;
        if (sword(0x3CU) < 0x40) return;
        byte(0x8BU) &= 0xF7U;
        return;
    }
    f_01795E();
    if (byte(0x8CU) != 0U) {
        v = u32(byte(0x89U));
        if (u8(v) == 0U && bit(0x8DU, 0U)) {
            byte(0x8CU) = 0U;
            byte(0x89U) = 0xFFU;
        }
        if (u8(v) == 1U && bit(0x8DU, 1U)) {
            byte(0x8CU) = 0U;
            byte(0x89U) = 0xFFU;
        }
        if (u8(v) == 2U && bit(0x8DU, 2U)) {
            byte(0x8CU) = 0U;
            byte(0x89U) = 0xFFU;
        }
        if (u8(v) == 3U && bit(0x8DU, 3U)) {
            byte(0x8CU) = 0U;
            byte(0x89U) = 0xFFU;
        }
        if (u8(v) == 4U && bit(0x8DU, 4U)) {
            byte(0x8CU) = 0U;
            byte(0x89U) = 0xFFU;
        }
        if (u8(v) == 5U && bit(0x8DU, 5U)) {
            byte(0x8CU) = 0U;
            byte(0x89U) = 0xFFU;
        }
        if (u8(v) == 6U && bit(0x8DU, 6U)) {
            byte(0x8CU) = 0U;
            byte(0x89U) = 0xFFU;
        }
    } else {
        if (word(0x90U) != 0U) {
            word(0x90U, word(0x90U) - 1U);
        } else {
            const auto got = f_0034B0();
            d0 = got.d0;
            a0 = got.a0;
            carry = got.carry;
            if (carry) goto at_015C78;
            lng(0x70U, a0);
            if (byte(0x88U) != 0U) {
                d0_2 = d0;
            } else {
                word(0x90U, u16(difficulty(0xF1E62U)));
                d0_3 = u16(difficulty(0xF1EC8U));
                d0_2 = d0_3;
            }
            if (byte(0x88U) != 1U) {
                d0_4 = d0_2;
            } else {
                word(0x90U, u16(difficulty(0xF1E84U)));
                d0_5 = u16(difficulty(0xF1F22U));
                d0_4 = d0_5;
            }
            if (byte(0x88U) != 2U) {
                d0_6 = d0_4;
            } else {
                word(0x90U, u16(difficulty(0xF1E62U)));
                d0_6 = u16(1U);
            }
            if (byte(0x8DU) != 0x7FU && (sword(0x3CU) > 0x100 || d0_6 == 0U || byte(0x89U) == 8U)) {
                if (byte(0x89U) == 7U) {
                    d0_8 = u8(8U);
                    goto at_015B9A;
                }
                d0_7 = u16(random(7U));
                if ((shr(byte(0x8DU), d0_7 & 7U) & 1U) == 0U) {
                    if (s16(word(0x3CU) + r16(s16(d0_7 << 2) + 0x18FEAU)) >= 0x20) {
                        d0_8 = u8(d0_7);
                        goto at_015B9A;
                    }
                }
                d0_9 = u16(0U);
                d7 = u16(6U);
                while (ok) {
                    if ((shr(byte(0x8DU), d0_9 & 7U) & 1U) == 0U) {
                        if (s16(word(0x3CU) + r16(s16(d0_9 << 2) + 0x18FEAU)) >= 0x20) {
                            d0_8 = u8(d0_9);
                            break;
                        }
                    }
                    if (u16(d7 - 1U) == 0xFFFFU) goto at_015B20;
                    d0_9 = u16(d0_9 + 1U);
                    d7 = u16(d7 - 1U);
                }
                goto at_015B9A;
            }
        at_015B20:
            d0_8 = u8(7U);
        at_015B9A:
            byte(0x89U) = d0_8;
            byte(0x8CU) = 0xFFU;
        }
    }
at_015C78:
    if (byte(0x88U) != 2U) {
        if (sword(0x3CU) <= 0x90) byte(0x8AU) = 1U;
        if (sword(0x3CU) <= 0x40) byte(0x8AU) = 2U;
        if (sword(0x3CU) >= 0xE0) byte(0x8AU) = 0U;
    } else {
        if (sword(0x3CU) <= 0xA0) {
            if (sword(0x3CU) >= 0x70) {
                byte(0x8AU) = 0U;
            } else {
                if (sword(0x3CU) >= 0x40) {
                    byte(0x8AU) = 1U;
                } else {
                    byte(0x8AU) = 2U;
                }
            }
        } else {
            byte(0x8AU) = 3U;
        }
    }
    if (!bit(0x14U, 7U)) return;
    set(0x15D0AU);
}

// P1 0x015D0A..0x015D1B, state
void CampaignActor::f_015D0A() {
    mission_complete();
    w16(0x10E7BAU, 0xE0U);
    set(0x15D1CU);
    f_015D1C();
}

// P1 0x015D1C..0x015D77, state
void CampaignActor::f_015D1C() {
    if (byte(0x8CU) != 0U) {
        refresh();
        return;
    }
    sound(0x1026U);
    byte(0x89U) = 7U;
    byte(0x8AU) = 0U;
    byte(0x8CU) = 0xFFU;
    byte(0x88U) = 2U;
    emitter(0x18E8AU);
    emitter(0x18EAEU);
    emitter(0x18EE4U);
    set(0x15D78U);
    f_015D78();
}

// P1 0x015D78..0x015D8D, state
void CampaignActor::f_015D78() {
    refresh();
    if (byte(0x8CU) != 0U) return;
    set(0x15D8EU);
}

// P1 0x015D8E..0x015DB1, state
void CampaignActor::f_015D8E() {
    emitter(0x18E9CU);
    emitter(0x18EF6U);
    word(0x92U, 0x30U);
    set(0x15DB2U);
    f_015DB2();
}

// P1 0x015DB2..0x015E0B, state
void CampaignActor::f_015DB2() {
    refresh();
    if (word(0x92U) != 0U) {
        word(0x92U, word(0x92U) - 1U);
        return;
    }
    byte(0x5FU) = 0xFFU;
    byte(0x8BU) |= 4U;
    emitter(0x18F08U);
    emitter(0x18EC0U);
    emitter(0x18F1AU);
    emitter(0x18ED2U);
    set(0x15E0CU);
}

// P1 0x015E0C..0x015E53, state
void CampaignActor::f_015E0C() {
    emitter(0x18F90U);
    emitter(0x18FA2U);
    emitter(0x18FB4U);
    emitter(0x18FC6U);
    emitter(0x18FD8U);
    word(0x92U, 0x10U);
    set(0x15E54U);
    f_015E54();
}

// P1 0x015E54..0x015E71, state
void CampaignActor::f_015E54() {
    refresh();
    if (word(0x92U) != 0U) {
        word(0x92U, word(0x92U) - 1U);
        return;
    }
    set(0x15E72U);
}

// P1 0x015E72..0x015E83, state
void CampaignActor::f_015E72() {
    f_08FB18();
    byte(0x8AU) = 4U;
    set(0x15E84U);
    f_015E84();
}

// P1 0x015E84..0x015E8B, state
void CampaignActor::f_015E84() {
    refresh();
}

// P1 0x015E8C..0x015EDD, state
void CampaignActor::f_015E8C() {
    release_palettes();
    palette(0xFBU, 0U);
    palette(0xFCU, 0U);
    byte(0x12U) = byte(0x17U);
    byte(0x13U) |= 4U;
    const auto v = u16(word(0x8EU) << 2);
    f_003076(r16(s16(v) + 0x18FEAU), r16(s16(v) + 0x18FECU));
    word(0x98U, 0U);
    set(0x15EDEU);
    f_015EDE();
}

// P1 0x015EDE..0x015F41, state
void CampaignActor::f_015EDE() {
    const auto v = word(0x8EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x19012U), 0x100U);
    if ((r8(lng(0xCU) + 0x8BU) & 2U) != 0U) {
        lng(0x82U, 0x1577CU);
        word(0x86U, 0U);
        word(0x92U, 0U);
    } else {
        lng(0x82U, 0x156B8U);
        word(0x86U, 0U);
        word(0x92U, 0U);
    }
    w8(lng(0xCU) + 0x5EU, 0U);
    w32(0x10E750U, 0U);
    w32(0x10E754U, 0U);
    set(0x15F42U);
    f_015F42();
}

// P1 0x015F42..0x01600D, state
void CampaignActor::f_015F42() {
    refresh();
    tick();
    f_0166B4();
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    if (r8(a0 + 0x8AU) == 1U) set(0x1600EU);
    if (r8(a0 + 0x8AU) == 2U) set(0x1600EU);
    if (r8(a0 + 0x8AU) == 3U) set(0x161E0U);
    if (r8(a0 + 0x89U) == 7U && r8(a0 + 0x8CU) != 0U) {
        if ((r8(a0 + 0x8BU) & 2U) != 0U) {
            if (r8(a0 + 0x8CU) != 0x7FU) set(0x15EDEU);
        } else {
            set(0x1637CU);
        }
    }
    if (r8(a0 + 0x89U) == 8U && r8(a0 + 0x8CU) != 0U) {
        if ((r8(a0 + 0x8BU) & 1U) != 0U) {
            set(0x15EDEU);
        } else {
            set(0x164C2U);
        }
    }
    const auto a0_2 = lng(0xCU);
    if ((r8(a0_2 + 0x14U) & 0x80U) == 0U || (r8(a0_2 + 0x8BU) & 4U) == 0U) return;
    set(0x16608U);
}

// P1 0x01600E..0x01606B, state
void CampaignActor::f_01600E() {
    sound(0x1071U);
    if ((r8(lng(0xCU) + 0x8BU) & 2U) != 0U) {
        lng(0x82U, 0x15790U);
        word(0x86U, 0U);
        word(0x92U, 0U);
    } else {
        lng(0x82U, 0x156CCU);
        word(0x86U, 0U);
        word(0x92U, 0U);
    }
    lng(0x7AU, 0x1000U);
    lng(0x7EU, 0U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x92U, 0U);
    word(0x94U, 0U);
    set(0x1606CU);
    f_01606C();
}

// P1 0x01606C..0x016145, state
void CampaignActor::f_01606C() {
    refresh();
    tick();
    f_0166B4();
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    if (r8(a0 + 0x8AU) != 2U) {
        if (lng(0x30U) != 0x18000U) {
            const auto d0 = lng(0x7AU);
            lng(0x30U, lng(0x30U) + (s32(lng(0x30U)) <= 0x18000 ? d0 : 0U - d0));
        }
    } else {
        lng(0x30U, lng(0x30U) + lng(0x7AU));
        if (s32(lng(0x30U)) > 0x28000) lng(0x30U, 0x28000U);
    }
    w32(0x10E750U, lng(0x30U));
    w32(0x10E754U, lng(0x34U));
    const auto a0_2 = lng(0xCU);
    if (r8(a0_2 + 0x8AU) != 1U && r8(a0_2 + 0x8AU) != 2U) set(0x16146U);
    if (r8(a0_2 + 0x89U) == 7U && r8(a0_2 + 0x8CU) != 0U && r8(a0_2 + 0x8CU) != 0x7FU && (r8(a0_2 + 0x8BU) & 2U) == 0U) {
        set(0x16146U);
    }
    if (r8(a0_2 + 0x89U) != 8U || r8(a0_2 + 0x8CU) == 0U) {
        f_0166CC();
        return;
    }
    set(0x16146U);
    f_0166CC();
}

// P1 0x016146..0x016191, state
void CampaignActor::f_016146() {
    if ((r8(lng(0xCU) + 0x8BU) & 2U) != 0U) {
        lng(0x82U, 0x157B4U);
        word(0x86U, 0U);
        word(0x92U, 0U);
    } else {
        lng(0x82U, 0x156F0U);
        word(0x86U, 0U);
        word(0x92U, 0U);
    }
    lng(0x7AU, 0xC00U);
    lng(0x7EU, 0U);
    word(0x92U, 0U);
    word(0x94U, 0U);
    set(0x16192U);
    f_016192();
}

// P1 0x016192..0x0161DF, state
void CampaignActor::f_016192() {
    refresh();
    tick();
    if (f_0166B4()) set(0x15EDEU);
    w16(lng(0xCU) + 0x98U, word(0x98U));
    lng(0x30U, lng(0x30U) - lng(0x7AU));
    if (s32(lng(0x30U)) < 0) lng(0x30U, 0U);
    w32(0x10E750U, lng(0x30U));
    w32(0x10E754U, lng(0x34U));
    f_0166CC();
}

// P1 0x0161E0..0x01623D, state
void CampaignActor::f_0161E0() {
    sound(0x1071U);
    if ((r8(lng(0xCU) + 0x8BU) & 2U) != 0U) {
        lng(0x82U, 0x157E8U);
        word(0x86U, 0U);
        word(0x92U, 0U);
    } else {
        lng(0x82U, 0x15724U);
        word(0x86U, 0U);
        word(0x92U, 0U);
    }
    lng(0x7AU, 0x1000U);
    lng(0x7EU, 0U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    word(0x92U, 0U);
    word(0x94U, 0U);
    set(0x1623EU);
    f_01623E();
}

// P1 0x01623E..0x0162DD, state
void CampaignActor::f_01623E() {
    refresh();
    tick();
    f_0166B4();
    w16(lng(0xCU) + 0x98U, word(0x98U));
    if (lng(0x30U) != 0x18000U) {
        const auto d0 = lng(0x7AU);
        lng(0x30U, lng(0x30U) + (s32(lng(0x30U)) <= 0x18000 ? d0 : 0U - d0));
    }
    w32(0x10E750U, 0U - lng(0x30U));
    w32(0x10E754U, lng(0x34U));
    const auto a0 = lng(0xCU);
    if (r8(a0 + 0x8AU) != 3U) set(0x162DEU);
    if (r8(a0 + 0x89U) == 7U && r8(a0 + 0x8CU) != 0U && (r8(a0 + 0x8BU) & 2U) == 0U) set(0x162DEU);
    if (r8(a0 + 0x89U) != 8U || r8(a0 + 0x8CU) == 0U) {
        f_0166CC();
        return;
    }
    set(0x162DEU);
    f_0166CC();
}

// P1 0x0162DE..0x016329, state
void CampaignActor::f_0162DE() {
    if ((r8(lng(0xCU) + 0x8BU) & 2U) != 0U) {
        lng(0x82U, 0x1580CU);
        word(0x86U, 0U);
        word(0x92U, 0U);
    } else {
        lng(0x82U, 0x15748U);
        word(0x86U, 0U);
        word(0x92U, 0U);
    }
    lng(0x7AU, 0xC00U);
    lng(0x7EU, 0U);
    word(0x92U, 0U);
    word(0x94U, 0U);
    set(0x1632AU);
    f_01632A();
}

// P1 0x01632A..0x01637B, state
void CampaignActor::f_01632A() {
    refresh();
    tick();
    if (f_0166B4()) set(0x15EDEU);
    w16(lng(0xCU) + 0x98U, word(0x98U));
    lng(0x30U, lng(0x30U) - lng(0x7AU));
    if (s32(lng(0x30U)) < 0) lng(0x30U, 0U);
    w32(0x10E750U, 0U - lng(0x30U));
    w32(0x10E754U, lng(0x34U));
    f_0166CC();
}

// P1 0x01637C..0x01639B, state
void CampaignActor::f_01637C() {
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    anim(0x1D0CEU, 0x100U);
    set(0x1639CU);
    f_01639C();
}

// P1 0x01639C..0x0163DD, state
void CampaignActor::f_01639C() {
    refresh();
    w16(lng(0xCU) + 0x98U, word(0x98U));
    const auto d0 = u16(word(0x98U) * 4U);
    u16 d0_2{};
    if (word(0x98U) != 9U) {
        d0_2 = d0;
    } else {
        d0_2 = u16(d0 - 2U);
    }
    const auto kept = lng(0x3CU);
    word(0x3CU, word(0x3CU) + d0_2);
    if (!tick()) {
        lng(0x3CU, kept);
        return;
    }
    set(0x163DEU);
    lng(0x3CU, kept);
}

// P1 0x0163DE..0x016415, state
void CampaignActor::f_0163DE() {
    sound(0x1074U);
    anim(0x1D15AU, 0x100U);
    lng(0x82U, 0x155B0U);
    word(0x86U, 0U);
    word(0x92U, 0U);
    f_018888();
    f_018970();
    set(0x16416U);
    f_016416();
}

// P1 0x016416..0x01645B, state
void CampaignActor::f_016416() {
    refresh();
    if (f_0166B4()) set(0x1645CU);
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    const auto d0 = u16(r16(a0 + 0x98U) * 4U);
    u16 d0_2{};
    if (word(0x98U) != 9U) {
        d0_2 = d0;
    } else {
        d0_2 = u16(d0 - 2U);
    }
    const auto kept = lng(0x3CU);
    word(0x3CU, word(0x3CU) + d0_2);
    tick();
    lng(0x3CU, kept);
}

// P1 0x01645C..0x016471, state
void CampaignActor::f_01645C() {
    anim(0x1D20CU, 0x100U);
    set(0x16472U);
    f_016472();
}

// P1 0x016472..0x0164C1, state
void CampaignActor::f_016472() {
    refresh();
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    const auto d0 = u16(r16(a0 + 0x98U) * 4U);
    u16 d0_2{};
    if (word(0x98U) != 9U) {
        d0_2 = d0;
    } else {
        d0_2 = u16(d0 - 2U);
    }
    const auto kept = lng(0x3CU);
    word(0x3CU, word(0x3CU) + d0_2);
    if (!tick()) {
        lng(0x3CU, kept);
        return;
    }
    const auto a0_2 = lng(0xCU);
    w8(a0_2 + 0x5EU, 0U);
    w8(a0_2 + 0x8BU, r8(a0_2 + 0x8BU) | 2U);
    set(0x15EDEU);
    lng(0x3CU, kept);
}

// P1 0x0164C2..0x0164E1, state
void CampaignActor::f_0164C2() {
    anim(0x1D0CEU, 0x100U);
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    set(0x164E2U);
    f_0164E2();
}

// P1 0x0164E2..0x016523, state
void CampaignActor::f_0164E2() {
    refresh();
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    const auto d0 = u16(r16(a0 + 0x98U) * 4U);
    u16 d0_2{};
    if (word(0x98U) != 9U) {
        d0_2 = d0;
    } else {
        d0_2 = u16(d0 - 2U);
    }
    const auto kept = lng(0x3CU);
    word(0x3CU, word(0x3CU) + d0_2);
    if (!tick()) {
        lng(0x3CU, kept);
        return;
    }
    set(0x16524U);
    lng(0x3CU, kept);
}

// P1 0x016524..0x01654D, state
void CampaignActor::f_016524() {
    anim(0x1D1B8U, 0x100U);
    lng(0x82U, 0x15634U);
    word(0x86U, 0U);
    word(0x92U, 0U);
    f_0188FC();
    set(0x1654EU);
    f_01654E();
}

// P1 0x01654E..0x016593, state
void CampaignActor::f_01654E() {
    refresh();
    if (f_0166B4()) set(0x16594U);
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    const auto d0 = u16(r16(a0 + 0x98U) * 4U);
    u16 d0_2{};
    if (word(0x98U) != 9U) {
        d0_2 = d0;
    } else {
        d0_2 = u16(d0 - 2U);
    }
    const auto kept = lng(0x3CU);
    word(0x3CU, word(0x3CU) + d0_2);
    tick();
    lng(0x3CU, kept);
}

// P1 0x016594..0x0165B3, state
void CampaignActor::f_016594() {
    sound(0x1075U);
    anim(0x1D20CU, 0x100U);
    set(0x165B4U);
    f_0165B4();
}

// P1 0x0165B4..0x016607, state
void CampaignActor::f_0165B4() {
    refresh();
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    const auto d0 = u16(r16(a0 + 0x98U) * 4U);
    u16 d0_2{};
    if (word(0x98U) != 9U) {
        d0_2 = d0;
    } else {
        d0_2 = u16(d0 - 2U);
    }
    const auto kept = lng(0x3CU);
    word(0x3CU, word(0x3CU) + d0_2);
    if (!tick()) {
        lng(0x3CU, kept);
        return;
    }
    const auto a0_2 = lng(0xCU);
    w8(a0_2 + 0x5EU, 0U);
    w8(a0_2 + 0x8BU, r8(a0_2 + 0x8BU) & 0xFDU);
    w8(a0_2 + 0x8CU, 0U);
    set(0x15EDEU);
    lng(0x3CU, kept);
}

// P1 0x016608..0x01665F, state
void CampaignActor::f_016608() {
    sound(0x1033U);
    const auto v = word(0x8EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x19012U), 0x100U);
    lng(0x82U, 0x15840U);
    word(0x86U, 0U);
    word(0x92U, 0U);
    w32(0x10E750U, 0xFFFE0000U);
    w32(0x10E754U, 0xFFFFE000U);
    word(0x96U, 1U);
    f_09B13C();
    set(0x16660U);
    f_016660();
}

// P1 0x016660..0x0166B3, state
void CampaignActor::f_016660() {
    refresh();
    f_0166B4();
    w32(0x10E750U, 0U - r32(0x10E750U));
    const auto a0 = lng(0xCU);
    w16(a0 + 0x98U, word(0x98U));
    const auto d0 = u16(r16(a0 + 0x98U) * 4U);
    u16 d0_2{};
    if (word(0x98U) != 9U) {
        d0_2 = d0;
    } else {
        d0_2 = u16(d0 - 2U);
    }
    const auto kept = lng(0x3CU);
    word(0x3CU, word(0x3CU) + d0_2);
    tick();
    lng(0x3CU, kept);
    if (sword(0x40U) >= 0x90) return;
    word(0x40U, 0x90U);
    w32(0x10E754U, 0U);
}

// P1 0x0166B4..0x0166C1, routine
bool CampaignActor::f_0166B4() {
    if (word(0x92U) == 0U) return next_map_picture();
    const auto v = u32(word(0x92U));
    word(0x92U, v - 1U);
    return u16(v) < 1U;
}

// P1 0x0166CC..0x0166FB, routine
void CampaignActor::f_0166CC() {
    if (word(0x94U) != 0U) {
        word(0x94U, word(0x94U) - 1U);
        return;
    }
    word(0x94U, 0x20U);
    emitter(0x18F6CU);
    emitter(0x18F7EU);
}

// P1 0x0166FC..0x01678B, state
void CampaignActor::f_0166FC() {
    release_palettes();
    palette(0xFBU, 0U);
    palette(0xFCU, 0U);
    flash_palette(0x147U);
    byte(0x12U) = byte(0x17U);
    byte(0x13U) |= 4U;
    word(0x4EU, u16(difficulty(0xF1E1EU)));
    word(0x78U, word(0x4EU));
    const auto v = u16(word(0x8EU) << 2);
    f_003076(r16(s16(v) + 0x18FEAU), r16(s16(v) + 0x18FECU));
    const auto v_2 = word(0x8EU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x19012U), 0x100U);
    byte(0x8AU) = 0U;
    set(0x167BEU);
}

// P1 0x0167BE..0x01685B, state
void CampaignActor::f_0167BE() {
    if ((r8(lng(0xCU) + 0x8BU) & 8U) != 0U) {
        lng(0x50U, 0U);
    } else {
        lng(0x50U, 0x18B08U);
    }
    refresh();
    tick();
    const auto a0 = lng(0xCU);
    if (r8(a0 + 0x8CU) != 0U && byte(0x89U) == r8(a0 + 0x89U)) set(0x1685CU);
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        f_01706C();
        const auto a0_2 = lng(0xCU);
        w8(a0_2 + 0x8DU, r8(a0_2 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
        set(0x1722AU);
    }
    f_017BCC();
    if (!f_0179C2()) return;
    f_01706C();
    const auto a0_3 = lng(0xCU);
    w8(a0_3 + 0x8DU, r8(a0_3 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    set(0x171B4U);
}

// P1 0x01685C..0x0168D9, state
void CampaignActor::f_01685C() {
    anim(r32(s16(word(0x8EU) << 2) + 0x19046U), 0x100U);
    const auto a0 = lng(0xCU);
    lng(0x70U, r32(a0 + 0x70U));
    byte(0x88U) = r8(a0 + 0x88U);
    if (byte(0x88U) == 0U) {
        word(0x90U, u16(difficulty(0xF1F7CU)));
        word(0x96U, u16(difficulty(0xF1FB0U)));
    }
    if (byte(0x88U) != 1U) {
        f_0168DA();
        return;
    }
    const auto d0 = u16(difficulty(0xF1F9EU));
    word(0x90U, d0);
    const auto d0_2 = u16(difficulty(0xF1FD2U));
    word(0x96U, d0_2);
    f_0168DA();
}

// P1 0x0168DA..0x0168FB, state
void CampaignActor::f_0168DA() {
    if (word(0x96U) != 0U) {
        byte(0x8BU) = 0U;
        spawn(0x1708AU, 0x1DU);
        set(0x168FCU);
        f_0168FC();
        return;
    }
    f_01706C();
    byte(0x8AU) = 0U;
    anim(r32(r32(byte(0x9AU) + 0x1903AU) + s16(word(0x8EU) << 2)), 0x100U);
    set(0x167BEU);
    f_0167BE();
}

// P1 0x0168FC..0x016975, state
void CampaignActor::f_0168FC() {
    refresh();
    tick();
    if (bit(0x8BU, 0U)) set(0x16976U);
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        f_01706C();
        const auto a0 = lng(0xCU);
        w8(a0 + 0x8DU, r8(a0 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
        byte(0x8BU) |= 2U;
        set(0x1722AU);
    }
    f_017BCC();
    if (!f_0179C2()) return;
    f_01706C();
    const auto a0_2 = lng(0xCU);
    w8(a0_2 + 0x8DU, r8(a0_2 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    byte(0x8BU) |= 2U;
    set(0x171B4U);
}

// P1 0x016976..0x0169AF, state
void CampaignActor::f_016976() {
    anim(r32(s16(word(0x8EU) << 2) + 0x19046U), 0x100U);
    word(0x92U, word(0x90U));
    f_017A4A();
    spawn(0x1712CU, 0x1DU);
    set(0x169B0U);
    f_0169B0();
}

// P1 0x0169B0..0x016A67, state
void CampaignActor::f_0169B0() {
    if (word(0x92U) != 0U) word(0x92U, word(0x92U) - 1U);
    refresh();
    if (tick()) {
        anim(r32(s16(word(0x8EU) << 2) + 0x19046U), 0x100U);
        if (f_017A1A()) {
            if (word(0x92U) != 0U) {
                f_017A4A();
            } else {
                byte(0x8BU) |= 2U;
                set(0x16A68U);
            }
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        f_01706C();
        const auto a0 = lng(0xCU);
        w8(a0 + 0x8DU, r8(a0 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
        byte(0x8BU) |= 2U;
        set(0x1722AU);
    }
    f_017BCC();
    if (!f_0179C2()) return;
    f_01706C();
    const auto a0_2 = lng(0xCU);
    w8(a0_2 + 0x8DU, r8(a0_2 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    byte(0x8BU) |= 2U;
    set(0x171B4U);
}

// P1 0x016A68..0x016AA9, state
void CampaignActor::f_016A68() {
    anim(r32(r32(byte(0x9AU) + 0x19062U) + s16(word(0x8EU) << 2)), 0x100U);
    word(0x74U, r16(lng(0x70U) + 0x3CU));
    word(0x76U, 0x130U);
    f_017C3E();
    word(0x96U, word(0x96U) - 1U);
    set(0x16AAAU);
    f_016AAA();
}

// P1 0x016AAA..0x016AF3, state
void CampaignActor::f_016AAA() {
    refresh();
    if (tick()) set(0x168DAU);
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_017BCC();
        return;
    }
    f_01706C();
    const auto a0 = lng(0xCU);
    w8(a0 + 0x8DU, r8(a0 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    set(0x1722AU);
    f_017BCC();
}

// P1 0x016AF4..0x016B91, state
void CampaignActor::f_016AF4() {
    release_palettes();
    palette(0xFBU, 0U);
    palette(0xFCU, 0U);
    palette(0xFCU, 0U);
    flash_palette(0x147U);
    byte(0x12U) = byte(0x17U);
    byte(0x13U) |= 4U;
    word(0x4EU, u16(difficulty(0xF1E40U)));
    word(0x78U, word(0x4EU));
    const auto v = u16(word(0x8EU) << 2);
    f_003076(r16(s16(v) + 0x18FEAU), r16(s16(v) + 0x18FECU));
    const auto v_2 = word(0x8EU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x19012U), 0x100U);
    byte(0x8AU) = 0U;
    set(0x16BC4U);
}

// P1 0x016BC4..0x016CBB, state
void CampaignActor::f_016BC4() {
    refresh();
    if (word(0x8EU) != 3U) {
        if ((r8(lng(0xCU) + 0x8BU) & 8U) != 0U) {
            lng(0x50U, 0U);
        } else {
            lng(0x50U, 0x18B3CU);
        }
        tick();
    } else {
        const auto a0 = lng(0xCU);
        const auto d0 = u16(r16(a0 + 0x98U) * 4U);
        if ((r8(a0 + 0x8BU) & 8U) != 0U) {
            lng(0x50U, 0U);
        } else {
            lng(0x50U, r32(s16(d0) + 0x18B14U));
        }
        u16 d0_2{};
        if (r16(a0 + 0x98U) != 9U) {
            d0_2 = d0;
        } else {
            d0_2 = u16(d0 - 2U);
        }
        const auto kept = lng(0x3CU);
        word(0x3CU, word(0x3CU) + d0_2);
        tick();
        lng(0x3CU, kept);
    }
    const auto a0_2 = lng(0xCU);
    if (r8(a0_2 + 0x8CU) != 0U && byte(0x89U) == r8(a0_2 + 0x89U)) set(0x16CBCU);
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        f_01706C();
        const auto a0_3 = lng(0xCU);
        w8(a0_3 + 0x8DU, r8(a0_3 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
        set(0x1722AU);
    }
    f_017BCC();
    if (!f_0179C2()) return;
    f_01706C();
    const auto a0_4 = lng(0xCU);
    w8(a0_4 + 0x8DU, r8(a0_4 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    set(0x171B4U);
}

// P1 0x016CBC..0x016D39, state
void CampaignActor::f_016CBC() {
    anim(r32(s16(word(0x8EU) << 2) + 0x19046U), 0x100U);
    const auto a0 = lng(0xCU);
    lng(0x70U, r32(a0 + 0x70U));
    byte(0x88U) = r8(a0 + 0x88U);
    if (byte(0x88U) == 0U) {
        word(0x90U, u16(difficulty(0xF1F7CU)));
        word(0x96U, u16(difficulty(0xF1FB0U)));
    }
    if (byte(0x88U) != 1U) {
        f_016D3A();
        return;
    }
    const auto d0 = u16(difficulty(0xF1F9EU));
    word(0x90U, d0);
    const auto d0_2 = u16(difficulty(0xF1FD2U));
    word(0x96U, d0_2);
    f_016D3A();
}

// P1 0x016D3A..0x016D5B, state
void CampaignActor::f_016D3A() {
    if (word(0x96U) != 0U) {
        byte(0x8BU) = 0U;
        spawn(0x1708AU, 0x1DU);
        set(0x16D5CU);
        f_016D5C();
        return;
    }
    f_01706C();
    byte(0x8AU) = 0U;
    anim(r32(r32(byte(0x9AU) + 0x1903AU) + s16(word(0x8EU) << 2)), 0x100U);
    set(0x16BC4U);
    f_016BC4();
}

// P1 0x016D5C..0x016E19, state
void CampaignActor::f_016D5C() {
    refresh();
    if (word(0x8EU) != 3U) {
        tick();
    } else {
        const auto a0 = lng(0xCU);
        const auto d0 = u16(r16(a0 + 0x98U) * 4U);
        lng(0x50U, r32(s16(d0) + 0x18B14U));
        u16 d0_2{};
        if (r16(a0 + 0x98U) != 9U) {
            d0_2 = d0;
        } else {
            d0_2 = u16(d0 - 2U);
        }
        const auto kept = lng(0x3CU);
        word(0x3CU, word(0x3CU) + d0_2);
        tick();
        lng(0x3CU, kept);
    }
    if (bit(0x8BU, 0U)) set(0x16E1AU);
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        f_01706C();
        const auto a0_2 = lng(0xCU);
        w8(a0_2 + 0x8DU, r8(a0_2 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
        byte(0x8BU) |= 2U;
        set(0x1722AU);
    }
    f_017BCC();
    if (!f_0179C2()) return;
    f_01706C();
    const auto a0_3 = lng(0xCU);
    w8(a0_3 + 0x8DU, r8(a0_3 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    byte(0x8BU) |= 2U;
    set(0x171B4U);
}

// P1 0x016E1A..0x016E53, state
void CampaignActor::f_016E1A() {
    anim(r32(s16(word(0x8EU) << 2) + 0x19046U), 0x100U);
    word(0x92U, word(0x90U));
    f_017A4A();
    spawn(0x1712CU, 0x1DU);
    set(0x16E54U);
    f_016E54();
}

// P1 0x016E54..0x016F91, state
void CampaignActor::f_016E54() {
    if (word(0x92U) != 0U) word(0x92U, word(0x92U) - 1U);
    refresh();
    if (word(0x8EU) != 3U) {
        if (tick()) {
            anim(r32(s16(word(0x8EU) << 2) + 0x19046U), 0x100U);
            if (f_017A1A()) {
                if (word(0x92U) != 0U) {
                    f_017A4A();
                } else {
                    byte(0x8BU) |= 2U;
                    set(0x16F92U);
                }
            }
        }
    } else {
        const auto a0 = lng(0xCU);
        const auto d0 = u16(r16(a0 + 0x98U) * 4U);
        lng(0x50U, r32(s16(d0) + 0x18B14U));
        u16 d0_2{};
        if (r16(a0 + 0x98U) != 9U) {
            d0_2 = d0;
        } else {
            d0_2 = u16(d0 - 2U);
        }
        const auto kept = lng(0x3CU);
        word(0x3CU, word(0x3CU) + d0_2);
        if (tick()) {
            anim(r32(s16(word(0x8EU) << 2) + 0x19046U), 0x100U);
            if (f_017A1A()) {
                if (word(0x92U) != 0U) {
                    f_017A4A();
                } else {
                    byte(0x8BU) |= 2U;
                    set(0x16F92U);
                }
            }
        }
        lng(0x3CU, kept);
    }
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        f_01706C();
        byte(0x8BU) |= 2U;
        const auto a0_2 = lng(0xCU);
        w8(a0_2 + 0x8DU, r8(a0_2 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
        set(0x1722AU);
    }
    f_017BCC();
    if (!f_0179C2()) return;
    f_01706C();
    const auto a0_3 = lng(0xCU);
    w8(a0_3 + 0x8DU, r8(a0_3 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    byte(0x8BU) |= 2U;
    set(0x171B4U);
}

// P1 0x016F92..0x016FD3, state
void CampaignActor::f_016F92() {
    anim(r32(r32(byte(0x9AU) + 0x19062U) + s16(word(0x8EU) << 2)), 0x100U);
    word(0x74U, r16(lng(0x70U) + 0x3CU));
    word(0x76U, 0x130U);
    f_017C3E();
    word(0x96U, word(0x96U) - 1U);
    set(0x16FD4U);
    f_016FD4();
}

// P1 0x016FD4..0x01706B, state
void CampaignActor::f_016FD4() {
    refresh();
    if (word(0x8EU) != 3U) {
        if (tick()) set(0x16D3AU);
    } else {
        const auto a0 = lng(0xCU);
        const auto d0 = u16(r16(a0 + 0x98U) * 4U);
        lng(0x50U, r32(s16(d0) + 0x18B14U));
        u16 d0_2{};
        if (r16(a0 + 0x98U) != 9U) {
            d0_2 = d0;
        } else {
            d0_2 = u16(d0 - 2U);
        }
        const auto kept = lng(0x3CU);
        word(0x3CU, word(0x3CU) + d0_2);
        if (tick()) set(0x16D3AU);
        lng(0x3CU, kept);
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_017BCC();
        return;
    }
    f_01706C();
    const auto a0_2 = lng(0xCU);
    w8(a0_2 + 0x8DU, r8(a0_2 + 0x8DU) | shl(1U, word(0x8EU) & 7U));
    set(0x1722AU);
    f_017BCC();
}

// P1 0x01706C..0x017089, routine
void CampaignActor::f_01706C() {
    const auto a0 = lng(0xCU);
    if (byte(0x89U) != r8(a0 + 0x89U) || r8(a0 + 0x8CU) == 0U) return;
    w8(a0 + 0x8CU, 0U);
}

// P1 0x01708A..0x0170EF, state
void CampaignActor::f_01708A() {
    f_003076(u16(0U), u16(0U));
    release_palettes();
    palette(0xFCU, 0U);
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) + 8U);
    byte(0x13U) |= 4U;
    const auto a1 = lng(0xCU);
    anim(r32(r32(r8(a1 + 0x9AU) + 0x1916EU) + s16(r16(a1 + 0x8EU) << 2)), 0x100U);
    set(0x170F0U);
    f_0170F0();
}

// P1 0x0170F0..0x01712B, state
void CampaignActor::f_0170F0() {
    refresh();
    if (tick()) {
        w8(lng(0xCU) + 0x8BU, r8(lng(0xCU) + 0x8BU) | 1U);
        leave();
        return;
    }
    const auto a0 = lng(0xCU);
    if ((r8(a0 + 0x8BU) & 2U) == 0U) return;
    w8(a0 + 0x8BU, r8(a0 + 0x8BU) | 1U);
    leave();
}

// P1 0x01712C..0x017187, state
void CampaignActor::f_01712C() {
    f_003076(u16(0U), u16(0U));
    release_palettes();
    palette(0xFCU, 0U);
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) + 8U);
    byte(0x13U) |= 4U;
    anim(r32(s16(r16(lng(0xCU) + 0x8EU) << 2) + 0x191CEU), 0x100U);
    set(0x17188U);
    f_017188();
}

// P1 0x017188..0x0171B3, state
void CampaignActor::f_017188() {
    byte(0x9AU) = r8(lng(0xCU) + 0x9AU);
    refresh();
    tick();
    if ((r8(lng(0xCU) + 0x8BU) & 2U) == 0U) return;
    leave();
}

// P1 0x0171B4..0x0171D5, state
void CampaignActor::f_0171B4() {
    word(0x26U, 0U);
    word(0x92U, u16(random(0x20U)) + 4U);
    lng(0x50U, 0U);
    set(0x171D6U);
    f_0171D6();
}

// P1 0x0171D6..0x017229, state
void CampaignActor::f_0171D6() {
    refresh();
    if (word(0x8EU) != 3U) {
        tick();
    } else {
        const auto a0 = lng(0xCU);
        const auto d0 = u16(r16(a0 + 0x98U) * 4U);
        u16 d0_2{};
        if (r16(a0 + 0x98U) != 9U) {
            d0_2 = d0;
        } else {
            d0_2 = u16(d0 - 1U);
        }
        const auto kept = lng(0x3CU);
        word(0x3CU, word(0x3CU) + d0_2);
        tick();
        lng(0x3CU, kept);
    }
    const auto v = u32(word(0x92U));
    word(0x92U, v - 1U);
    if (u16(v) != 1U) return;
    set(0x1722AU);
}

// P1 0x01722A..0x017291, state
void CampaignActor::f_01722A() {
    sound(0x1021U);
    const auto a0 = u32(spawn(0x5096U, 0x2CU).a0);
    place(a0, 0U, 0U);
    lng(0x50U, 0U);
    const auto v = word(0x8EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x19116U), 0x100U);
    const auto a0_2 = lng(0xCU);
    const auto v_3 = u8(word(0x8EU));
    if ((shr(r8(a0_2 + 0x8DU), v_3 & 7U) & 1U) == 0U) w8(a0_2 + 0x8DU, r8(a0_2 + 0x8DU) | shl(1U, v_3 & 7U));
    byte(0x5AU) = 0xFFU;
    set(0x17292U);
    f_017292();
}

// P1 0x017292..0x0172EB, state
void CampaignActor::f_017292() {
    refresh();
    if (word(0x8EU) != 3U) {
        tick();
    } else {
        const auto a0 = lng(0xCU);
        const auto d0 = u16(r16(a0 + 0x98U) * 4U);
        u16 d0_2{};
        if (r16(a0 + 0x98U) != 9U) {
            d0_2 = d0;
        } else {
            d0_2 = u16(d0 - 1U);
        }
        const auto kept = lng(0x3CU);
        word(0x3CU, word(0x3CU) + d0_2);
        tick();
        lng(0x3CU, kept);
    }
    if ((r8(lng(0xCU) + 0x8BU) & 4U) == 0U) return;
    leave();
}

// P1 0x0172EC..0x017339, state
void CampaignActor::f_0172EC() {
    release_palettes();
    palette(0xF3U, 0U);
    flash_palette(0x146U);
    byte(0x13U) |= 4U;
    word(0x4EU, 0x3000U);
    word(0x78U, word(0x4EU));
    const auto v = u16(word(0x8EU) << 2);
    f_003076(r16(s16(v) + 0x18FEAU), r16(s16(v) + 0x18FECU));
    f_017342();
}

// P1 0x017342..0x017397, state
void CampaignActor::f_017342() {
    if ((r8(lng(0xCU) + 0x8BU) & 1U) != 0U) {
        anim(0x1C8BAU, 0x100U);
    } else {
        const auto v = word(0x8EU);
        const auto v_2 = u16(v + v);
        anim(r32(s16(v_2 + v_2) + 0x19012U), 0x100U);
    }
    byte(0x8AU) = 0U;
    word(0x26U, 0x100U);
    lng(0x50U, 0U);
    set(0x17398U);
    f_017398();
}

// P1 0x017398..0x01741D, state
void CampaignActor::f_017398() {
    refresh();
    tick();
    const auto a0 = lng(0xCU);
    if (r8(a0 + 0x8CU) != 0U) {
        if (byte(0x89U) == r8(a0 + 0x89U)) {
            if ((r8(a0 + 0x8BU) & 1U) != 0U) {
                set(0x174A8U);
            } else {
                if ((r8(a0 + 0x8BU) & 2U) != 0U) set(0x1741EU);
            }
        }
        if (r8(a0 + 0x89U) == 8U && (r8(a0 + 0x8BU) & 1U) != 0U) set(0x17652U);
    }
    if (hurt()) byte(0x58U) = 0U;
    f_017C02();
    if (!f_0179DE()) return;
    lng(0x50U, 0U);
}

// P1 0x01741E..0x01745B, state
void CampaignActor::f_01741E() {
    anim(0x1CC2AU, 0x100U);
    byte(0x88U) = r8(lng(0xCU) + 0x88U);
    if (byte(0x88U) != 2U) {
        word(0x26U, 0x100U);
    } else {
        word(0x26U, 0x200U);
    }
    byte(0x9AU) = 0U;
    set(0x1745CU);
    f_01745C();
}

// P1 0x01745C..0x0174A7, state
void CampaignActor::f_01745C() {
    refresh();
    if (tick()) {
        if (!f_0179DE()) {
            set(0x174A8U);
        } else {
            set(0x1773EU);
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    f_017C02();
    if (!f_0179DE()) return;
    lng(0x50U, 0U);
}

// P1 0x0174A8..0x017509, state
void CampaignActor::f_0174A8() {
    word(0x26U, 0x100U);
    const auto a0 = lng(0xCU);
    w8(a0 + 0x8BU, r8(a0 + 0x8BU) | 1U);
    byte(0x88U) = r8(a0 + 0x88U);
    if (r8(a0 + 0x88U) == 0U) {
        word(0x96U, u16(difficulty(0xF209EU)));
        f_01750A();
        return;
    }
    if (r8(a0 + 0x88U) != 1U) {
        word(0x96U, u16(difficulty(0xF20E2U)));
        f_01750A();
        return;
    }
    word(0x96U, u16(difficulty(0xF20C0U)));
    f_01750A();
}

// P1 0x01750A..0x01757D, state
void CampaignActor::f_01750A() {
    if (word(0x96U) == 0U) {
        w8(lng(0xCU) + 0x8CU, 0U);
        f_017342();
        return;
    }
    anim(0x1C8BAU, 0x100U);
    const auto a0 = lng(0xCU);
    lng(0x70U, r32(a0 + 0x70U));
    if (r8(a0 + 0x88U) == 0U) {
        word(0x90U, u16(difficulty(0xF2038U)));
        set(0x1757EU);
        f_01757E();
        return;
    }
    if (r8(a0 + 0x88U) != 1U) {
        word(0x90U, u16(difficulty(0xF207CU)));
        set(0x1757EU);
        f_01757E();
        return;
    }
    word(0x90U, u16(difficulty(0xF205AU)));
    set(0x1757EU);
    f_01757E();
}

// P1 0x01757E..0x01760D, state
void CampaignActor::f_01757E() {
    refresh();
    if (tick()) {
        anim(0x1C8BAU, 0x100U);
        f_017A94();
    }
    if (word(0x90U) != 0U) {
        word(0x90U, word(0x90U) - 1U);
    } else {
        if (!bit(0x9AU, 0U)) {
            if (sword(0x3CU) < 0x30) {
                w8(lng(0xCU) + 0x8CU, 0x7FU);
            } else {
                set(0x1760EU);
            }
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    f_017C02();
    if (!f_0179DE()) return;
    lng(0x50U, 0U);
    if (bit(0x9AU, 0U)) return;
    set(0x17652U);
}

// P1 0x01760E..0x017623, state
void CampaignActor::f_01760E() {
    anim(0x1C910U, 0x100U);
    set(0x17624U);
    f_017624();
}

// P1 0x017624..0x017651, state
void CampaignActor::f_017624() {
    refresh();
    if (tick()) {
        word(0x96U, word(0x96U) - 1U);
        set(0x1750AU);
    }
    if (!hurt()) {
        f_017C02();
        return;
    }
    byte(0x58U) = 0U;
    f_017C02();
}

// P1 0x017652..0x01766B, state
void CampaignActor::f_017652() {
    anim(0x1C8BAU, 0x100U);
    byte(0x9BU) = 0U;
    set(0x1766CU);
    f_01766C();
}

// P1 0x01766C..0x0176CF, state
void CampaignActor::f_01766C() {
    refresh();
    if (tick()) {
        anim(0x1C8BAU, 0x100U);
        if (f_017A1A()) {
            if (!f_0179DE()) {
                set(0x176D0U);
            } else {
                set(0x1773EU);
            }
        }
    }
    if (hurt()) byte(0x58U) = 0U;
    f_017C02();
    if (!f_0179DE()) return;
    lng(0x50U, 0U);
}

// P1 0x0176D0..0x017709, state
void CampaignActor::f_0176D0() {
    anim(0x1CD80U, 0x100U);
    byte(0x88U) = r8(lng(0xCU) + 0x88U);
    if (byte(0x88U) != 2U) {
        word(0x26U, 0x100U);
        set(0x1770AU);
        f_01770A();
        return;
    }
    word(0x26U, 0x200U);
    set(0x1770AU);
    f_01770A();
}

// P1 0x01770A..0x01773D, state
void CampaignActor::f_01770A() {
    refresh();
    if (tick()) {
        w8(lng(0xCU) + 0x8BU, r8(lng(0xCU) + 0x8BU) & 0xFEU);
        set(0x17342U);
    }
    if (!hurt()) {
        f_017C02();
        return;
    }
    byte(0x58U) = 0U;
    f_017C02();
}

// P1 0x01773E..0x017743, state
void CampaignActor::f_01773E() {
    set(0x17744U);
    f_017744();
}

// P1 0x017744..0x017771, state
void CampaignActor::f_017744() {
    lng(0x50U, 0U);
    refresh();
    tick();
    const auto a0 = lng(0xCU);
    w8(a0 + 0x8CU, 0U);
    if ((r8(a0 + 0x8BU) & 4U) == 0U) return;
    set(0x17772U);
}

// P1 0x017772..0x017787, state
void CampaignActor::f_017772() {
    anim(0x1CFE8U, 0x100U);
    set(0x17788U);
    f_017788();
}

// P1 0x017788..0x017795, state
void CampaignActor::f_017788() {
    refresh();
    tick();
}

// P1 0x017796..0x0177C9, state
void CampaignActor::f_017796() {
    release_palettes();
    palette(0xFBU, 0U);
    byte(0x13U) |= 4U;
    const auto v = u16(word(0x8EU) << 2);
    f_003076(r16(s16(v) + 0x18FEAU), r16(s16(v) + 0x18FECU));
    f_0177CA();
}

// P1 0x0177CA..0x0177EB, state
void CampaignActor::f_0177CA() {
    const auto v = word(0x8EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x19012U), 0x100U);
    set(0x177ECU);
    f_0177EC();
}

// P1 0x0177EC..0x017819, state
void CampaignActor::f_0177EC() {
    refresh();
    tick();
    const auto a0 = lng(0xCU);
    if (r8(a0 + 0x5EU) != 0U) set(0x1781AU);
    if (r8(a0 + 0x5FU) == 0U) return;
    leave();
}

// P1 0x01781A..0x01782F, state
void CampaignActor::f_01781A() {
    anim(0x1D006U, 0x100U);
    set(0x17830U);
    f_017830();
}

// P1 0x017830..0x017865, state
void CampaignActor::f_017830() {
    refresh();
    tick();
    const auto a0 = u32(a + 0x20U);
    u32 a0_2{};
    if (byte(0x8AU) == 0U) {
        a0_2 = a0;
    } else {
        const auto a0_3 = lng(0xCU);
        if (r8(a0_3 + 0x5EU) != 0U) {
            a0_2 = a0_3;
        } else {
            set(0x177CAU);
            a0_2 = a0_3;
        }
    }
    if (r8(a0_2 + 0x5FU) == 0U) return;
    leave();
}

// P1 0x017866..0x0178C7, state
void CampaignActor::f_017866() {
    palette(0x28AU, 0U);
    word(0x64U, 0xFFF1U);
    word(0x1EU, 0xFFF1U);
    const auto got = polar(0x50000U, 0x40U);
    const auto d0 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0);
    lng(0x34U, d1);
    anim(0x1D5F0U, 0x100U);
    word(0x96U, 0U);
    if ((u8(rng()) & 1U) == 0U) {
        set(0x178C8U);
        f_0178C8();
        return;
    }
    byte(0x13U) |= 1U;
    set(0x178C8U);
    f_0178C8();
}

// P1 0x0178C8..0x017915, state
void CampaignActor::f_0178C8() {
    if (sword(0x96U) < 0xFF) {
        word(0x96U, word(0x96U) + 8U);
        if (sword(0x96U) >= 0xFF) word(0x96U, 0xFFU);
    } else {
        word(0x96U, 0xFFU);
    }
    const auto v = u8(word(0x96U));
    byte(0x1CU) = v;
    byte(0x1DU) = v;
    advance();
    lng(0x34U, lng(0x34U) - 0x4000U);
    tick();
    f_017946();
    if (gone) return;
}

// P1 0x017916..0x01792D, routine
void CampaignActor::f_017916() {
    if (!offscreen(0x18AF8U)) return;
    leave();
}

// P1 0x01792E..0x017945, routine
void CampaignActor::f_01792E() {
    if (!offscreen(0x18AF8U, false)) return;
    leave();
}

// P1 0x017946..0x01795D, routine
void CampaignActor::f_017946() {
    if (!offscreen(0x18B00U)) return;
    leave();
}

// P1 0x01795E..0x0179C1, routine
void CampaignActor::f_01795E() {
    if (byte(0x8DU) == 0x7FU) {
        byte(0x88U) = 2U;
        return;
    }
    const auto v = word(0x4EU);
    if (s16(v) <= sword(0x6EU)) {
        byte(0x88U) = 2U;
        return;
    }
    if (s16(v) <= sword(0x6CU)) {
        byte(0x88U) = 1U;
        return;
    }
    auto d0 = u16(0U);
    auto d1 = u16(0U);
    u16 d1_2{};
    while (ok) {
        d1_2 = (shr(byte(0x8DU), d0 & 7U) & 1U) != 0U ? d1 : u16(d1 + 1U);
        if (s16(d0 + 1U) > 7) break;
        d0 = u16(d0 + 1U);
        d1 = d1_2;
    }
    if (s16(d1_2) > 3) return;
    byte(0x88U) = 1U;
}

// P1 0x0179C2..0x0179DD, routine
bool CampaignActor::f_0179C2() {
    return r8(lng(0xCU) + 0x88U) != 2U ? false : true;
}

// P1 0x0179DE..0x0179F9, routine
bool CampaignActor::f_0179DE() {
    return (r8(lng(0xCU) + 0x14U) & 0x80U) != 0U ? true : false;
}

// P1 0x0179FA..0x017A19, routine
bool CampaignActor::f_0179FA() {
    return (r8(r32(lng(0xCU) + 0xCU) + 0x14U) & 0x80U) != 0U ? true : false;
}

// P1 0x017A1A..0x017A2B, routine
bool CampaignActor::f_017A1A() {
    const auto v = u32(byte(0x9AU));
    if (u8(v) == byte(0x9BU)) return true;
    if (s8(v) >= s8(byte(0x9BU))) {
        byte(0x9AU) = u8(byte(0x9AU) - 1U);
        return false;
    }
    byte(0x9AU) = u8(byte(0x9AU) + 1U);
    return false;
}

// P1 0x017A4A..0x017A93, routine
void CampaignActor::f_017A4A() {
    const auto a0 = lng(0x70U);
    const auto kept = r32(a0 + 0x40U);
    w32(a0 + 0x40U, 0x1300000U);
    const u16 d0 = f_003594(a0);
    w32(a0 + 0x40U, kept);
    if (s16(d0) <= 0xA8) {
        byte(0x9BU) = 0U;
        return;
    }
    if (s16(d0) < 0xD8) {
        byte(0x9BU) = 4U;
        return;
    }
    byte(0x9BU) = 8U;
}

// P1 0x017A94..0x017AED, routine
void CampaignActor::f_017A94() {
    f_017A1A();
    if (bit(0x9AU, 0U)) return;
    const auto a0 = lng(0x70U);
    const auto kept = r32(a0 + 0x40U);
    w32(a0 + 0x40U, 0x1300000U);
    const auto kept_2 = lng(0x40U);
    lng(0x40U, lng(0x40U) + 0x700000U);
    const u16 d0 = f_003594(a0);
    lng(0x40U, kept_2);
    w32(a0 + 0x40U, kept);
    auto d1 = u16(0U);
    while (ok) {
        if (s16(d0) <= s16(r16(0x17AEEU + s16(d1)))) break;
        d1 = u16(d1 + 4U);
    }
    byte(0x9BU) = u8(r16(0x17AEEU + 2U + s16(d1)));
}

// P1 0x017B12..0x017BCB, routine
void CampaignActor::f_017B12() {
    w32(0x10E750U, 0U);
    w32(0x10E754U, 0U);
    hide_layer(0x10D5BEU);
    f_096B3E(0x10D5BEU);
    f_096B50(0x10D5BEU);
    f_002EAA(word(0x28U), word(0x2CU), 0x10D5BEU, 0x10E76AU);
    f_09AD46(u8(3U), 0x10D5BEU);
    w8(0x10D63EU, r8(0x10D63EU) & 0xFDU);
    w8(0x10D63EU, r8(0x10D63EU) & 0xFBU);
    w8(0x10D63EU, r8(0x10D63EU) | 8U);
    f_096A74(u16(0U), u16(0U), 0x10D5BEU, 0x154CAU, 0x1557EU);
    layer_rect_and_sync(0x10D5BEU, 0U, 0U, 0x14U, 0xDU);
    f_096B86(0x10D5BEU);
    redraw_layer(0x10D5BEU);
    f_096842(0x10D5BEU);
    f_002EA6(u16(0xA8U), u16(0xFF40U), 0x10D5BEU);
}

// P1 0x017BCC..0x017C01, routine
void CampaignActor::f_017BCC() {
    const auto v = u32(word(0x78U));
    if (u16(v) == word(0x4EU)) return;
    const auto a0 = lng(0xCU);
    const auto v_2 = u16(r16(a0 + 0x4EU) - (v - word(0x4EU)));
    w16(a0 + 0x4EU, v_2);
    if (s16(v_2) < 0) {
        w16(a0 + 0x4EU, 0U);
        w8(a0 + 0x14U, r8(a0 + 0x14U) | 0x80U);
        w8(a0 + 0x5BU, byte(0x5BU));
    }
    word(0x78U, word(0x4EU));
}

// P1 0x017C02..0x017C3D, routine
void CampaignActor::f_017C02() {
    const auto v = u32(word(0x78U));
    if (u16(v) == word(0x4EU)) return;
    const auto a0 = lng(0xCU);
    const auto v_2 = u16(r16(a0 + 0x4EU) - (v - word(0x4EU)));
    w16(a0 + 0x4EU, v_2);
    if (s16(v_2) < 0) {
        w16(a0 + 0x4EU, 0U);
        w8(a0 + 0x14U, r8(a0 + 0x14U) | 0x80U);
        w8(a0 + 0x5BU, byte(0x5BU));
    }
    word(0x4EU, word(0x78U));
    byte(0x14U) &= 0x7FU;
}

// P1 0x017C3E..0x017CF9, routine
void CampaignActor::f_017C3E() {
    const auto a0 = lng(0x70U);
    const auto kept = r32(a0 + 0x40U);
    w32(a0 + 0x40U, 0x1300000U);
    const u16 d0 = f_003594(a0);
    w32(a0 + 0x40U, kept);
    const u32 v = ((byte(0x9AU) + 1U) & 0xEU) >> 2;
    const auto v_2 = word(0x74U);
    word(0x74U, s16(d0) > 0xA8 ? (s16(d0) < 0xD8 ? (u16(v) == 1U ? v_2 : (u16(v) != 0U ? word(0x3CU) + 0x28U : word(0x3CU) - 0x28U)) : (u16(v) == 2U ? v_2 : (u16(v) != 0U ? word(0x3CU) + 0x10U : word(0x3CU) - 0x28U))) : (u16(v) == 0U ? v_2 : (u16(v) != 2U ? word(0x3CU) - 0x10U : word(0x3CU) + 0x28U)));
}

// P1 0x017CFA..0x017D49, animation callback
void CampaignActor::f_017CFA() {
    sound(0x1066U);
    const auto a0 = u32(spawn(0x17E4AU, 0x1DU).a0);
    const auto d1 = u16(byte(0x9AU));
    const auto v = u16(d1 + d1);
    w8(a0 + 0x9AU, r16(s16(v) + 0x17D50U));
    place(a0, r16(s16(v) + 0x17D4AU), r16(s16(v) + 0x17D4CU));
    w32(a0 + 0x70U, lng(0x70U));
    w16(a0 + 0x74U, word(0x74U));
    w16(a0 + 0x76U, word(0x76U));
}

// P1 0x017D62..0x017DBD, animation callback
void CampaignActor::f_017D62() {
    sound(0x1066U);
    const auto a0 = u32(spawn(0x17E4AU, 0x1DU).a0);
    const auto d1 = u16(byte(0x9AU));
    const auto v = u16(d1 + d1);
    w8(a0 + 0x9AU, r16(s16(v) + 0x17DC4U));
    const auto v_2 = r16(s16(v) + 0x17DC2U);
    place(a0, r16(s16(v) + 0x17DBEU), r16(s16(v) + 0x17DC0U));
    w32(a0 + 0x70U, lng(0x70U));
    w16(a0 + 0x74U, word(0x74U));
    w16(a0 + 0x74U, r16(a0 + 0x74U) + v_2);
    w16(a0 + 0x76U, word(0x76U));
}

// P1 0x017DD6..0x017E31, animation callback
void CampaignActor::f_017DD6() {
    sound(0x1066U);
    const auto a0 = u32(spawn(0x17E4AU, 0x1DU).a0);
    const auto d1 = u16(byte(0x9AU));
    const auto v = u16(d1 + d1);
    w8(a0 + 0x9AU, r16(s16(v) + 0x17E38U));
    const auto v_2 = r16(s16(v) + 0x17E36U);
    place(a0, r16(s16(v) + 0x17E32U), r16(s16(v) + 0x17E34U));
    w32(a0 + 0x70U, lng(0x70U));
    w16(a0 + 0x74U, word(0x74U));
    w16(a0 + 0x74U, r16(a0 + 0x74U) + v_2);
    w16(a0 + 0x76U, word(0x76U));
}

// P1 0x017E4A..0x017ED9, state
void CampaignActor::f_017E4A() {
    release_palettes();
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    refresh();
    const auto a0 = lng(0x70U);
    const auto kept = r32(a0 + 0x3CU);
    const auto kept_2 = r32(a0 + 0x40U);
    f_003594(a0);
    w32(a0 + 0x40U, kept_2);
    w32(a0 + 0x3CU, kept);
    const auto d0 = u16(difficulty(0xF1FF4U));
    const auto got = f_073068(u16(word(0x74U) - word(0x3CU)), u16(word(0x76U) - word(0x40U)), 0xFFFFE000U, d0);
    const u32 d0_2 = got.d0;
    const u32 d1 = got.d1;
    lng(0x30U, d0_2);
    lng(0x34U, d1);
    lng(0x7EU, 0xFFFFE000U);
    word(0x96U, 0U);
    f_018032();
    anim(0x1D292U, 0x100U);
    set(0x17EDAU);
    f_017EDA();
}

// P1 0x017EDA..0x017F2F, state
void CampaignActor::f_017EDA() {
    f_018064();
    lng(0x34U, lng(0x34U) + lng(0x7EU));
    collide_surface();
    tick();
    if (u16(u32(strike(0x18DE0U).hit_class)) != 0U) set(0x17F94U);
    if (bit(0x13U, 7U)) set(0x17F30U);
    if (!f_0179FA()) {
        f_017916();
        if (gone) return;
        return;
    }
    set(0x17F94U);
    f_017916();
    if (gone) return;
}

// P1 0x017F30..0x017F7B, state
void CampaignActor::f_017F30() {
    free_children();
    release_palettes();
    palette(0x378U, 0U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    anim(0x4718U, 0x100U);
    word(0x92U, 0x64U);
    sound(0x1022U);
    set(0x17F7CU);
    f_017F7C();
}

// P1 0x017F7C..0x017F93, state
void CampaignActor::f_017F7C() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x017F94..0x017FB5, state
void CampaignActor::f_017F94() {
    free_children();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    sound(0x1022U);
    f_00507E();
}

// P1 0x017FB6..0x017FE1, state
void CampaignActor::f_017FB6() {
    release_palettes();
    word(0x64U, 0xE0DFU);
    word(0x1EU, 0xE0DFU);
    anim(0x1D2A8U, 0x100U);
    word(0x96U, 0U);
    set(0x17FE2U);
    f_017FE2();
}

// P1 0x017FE2..0x018003, state
void CampaignActor::f_017FE2() {
    byte(0x12U) = r8(lng(0xCU) + 0x12U);
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x018004..0x018031, animation callback
void CampaignActor::f_018004() {
    const auto got = spawn(0x17FB6U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        w16(a0 + 0x1EU, word(0x1EU) - 1U);
        return;
    }
    inherit(a0, 0U, 0U);
    w16(a0 + 0x1EU, word(0x1EU) - 1U);
}

// P1 0x018032..0x018063, routine
void CampaignActor::f_018032() {
    palette(0x357U, 0U);
    palette(0x358U, 0U);
    palette(0x359U, 0U);
    byte(0x12U) = byte(0x17U);
}

// P1 0x018064..0x0180A7, routine
void CampaignActor::f_018064() {
    if (word(0x96U) == 0U) byte(0x12U) = byte(0x17U);
    if (word(0x96U) == 1U) byte(0x12U) = byte(0x18U);
    if (word(0x96U) == 2U) byte(0x12U) = byte(0x19U);
    word(0x96U, word(0x96U) + 1U);
    if (sword(0x96U) <= 2) return;
    word(0x96U, 0U);
}

// P1 0x018124..0x01812B, animation callback
void CampaignActor::f_018124() {
    byte(0x13U) |= 1U;
}

// P1 0x01812C..0x018197, animation callback
void CampaignActor::f_01812C() {
    sound(0x1065U);
    const auto a0 = u32(spawn(0x18234U, 0x1DU).a0);
    w8(a0 + 0x9AU, byte(0x9AU));
    const auto v = u16(byte(0x9AU) << 2);
    place(a0, r16(s16(v) + 0x181BCU), r16(s16(v) + 0x181BEU));
    const auto a0_2 = u32(spawn(0x181E0U, 0x2CU).a0);
    w8(a0_2 + 0x9AU, byte(0x9AU));
    const auto v_2 = u16(byte(0x9AU) << 2);
    place(a0_2, r16(s16(v_2) + 0x18198U), r16(s16(v_2) + 0x1819AU));
}

// P1 0x0181E0..0x01821B, state
void CampaignActor::f_0181E0() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    release_palettes();
    byte(0x13U) |= 4U;
    palette(0x141U, 0U);
    anim(0x67F0U, 0x100U);
    set(0x1821CU);
    f_01821C();
}

// P1 0x01821C..0x018233, state
void CampaignActor::f_01821C() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x018234..0x0182FB, state
void CampaignActor::f_018234() {
    release_palettes();
    palette(0xF4U, 0U);
    palette(0x156U, 0U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    anim(r32(s16(byte(0x9AU) << 2) + 0x19132U), 0x100U);
    const auto v = r8(byte(0x9AU) + 0x183DAU);
    const auto a0 = lng(0xCU);
    u16 d0_2{};
    if (r8(a0 + 0x88U) != 0U) {
        if (r8(a0 + 0x88U) != 1U) {
            const auto d0 = u16(difficulty(0xF2148U));
            d0_2 = d0;
        } else {
            const auto d0_3 = u16(difficulty(0xF2126U));
            d0_2 = d0_3;
        }
    } else {
        const auto d0_4 = u16(difficulty(0xF2104U));
        d0_2 = d0_4;
    }
    const auto got = polar(u32(s16(d0_2)) << 8, v);
    const auto d0_5 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0_5);
    lng(0x34U, d1);
    word(0x96U, 0U);
    lng(0x7EU, 0U);
    set(0x182FCU);
    f_0182FC();
}

// P1 0x0182FC..0x0183D9, state
void CampaignActor::f_0182FC() {
    const auto d0 = lng(0x34U);
    lng(0x7EU, lng(0x7EU) + (s32(d0) >= 0 ? d0 : 0U - d0));
    if (s32(lng(0x7EU)) >= 0x140000) {
        lng(0x7EU, lng(0x7EU) - 0x140000U);
        const auto a0 = u32(spawn(0x183E4U, 0x2CU).a0);
        place(a0, 0U, 0xFFFCU);
    }
    word(0x8EU, 0xFEDU);
    collide_surface();
    tick();
    word(0x96U, word(0x96U) + 1U);
    if ((word(0x96U) & 1U) != 0U) {
        byte(0x12U) = byte(0x18U);
    } else {
        byte(0x12U) = byte(0x17U);
    }
    if (u16(u32(strike(r32(s16(byte(0x9AU) << 2) + 0x18E00U)).hit_class)) != 0U) {
        word(0x64U, 0x1001U);
        word(0x1EU, 0x1001U);
        sound(0x1025U);
        set(0x5096U);
    }
    if (bit(0x13U, 6U)) set(0x1843EU);
    if (!f_0179FA()) {
        f_017916();
        if (gone) return;
        return;
    }
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    set(0x5096U);
    f_017916();
    if (gone) return;
}

// P1 0x0183E4..0x01840D, state
void CampaignActor::f_0183E4() {
    release_palettes();
    palette(0x276U, 0U);
    anim(0x1D4EAU, 0x100U);
    set(0x1840EU);
    f_01840E();
}

// P1 0x01840E..0x01843D, state
void CampaignActor::f_01840E() {
    const auto a0 = lng(0xCU);
    word(0x1EU, r16(a0 + 0x8EU));
    w16(a0 + 0x8EU, r16(a0 + 0x8EU) - 1U);
    refresh();
    f_003094();
    if (tick()) {
        leave();
        return;
    }
    f_01792E();
    if (gone) return;
}

// P1 0x01843E..0x018441, state
void CampaignActor::f_01843E() {
    release_palettes();
    palette(0x113U, 0U);
    anim(0xBA578U, 0x100U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    word(0x98U, 0xFFF0U);
    lng(0x30U, 0U);
    lng(0x34U, 0xFFF00000U);
    lng(0x7EU, 0xF0000U);
    set(0x18572U);
    f_018572();
}

// P1 0x01850C..0x01851D, state
void CampaignActor::f_01850C() {
    const auto v = u32(word(0x92U));
    word(0x92U, v - 1U);
    if (u16(v) != 1U) return;
    set(0x507EU);
}

// P1 0x018572..0x018593, state
void CampaignActor::f_018572() {
    refresh();
    f_003094();
    if (tick()) {
        free_terrain_slot();
        leave();
        return;
    }
    if (s32(lng(0x7EU)) < 0) {
        free_terrain_slot();
        return;
    }
    terrain_slot(0x18AE6U, word(0x30U), word(0x34U));
    lng(0x34U, lng(0x34U) + lng(0x7EU));
    lng(0x7EU, lng(0x7EU) - 0x14000U);
}

// P1 0x0185D0..0x018601, animation callback
void CampaignActor::f_0185D0() {
    const auto a0 = u32(spawn(0x18626U, 0x1DU).a0);
    w8(a0 + 0x9AU, byte(0x9AU));
    const auto v = u16(byte(0x9AU) << 2);
    place(a0, r16(s16(v) + 0x18602U), r16(s16(v) + 0x18604U));
}

// P1 0x018626..0x0186A5, state
void CampaignActor::f_018626() {
    release_palettes();
    palette(0xF4U, 0U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x1CF16U, 0x100U);
    byte(0x13U) |= 0x20U;
    byte(0x13U) |= 4U;
    byte(0x5FU) = 0U;
    if (s8(byte(0x9AU)) <= 4) byte(0x13U) |= 1U;
    const auto got = polar(0x10000U, r8(s16((0U & 0xFF00U) | byte(0x9AU)) + 0x18704U));
    const auto d0 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0);
    lng(0x34U, d1);
    lng(0x7EU, lng(0x34U));
    set(0x186A6U);
    f_0186A6();
}

// P1 0x0186A6..0x018703, state
void CampaignActor::f_0186A6() {
    if (byte(0x5FU) != 0U) {
        lng(0x34U, lng(0x34U) - 0x53A0U);
        advance();
    } else {
        fall_surface();
        if (!bit(0x13U, 6U)) {
            lng(0x7EU, lng(0x34U));
        } else {
            byte(0x13U) &= 0xBFU;
            byte(0x14U) |= 8U;
            byte(0x5FU) = 0xFFU;
            lng(0x34U, u32(s32(0U - lng(0x7EU)) >> 2));
        }
    }
    tick();
    f_017916();
    if (gone) return;
}

// P1 0x01870E..0x018721, animation callback
void CampaignActor::f_01870E() {
    lng(0x50U, r32(s16(byte(0x9AU) << 2) + 0x18722U));
}

// P1 0x018746..0x018765, animation callback
void CampaignActor::f_018746() {
    const auto a0 = u32(spawn(0x18766U, 0x2CU).a0);
    place(a0, 0U, 0U);
}

// P1 0x018766..0x01879B, state
void CampaignActor::f_018766() {
    release_palettes();
    palette(0xF8U, 0U);
    word(0x64U, 0x200U);
    word(0x1EU, 0x200U);
    anim(0x1CFAAU, 0x100U);
    set(0x1879CU);
    f_01879C();
}

// P1 0x01879C..0x0187B3, state
void CampaignActor::f_01879C() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0187B4..0x018803, state
void CampaignActor::f_0187B4() {
    release_palettes();
    word(0x64U, 0xE0ECU);
    word(0x1EU, 0xE0ECU);
    palette(0xF0U, 0U);
    anim(0xB4B26U, 0x100U);
    byte(0x13U) |= 4U;
    if ((u8(rng()) & 1U) != 0U) {
        set(0x18804U);
        f_018804();
        return;
    }
    byte(0x13U) |= 1U;
    set(0x18804U);
    f_018804();
}

// P1 0x018804..0x01881F, state
void CampaignActor::f_018804() {
    refresh();
    if (tick()) {
        leave();
        return;
    }
    f_01792E();
    if (gone) return;
}

// P1 0x018820..0x01886B, state
void CampaignActor::f_018820() {
    release_palettes();
    word(0x64U, 0xE0ECU);
    word(0x1EU, 0xE0ECU);
    palette(0x276U, 0U);
    lng(0x30U, 0x1000U);
    lng(0x34U, 0xC000U);
    byte(0x13U) |= 4U;
    anim(0x1D3E4U, 0x100U);
    set(0x1886CU);
    f_01886C();
}

// P1 0x01886C..0x018887, state
void CampaignActor::f_01886C() {
    advance();
    if (tick()) {
        leave();
        return;
    }
    f_01792E();
    if (gone) return;
}

// P1 0x018888..0x0188A7, routine
void CampaignActor::f_018888() {
    const auto a0 = u32(spawn(0x188A8U, 0x2CU).a0);
    place(a0, 0xFFB8U, 0xFFD0U);
}

// P1 0x0188A8..0x0188E3, state
void CampaignActor::f_0188A8() {
    release_palettes();
    word(0x64U, 0x1301U);
    word(0x1EU, 0x1301U);
    palette(0xFCU, 0U);
    byte(0x13U) |= 4U;
    anim(0x1D2E6U, 0x100U);
    set(0x188E4U);
    f_0188E4();
}

// P1 0x0188E4..0x0188FB, state
void CampaignActor::f_0188E4() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0188FC..0x01891B, routine
void CampaignActor::f_0188FC() {
    const auto a0 = u32(spawn(0x1891CU, 0x2CU).a0);
    place(a0, 0xFFB8U, 0xFFD0U);
}

// P1 0x01891C..0x018957, state
void CampaignActor::f_01891C() {
    release_palettes();
    word(0x64U, 0x1301U);
    word(0x1EU, 0x1301U);
    palette(0xFCU, 0U);
    byte(0x13U) |= 4U;
    anim(0x1D2DCU, 0x100U);
    set(0x18958U);
    f_018958();
}

// P1 0x018958..0x01896F, state
void CampaignActor::f_018958() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x018970..0x01898F, routine
void CampaignActor::f_018970() {
    const auto a0 = u32(spawn(0x18990U, 0x2CU).a0);
    place(a0, 0xFFB8U, 0xFFD0U);
}

// P1 0x018990..0x0189CB, state
void CampaignActor::f_018990() {
    release_palettes();
    word(0x64U, 0x1301U);
    word(0x1EU, 0x1301U);
    palette(0xFCU, 0U);
    byte(0x13U) |= 4U;
    anim(0x1D342U, 0x100U);
    set(0x189CCU);
    f_0189CC();
}

// P1 0x0189CC..0x0189E3, state
void CampaignActor::f_0189CC() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0189E4..0x0189FB, animation callback
void CampaignActor::f_0189E4() {
    w16(u32(spawn(0x18A74U, 0x2CU).a0) + 0x8EU, 0U);
}

// P1 0x0189FC..0x018A13, animation callback
void CampaignActor::f_0189FC() {
    w16(u32(spawn(0x18A74U, 0x2CU).a0) + 0x8EU, 1U);
}

// P1 0x018A14..0x018A2B, animation callback
void CampaignActor::f_018A14() {
    w16(u32(spawn(0x18A74U, 0x2CU).a0) + 0x8EU, 2U);
}

// P1 0x018A2C..0x018A43, animation callback
void CampaignActor::f_018A2C() {
    w16(u32(spawn(0x18A74U, 0x2CU).a0) + 0x8EU, 3U);
}

// P1 0x018A44..0x018A5B, animation callback
void CampaignActor::f_018A44() {
    w16(u32(spawn(0x18A74U, 0x2CU).a0) + 0x8EU, 4U);
}

// P1 0x018A5C..0x018A73, animation callback
void CampaignActor::f_018A5C() {
    w16(u32(spawn(0x18A74U, 0x2CU).a0) + 0x8EU, 5U);
}

// P1 0x018A74..0x018AC9, state
void CampaignActor::f_018A74() {
    release_palettes();
    palette(0xFCU, 0U);
    word(0x64U, 0x1301U);
    word(0x1EU, 0x1301U);
    byte(0x13U) |= 4U;
    f_003076(u16(0U), u16(0U));
    const auto v = word(0x8EU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0x19156U), 0x100U);
    set(0x18ACAU);
    f_018ACA();
}

// P1 0x018ACA..0x018AE5, state
void CampaignActor::f_018ACA() {
    refresh();
    if (tick()) {
        leave();
        return;
    }
    f_01792E();
    if (gone) return;
}

// P1 0x02B630..0x02B637, state
void CampaignActor::f_02B630() {
    f_02B982();
    f_02B638(u8(2U));
}

// P1 0x02B638..0x02B6B7, routine
void CampaignActor::f_02B638(u8 d0) {
    byte(0x82U) = d0;
    byte(0x5EU) = 0U;
    byte(0x84U) &= 0xF7U;
    lng(0x50U, 0x2BEACU);
    snap_to_floor();
    stop();
    collide_surface();
    f_02BE84();
    f_02BCDE();
    registry(0x2BEF4U);
    flash_palette(0x30BU);
    word(0x4EU, u16(difficulty(0xF6936U)));
    f_00638E(u16(0U));
    if (byte(0x82U) != 0U) {
        anim(0x2C100U, 0x100U);
        set(0x2B718U);
        f_02B718();
        return;
    }
    byte(0x84U) &= 0xF7U;
    anim(0x2C0F4U, 0x100U);
    set(0x2B6B8U);
    f_02B6B8();
}

// P1 0x02B6B8..0x02B701, state
void CampaignActor::f_02B6B8() {
    f_02BC2E();
    tick();
    if (sword(0x3CU) <= sword(0x7EU)) {
        const auto got = f_003400();
        const u32 a0 = got.a0;
        const auto carry = got.carry;
        if (!carry && s16(word(0x3CU) - r16(a0 + 0x3CU)) <= 0x60) set(0x2B746U);
    }
    if (!bit(0x84U, 3U)) {
        f_02B870();
        return;
    }
    set(0x2B746U);
    f_02B870();
}

// P1 0x02B718..0x02B745, state
void CampaignActor::f_02B718() {
    f_02BC2E();
    tick();
    if (sword(0x3CU) > sword(0x7EU)) {
        f_02B870();
        return;
    }
    if (f_003462(0U, 0U, 0x2BF0AU).carry) {
        f_02B870();
        return;
    }
    set(0x2B7EAU);
    f_02B870();
}

// P1 0x02B746..0x02B75B, state
void CampaignActor::f_02B746() {
    anim(0x2C118U, 0x100U);
    set(0x2B75CU);
    f_02B75C();
}

// P1 0x02B75C..0x02B773, state
void CampaignActor::f_02B75C() {
    f_02BC2E();
    if (!tick()) {
        f_02B870();
        return;
    }
    set(0x2B7EAU);
    f_02B870();
}

// P1 0x02B774..0x02B799, state
void CampaignActor::f_02B774() {
    word(0x7CU, u16(difficulty(0xF6978U)));
    anim(0x2C10CU, 0x100U);
    set(0x2B79AU);
    f_02B79A();
}

// P1 0x02B79A..0x02B7E9, state
void CampaignActor::f_02B79A() {
    f_02BC2E();
    tick();
    word(0x7CU, word(0x7CU) - 1U);
    if (sword(0x7CU) > 0) {
        f_02B870();
        return;
    }
    if (byte(0x82U) == 0U) set(0x2B804U);
    if (byte(0x82U) == 2U) set(0x2B804U);
    if (f_003462(0U, 0U, 0x2BF0AU).carry) {
        f_02B870();
        return;
    }
    set(0x2B804U);
    f_02B870();
}

// P1 0x02B7EA..0x02B803, state
void CampaignActor::f_02B7EA() {
    byte(0x80U) = 1U;
    anim(0x2C150U, 0x100U);
    word(0x7CU, u16(difficulty(0xF69BAU)));
    set(0x2B83AU);
    f_02B83A();
}

// P1 0x02B804..0x02B813, state
void CampaignActor::f_02B804() {
    byte(0x80U) = u8(difficulty(0xF69ECU));
    f_02B814();
}

// P1 0x02B814..0x02B839, state
void CampaignActor::f_02B814() {
    anim(0x2C186U, 0x100U);
    word(0x7CU, u16(difficulty(0xF69BAU)));
    set(0x2B83AU);
    f_02B83A();
}

// P1 0x02B83A..0x02B86F, state
void CampaignActor::f_02B83A() {
    f_02BC2E();
    if (!tick()) {
        f_02B870();
        return;
    }
    word(0x7CU, word(0x7CU) - 1U);
    if (sword(0x7CU) > 0) {
        f_02B870();
        return;
    }
    set(0x2B814U);
    byte(0x80U) = u8(byte(0x80U) - 1U);
    if (s8(byte(0x80U)) > 0) {
        f_02B870();
        return;
    }
    set(0x2B774U);
    f_02B870();
}

// P1 0x02B870..0x02B8C3, routine
void CampaignActor::f_02B870() {
    if (hurt()) {
        byte(0x84U) |= 8U;
        byte(0x58U) = 0U;
    }
    if (bit(0x14U, 7U)) set(0x2B8C4U);
    if (bit(0x84U, 7U) && !bit(0x13U, 6U)) set(0x2B92AU);
    if (!offscreen(0x2BF02U)) return;
    set(0x2B96AU);
}

// P1 0x02B8C4..0x02B8EF, state
void CampaignActor::f_02B8C4() {
    registry(0U);
    f_090670();
    stop();
    anim(0x2C1FCU, 0x100U);
    set(0x2B8F0U);
    f_02B8F0();
}

// P1 0x02B8F0..0x02B929, state
void CampaignActor::f_02B8F0() {
    f_02BC2E();
    tick();
    if (bit(0x84U, 7U) && !bit(0x13U, 6U)) set(0x2B92AU);
    if (!offscreen(0x2BF02U)) return;
    set(0x2B96AU);
}

// P1 0x02B92A..0x02B967, state
void CampaignActor::f_02B92A() {
    sound(0x1033U);
    const auto got = spawn(0x5096U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    w16(a0 + 0x64U, 0xE0EDU);
    w16(a0 + 0x1EU, 0xE0EDU);
    leave();
}

// P1 0x02B96A..0x02B96F, state
void CampaignActor::f_02B96A() {
    leave_with_children();
}

// P1 0x02B97A..0x02B97F, state
void CampaignActor::f_02B97A() {
    leave_with_children();
}

// P1 0x02B982..0x02BA33, routine
void CampaignActor::f_02B982() {
    byte(0x84U) = 0U;
    const auto v = u8(word(0x6CU));
    if (v != 0U) {
        if (v == 2U) byte(0x84U) |= 1U;
        if (v == 3U) {
            byte(0x84U) |= 1U;
            byte(0x84U) |= 2U;
        }
    } else {
        byte(0x84U) |= 0x80U;
    }
    byte(0x81U) = u8(word(0x6EU));
    const auto v_2 = u32(word(0x70U));
    word(0x7EU, u16(v_2) != 0U ? v_2 : 0x150U);
    if (word(0x72U) == 0U) {
        word(0x64U, 0x1110U);
        word(0x1EU, 0x1110U);
    } else {
        word(0x64U, 0x8820U);
        word(0x1EU, 0x8820U);
    }
    if (word(0x74U) != 0U) byte(0x84U) |= 0x20U;
    if (word(0x76U) != 0U) byte(0x84U) |= 0x40U;
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    word(0x72U, 0U);
    word(0x74U, 0U);
    word(0x76U, 0U);
}

// P1 0x02BA34..0x02BA4F, state
void CampaignActor::f_02BA34() {
    release_palettes();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    lng(0x50U, 0U);
    f_005096();
}

// P1 0x02BA5A..0x02BA89, state
void CampaignActor::f_02BA5A() {
    f_02BC36();
    byte(0x13U) |= 0x20U;
    f_02BD10();
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    anim(0x2C460U, 0x100U);
    set(0x2BA8AU);
    f_02BA8A();
}

// P1 0x02BA8A..0x02BADB, state
void CampaignActor::f_02BA8A() {
    lng(0x34U, lng(0x34U) + lng(0x78U));
    collide_surface();
    if (bit(0x13U, 7U)) set(0x2BADCU);
    tick();
    if (u16(u32(strike(0x2BEC4U).hit_class)) != 0U) set(0x2BA34U);
    if (!offscreen(0x2BF1AU, false)) return;
    set(0x2B97AU);
}

// P1 0x02BC2E..0x02BC35, routine
void CampaignActor::f_02BC2E() {
    refresh();
}

// P1 0x02BC36..0x02BCC5, routine
void CampaignActor::f_02BC36() {
    const auto d0 = u8(difficulty(0xF69FEU));
    lng(0x30U, r32(s16((byte(0x82U) != 2U ? d0 & 3U : 4U) << 2) + 0x2BFE8U));
    const auto got = f_003462(0U, 0U, 0x2BF0AU);
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    u32 a0_2{};
    if (!carry) {
        a0_2 = a0;
    } else {
        const u32 a0_3 = f_003400().a0;
        a0_2 = a0_3;
    }
    const auto v = u16(word(0x3CU) - r16(a0_2 + 0x3CU));
    const auto v_2 = u32(u16((s16(v) > 0x60 ? v : 0x60U) - 0x60U) >> 4);
    const u32 a0_4 = lng(0x30U) + s16((u16(v_2) < 3U ? u32(u16(v_2)) : 3U) * 0xCU);
    lng(0x30U, r32(a0_4 + 8U));
    lng(0x78U, r32(a0_4 + 4U));
    lng(0x34U, r32(a0_4));
    if (!bit(0x13U, 0U)) return;
    lng(0x30U, 0U - lng(0x30U));
}

// P1 0x02BCDE..0x02BD0F, routine
void CampaignActor::f_02BCDE() {
    const auto v = u16(byte(0x81U) & 3U);
    palette(r16(s16(v + v) + 0x2C0ECU), 0U);
    palette(0x201U, 0U);
    byte(0x12U) = byte(0x17U);
}

// P1 0x02BD10..0x02BD41, routine
void CampaignActor::f_02BD10() {
    palette(0x357U, 0U);
    palette(0x358U, 0U);
    palette(0x359U, 0U);
    byte(0x12U) = byte(0x17U);
}

// P1 0x02BD42..0x02BDA5, animation callback
void CampaignActor::f_02BD42() {
    sound(0x1065U);
    const auto got = spawn(0x2BBB6U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0xFFECU, 0xCU);
    const auto got_2 = spawn(0x2BA5AU, 0x1DU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0xFFD0U, 0x2CU);
    byte(0x84U) = r8(a0_2 + 0x84U);
    w8(a0_2 + 0x82U, byte(0x82U));
}

// P1 0x02BE84..0x02BEAB, routine
void CampaignActor::f_02BE84() {
    if (!bit(0x84U, 0U)) return;
    f_09B664(bit(0x84U, 1U) ? 0x2BF3CU : 0x2BF22U);
}

// P1 0x02C4BA..0x02C581, state
void CampaignActor::f_02C4BA() {
    f_02CBEC();
    palette(0x23BU, 0U);
    flash_palette(0x30CU);
    const auto v = u16(byte(0x80U) & 3U);
    word(0x76U, r16(s16(v + v) + 0x2CFE4U));
    byte(0x5EU) = 0U;
    word(0x4EU, u16(difficulty(0xF6A40U)));
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    f_02CCE8();
    lng(0x50U, 0x2CEF8U);
    f_02CCBC();
    f_0063CE(u16(0xFFE0U));
    const auto got = spawn(0x2C7D6U, 0xEU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto got_2 = spawn(0x2C836U, 0xEU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    w8(a0_2 + 0x82U, byte(0x82U));
    w8(a0_2 + 0x81U, byte(0x81U));
    byte(0x7EU) = 1U;
    set(0x2C582U);
    f_02C582();
}

// P1 0x02C582..0x02C5F5, state
void CampaignActor::f_02C582() {
    f_02CC9A();
    if (f_010DEC()) set(0x2C6D8U);
    if (!bit(0x82U, 7U) && byte(0x7EU) == 0U) {
        byte(0x82U) |= 0x80U;
        f_02CCE8();
    }
    f_02CD18();
    tick();
    if (hurt()) {
        byte(0x58U) = 0U;
        byte(0x7CU) = 0x10U;
    }
    if (bit(0x14U, 7U)) set(0x2C5F6U);
    if (!offscreen(0x2CF6CU)) return;
    set(0x2C7C0U);
}

// P1 0x02C5F6..0x02C653, state
void CampaignActor::f_02C5F6() {
    if (bit(0x82U, 2U)) {
        f_02C6D8();
        return;
    }
    sound(0x10B8U);
    word(0xA2U, word(0xA2U) >> 8);
    byte(0x7CU) = 0U;
    lng(0x34U, 0U);
    lng(0x70U, 0xFFFFE000U);
    const auto v = word(0xA0U);
    const auto d0 = u16(s16(v) <= 0x600 ? u32(v) : 0x600U);
    lng(0x30U, u32(s16(bit(0x13U, 0U) ? d0 : 0U - d0)) << 8);
    byte(0x13U) |= 0x20U;
    set(0x2C654U);
    f_02C654();
}

// P1 0x02C654..0x02C6A3, state
void CampaignActor::f_02C654() {
    const auto got = f_02CC6E();
    const u32 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) set(0x2C6D8U);
    f_02CD50(d0);
    tick();
    strike(0x2CF28U);
    if (byte(0x81U) != 0U && sword(0x40U) <= 0x120) set(0x2C6A4U);
    if (!offscreen(0x2CF6CU)) return;
    set(0x2C7C0U);
}

// P1 0x02C6A4..0x02C6D7, state
void CampaignActor::f_02C6A4() {
    f_00305A();
    word(0x2CU, 0x120U);
    word(0x1EU, 0xFFFFU);
    const auto got = spawn(0x54D6U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        f_02C6D8();
        return;
    }
    inherit(a0, 0U, 0U);
    f_02C6D8();
}

// P1 0x02C6D8..0x02C7BF, state
void CampaignActor::f_02C6D8() {
    if (!bit(0x82U, 2U) && byte(0x81U) == 0U) f_09B13C();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    sound(0x1023U);
    const auto got = spawn(0x5096U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    emitter(0x2CF86U);
    const auto got_2 = spawn(0x2CB8AU, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    const auto got_3 = spawn(0x2CB9EU, 0x2CU);
    const auto a0_3 = u32(got_3.a0);
    const auto carry_3 = got_3.made;
    if (carry_3) inherit(a0_3, 0U, 0U);
    const auto got_4 = spawn(0x2CBB2U, 0x2CU);
    const auto a0_4 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (carry_4) inherit(a0_4, 0U, 0U);
    const auto got_5 = spawn(0x2CB8AU, 0x2CU);
    const auto a0_5 = u32(got_5.a0);
    const auto carry_5 = got_5.made;
    if (!carry_5) {
        w8(a0_5 + 0x13U, r8(a0_5 + 0x13U) ^ 1U);
        f_02C7C0();
        return;
    }
    inherit(a0_5, 0U, 0U);
    w8(a0_5 + 0x13U, r8(a0_5 + 0x13U) ^ 1U);
    f_02C7C0();
}

// P1 0x02C7C0..0x02C7CB, state
void CampaignActor::f_02C7C0() {
    byte(0x5EU) = 1U;
    leave();
}

// P1 0x02C7CE..0x02C7D3, state
void CampaignActor::f_02C7CE() {
    leave();
}

// P1 0x02C7D6..0x02C80D, state
void CampaignActor::f_02C7D6() {
    f_003076(u16(0U), u16(0U));
    palette(0x23BU, 0U);
    flash_palette(0x30CU);
    anim(0x2D344U, 0x100U);
    set(0x2C80EU);
    f_02C80E();
}

// P1 0x02C80E..0x02C835, state
void CampaignActor::f_02C80E() {
    refresh();
    const auto a0 = lng(0xCU);
    byte(0x5AU) = r8(a0 + 0x5AU);
    if (r8(a0 + 0x5EU) != 1U) {
        tick();
        return;
    }
    set(0x2C7CEU);
    tick();
}

// P1 0x02C836..0x02C8B9, state
void CampaignActor::f_02C836() {
    f_003076(u16(!bit(0x13U, 0U) ? 0xFFF8U : u32(u16(0U - 0xFFF8U))), u16(0xFFF0U));
    palette(0x23CU, 0U);
    flash_palette(0x30CU);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    byte(0x13U) |= 0x20U;
    word(0x4EU, u16(difficulty(0xF6A82U)));
    const auto d0 = u16(difficulty(0xF6AC4U));
    const u32 d0_2 = u32(s16(d0)) << 8;
    lng(0x60U, bit(0x13U, 0U) ? d0_2 : 0U - d0_2);
    lng(0x50U, 0x2CF04U);
    set(0x2C8BAU);
    f_02C8BA();
}

// P1 0x02C8BA..0x02C8C7, state
void CampaignActor::f_02C8BA() {
    if (!f_02CD94()) {
        refresh();
        f_02C8C8();
        return;
    }
    anim(0x2D406U, 0x100U);
    set(0x2C908U);
    f_02C908();
}

// P1 0x02C8C8..0x02C8F1, routine
void CampaignActor::f_02C8C8() {
    if (r8(lng(0xCU) + 0x5EU) == 1U) set(0x2C7CEU);
    if (!offscreen(0x2CF6CU)) return;
    set(0x2C7CEU);
}

// P1 0x02C908..0x02C939, state
void CampaignActor::f_02C908() {
    refresh();
    const auto d0 = u16(lng(0x3CU));
    f_02CD70(d0);
    if (!tick()) {
        f_02C8C8();
        return;
    }
    set(0x2C93AU);
    if (bit(0x82U, 0U)) set(0x2CA34U);
    f_00305A();
    f_02C8C8();
}

// P1 0x02C93A..0x02C963, state
void CampaignActor::f_02C93A() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    lng(0x70U, 0xFFFF8000U);
    anim(0x2D430U, 0x100U);
    set(0x2C964U);
    f_02C964();
}

// P1 0x02C964..0x02C97B, state
void CampaignActor::f_02C964() {
    f_02CC6E();
    if (!f_02CE02()) {
        tick();
        f_02C97C();
        return;
    }
    set(0x2C9D2U);
    tick();
    f_02C97C();
}

// P1 0x02C97C..0x02C9D1, routine
void CampaignActor::f_02C97C() {
    if (u16(u32(strike(0x2CF3CU).hit_class)) != 0U) set(0x2CBDEU);
    if (hurt()) byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        sound(0x1022U);
        set(0x2CBDEU);
    }
    if (!offscreen(0x2CF6CU)) return;
    set(0x2C7CEU);
}

// P1 0x02C9D2..0x02C9F3, state
void CampaignActor::f_02C9D2() {
    lng(0x70U, 0U - (s32(lng(0x34U)) >> 4));
    anim(0x2D46EU, 0x100U);
    set(0x2C9F4U);
    f_02C9F4();
}

// P1 0x02C9F4..0x02CA13, state
void CampaignActor::f_02C9F4() {
    f_02CC6E();
    if (f_02CE38()) set(0x2CA14U);
    f_02CE94();
    tick();
    f_02C97C();
}

// P1 0x02CA14..0x02CA21, state
void CampaignActor::f_02CA14() {
    lng(0x34U, 0U);
    lng(0x70U, 0U);
    set(0x2CA22U);
    f_02CA22();
}

// P1 0x02CA22..0x02CA33, state
void CampaignActor::f_02CA22() {
    f_02CC6E();
    f_02CE94();
    tick();
    f_02C97C();
}

// P1 0x02CA34..0x02CA71, state
void CampaignActor::f_02CA34() {
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    lng(0x70U, 0xFFFF8000U);
    lng(0x50U, 0x2CF1CU);
    word(0x7AU, 0x28U);
    word(0x2CU, word(0x2CU) - 0x28U);
    anim(0x2D430U, 0x100U);
    set(0x2CA72U);
    f_02CA72();
}

// P1 0x02CA72..0x02CA9F, state
void CampaignActor::f_02CA72() {
    f_02CC6E();
    if (bit(0x13U, 6U)) set(0x2CAE4U);
    word(0x40U, word(0x40U) + word(0x7AU));
    tick();
    word(0x40U, word(0x40U) - word(0x7AU));
    f_02CAA0(0x2CF5CU);
}

// P1 0x02CAA0..0x02CAE3, routine
void CampaignActor::f_02CAA0(u32 a0) {
    if (u16(u32(strike(a0).hit_class)) != 0U) set(0x2CBD6U);
    if (hurt()) {
        sound(0x1022U);
        set(0x2CBD6U);
    }
    if (!offscreen(0x2CF6CU)) return;
    set(0x2C7CEU);
}

// P1 0x02CAE4..0x02CB1D, state
void CampaignActor::f_02CAE4() {
    word(0x2CU, word(0x2CU) + word(0x7AU));
    lng(0x50U, 0x2CF10U);
    word(0x7AU, 8U);
    word(0x2CU, word(0x2CU) - 8U);
    lng(0x70U, 0xFFFF8000U);
    anim(0x2D46EU, 0x100U);
    set(0x2CB1EU);
    f_02CB1E();
}

// P1 0x02CB1E..0x02CB53, state
void CampaignActor::f_02CB1E() {
    f_02CC6E();
    if (bit(0x13U, 6U)) set(0x2CB54U);
    f_02CE94();
    word(0x40U, word(0x40U) + word(0x7AU));
    tick();
    word(0x40U, word(0x40U) - word(0x7AU));
    f_02CAA0(0x2CF4CU);
}

// P1 0x02CB54..0x02CB61, state
void CampaignActor::f_02CB54() {
    lng(0x70U, 0U);
    lng(0x34U, 0U);
    set(0x2CB62U);
    f_02CB62();
}

// P1 0x02CB62..0x02CB89, state
void CampaignActor::f_02CB62() {
    slide_surface();
    f_02CE94();
    word(0x40U, word(0x40U) + word(0x7AU));
    tick();
    word(0x40U, word(0x40U) - word(0x7AU));
    f_02CAA0(0x2CF4CU);
}

// P1 0x02CB8A..0x02CB9D, state
void CampaignActor::f_02CB8A() {
    anim(0x2D54EU, 0x100U);
    palette(0x23BU, 0U);
    f_005CA2();
}

// P1 0x02CB9E..0x02CBB1, state
void CampaignActor::f_02CB9E() {
    anim(0x2D5A4U, 0x100U);
    palette(0x23BU, 0U);
    f_005CA2();
}

// P1 0x02CBB2..0x02CBD5, state
void CampaignActor::f_02CBB2() {
    anim(0x2D5FAU, 0x100U);
    palette(0x23BU, 0U);
    f_005CA2();
}

// P1 0x02CBD6..0x02CBDD, state
void CampaignActor::f_02CBD6() {
    word(0x2CU, word(0x2CU) + word(0x7AU));
    f_02CBDE();
}

// P1 0x02CBDE..0x02CBEB, state
void CampaignActor::f_02CBDE() {
    lng(0x50U, 0U);
    lng(0x60U, 0U);
    f_00507E();
}

// P1 0x02CBEC..0x02CC6D, routine
void CampaignActor::f_02CBEC() {
    byte(0x7FU) = u8(word(0x6CU));
    byte(0x80U) = u8(word(0x6EU));
    byte(0x81U) = u8(word(0x70U));
    const auto v = u8(word(0x72U));
    u8 d0{};
    if (v != 2U) {
        d0 = v;
    } else {
        const auto d0_2 = u8(rng());
        d0 = d0_2;
    }
    if ((d0 & 1U) != 0U) byte(0x82U) |= 4U;
    const auto v_2 = u8(word(0x74U));
    u8 d0_3{};
    if (v_2 != 2U) {
        d0_3 = v_2;
    } else {
        const auto d0_4 = u8(rng());
        d0_3 = d0_4;
    }
    if ((d0_3 & 1U) != 0U) byte(0x82U) |= 2U;
    if (word(0x76U) != 0U) byte(0x82U) |= 1U;
    word(0x6CU, 0U);
    word(0x6EU, 0U);
    word(0x70U, 0U);
    word(0x72U, 0U);
    word(0x74U, 0U);
    word(0x76U, 0U);
}

// P1 0x02CC6E..0x02CC99, routine
auto CampaignActor::f_02CC6E() -> R02CC6E {
    collide_surface();
    const auto d0 = lng(0x6CU);
    const auto d1 = lng(0x70U);
    lng(0x30U, lng(0x30U) + d0);
    lng(0x34U, lng(0x34U) + d1);
    if (!bit(0x13U, 7U)) return {d0, false};
    return {d0, true};
}

// P1 0x02CC9A..0x02CCBB, routine
void CampaignActor::f_02CC9A() {
    word(0xA0U, (s16(r16(s16((byte(0xA2U) >> 3) << 1) + 0x2CFF4U)) * sword(0x76U)) >> 8);
}

// P1 0x039FA2..0x039FB5, state
void CampaignActor::f_039FA2() {
    f_03BB14();
    byte(0x8AU) = 0xC0U;
    byte(0x89U) = 0x20U;
    f_03A062();
}

// P1 0x039FB6..0x039FC9, state
void CampaignActor::f_039FB6() {
    f_03BB14();
    byte(0x8AU) = 0xE0U;
    byte(0x89U) = 0x10U;
    f_03A062();
}

// P1 0x04A0EC..0x04A0F5, state
void CampaignActor::f_04A0EC() {
    word(0x7AU, 1U);
    f_04A17A();
}

// P1 0x04A176..0x04A179, state
void CampaignActor::f_04A176() {
    word(0x7AU, 0U);
    f_04A17A();
}

// P1 0x04A17A..0x04A1BF, routine
void CampaignActor::f_04A17A() {
    const auto v = u16((word(0x6CU) & 3U) << 2);
    lng(0x50U, r32(s16(v) + 0x4A700U));
    word(0x7CU, r16(s16(v) + 0x4A710U));
    word(0x7EU, r16(s16(v) + 0x4A712U));
    word(0x4EU, 0U);
    if (word(0x6EU) != 0U) {
        set(0x4A1C0U);
        f_04A1C0();
        return;
    }
    word(0x6EU, u16(random(3U)));
    set(0x4A1C0U);
    f_04A1C0();
}

// P1 0x04A1C0..0x04A207, state
void CampaignActor::f_04A1C0() {
    refresh();
    if (hurt()) {
        byte(0x14U) &= 0x7FU;
        word(0x4EU, 0U);
        word(0x70U, word(0x70U) - 1U);
        if (sword(0x70U) <= 0) byte(0x14U) |= 0x80U;
    }
    byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_04A160();
        return;
    }
    set(0x4A208U);
    f_04A160();
}

// P1 0x05B9A4..0x05B9B3, animation callback
void CampaignActor::f_05B9A4() {
    if (f_0022B4()) return;
    byte(0x7AU) = 0xFFU;
}

// P1 0x05B9B4..0x05B9E1, animation callback
void CampaignActor::f_05B9B4() {
    lng(0x70U, f_05E4DE(u16(0U), u16(0U), u16(0x30U), u16(0xFFFFU), u8(0U), u16(word(0x6EU) == 0U ? 0U : 1U)));
    byte(0x79U) = 0xFFU;
}

// P1 0x05B9E2..0x05B9FF, animation callback
void CampaignActor::f_05B9E2() {
    if (word(0x6EU) == 0U) {
        lng(0x60U, 0xFFFE0000U);
        return;
    }
    lng(0x60U, 0x40000U);
}

// P1 0x05BB9E..0x05BBC5, animation callback
void CampaignActor::f_05BB9E() {
    const auto a4 = lng(0x74U);
    const auto v = u16(r16(a4 + 0x3CU) - word(0x3CU));
    if (s16(s16(v) >= 0 ? v : 0U - v) >= 0x28) return;
    w8(a4 + 0x7CU, 0xFFU);
    byte(0x7CU) = 0xFFU;
    lng(0x60U, 0U);
}

// P1 0x05BBC6..0x05BBD7, animation callback
void CampaignActor::f_05BBC6() {
    const auto a4 = lng(0x74U);
    byte(0x78U) = r8(a4 + 0x78U);
    byte(0x7BU) = r8(a4 + 0x7BU);
}

// P1 0x05BBD8..0x05BBDF, animation callback
void CampaignActor::f_05BBD8() {
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
}

// P1 0x05BBE0..0x05BBFD, animation callback
void CampaignActor::f_05BBE0() {
    if (word(0x6EU) == 0U) {
        lng(0x60U, 0xFFFDC000U);
        return;
    }
    lng(0x60U, 0x3C000U);
}

// P1 0x05BBFE..0x05BC13, animation callback
void CampaignActor::f_05BBFE() {
    lng(0x60U, 0x38000U);
    if (word(0x6EU) == 0U) return;
    lng(0x60U, 0U - lng(0x60U));
}

// P1 0x05BC14..0x05BC21, animation callback
void CampaignActor::f_05BC14() {
    w8(lng(0x74U) + 0x78U, 0U);
    byte(0x78U) = 0U;
}

// P1 0x05BC22..0x05BC2B, animation callback
void CampaignActor::f_05BC22() {
    w8(lng(0x74U) + 0x7EU, 0xFFU);
}

// P1 0x05BC2C..0x05BC35, animation callback
void CampaignActor::f_05BC2C() {
    w8(lng(0x74U) + 0x7DU, 0xFFU);
}

// P1 0x05BC3E..0x05BC93, state
void CampaignActor::f_05BC3E() {
    f_090670();
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x114U, 0U);
    anim(0x5B404U, 0x100U);
    f_05BD86();
    word(0x6CU, word(0x6CU) + r16(0x10E7A0U));
    if (word(0x6EU) != 0U) byte(0x13U) |= 1U;
    snap_to_floor();
    set(0x5BC94U);
    f_05BC94();
}

// P1 0x05BC94..0x05BCF1, state
void CampaignActor::f_05BC94() {
    if (word(0x6CU) == 0xFFFFU) {
        f_05BCF2();
        return;
    }
    if (r16(0x10E7A0U) <= word(0x6CU)) {
        f_05BCF2();
        return;
    }
    const auto a0 = u32(spawn(0x5BD14U, 0x1DU, 0x1013ECU).a0);
    place(a0, u16((word(0x6EU) == 0U ? 0U : 0x140U) - word(0x3CU)), 0x10U);
    w16(a0 + 0x6CU, word(0x6CU));
    w16(a0 + 0x6EU, word(0x6EU));
    w32(a0 + 0x74U, a);
    set(0x5BCF2U);
    f_05BCF2();
}

// P1 0x05BCF2..0x05BD13, state
void CampaignActor::f_05BCF2() {
    f_05E442();
    tick();
    if (!offscreen(0x5BC36U)) return;
    leave();
}

// P1 0x05BD14..0x05BD5B, state
void CampaignActor::f_05BD14() {
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    palette(0x124U, 0U);
    anim(0x5BA00U, 0x100U);
    snap_to_floor();
    f_05BD86();
    if (word(0x6EU) != 0U) {
        set(0x5BD5CU);
        f_05BD5C();
        return;
    }
    byte(0x13U) |= 1U;
    set(0x5BD5CU);
    f_05BD5C();
}

// P1 0x05BD5C..0x05BD85, state
void CampaignActor::f_05BD5C() {
    f_05E442();
    tick();
    if (!offscreen(0x5BC36U)) return;
    w8(lng(0x74U) + 0x7FU, 0xFFU);
    leave();
}

// P1 0x05BD86..0x05BDA7, routine
void CampaignActor::f_05BD86() {
    byte(0x78U) = 0U;
    byte(0x79U) = 0U;
    byte(0x7AU) = 0U;
    byte(0x7BU) = 0U;
    byte(0x7CU) = 0U;
    byte(0x7DU) = 0U;
    byte(0x7EU) = 0U;
    byte(0x7FU) = 0U;
}

// P1 0x05BE74..0x05BEFD, state
void CampaignActor::f_05BE74() {
    palette(0xB5U, 0U);
    flash_palette(0x318U);
    lng(0x50U, 0x5C320U);
    word(0x64U, 0x8848U);
    word(0x1EU, 0x8848U);
    word(0x4EU, u16(difficulty(0xF828CU)));
    anim(0x5C5EEU, 0x100U);
    word(0x6EU, 0U);
    word(0x70U, word(0x4EU));
    byte(0x76U) = 0U;
    byte(0x78U) = 0U;
    snap_to_floor();
    lng(0x60U, 0U);
    spawn(0x5C186U, 0x1DU);
    registry(0x5C25CU);
    set(0x5BEFEU);
    f_05BEFE();
}

// P1 0x05BEFE..0x05BF39, state
void CampaignActor::f_05BEFE() {
    stand();
    f_003094();
    word(0x4EU, word(0x70U));
    tick();
    if (s16(r16(0x10E7A0U)) < sword(0x6CU)) {
        terrain_slot(0x5C3AEU);
        return;
    }
    byte(0x78U) = 0xFFU;
    set(0x5BF3AU);
    terrain_slot(0x5C3AEU);
}

// P1 0x05BF3A..0x05BF8B, state
void CampaignActor::f_05BF3A() {
    const auto v = word(0x6EU);
    word(0x72U, (u32(r16(s16(v + v) + 0xF8278U)) * word(0x70U)) >> 8);
    const auto v_2 = word(0x6EU);
    const auto v_3 = u16(v_2 + v_2);
    const auto v_4 = u16(v_3 + v_3);
    if (r32(s16(v_4) + 0x5C58AU) != 0U) {
        anim(r32(s16(v_4) + 0x5C58AU), 0x100U);
        word(0x6EU, word(0x6EU) + 1U);
    }
    if (bit(0x14U, 7U)) {
        f_05C056();
        return;
    }
    set(0x5BF8CU);
    f_05BF8C();
}

// P1 0x05BF8C..0x05C055, state
void CampaignActor::f_05BF8C() {
    stand();
    f_003094();
    hurt();
    byte(0x58U) = 0U;
    const auto carry = tick();
    if (carry && sword(0x4EU) <= sword(0x72U)) {
        sound(0x102CU);
        set(0x5BF3AU);
        if ((r8(sword(0x6EU) + 0x5C28EU) & 1U) != 0U) {
            const auto a0 = u32(emitter(0x5C29AU));
            w16(a0 + 0x64U, 0x1001U);
            w16(a0 + 0x1EU, 0x1001U);
        }
        if ((r8(sword(0x6EU) + 0x5C28EU) & 2U) != 0U) {
            const auto a0_2 = u32(emitter(0x5C2ACU));
            w16(a0_2 + 0x64U, 0xE0EDU);
            w16(a0_2 + 0x1EU, 0xE0EDU);
        }
    }
    if (offscreen(0x5C582U)) {
        leave();
        return;
    }
    terrain_slot(0x5C458U);
    if (bit(0x14U, 7U)) {
        f_05C056();
        return;
    }
    if (byte(0x76U) == 0U) return;
    f_05C056();
}

// P1 0x05C056..0x05C0F5, routine
void CampaignActor::f_05C056() {
    word(0x74U, 0xFFD0U);
    const auto d0 = u8(rng());
    byte(0x77U) = r8((d0 & 0x1FU) + 0x5C26AU);
    const auto d0_2 = u8(rng());
    const auto v = u16(d0_2 & 7U);
    const auto v_2 = u16(v + v);
    auto a4 = r32(s16(v_2 + v_2) + 0xF8218U);
    auto d7 = u16(3U);
    while (ok) {
        u16 d7_2{};
        if (s16(r16(a4)) < 0) {
            d7_2 = d7;
        } else {
            auto d6 = byte(0x77U);
            while (ok) {
                if ((d6 & 1U) != 0U) break;
                word(0x74U, word(0x74U) + 0x10U);
                d6 = u8(d6 >> 1);
            }
            word(0x74U, word(0x74U) + 0x10U);
            byte(0x77U) = u8(d6 >> 1);
            f_05E520(word(0x74U), u16(0x50U), r16(a4), u16(0U), u8(0U));
            d7_2 = d7;
        }
        if (u16(d7_2 - 1U) == 0xFFFFU) break;
        a4 = a4 + 2U;
        d7 = u16(d7_2 - 1U);
    }
    strike(0x5C310U);
    emitter(0x5C2BEU);
    set(0x5C0F6U);
}

// P1 0x05C0F6..0x05C149, state
void CampaignActor::f_05C0F6() {
    sound(0x102FU);
    word(0x64U, 0x8848U);
    word(0x1EU, 0x8848U);
    f_090670();
    word(0x6EU, 9U);
    if (r32(0x5C5AEU) != 0U) {
        anim(r32(0x5C5AEU), 0x100U);
        word(0x6EU, word(0x6EU) + 1U);
    }
    registry(0U);
    set(0x5C14AU);
    f_05C14A();
}

// P1 0x05C14A..0x05C185, state
void CampaignActor::f_05C14A() {
    stand();
    f_003094();
    tick();
    terrain_slot(0x5C32CU);
    if (!offscreen(0x5C582U)) return;
    free_terrain_slot();
    leave();
}

// P1 0x05C186..0x05C1D1, state
void CampaignActor::f_05C186() {
    f_003076(u16(0U), u16(0U));
    palette(0xB5U, 0U);
    flash_palette(0x318U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x5C5E2U, 0x100U);
    word(0x6EU, 0U);
    lng(0x60U, 0U);
    set(0x5C1D2U);
    f_05C1D2();
}

// P1 0x05C1D2..0x05C1E7, state
void CampaignActor::f_05C1D2() {
    if (r8(lng(0xCU) + 0x78U) == 0U) {
        f_05C232();
        return;
    }
    set(0x5C1E8U);
    f_05C232();
}

// P1 0x05C1E8..0x05C21B, state
void CampaignActor::f_05C1E8() {
    const auto v = r16(lng(0xCU) + 0x6EU);
    word(0x6EU, v);
    const auto v_2 = u16(v - 1U);
    const auto v_3 = u16(v_2 + v_2);
    const auto v_4 = u16(v_3 + v_3);
    if (r32(s16(v_4) + 0x5C5B6U) == 0U) {
        set(0x5C21CU);
        f_05C21C();
        return;
    }
    anim(r32(s16(v_4) + 0x5C5B6U), 0x100U);
    set(0x5C21CU);
    f_05C21C();
}

// P1 0x05C21C..0x05C231, state
void CampaignActor::f_05C21C() {
    if (r16(lng(0xCU) + 0x6EU) == word(0x6EU)) {
        f_05C232();
        return;
    }
    set(0x5C1E8U);
    f_05C232();
}

// P1 0x05C232..0x05C25B, routine
void CampaignActor::f_05C232() {
    refresh();
    f_003094();
    f_002DD6();
    tick();
    if (f_0022C2().carry) return;
    leave();
}

// P1 0x065376..0x065389, animation callback
void CampaignActor::f_065376() {
    byte(0x7AU) = u8(byte(0x7AU) + 1U);
    if (s8(byte(0x7AU)) < 0x11) return;
    byte(0x7AU) = 0U;
}

// P1 0x0654DA..0x0654ED, animation callback
void CampaignActor::f_0654DA() {
    byte(0x7AU) = u8(byte(0x7AU) + 1U);
    if (s8(byte(0x7AU)) < 0xF) return;
    byte(0x7AU) = 0U;
}

// P1 0x06563C..0x06564F, animation callback
void CampaignActor::f_06563C() {
    byte(0x7AU) = u8(byte(0x7AU) + 1U);
    if (s8(byte(0x7AU)) < 0x10) return;
    byte(0x7AU) = 0U;
}

// P1 0x0656A4..0x065749, animation callback
void CampaignActor::f_0656A4() {
    if (word(0x6EU) == 0U) return;
    if ((u8(rng()) & 3U) != 0U) return;
    const auto d0 = u8(rng());
    const auto v = u16(d0 & 7U);
    const u32 a0 = f_05E4D2(word(0x70U), word(0x72U), r16(lng(0x74U) + s16(v + v)), u16(0U), u8(0U), u16(0U));
    const auto d0_2 = u16(rng());
    w16(a0 + 0x32U, d0_2);
    w16(a0 + 0x30U, d0_2 & 3U);
    if ((u8(rng()) & 1U) != 0U) w32(a0 + 0x30U, 0U - r32(a0 + 0x30U));
    w16(a0 + 0x34U, (u8(rng()) & 3U) + 5U);
    word(0x6EU, word(0x6EU) - 1U);
    const auto a0_2 = u32(spawn(0x659A0U, 0x2CU, 0x1013ECU).a0);
    place(a0_2, word(0x70U), word(0x72U));
    w16(a0_2 + 0x6CU, word(0x6CU));
}

// P1 0x0657C4..0x065863, state
void CampaignActor::f_0657C4() {
    const auto v = word(0x6CU);
    palette(r16(s16(v + v) + 0x6520EU), 0U);
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0x6526EU), 0x100U);
    word(0x64U, 0x87C0U);
    word(0x1EU, 0x87C0U);
    const auto v_4 = word(0x6CU);
    const auto v_5 = u16(v_4 + v_4);
    lng(0x50U, r32(s16(v_5 + v_5) + 0x65222U));
    word(0x4EU, u16(difficulty(0xF9A2EU)));
    byte(0x78U) = 0U;
    byte(0x79U) = 0U;
    const auto d7 = word(0x6CU);
    const auto v_6 = u16(d7 + d7);
    const auto v_7 = u16(v_6 + v_6);
    lng(0x70U, r32(s16(v_7) + 0x65262U));
    lng(0x74U, r32(s16(v_7) + 0xF9A40U));
    snap_to_floor();
    lng(0x60U, 0U);
    f_003094();
    word(0x2CU, word(0x2CU) - 4U);
    set(0x65864U);
    f_065864();
}

// P1 0x065864..0x06597B, state
void CampaignActor::f_065864() {
    stand();
    if (hurt()) {
        byte(0x58U) = 0U;
        byte(0x78U) = 0xFFU;
    }
    const auto carry = f_06597C(u8(0U), 0x6525AU);
    byte(0x79U) = u8(carry ? 0xFFU : 0U);
    if (!carry) byte(0x79U) = u8(f_06597C(u8(1U), 0x6525AU) ? 0xFFU : 0U);
    tick();
    if (offscreen(0x6521AU)) {
        leave();
        return;
    }
    if (!bit(0x14U, 7U)) {
        const auto v = word(0x6CU);
        const auto v_2 = u16(v + v);
        terrain_slot(r32(s16(v_2 + v_2) + 0x65130U));
        return;
    }
    sound(0x1025U);
    f_0062AA();
    free_terrain_slot();
    const auto a0 = u32(spawn(0xD04F0U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
    const auto a0_2 = u32(spawn(0x659F2U, 0x2CU, 0x1013ECU).a0);
    place(a0_2, 0x10U, 8U);
    w32(a0_2 + 0x30U, 0x10000U);
    w32(a0_2 + 0x34U, 0x34000U);
    w16(a0_2 + 0x6CU, 0U);
    const auto a0_3 = u32(spawn(0x659F2U, 0x2CU, 0x1013ECU).a0);
    place(a0_3, 0xFFF0U, 8U);
    w32(a0_3 + 0x30U, 0xFFFEC000U);
    w32(a0_3 + 0x34U, 0x38000U);
    w16(a0_3 + 0x6CU, 0U);
    leave();
}

// P1 0x06597C..0x06599F, routine
bool CampaignActor::f_06597C(u8 d0, u32 a1) {
    if (!f_0037D2(d0, a1)) return false;
    if (f_003282(d0).carry) return false;
    return true;
}

// P1 0x0659A0..0x0659D9, state
void CampaignActor::f_0659A0() {
    const auto v = word(0x6CU);
    palette(r16(s16(v + v) + 0x65214U), 0U);
    anim(0x6574AU, 0x100U);
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    set(0x659DAU);
    f_0659DA();
}

// P1 0x0659DA..0x0659F1, state
void CampaignActor::f_0659DA() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0659F2..0x065A45, state
void CampaignActor::f_0659F2() {
    const auto v = word(0x6CU);
    palette(r16(s16(v + v) + 0xBB154U), 0U);
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xBAE56U), 0x100U);
    word(0x64U, 0xE0E8U);
    word(0x1EU, 0xE0E8U);
    word(0x7CU, 0x3CU);
    snap_to_floor();
    set(0x65A46U);
    f_065A46();
}

// P1 0x065A46..0x065AAB, state
void CampaignActor::f_065A46() {
    const auto v = u32(word(0x7CU));
    word(0x7CU, v - 1U);
    if (u16(v) == 1U) {
        leave();
        return;
    }
    lng(0x34U, lng(0x34U) - 0x5000U);
    collide_surface();
    if (!bit(0x13U, 6U)) {
        tick();
        return;
    }
    const auto d0 = lng(0x34U);
    const u32 d0_2 = s32(d0) >= 0 ? d0 : 0U - d0;
    lng(0x34U, u32(s32(d0_2 + d0_2 + d0_2) >> 2));
    byte(0x14U) |= 8U;
    const auto v_2 = word(0x6CU);
    const auto v_3 = u16(v_2 + v_2);
    anim(r32(s16(v_3 + v_3) + 0xBAE6EU), 0x100U);
    tick();
}

// P1 0x066406..0x066423, animation callback
void CampaignActor::f_066406() {
    const auto a0 = u32(spawn(0x68578U, 0x2CU, 0x1013ECU).a0);
    f_066424(u16(7U), u16(0x27U), a0);
}

// P1 0x066424..0x066459, routine
void CampaignActor::f_066424(u16 d0, u16 d1, u32 a0) {
    place(a0, !bit(0x13U, 0U) ? d0 : u16(0U - d0), d1);
    if (bit(0x13U, 0U)) w8(a0 + 0x13U, r8(a0 + 0x13U) | 1U);
    w16(a0 + 0x7EU, word(0x7EU));
    w16(a0 + 0x7EU, r16(a0 + 0x7EU) & 3U);
    w8(a0 + 0x86U, byte(0x86U));
}

// P1 0x066508..0x066523, animation callback
void CampaignActor::f_066508() {
    const auto a0 = u32(spawn(0x68578U, 0x1DU).a0);
    f_066424(u16(0U), u16(0x20U), a0);
}

// P1 0x06BE7C..0x06BEE1, state
void CampaignActor::f_06BE7C() {
    if (word(0x6CU) != 0U) word(0x6CU, word(0x6CU) - 1U);
    stand();
    const auto d0 = u32(strike(0x6BE1CU).hit_class);
    if (u16(d0) != 0U && word(0x6CU) == 0U) {
        word(0x6CU, 5U);
        const auto a0 = u32(spawn(0x6BF2AU, 0x1DU).a0);
        place(a0, 0U, 0U);
    }
    tick();
    if (!offscreen(0x6BE14U)) return;
    leave_with_children();
}

// P1 0x06BEE2..0x06BF1B, state
void CampaignActor::f_06BEE2() {
    f_003076(u16(0U), u16(0U));
    palette(0x3E4U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x6BD3EU, 0x100U);
    set(0x6BF1CU);
    f_06BF1C();
}

// P1 0x06BF1C..0x06BF29, state
void CampaignActor::f_06BF1C() {
    refresh();
    tick();
}

// P1 0x06BF2A..0x06BF59, state
void CampaignActor::f_06BF2A() {
    palette(0x3E4U, 0U);
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    anim(0x6BD76U, 0x100U);
    set(0x6BF5AU);
    f_06BF5A();
}

// P1 0x06BF5A..0x06BF71, state
void CampaignActor::f_06BF5A() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x06BFBE..0x06BFED, state
void CampaignActor::f_06BFBE() {
    anim(0x6BF72U, 0x100U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    palette(0x574U, 0U);
    set(0x6BFEEU);
    f_06BFEE();
}

// P1 0x06BFEE..0x06C019, state
void CampaignActor::f_06BFEE() {
    stand();
    tick();
    if (!offscreen(0x6BF7EU)) {
        terrain_slot(0x6BF86U);
        return;
    }
    leave();
}

// P1 0x06C2AE..0x06C301, state
void CampaignActor::f_06C2AE() {
    palette(0x93U, 0U);
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    lng(0x50U, 0x6C292U);
    word(0x4EU, 0x7000U);
    word(0x74U, 0U);
    lng(0x6EU, u32(sword(0x6CU)) << 8);
    snap_to_floor();
    refresh();
    if (sword(0x3CU) >= 0xA0) {
        f_06C302();
        return;
    }
    byte(0x13U) |= 1U;
    f_06C302();
}

// P1 0x06C302..0x06C34B, state
void CampaignActor::f_06C302() {
    f_06C570();
    lng(0x60U, lng(0x6EU));
    if (!bit(0x13U, 0U)) lng(0x60U, 0U - lng(0x60U));
    const auto d7 = lng(0x6EU);
    const u32 d7_2 = d7 + d7;
    const auto d7_3 = u16((d7_2 + d7_2) >> 16);
    const auto d7_4 = u16(d7_3 <= 7U ? u32(d7_3) : 7U);
    anim(0x6C01AU, r16(s16(d7_4 + d7_4) + 0x6C29EU));
    set(0x6C34CU);
    f_06C34C();
}

// P1 0x06C34C..0x06C3CF, state
void CampaignActor::f_06C34C() {
    f_06C55E();
    tick();
    if (!bit(0x13U, 6U)) {
        f_06C3D0();
        return;
    }
    if (bit(0x14U, 0U)) {
        set(0x6C4DAU);
        return;
    }
    if (word(0x74U) < 0x3E8U) {
        word(0x74U, word(0x74U) + 1U);
        const auto v = word(0x72U);
        word(0x72U, v - 1U);
        if (s16(v - 1U) < 0) {
            set(0x6C4DAU);
            return;
        }
    }
    if (offscreen(0x6C28AU)) {
        leave();
        return;
    }
    if (!hurt()) return;
    const auto v_2 = u32(byte(0x58U));
    byte(0x58U) = 0U;
    if (u8(v_2) == 1U) {
        f_06C3DA();
        return;
    }
    if (u8(v_2) != 9U) return;
    f_06C3DA();
}

// P1 0x06C3D0..0x06C3D9, routine
void CampaignActor::f_06C3D0() {
    stop();
    anim(0x6C20CU, 0x100U);
    set(0x6C41AU);
}

// P1 0x06C3DA..0x06C419, routine
void CampaignActor::f_06C3DA() {
    lng(0x30U, 0x20000U);
    lng(0x34U, 0x40000U);
    byte(0x13U) |= 1U;
    if (s8(byte(0x59U)) < 0) {
        lng(0x30U, 0U - lng(0x30U));
        byte(0x13U) &= 0xFEU;
    }
    anim(0x6C20CU, 0x100U);
    set(0x6C41AU);
}

// P1 0x06C41A..0x06C451, state
void CampaignActor::f_06C41A() {
    fall_surface();
    word(0x74U, word(0x74U) + 1U);
    tick();
    if (bit(0x13U, 6U)) {
        set(0x6C452U);
        return;
    }
    if (!offscreen(0x6C28AU)) return;
    leave();
}

// P1 0x06C452..0x06C46B, state
void CampaignActor::f_06C452() {
    lng(0x60U, 0U);
    anim(0x6C138U, 0x100U);
    set(0x6C46CU);
    f_06C46C();
}

// P1 0x06C46C..0x06C4D9, state
void CampaignActor::f_06C46C() {
    f_06C55E();
    word(0x74U, word(0x74U) + 1U);
    if (tick()) {
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        set(0x6C302U);
        return;
    }
    if (!bit(0x13U, 6U)) {
        f_06C3D0();
        return;
    }
    if (offscreen(0x6C28AU)) {
        leave();
        return;
    }
    if (!hurt()) return;
    const auto v = u32(byte(0x58U));
    byte(0x58U) = 0U;
    if (u8(v) == 1U) {
        f_06C3DA();
        return;
    }
    if (u8(v) != 9U) return;
    f_06C3DA();
}

// P1 0x06C4DA..0x06C4F3, state
void CampaignActor::f_06C4DA() {
    lng(0x60U, 0U);
    anim(0x6C070U, 0x100U);
    set(0x6C4F4U);
    f_06C4F4();
}

// P1 0x06C4F4..0x06C55D, state
void CampaignActor::f_06C4F4() {
    f_06C55E();
    word(0x74U, word(0x74U) + 1U);
    if (tick()) {
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        set(0x6C302U);
        return;
    }
    if (!bit(0x13U, 6U)) {
        f_06C3D0();
        return;
    }
    if (offscreen(0x6C28AU)) {
        leave();
        return;
    }
    if (!hurt()) return;
    const auto v = u32(byte(0x58U));
    byte(0x58U) = 0U;
    if (u8(v) == 1U) {
        f_06C3DA();
        return;
    }
    if (u8(v) != 9U) return;
    f_06C3DA();
}

// P1 0x06C55E..0x06C56F, routine
void CampaignActor::f_06C55E() {
    if (!bit(0x13U, 6U)) return;
    slide_surface();
}

// P1 0x06C570..0x06C583, routine
void CampaignActor::f_06C570() {
    word(0x72U, u16(random(0x64U)) + 0x64U);
}

// P1 0x06E328..0x06E379, state
void CampaignActor::f_06E328() {
    word(0x64U, 0x8820U);
    word(0x1EU, 0x8820U);
    snap_to_floor();
    refresh();
    palette(0x4C2U, 0U);
    const auto v = word(0x6CU);
    if (s16(v) < 0) byte(0x13U) |= 1U;
    lng(0x60U, u32(s16(v)) << 8);
    word(0x72U, 7U);
    byte(0x74U) = 0U;
    front_layer();
    set(0x6E37AU);
    f_06E37A();
}

// P1 0x06E37A..0x06E41F, state
void CampaignActor::f_06E37A() {
    u32 d7_2{};
    if (bit(0x13U, 6U)) {
        const auto d7 = u32(slide_surface());
        d7_2 = d7;
    } else {
        const auto d7_3 = u32(collide_surface());
        lng(0x34U, lng(0x34U) - 0x5000U);
        if (byte(0x74U) != 0U) {
            anim(0x6E22EU, 0x100U);
            byte(0x74U) = 0U;
        }
        d7_2 = d7_3;
    }
    const auto d7_4 = u16(d7_2 >> 16);
    const auto v = u32(word(0x72U));
    word(0x72U, d7_4);
    if (d7_4 == u16(v)) {
        tick();
        f_06E420(0x6E310U);
        return;
    }
    if (d7_4 != 5U) {
        anim(0x6E22EU, 0x100U);
        tick();
        f_06E420(0x6E310U);
        return;
    }
    if (!bit(0x13U, 6U)) {
        anim(0x6E22EU, 0x100U);
    } else {
        anim(0x6E1ECU, 0x100U);
        byte(0x74U) = 0xFFU;
    }
    tick();
    f_06E420(0x6E310U);
}

// P1 0x06E420..0x06E431, routine
void CampaignActor::f_06E420(u32 a0) {
    if (!offscreen(a0)) return;
    leave();
}

// P1 0x06E432..0x06E4A1, state
void CampaignActor::f_06E432() {
    if (word(0x70U) != 0U) byte(0x13U) |= 4U;
    if ((word(0x6EU) & 8U) == 0U) byte(0x13U) |= 1U;
    palette(0x4C1U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    const auto got = polar(u32(sword(0x6CU)) << 8, u8((word(0x6EU) & 0xFU) << 3));
    const auto d0 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0);
    lng(0x34U, d1);
    anim(0x6E270U, 0x100U);
    set(0x6E4A2U);
    f_06E4A2();
}

// P1 0x06E4A2..0x06E4B5, state
void CampaignActor::f_06E4A2() {
    advance();
    tick();
    f_06E420(0x6E318U);
}

// P1 0x06E4B6..0x06E4F1, state
void CampaignActor::f_06E4B6() {
    snap_to_floor();
    palette(0x326U, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    anim(0x6E29EU, 0x100U);
    stop();
    set(0x6E4F2U);
    f_06E4F2();
}

// P1 0x06E4F2..0x06E537, state
void CampaignActor::f_06E4F2() {
    collide_surface();
    tick();
    if (!bit(0x13U, 6U)) {
        set(0x6E538U);
        f_06E420(0x6E320U);
        return;
    }
    if ((u8(rng()) & 7U) != 0U) {
        f_06E420(0x6E320U);
        return;
    }
    anim(0x6E2CCU, 0x100U);
    f_06E420(0x6E320U);
}

// P1 0x06E538..0x06E55B, state
void CampaignActor::f_06E538() {
    stop();
    lng(0x34U, 0x40000U);
    anim(0x6E2E2U, 0x100U);
    set(0x6E55CU);
    f_06E55C();
}

// P1 0x06E55C..0x06E57F, state
void CampaignActor::f_06E55C() {
    fall_surface();
    if (!bit(0x13U, 6U)) {
        tick();
        f_06E420(0x6E320U);
        return;
    }
    set(0x6E580U);
    tick();
    f_06E420(0x6E320U);
}

// P1 0x06E580..0x06E5B7, state
void CampaignActor::f_06E580() {
    lng(0x60U, 0x8000U);
    anim(0x6E29EU, 0x100U);
    if (bit(0x13U, 0U)) {
        set(0x6E5B8U);
        f_06E5B8();
        return;
    }
    anim(0x6E2CCU, 0x100U);
    set(0x6E5B8U);
    f_06E5B8();
}

// P1 0x06E5B8..0x06E5DB, state
void CampaignActor::f_06E5B8() {
    slide_surface();
    tick();
    if (bit(0x13U, 6U)) {
        f_06E420(0x6E320U);
        return;
    }
    set(0x6E538U);
    f_06E420(0x6E320U);
}

// P1 0x06EA58..0x06EA71, routine
auto CampaignActor::f_06EA58(u8 d0, u32 a0) -> R06EA58 {
    u32 a0_2 = a0;
    auto d1 = u8(0U);
    while (ok) {
        if (r32(a0_2) == 0U) break;
        if (u8(d1 + 1U) == d0) return {u8(d1 + 1U), false};
        a0_2 = a0_2 + 4U;
        d1 = u8(d1 + 1U);
    }
    return {d1, true};
}

// P1 0x06EA72..0x06EAAB, state
void CampaignActor::f_06EA72() {
    auto zero = false;
    u32 a0 = a + 0x74U;
    auto d0 = u16(1U);
    while (ok) {
        if (zero) break;
        w32(a0, 0U);
        zero = d0 == 1U;
        a0 = a0 + 4U;
        d0 = u16(d0 - 1U);
    }
    auto zero_2 = false;
    u32 a0_2 = a + 0x7CU;
    auto d0_2 = u16(1U);
    while (ok) {
        if (zero_2) break;
        w32(a0_2, 0U);
        zero_2 = d0_2 == 1U;
        a0_2 = a0_2 + 4U;
        d0_2 = u16(d0_2 - 1U);
    }
    spawn(0x6F40AU, 0x1DU);
    set(0x6EAACU);
    f_06EAAC();
}

// P1 0x06EAAC..0x06EB27, state
void CampaignActor::f_06EAAC() {
    const auto got = f_06EA58(u8(1U), a + 0x7CU);
    const u8 d1 = got.d1;
    const auto carry = got.carry;
    if (carry) {
        byte(0x93U) = d1;
        const auto got_2 = spawn(0x6EEF2U, 0x2CU);
        const auto a0 = u32(got_2.a0);
        const auto carry_2 = got_2.made;
        if (carry_2) {
            const auto v = byte(0x93U);
            w8(a0 + 0x93U, v);
            w32(a + 0x7CU + s16((v & 0xFU) << 2), a0);
        }
    }
    const auto got_3 = f_06EA58(u8(1U), a + 0x74U);
    const u8 d1_2 = got_3.d1;
    const auto carry_3 = got_3.carry;
    if (!carry_3) return;
    byte(0x92U) = d1_2;
    const auto got_4 = spawn(0x6EC10U, 0x2CU);
    const auto a0_2 = u32(got_4.a0);
    const auto carry_4 = got_4.made;
    if (!carry_4) return;
    const auto v_2 = byte(0x92U);
    w8(a0_2 + 0x92U, v_2);
    w32(a + 0x74U + s16((v_2 & 0xFU) << 2), a0_2);
}

// P1 0x06EB28..0x06EB33, routine
void CampaignActor::f_06EB28(u16 d0, u16 d1) {
    f_002EA6(d0, d1, 0x10E644U);
    f_06EB34();
}

// P1 0x06EB34..0x06EB45, routine
void CampaignActor::f_06EB34() {
    word(0x64U, 0U);
    word(0x1EU, 0U);
    back_layer();
}

// P1 0x06EB46..0x06EB7F, routine
bool CampaignActor::f_06EB46() {
    if (word(0x28U) > 0x60U && word(0x28U) < 0x1F0U && word(0x2CU) > 0x20U && word(0x2CU) < 0x110U) return false;
    byte(0x14U) |= 0x80U;
    return true;
}

// P1 0x06EB80..0x06EB8D, routine
void CampaignActor::f_06EB80() {
    if (!f_06EB46()) return;
    leave();
}

// P1 0x06EB8E..0x06EBAF, routine
auto CampaignActor::f_06EB8E() -> R06EB8E {
    const auto d0 = u16(random(0x50U));
    const auto d0_2 = u16(random(0x130U));
    return {u16(d0_2 + 0x90U), u16(d0 + 0x80U)};
}

// P1 0x06EBB0..0x06EBE7, routine
bool CampaignActor::f_06EBB0() {
    const auto v = u16(word(0x28U) - word(0x8AU));
    const auto v_2 = u16(word(0x2CU) - word(0x8CU));
    if ((s16(v) >= 0 ? v : u16(0U - v)) > 4U || (s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) > 4U) return false;
    return true;
}

// P1 0x06EBE8..0x06EBFB, routine
void CampaignActor::f_06EBE8() {
    word(0x88U, u16(random(0x1EU)) + 0x3CU);
}

// P1 0x06EBFC..0x06EC0F, routine
void CampaignActor::f_06EBFC() {
    word(0x88U, u16(random(0x1EU)) + 0x14U);
}

// P1 0x06EC10..0x06EC73, state
void CampaignActor::f_06EC10() {
    byte(0x95U) = 0U;
    const u16 d0 = f_06EB8E().d0;
    f_06EB28(d0, u16(0x10FU));
    const auto got = f_06EB8E();
    const u16 d0_2 = got.d0;
    const u16 d1 = got.d1;
    word(0x8AU, d0_2);
    word(0x8CU, d1);
    palette(0xFDU, 0U);
    lng(0x6CU, u32(s16(u16(random(0x31U)) + 0x280U)) << 8);
    f_06EBE8();
    anim(0x6E5DCU, 0x100U);
    word(0x86U, 0U);
    byte(0x98U) = 0U;
    set(0x6EC74U);
    f_06EC74();
}

// P1 0x06EC74..0x06ED43, state
void CampaignActor::f_06EC74() {
    if (bit(0x14U, 7U)) {
        f_06EFE4();
        return;
    }
    f_06EEB8();
    if (word(0x86U) == 0U) {
        const auto d0 = u8(heading(u16(word(0x8AU) - word(0x28U)), u16(word(0x8CU) - word(0x2CU))));
        const auto got = polar(lng(0x6CU), d0);
        const auto d0_2 = u32(got.x);
        const auto d1 = u32(got.y);
        lng(0x30U, d0_2);
        lng(0x34U, d1);
    } else {
        lng(0x30U, 0U);
        lng(0x34U, 0U);
    }
    advance();
    tick();
    if (word(0x86U) != 0U) {
        word(0x86U, word(0x86U) - 1U);
    } else {
        if (f_06EBB0()) {
            word(0x86U, u16(random(0x3CU)) + 0x14U);
            const auto got_2 = f_06EB8E();
            const u16 d0_3 = got_2.d0;
            const u16 d1_2 = got_2.d1;
            word(0x8AU, d0_3);
            word(0x8CU, d1_2);
        }
    }
    const auto v = word(0x88U);
    word(0x88U, v - 1U);
    if (s16(v - 1U) < 0) {
        const auto got_3 = spawn(0x6F1C2U, 0x1DU);
        const auto a0 = u32(got_3.a0);
        const auto carry = got_3.made;
        if (carry) inherit(a0, 0U, 0U);
        f_06EBE8();
    }
    if (!f_06EB46()) return;
    f_06F02A();
    leave();
}

// P1 0x06ED44..0x06EDBF, routine
void CampaignActor::f_06ED44() {
    if (s32(lng(0x70U)) >= 0) {
        const auto carry = f_0022D4(lng(0x70U));
        if (carry && (r8(lng(0x70U) + 0x14U) & 0x80U) == 0U) return;
    }
    lng(0x70U, 0xFFFFFFFFU);
    auto zero = false;
    auto a0 = lng(0xCU) + 0x74U;
    auto d6 = u16(0xFFFFU);
    auto d7 = u16(1U);
    while (ok) {
        if (zero) break;
        const auto d0 = r32(a0);
        u16 d6_2{};
        if (d0 == 0U) {
            d6_2 = d6;
        } else {
            const auto v = u16(r16(d0 + 0x28U) - word(0x28U));
            const u16 d1 = s16(v) >= 0 ? v : u16(0U - v);
            if (s16(!bit(0x13U, 0U) ? v : 0U - v) >= 0 || d6 < d1) {
                d6_2 = d6;
            } else {
                lng(0x70U, d0);
                d6_2 = d1;
            }
        }
        zero = d7 == 1U;
        a0 = a0 + 4U;
        d6 = d6_2;
        d7 = u16(d7 - 1U);
    }
}

// P1 0x06EDC0..0x06EDDD, routine
void CampaignActor::f_06EDC0() {
    if (s8(byte(0x96U)) < 0) byte(0x96U) = 0U;
    if (byte(0x96U) <= 0xCU) return;
    byte(0x96U) = 0xCU;
}

// P1 0x06EDDE..0x06EE39, routine
void CampaignActor::f_06EDDE() {
    const auto d0 = lng(0x70U);
    if (s32(d0) >= 0) {
        const auto v = u16(r16(d0 + 0x2CU) - word(0x2CU));
        if ((s16(v) >= 0 ? v : u16(0U - v)) > (byte(0x96U) != 6U ? 8U : 0x10U)) {
            byte(0x96U) = u8(byte(0x96U) + (s16(v) < 0 ? 1U : 0U - 1U));
            f_06EDC0();
            return;
        }
    }
    const auto v_2 = u32(byte(0x96U));
    if (u8(v_2) == 6U) return;
    byte(0x96U) = u8(byte(0x96U) + (u8(v_2) <= 6U ? 1U : 0U - 1U));
}

// P1 0x06EE3A..0x06EE51, routine
void CampaignActor::f_06EE3A() {
    const auto v = byte(0x96U);
    byte(0x97U) = u8(v + v + (r16(0x10000EU) & 1U));
}

// P1 0x06EE52..0x06EE73, routine
void CampaignActor::f_06EE52() {
    f_06EE3A();
    lng(0x34U, 0U);
    const auto v = u32(byte(0x96U));
    if (u8(v) == 6U) return;
    lng(0x34U, u8(v) <= 6U ? 0x8000U : 0xFFFF8000U);
}

// P1 0x06EE74..0x06EEB7, routine
void CampaignActor::f_06EE74() {
    const auto d0 = lng(0x70U);
    const auto v = u16(peek16(d0 + 0x2CU) - word(0x2CU));
    if (s32(d0) < 0 || (s16(v) >= 0 ? v : u16(0U - v)) > 8U) return;
    const auto got = spawn(0x6F2DAU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0U, 0U);
}

// P1 0x06EEB8..0x06EEF1, routine
void CampaignActor::f_06EEB8() {
    if (byte(0x58U) == 0U || (r16(0x10000EU) & 0xFU) != 0U) return;
    const auto got = spawn(0x6F05EU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) return;
    inherit(a0, 0U, 0U);
}

// P1 0x06EEF2..0x06EF7B, state
void CampaignActor::f_06EEF2() {
    byte(0x95U) = 1U;
    const auto got = f_06EB8E();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    f_06EB28(d0, d1);
    palette(0xFFU, 0U);
    if (s16(u16(rng())) < 0) byte(0x13U) |= 1U;
    const auto d0_2 = u16(random(0x19U));
    const u32 d0_3 = u32(s16(d0_2 + 0x300U)) << 8;
    const auto flag = bit(0x13U, 0U);
    lng(0x30U, flag ? d0_3 : 0U - d0_3);
    word(0x28U, flag ? 0x61U : 0x1EFU);
    anim(0x6E710U, 0x100U);
    f_06EBFC();
    lng(0x70U, 0xFFFFFFFFU);
    byte(0x96U) = 6U;
    byte(0x98U) = 0U;
    set(0x6EF7CU);
    f_06EF7C();
}

// P1 0x06EF7C..0x06EFE3, state
void CampaignActor::f_06EF7C() {
    if (bit(0x14U, 7U)) {
        f_06EFE4();
        return;
    }
    f_06ED44();
    f_06EDDE();
    const auto v = word(0x88U);
    word(0x88U, v - 1U);
    if (s16(v - 1U) < 0) {
        f_06EBFC();
        f_06EE74();
    }
    f_06EEB8();
    f_06EE52();
    advance();
    tick();
    const auto got = f_06F0E0();
    const u32 a2 = got.a2;
    const auto carry = got.carry;
    if (!carry) {
        f_06F8A6(a2);
        if (bit(0x14U, 7U)) set(0x6EFE4U);
    }
    if (!f_06EB46()) return;
    f_06F02A();
    leave();
}

// P1 0x06EFE4..0x06EFE7, state
void CampaignActor::f_06EFE4() {
    f_06F02A();
    f_06EFE8();
}

// P1 0x06EFE8..0x06F011, routine
void CampaignActor::f_06EFE8() {
    release_palettes();
    palette(0x100U, 0U);
    anim(0x6E83EU, 0x100U);
    set(0x6F012U);
    f_06F012();
}

// P1 0x06F012..0x06F029, state
void CampaignActor::f_06F012() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x06F02A..0x06F05D, routine
void CampaignActor::f_06F02A() {
    byte(0x14U) |= 0x80U;
    const auto a0 = lng(0xCU);
    const auto zero = byte(0x95U) == 0U;
    w32((zero ? a0 + 0x74U : a0 + 0x7CU) + s16(((zero ? byte(0x92U) : byte(0x93U)) & 0xFU) << 2), 0U);
}

// P1 0x06F05E..0x06F0C7, state
void CampaignActor::f_06F05E() {
    const auto a0 = lng(0xCU);
    const auto v = r16(a0 + 0x28U);
    const auto v_2 = r16(a0 + 0x2CU);
    const auto flag = r8(a0 + 0x95U) != 1U;
    f_002EA6(flag ? v : u16(v + ((r8(a0 + 0x13U) & 1U) == 0U ? 4U : 0U - 4U)), flag ? u16(v_2 - 3U) : v_2, 0x10E644U);
    palette(0x100U, 0U);
    anim(0x6E944U, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0x2000U);
    set(0x6F0C8U);
    f_06F0C8();
}

// P1 0x06F0C8..0x06F0DF, state
void CampaignActor::f_06F0C8() {
    advance();
    if (!tick()) return;
    leave();
}

// P1 0x06F0E0..0x06F0F9, routine
auto CampaignActor::f_06F0E0() -> R06F0E0 {
    const auto a0 = lng(0xCU);
    const auto got = f_06F0FA(u16(0U), u16(0U), u16(1U), (byte(0x95U) != 2U ? a0 : r32(a0 + 0xCU)) + 0x74U, 0U);
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    const u32 a2 = got.a2;
    const auto carry = got.carry;
    return {d0, d1, a2, carry};
}

// P1 0x06F0FA..0x06F14D, routine
auto CampaignActor::f_06F0FA(u16 d0, u16 d1, u16 d7, u32 a0, u32 a2) -> R06F0FA {
    auto zero = false;
    u32 a0_2 = a0;
    auto d6 = u16(0xFFFFU);
    u16 d0_2 = d0;
    u16 d1_2 = d1;
    u16 d7_2 = d7;
    u32 a2_2 = a2;
    while (ok) {
        if (zero) break;
        const u32 a1 = peek32(a0_2);
        u16 d6_2{};
        u16 d0_3{};
        u16 d1_3{};
        u32 a2_3{};
        if (r32(a0_2) == 0U || (r8(a1 + 0x14U) & 0x80U) != 0U) {
            d6_2 = d6;
            d0_3 = d0_2;
            d1_3 = d1_2;
            a2_3 = a2_2;
        } else {
            const auto v = r16(a1 + 0x28U);
            const auto v_2 = r16(a1 + 0x2CU);
            const auto v_3 = u16(v - word(0x28U));
            const auto v_4 = u16(v_2 - word(0x2CU));
            const auto v_5 = u16((s16(v_3) >= 0 ? v_3 : 0U - v_3) + (s16(v_4) >= 0 ? v_4 : 0U - v_4));
            if (d6 < v_5) {
                d6_2 = d6;
                d0_3 = d0_2;
                d1_3 = d1_2;
                a2_3 = a2_2;
            } else {
                d6_2 = v_5;
                d0_3 = v;
                d1_3 = v_2;
                a2_3 = a1;
            }
        }
        zero = d7_2 == 1U;
        a0_2 = a0_2 + 4U;
        d6 = d6_2;
        d0_2 = d0_3;
        d1_2 = d1_3;
        d7_2 = u16(d7_2 - 1U);
        a2_2 = a2_3;
    }
    return {d0_2, d1_2, a2_2, carries<16>(d6, d6)};
}

// P1 0x06F14E..0x06F169, routine
auto CampaignActor::f_06F14E() -> R06F14E {
    const auto a0 = lng(0xCU);
    const auto got = f_06F0FA(u16(0U), u16(0U), u16(1U), (byte(0x95U) != 2U ? a0 : r32(a0 + 0xCU)) + 0x7CU, 0U);
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    const u32 a2 = got.a2;
    const auto carry = got.carry;
    return {d0, d1, a2, carry};
}

// P1 0x06F16A..0x06F1C1, routine
void CampaignActor::f_06F16A(u32 a0) {
    const auto v = r16(a0 + 0x28U);
    const auto v_2 = word(0x28U);
    const auto v_3 = u16(r16(a0 + 0x2CU) - word(0x2CU));
    u8 d1{};
    if (s16(v_3) <= 0) {
        const auto d0 = u8(heading(u16(v - v_2), v_3));
        d1 = u8((d0 + 8U) & 0xF0U);
    } else {
        const auto d0_2 = u8(rng());
        d1 = u8((d0_2 & 0x70U) - 0x80U);
    }
    byte(0x94U) = u8(d1 >> 4);
    const auto got = polar(0x90000U, d1);
    const auto d0_3 = u32(got.x);
    const auto d1_2 = u32(got.y);
    lng(0x30U, d0_3);
    lng(0x34U, d1_2);
}

// P1 0x06F1C2..0x06F213, state
void CampaignActor::f_06F1C2() {
    byte(0x95U) = 2U;
    const auto a0 = lng(0xCU);
    word(0x28U, r16(a0 + 0x28U));
    word(0x2CU, r16(a0 + 0x2CU));
    const auto got = f_06F14E();
    const u32 a2 = got.a2;
    const auto carry = got.carry;
    if (carry) {
        leave();
        return;
    }
    f_06F16A(a2);
    f_003076(u16(0U), u16(0xFFF8U));
    palette(0xFEU, 0U);
    anim(0x6E682U, 0x100U);
    set(0x6F214U);
    f_06F214();
}

// P1 0x06F214..0x06F239, state
void CampaignActor::f_06F214() {
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U) {
        leave();
        return;
    }
    refresh();
    if (!tick()) return;
    set(0x6F23AU);
}

// P1 0x06F23A..0x06F27F, state
void CampaignActor::f_06F23A() {
    const auto a0 = lng(0xCU);
    f_002EA6(r16(a0 + 0x28U), u16(r16(a0 + 0x2CU) - 8U), 0x10E644U);
    release_palettes();
    palette(0xFEU, 0U);
    anim(0x6E9C8U, 0x100U);
    set(0x6F280U);
    f_06F280();
}

// P1 0x06F280..0x06F2D9, state
void CampaignActor::f_06F280() {
    const auto got = f_06F14E();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    const u32 a2 = got.a2;
    const auto carry = got.carry;
    const auto v = u16(d0 - word(0x28U));
    const auto v_2 = u16(d1 - word(0x2CU));
    if (carry || (s16(v) >= 0 ? v : u16(0U - v)) > 0x10U || (s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) > 0xAU) {
        advance();
        tick();
        f_06EB80();
        if (gone) return;
        return;
    }
    if (r8(a2 + 0x58U) != 0U) {
        w8(a2 + 0x14U, r8(a2 + 0x14U) | 0x80U);
        leave();
        return;
    }
    w8(a2 + 0x58U, 0xFFU);
    leave();
}

// P1 0x06F2DA..0x06F335, state
void CampaignActor::f_06F2DA() {
    byte(0x95U) = 2U;
    lng(0x30U, bit(0x13U, 0U) ? 0xA0000U : 0xFFF60000U);
    lng(0x34U, 0U);
    f_003076(u16(!bit(0x13U, 0U) ? 0xFFF0U : u32(u16(0U - 0xFFF0U))), u16(0U));
    palette(0xFEU, 0U);
    anim(0x6E7ECU, 0x100U);
    set(0x6F336U);
    f_06F336();
}

// P1 0x06F336..0x06F35B, state
void CampaignActor::f_06F336() {
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) != 0U) {
        leave();
        return;
    }
    refresh();
    if (!tick()) return;
    set(0x6F35CU);
}

// P1 0x06F35C..0x06F3AF, state
void CampaignActor::f_06F35C() {
    const auto a0 = lng(0xCU);
    f_002EA6(u16(r16(a0 + 0x28U) + ((r8(a0 + 0x13U) & 1U) == 0U ? 0xFFF0U : 0U - 0xFFF0U)), r16(a0 + 0x2CU), 0x10E644U);
    release_palettes();
    palette(0xFEU, 0U);
    anim(0x6EA4EU, 0x100U);
    set(0x6F3B0U);
    f_06F3B0();
}

// P1 0x06F3B0..0x06F409, state
void CampaignActor::f_06F3B0() {
    const auto got = f_06F0E0();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    const u32 a2 = got.a2;
    const auto carry = got.carry;
    const auto v = u16(d0 - word(0x28U));
    const auto v_2 = u16(d1 - word(0x2CU));
    if (carry || (s16(v) >= 0 ? v : u16(0U - v)) > 8U || (s16(v_2) >= 0 ? v_2 : u16(0U - v_2)) > 7U) {
        advance();
        tick();
        f_06EB80();
        if (gone) return;
        return;
    }
    if (r8(a2 + 0x58U) != 0U) {
        w8(a2 + 0x14U, r8(a2 + 0x14U) | 0x80U);
        leave();
        return;
    }
    w8(a2 + 0x58U, 0xFFU);
    leave();
}

// P1 0x06F40A..0x06F463, state
void CampaignActor::f_06F40A() {
    if (f_0022B4()) return;
    const auto d0 = u32(random(3U));
    if (u16(d0) == 0U) {
        spawn(0x6F4E0U, 0x2CU);
        return;
    }
    if (u16(d0) != 1U) {
        spawn(0x6F9CAU, 0x2CU);
        return;
    }
    spawn(0x6F850U, 0x2CU);
}

// P1 0x06F464..0x06F4DF, routine
void CampaignActor::f_06F464(u32 a0) {
    const auto got = spawn(a0, 0x2CU);
    const auto a0_2 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        leave();
        return;
    }
    lng(0x70U, a0_2);
    byte(0x95U) = u8(s8(u8(rng())) < 0 ? 0U : 1U);
    f_06F54A();
    const auto d0 = u8(rng());
    u16 d1{};
    if (s8(d0) < 0) {
        d1 = u16(0x1EFU);
    } else {
        lng(0x30U, 0U - lng(0x30U));
        byte(0x13U) |= 1U;
        d1 = u16(0x61U);
    }
    word(0x28U, d1);
    const auto d0_2 = u8(rng());
    f_06EB28(word(0x28U), u16((d0_2 & 0x3FU) - 0x20U + 0xA8U));
    byte(0x94U) = 6U;
}

// P1 0x07285E..0x072867, state
void CampaignActor::f_07285E() {
    f_07299C();
    set(0x72868U);
    f_072868();
}

// P1 0x072868..0x07287F, state
void CampaignActor::f_072868() {
    if (f_072B7E()) {
        f_072880();
        return;
    }
    f_072B28();
    byte(0x76U) = 1U;
    set(0x72880U);
    f_072880();
}

// P1 0x072880..0x0728B5, state
void CampaignActor::f_072880() {
    stand();
    tick();
    if (byte(0x76U) == 0U) {
        f_072A26();
        return;
    }
    if (!hurt()) {
        f_072A26();
        return;
    }
    byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        f_072A26();
        return;
    }
    set(0x728E4U);
    f_072A26();
}

// P1 0x0728B6..0x0728E3, state
void CampaignActor::f_0728B6() {
    snap_to_floor();
    palette(0x57CU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    word(0x74U, 4U);
    word(0x72U, 0U);
    f_072BA2();
    anim(0x72BBAU, 0x100U);
    set(0x72988U);
    f_072988();
}

// P1 0x0728E4..0x07293D, state
void CampaignActor::f_0728E4() {
    f_090670();
    sound(0x1036U);
    free_children();
    registry(0U);
    f_072A56();
    f_072A4A();
    word(0x72U, 6U);
    switch (word(0x74U)) {
    case 0U: {
        anim(0x72BBAU, 0x100U);
        word(0x6CU, 0x1EU);
        set(0x7293EU);
        f_07293E();
        return;
    }
    case 4U: {
        f_072BA2();
        anim(0x72BBAU, 0x100U);
        set(0x72988U);
        f_072988();
        return;
    }
    default: fail();
    }
}

// P1 0x07293E..0x07296D, state
void CampaignActor::f_07293E() {
    stand();
    tick();
    const auto v = word(0x6CU);
    word(0x6CU, v - 1U);
    if (s16(v - 1U) >= 0) {
        f_072B88();
        f_072A26();
        return;
    }
    sound(0x1030U);
    f_072A56();
    leave();
}

// P1 0x072988..0x07299B, state
void CampaignActor::f_072988() {
    stand();
    tick();
    f_072B88();
    f_072A26();
}

// P1 0x07299C..0x072A25, routine
void CampaignActor::f_07299C() {
    const auto v = word(0x6EU);
    const auto v_2 = u32(word(0x70U));
    word(0x6EU, word(0x6CU));
    word(0x70U, v);
    word(0x74U, u16(v_2) == 0U ? v_2 : 4U);
    snap_to_floor();
    lng(0x50U, 0x72CFAU);
    word(0x4EU, u16(difficulty(0xF96F4U)));
    flash_palette(0x16FU);
    byte(0x76U) = 0U;
    anim(0x72BAEU, 0x100U);
    palette(0x57CU, 0U);
    word(0x64U, 0U);
    word(0x1EU, 0U);
    registry(0x72CDCU);
    f_072A3E();
}

// P1 0x072A26..0x072A3D, routine
void CampaignActor::f_072A26() {
    if (!offscreen(0x72D84U)) return;
    leave();
}

// P1 0x072A3E..0x072A49, routine
void CampaignActor::f_072A3E() {
    f_09B664(0x72BC6U);
}

// P1 0x072A4A..0x072A55, routine
void CampaignActor::f_072A4A() {
    f_09B664(0x72C24U);
}

// P1 0x072A56..0x072AE7, routine
void CampaignActor::f_072A56() {
    const auto a0 = u32(spawn(0x5096U, 0x1DU).a0);
    const auto got = f_072AE8();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    inherit(a0, d0, d1);
    const auto a0_2 = u32(spawn(0x5096U, 0x1DU).a0);
    const auto got_2 = f_072AE8();
    const u16 d0_2 = got_2.d0;
    const u16 d1_2 = got_2.d1;
    inherit(a0_2, d0_2, d1_2);
    const auto a0_3 = u32(spawn(0x5096U, 0x1DU).a0);
    const auto got_3 = f_072B08();
    const u16 d0_3 = got_3.d0;
    const u16 d1_3 = got_3.d1;
    inherit(a0_3, d0_3, d1_3);
    const auto a0_4 = u32(spawn(0x5096U, 0x1DU).a0);
    const auto got_4 = f_072B08();
    const u16 d0_4 = got_4.d0;
    const u16 d1_4 = got_4.d1;
    inherit(a0_4, d0_4, d1_4);
    const auto a0_5 = u32(emitter(0x72D0EU));
    w16(a0_5 + 0x64U, 0xE0EDU);
    w16(a0_5 + 0x1EU, 0xE0EDU);
}

// P1 0x072AE8..0x072B07, routine
auto CampaignActor::f_072AE8() -> R072AE8 {
    const auto d0 = u16(random(0x40U));
    const auto d0_2 = u16(random(0x20U));
    return {u16(d0_2 - 0x20U), u16(d0 - 0x10U)};
}

// P1 0x072B08..0x072B27, routine
auto CampaignActor::f_072B08() -> R072B08 {
    const auto d0 = u16(random(0x40U));
    const auto d0_2 = u16(random(0x30U));
    return {d0_2, u16(d0 - 0x10U)};
}

// P1 0x072B28..0x072B37, routine
void CampaignActor::f_072B28() {
    f_072B38(u16(0U));
    f_072B38(u16(1U));
}

// P1 0x072B38..0x072B7D, routine
void CampaignActor::f_072B38(u16 d0) {
    const auto a0 = u32(spawn(0x906D6U, 0x1DU).a0);
    const auto v = word(0x70U);
    const auto v_2 = u16(v + v);
    const auto v_3 = u16(d0 + d0);
    w32(a0 + 0x6CU, r32(r32(s16(v_2 + v_2) + 0xFA3F6U) + s16(v_3 + v_3)));
    f_002EAA(u16(0U), u16(0U), a0 + 0x28U, a + 0x28U);
}

// P1 0x072B7E..0x072B87, routine
bool CampaignActor::f_072B7E() {
    return r16(0x10E7A0U) < word(0x6EU);
}

// P1 0x072B88..0x072BA1, routine
void CampaignActor::f_072B88() {
    if (word(0x72U) == 0U) return;
    word(0x72U, word(0x72U) - 1U);
    strike(0x72CEAU);
}

// P1 0x072BA2..0x072BAD, routine
void CampaignActor::f_072BA2() {
    f_09B664(0x72C82U);
}

// P1 0x072D8C..0x072D99, state
void CampaignActor::f_072D8C() {
    word(0x70U, 0xFFE2U);
    set(0x72D9AU);
}

// P1 0x072D9A..0x072DA3, state
void CampaignActor::f_072D9A() {
    f_072DBC(0x72FECU);
}

// P1 0x072DA4..0x072DB1, state
void CampaignActor::f_072DA4() {
    word(0x70U, 0xFFE2U);
    set(0x72DB2U);
}

// P1 0x072DB2..0x072DBB, state
void CampaignActor::f_072DB2() {
    f_072DBC(0x7302AU);
}

// P1 0x072DBC..0x072E2F, routine
void CampaignActor::f_072DBC(u32 a0) {
    const auto v = u16(word(0x70U) + 3U);
    if (s16(v) >= 0x46) {
        w8(lng(0xCU) + 0x5EU, 1U);
        leave();
        return;
    }
    word(0x70U, v);
    const auto flag = s16(v) > 0;
    const auto v_2 = u16(0U - v + 1U);
    r.cycles += 34U + (flag ? 46U : 48U + 28U) + 4U;
    u32 a0_2 = flag ? a0 : a0 + s16(v_2 + v_2);
    auto d1 = u16(flag ? u32(v) : 1U);
    auto d2 = u16(1U);
    while (ok) {
        const auto v_3 = u32(r16(a0_2));
        r.cycles += d1 >= 0x27U ? 26U + 16U : 28U + 18U;
        if (d1 >= 0x27U || u16(v_3) == 0xFFFFU) break;
        r.cycles += 2U + 18U + 18U;
        u16 d2_2 = d2;
        while (ok) {
            if (d2_2 >= 0x1FU) break;
            r.cycles += 20U + 62U;
            w16(0x3C0000U, (d1 << 5) + d2_2 + 0x7000U);
            w16(0x3C0000U + 2U, v_3);
            d2_2 = u16(d2_2 + 1U);
        }
        a0_2 = a0_2 + 2U;
        d1 = u16(d1 + 1U);
        d2 = u16(1U);
    }
}

// P1 0x096B86..0x096BCF, routine
void CampaignActor::f_096B86(u32 a0) {
    w16(a0 + 0x40U, r16(a0 + 0x40U) & 0xFF00U);
    w16(a0 + 0x42U, r16(a0 + 0x42U) & 0xFF00U);
    w16(a0 + 0x44U, r16(a0 + 0x44U) & 0xFF00U);
    w16(a0 + 0x46U, r16(a0 + 0x46U) & 0xFF00U);
    w16(a0 + 0x48U, r16(a0 + 0x48U) & 0xFF00U);
    w16(a0 + 0x4AU, r16(a0 + 0x4AU) & 0xFF00U);
    w16(a0 + 0x4CU, r16(a0 + 0x4CU) & 0xFF00U);
    w16(a0 + 0x4EU, r16(a0 + 0x4EU) & 0xFF00U);
    w16(a0 + 0x50U, r16(a0 + 0x50U) & 0xFF00U);
    w16(a0 + 0x52U, r16(a0 + 0x52U) & 0xFF00U);
    w16(a0 + 0x54U, r16(a0 + 0x54U) & 0xFF00U);
    w16(a0 + 0x56U, r16(a0 + 0x56U) & 0xFF00U);
    w16(a0 + 0x58U, r16(a0 + 0x58U) & 0xFF00U);
    w16(a0 + 0x5AU, r16(a0 + 0x5AU) & 0xFF00U);
    w16(a0 + 0x5CU, r16(a0 + 0x5CU) & 0xFF00U);
    w16(a0 + 0x5EU, r16(a0 + 0x5EU) & 0xFF00U);
    w16(a0 + 0x60U, r16(a0 + 0x60U) & 0xFF00U);
    w16(a0 + 0x62U, r16(a0 + 0x62U) & 0xFF00U);
    w16(a0 + 0x64U, r16(a0 + 0x64U) & 0xFF00U);
    w16(a0 + 0x66U, r16(a0 + 0x66U) & 0xFF00U);
    w16(a0 + 0x68U, r16(a0 + 0x68U) & 0xFF00U);
    w16(a0 + 0x6AU, r16(a0 + 0x6AU) & 0xFF00U);
    w16(a0 + 0x6CU, r16(a0 + 0x6CU) & 0xFF00U);
    w16(a0 + 0x6EU, r16(a0 + 0x6EU) & 0xFF00U);
    w16(a0 + 0x70U, r16(a0 + 0x70U) & 0xFF00U);
    w16(a0 + 0x72U, r16(a0 + 0x72U) & 0xFF00U);
    w16(a0 + 0x74U, r16(a0 + 0x74U) & 0xFF00U);
    w16(a0 + 0x76U, r16(a0 + 0x76U) & 0xFF00U);
    w16(a0 + 0x78U, r16(a0 + 0x78U) & 0xFF00U);
    w16(a0 + 0x7AU, r16(a0 + 0x7AU) & 0xFF00U);
    w16(a0 + 0x7CU, r16(a0 + 0x7CU) & 0xFF00U);
    w16(a0 + 0x7EU, r16(a0 + 0x7EU) & 0xFF00U);
}

// P1 0x0C5418..0x0C547F, state
void CampaignActor::f_0C5418() {
    if ((f_08FC86().d1 & 0xF0U) != 0U) {
        f_002756();
        f_002750();
        w8(lng(0xCU) + 0x5EU, 0xFFU);
        leave();
        return;
    }
    if (f_0C5224()) {
        f_085F4E(u16(0xFFE1U), u16(0xFFE1U), u16(0xFFE1U), u8(0x10U));
        f_002790(u8(0x80U));
        byte(0x70U) = 0x14U;
        set(0xC5480U);
        f_0C5480();
        return;
    }
    latch_inputs();
    f_077BA8();
    f_05D974();
    f_0989BC();
    checkpoint_tick();
    f_0906A4();
    f_0873DA();
}

// P1 0x0C5480..0x0C54A3, state
void CampaignActor::f_0C5480() {
    const auto v = u32(byte(0x70U));
    byte(0x70U) = u8(v - 1U);
    if (u8(v) != 1U) return;
    f_002756();
    f_002750();
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave();
}

// P1 0x0C54A4..0x0C54C5, state
void CampaignActor::f_0C54A4() {
    palette(0x2AEU, 0U);
    anim(0xC4622U, 0x100U);
    f_003076(u16(0U), u16(0U));
    front_layer();
    set(0xC553EU);
    f_0C553E();
}

// P1 0x0C54C6..0x0C54E7, state
void CampaignActor::f_0C54C6() {
    palette(0x2AFU, 0U);
    anim(0xC462CU, 0x100U);
    f_003076(u16(0U), u16(0U));
    front_layer();
    set(0xC553EU);
    f_0C553E();
}

// P1 0x0C54E8..0x0C5509, state
void CampaignActor::f_0C54E8() {
    palette(0x2B0U, 0U);
    anim(0xC4636U, 0x100U);
    f_003076(u16(0U), u16(0U));
    front_layer();
    set(0xC553EU);
    f_0C553E();
}

// P1 0x0C550A..0x0C553D, state
void CampaignActor::f_0C550A() {
    palette(0x2B2U, 0U);
    anim(0xC4640U, 0x100U);
    f_003076(u16(0U), u16(0U));
    front_layer();
    set(0xC553EU);
    f_0C553E();
}

// P1 0x0C553E..0x0C554B, state
void CampaignActor::f_0C553E() {
    refresh();
    tick();
}

// P1 0x0C554C..0x0C558B, state
void CampaignActor::f_0C554C() {
    palette(0x2AEU, 0U);
    word(0x28U, 0x70U);
    const auto got = spawn(0xC54A4U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        byte(0x72U) = 0x10U;
        f_0C565E();
        return;
    }
    inherit(a0, 0U, 0U);
    byte(0x72U) = 0x10U;
    f_0C565E();
}

// P1 0x0C558C..0x0C55CB, state
void CampaignActor::f_0C558C() {
    palette(0x2AFU, 0U);
    word(0x28U, 0xA0U);
    const auto got = spawn(0xC54C6U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        byte(0x72U) = 0x20U;
        f_0C565E();
        return;
    }
    inherit(a0, 0U, 0U);
    byte(0x72U) = 0x20U;
    f_0C565E();
}

// P1 0x0C55CC..0x0C560B, state
void CampaignActor::f_0C55CC() {
    palette(0x2B0U, 0U);
    word(0x28U, 0xD0U);
    const auto got = spawn(0xC54E8U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        byte(0x72U) = 0x40U;
        f_0C565E();
        return;
    }
    inherit(a0, 0U, 0U);
    byte(0x72U) = 0x40U;
    f_0C565E();
}

// P1 0x0C560C..0x0C565D, state
void CampaignActor::f_0C560C() {
    f_078B98(u16(0x73D7U), u16(0x8C60U), u16(4U), u16(4U));
    palette(0x2B2U, 0U);
    word(0x28U, 0x100U);
    const auto got = spawn(0xC550AU, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        byte(0x72U) = 0x80U;
        f_0C565E();
        return;
    }
    inherit(a0, 0U, 0U);
    byte(0x72U) = 0x80U;
    f_0C565E();
}

// P1 0x0C565E..0x0C568D, routine
void CampaignActor::f_0C565E() {
    front_layer();
    word(0x2AU, 0U);
    word(0x2EU, 0U);
    word(0x2CU, 0x12BU);
    byte(0x71U) = 0U;
    anim(0xC45E0U, 0x100U);
    set(0xC568EU);
    f_0C568E();
}

// P1 0x0C568E..0x0C56ED, state
void CampaignActor::f_0C568E() {
    if ((r8(0x10E7F7U) & byte(0x72U)) == 0U) {
        if ((r8(0x10E7F6U) & byte(0x72U)) == 0U && byte(0x71U) == 0xFFU) {
            byte(0x71U) = 0U;
            anim(0xC4608U, 0x100U);
        }
    } else {
        byte(0x71U) = 0xFFU;
        anim(0xC45EAU, 0x100U);
    }
    refresh();
    tick();
}

// P1 0x0C56EE..0x0C5717, state
void CampaignActor::f_0C56EE() {
    front_layer();
    palette(0x2B1U, 0U);
    lng(0x28U, 0x400000U);
    lng(0x2CU, 0x12B0000U);
    set(0xC5718U);
    f_0C5718();
}

// P1 0x0C5718..0x0C5743, state
void CampaignActor::f_0C5718() {
    const auto v = u16(r8(0x10E7F6U) & 0xFU);
    const auto v_2 = u16(v + v);
    anim(r32(s16(v_2 + v_2) + 0xC46E4U), 0x100U);
    refresh();
    tick();
}

// P1 0x0C5744..0x0C5773, routine
u32 CampaignActor::f_0C5744() {
    return r8(0x100000U) != 3U ? (r8(0x100000U) != 2U ? (r8(0x100000U) != 1U ? 0xC4AEAU : 0xC4D12U) : 0xC4F98U) : 0xC51B4U;
}

// P1 0x0C5774..0x0C577F, state
void CampaignActor::f_0C5774(u16 d2) {
    byte(0x71U) = 0U;
    set(0xC5780U);
    f_0C5780(d2);
}

// P1 0x0C5780..0x0C57BD, state
void CampaignActor::f_0C5780(u16 d2) {
    const auto v = u32(r8(lng(0xCU) + 0x71U));
    if (u8(v) == byte(0x71U)) return;
    byte(0x71U) = u8(v);
    const u32 a1 = f_0C5744();
    f_078FEA(u16(0x70A6U), u16(0x84BU), d2, r32(a1 + s16((byte(0x71U) & 0x3FU) << 2)), 0xC57CAU, 0U);
}

// P1 0x0C57CA..0x0C57FF, routine
auto CampaignActor::f_0C57CA(u16 d0, u16 d1, u16 d2, u32 a0) -> R0C57CA {
    u16 d1_2{};
    u16 d0_2{};
    u16 d2_2{};
    u32 a0_2{};
    if (u8(d2) != 0xFFU) {
        d1_2 = d1;
        d0_2 = d0;
        d2_2 = d2;
        a0_2 = a0;
    } else {
        const auto v = u16((r8(a0) & 3U) << 2);
        const u16 d2_3 = f_FC57E4(v, r32(s16(v) + 0xC57BEU));
        const auto v_2 = u32(r8(a0 + 1U));
        const auto d2_4 = u16((d2_3 & 0xFF00U) | u8(v_2));
        if (u8(v_2) == 0U) return {d0, d1, d2_4, a0 + 1U};
        d1_2 = d1;
        d0_2 = d0;
        d2_2 = d2_4;
        a0_2 = a0 + 2U;
    }
    const auto got = f_0798FE(d0_2, d1_2, u8(d2_2), a0_2);
    const u16 d0_3 = got.d0;
    const u32 a0_3 = got.a0;
    return {d0_3, d1_2, d2_2, a0_3};
}

// P1 0x0C5800..0x0C5815, routine
u16 CampaignActor::f_0C5800() {
    return f_078B4A(u16(0x70A5U), u16(0x840U), u16(0x1FU), u16(6U), 0U).d2;
}

// P1 0x0C5816..0x0C5827, routine
void CampaignActor::f_0C5816() {
    spawn(0xC5828U, 0U);
}

// P1 0x0C5828..0x0C5873, state
void CampaignActor::f_0C5828() {
    palette(0x379U, 0U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    lng(0x28U, 0x1400000U);
    lng(0x2CU, 0x1800000U);
    lng(0x30U, 0xFFF80000U);
    lng(0x34U, 0U);
    anim(0xC45B2U, 0x100U);
    set(0xC5874U);
    f_0C5874();
}

// P1 0x0C5874..0x0C58B9, state
void CampaignActor::f_0C5874() {
    advance();
    if (u16(u32(strike(0xC45A2U).hit_class)) == 0U) {
        tick();
        return;
    }
    const auto got = spawn(0x507EU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        leave();
        return;
    }
    inherit(a0, 0U, 0U);
    leave();
}

// P1 0x0C6248..0x0C624B, state
void CampaignActor::f_0C6248() {
    word(0x78U, 0U);
    f_0C624C();
}

// P1 0x0C624C..0x0C62F5, state
void CampaignActor::f_0C624C() {
    f_0C6AD2();
    sound(0x10E8U);
    byte(0x13U) &= 0xFEU;
    if (word(0x6CU) != 0U) byte(0x13U) |= 1U;
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    byte(0x5FU) = 0U;
    const auto got = spawn(0xC6A40U, 0x1DU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto d0 = u16(difficulty(0xF74E2U));
    word(0x4EU, d0);
    const auto d0_2 = u16(difficulty(0xF7566U));
    word(0x8CU, d0_2);
    byte(0x96U) = 0xFFU;
    lng(0x50U, 0xC61FCU);
    anim(0xC58BCU, 0x100U);
    byte(0x94U) = 3U;
    byte(0x99U) = 0U;
    byte(0x9AU) = 0U;
    f_0C6BA0();
    set(0xC62F6U);
    f_0C62F6();
}

// P1 0x0C62F6..0x0C633D, state
void CampaignActor::f_0C62F6() {
    f_0C6DD4();
    f_0C6E16();
    f_0C6E98();
    f_0C6BEA();
    if (!f_0C6C4A()) {
        word(0x88U, 0x1FFU);
        anim(0xC5F98U, 0x100U);
        set(0xC639AU);
        f_0C639A();
        return;
    }
    if (f_0C6FAC(u16(8U))) {
        set(0xC633EU);
        f_0C633E();
        return;
    }
    if (f_0C6FD8()) {
        set(0xC63FEU);
        f_0C63FE();
        return;
    }
    if (f_0C6BC4()) {
        word(0x88U, 0x2FFU);
        set(0xC63DCU);
        f_0C63DC();
        return;
    }
    advance();
    tick();
    f_0C6F86();
}

// P1 0x0C633E..0x0C6399, state
void CampaignActor::f_0C633E() {
    f_0C6DD4();
    f_0C6C60();
    f_0C6E98();
    f_0C6BEA();
    if (!f_0C6C4A()) {
        word(0x88U, 0x1FFU);
        anim(0xC5F98U, 0x100U);
        set(0xC639AU);
        f_0C639A();
        return;
    }
    if (!f_0C6FAC(u16(0x10U))) {
        set(0xC62F6U);
        f_0C62F6();
        return;
    }
    if (f_0C6FD8()) {
        set(0xC63FEU);
        f_0C63FE();
        return;
    }
    if (f_0C6BC4()) {
        word(0x88U, 0x2FFU);
        set(0xC63DCU);
        f_0C63DC();
        return;
    }
    advance();
    tick();
    f_0C6F86();
}

// P1 0x0C639A..0x0C63CF, state
void CampaignActor::f_0C639A() {
    f_0C6E16();
    f_0C6BEA();
    f_0C6B10();
    advance();
    if (!f_0C6B42()) {
        tick();
        f_0C6F86();
        return;
    }
    byte(0x5FU) = 1U;
    f_090670();
    leave();
}

// P1 0x0C63DC..0x0C63F7, state
void CampaignActor::f_0C63DC() {
    f_0C6E16();
    f_0C6E98();
    f_0C6BEA();
    advance();
    tick();
    f_0C6F86();
}

// P1 0x0C63FE..0x0C641B, state
void CampaignActor::f_0C63FE() {
    const auto v = u32(byte(0x94U));
    if (u8(v) != 3U) {
        byte(0x94U) = u8(byte(0x94U) + (u8(v) >= 3U ? 0xFFU : 1U));
        f_0C641C();
        return;
    }
    if (byte(0x99U) != 0U) {
        byte(0x99U) = 0U;
        byte(0x5FU) = 3U;
        byte(0x5EU) = 0U;
        set(0xC6454U);
        f_0C6454();
        return;
    }
    if (bit(0x13U, 0U)) {
        if (byte(0x9BU) == 0U) {
            f_0C64B8();
            return;
        }
    } else if (byte(0x9BU) != 0U) {
        f_0C64B8();
        return;
    }
    anim(0xC600EU, 0x100U);
    set(0xC6492U);
    f_0C6492();
}

// P1 0x0C641C..0x0C6437, routine
void CampaignActor::f_0C641C() {
    f_0C6BEA();
    if (f_0C6C4A()) {
        refresh();
        tick();
        f_0C6F86();
        return;
    }
    word(0x88U, 0x1FFU);
    anim(0xC5F98U, 0x100U);
    set(0xC639AU);
    f_0C639A();
}

// P1 0x0C6454..0x0C645D, state
void CampaignActor::f_0C6454() {
    if (byte(0x5EU) == 0U) {
        f_0C641C();
        return;
    }
    f_0C6DD4();
    word(0x86U, word(0x3CU));
    set(0xC65EEU);
    f_0C65EE();
}

// P1 0x0C6492..0x0C64B7, state
void CampaignActor::f_0C6492() {
    f_0C6BEA();
    if (!f_0C6C4A()) {
        word(0x88U, 0x1FFU);
        anim(0xC5F98U, 0x100U);
        set(0xC639AU);
        f_0C639A();
        return;
    }
    refresh();
    if (!tick()) {
        f_0C6F86();
        return;
    }
    set(0xC64B8U);
    f_0C6F86();
}

// P1 0x0C64B8..0x0C6503, state
void CampaignActor::f_0C64B8() {
    const auto got = spawn(0xC682EU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    byte(0x99U) = 1U;
    byte(0x5FU) = 0U;
    byte(0x9AU) = 0U;
    byte(0x5EU) = 0U;
    anim(0xC58BCU, 0x100U);
    set(0xC6504U);
    f_0C6504();
}

// P1 0x0C6504..0x0C652B, state
void CampaignActor::f_0C6504() {
    if (byte(0x5EU) == 0U) {
        f_0C641C();
        return;
    }
    word(0x86U, byte(0x9BU) == 0U ? 0x40U : 0x100U);
    word(0x88U, 0x180U);
    set(0xC652CU);
    f_0C652C();
}

// P1 0x0C652C..0x0C654D, state
void CampaignActor::f_0C652C() {
    f_0C6E16();
    if (f_00371C(word(0x3CU), word(0x40U), word(0x86U), word(0x88U)) > 0xAU) {
        f_0C654E();
        return;
    }
    word(0x8CU, 0U);
    byte(0x96U) = 0xFFU;
    byte(0x5FU) = 0U;
    byte(0x9CU) = 0U;
    set(0xC6584U);
    f_0C6584();
}

// P1 0x0C654E..0x0C6569, routine
void CampaignActor::f_0C654E() {
    f_0C6BEA();
    if (f_0C6C4A()) {
        advance();
        tick();
        f_0C6F86();
        return;
    }
    word(0x88U, 0x1FFU);
    anim(0xC5F98U, 0x100U);
    set(0xC639AU);
    f_0C639A();
}

// P1 0x0C6584..0x0C65DD, state
void CampaignActor::f_0C6584() {
    if (byte(0x9CU) != 0U) {
        word(0x8CU, u16(difficulty(0xF7524U)));
        byte(0x96U) = 0xFFU;
        set(0xC63FEU);
        f_0C63FE();
        return;
    }
    f_0C7102();
    f_0C6BEA();
    if (!f_0C6C4A()) {
        word(0x88U, 0x1FFU);
        anim(0xC5F98U, 0x100U);
        set(0xC639AU);
        f_0C639A();
        return;
    }
    refresh();
    if (!tick()) {
        f_0C6F86();
        return;
    }
    byte(0x5FU) = 0U;
    anim(0xC58BCU, 0x100U);
    f_0C6F86();
}

// P1 0x0C65EE..0x0C6601, state
void CampaignActor::f_0C65EE() {
    f_0C6E16();
    if (sword(0x88U) > sword(0x40U)) {
        f_0C654E();
        return;
    }
    set(0xC62F6U);
    f_0C62F6();
}

// P1 0x0C662A..0x0C6635, state
void CampaignActor::f_0C662A() {
    byte(0x98U) = 4U;
    set(0xC6636U);
    f_0C6636();
}

// P1 0x0C6636..0x0C66EF, state
void CampaignActor::f_0C6636() {
    const auto v = byte(0x98U);
    byte(0x98U) = u8(v - 1U);
    if (s8(v - 1U) >= 0) return;
    palette(0xAEU, 0U);
    f_0C6AAC();
    word(0x2CU, word(0x2CU) + s8(r8((byte(0x94U) & 7U) + 0xC6622U)));
    const auto v_2 = r8((byte(0x94U) & 7U) + 0xC6240U);
    const auto got = polar(0x28000U, bit(0x13U, 0U) ? v_2 : u8(v_2 - 0x80U));
    const auto d0 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0);
    lng(0x34U, d1);
    const auto v_3 = u16(byte(0x94U) & 7U);
    const auto v_4 = u16(v_3 + v_3);
    anim(r32(s16(v_4 + v_4) + 0xC6602U), 0x100U);
    word(0x4EU, u16(difficulty(0xF829EU)));
    lng(0x50U, 0xC6214U);
    lng(0x7AU, r32(r32(lng(0xCU) + 0xCU) + 0x7AU));
    byte(0x98U) = 4U;
    sound(0x1062U);
    set(0xC66F0U);
    f_0C66F0();
}

// P1 0x0C66F0..0x0C6705, state
void CampaignActor::f_0C66F0() {
    const auto v = byte(0x98U);
    byte(0x98U) = u8(v - 1U);
    if (s8(v - 1U) >= 0) {
        f_0C6706();
        return;
    }
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    set(0xC6706U);
    f_0C6706();
}

// P1 0x0C6706..0x0C673B, state
void CampaignActor::f_0C6706() {
    advance();
    tick();
    if (f_0032BC(lng(0x7AU)).carry) {
        if (s16(r16(lng(0x7AU) + 0x40U) + 0x10U) < sword(0x40U)) {
            lng(0x34U, lng(0x34U) - 0x5000U);
            f_0C673C();
            return;
        }
    }
    lng(0x34U, 0U);
    lng(0x30U, u32(s16(u16(difficulty(0xF82E0U)))) << 8);
    if (!bit(0x13U, 0U)) lng(0x30U, 0U - lng(0x30U));
    anim(0xC5C9EU, 0x100U);
    set(0xC681EU);
}

// P1 0x0C673C..0x0C67DD, routine
void CampaignActor::f_0C673C() {
    if ((r16(0x10000EU) & 1U) == 0U) {
        const auto got = spawn(0xD6068U, 0x2CU);
        const auto a0 = u32(got.a0);
        const auto carry = got.made;
        if (carry) inherit(a0, 8U, 0U);
    }
    if (hurt()) byte(0x58U) = 0U;
    if (!bit(0x14U, 7U)) {
        if (u16(u32(strike(0xC6230U).hit_class)) == 0U) {
            if (!offscreen(0xC61F4U)) return;
            leave();
            return;
        }
    }
    sound(0x1022U);
    const auto got_2 = spawn(0x507EU, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) {
        leave();
        return;
    }
    inherit(a0_2, 0U, 0U);
    leave();
}

// P1 0x0C681E..0x0C682D, state
void CampaignActor::f_0C681E() {
    advance();
    tick();
    f_0C673C();
}

// P1 0x0C682E..0x0C6857, state
void CampaignActor::f_0C682E() {
    f_0C6AD2();
    f_003076(u16(0U), u16(0U));
    anim(0xC5956U, 0x100U);
    byte(0x97U) = 0xFFU;
    set(0xC6858U);
    f_0C6858();
}

// P1 0x0C6858..0x0C6957, state
void CampaignActor::f_0C6858() {
    f_0C6AFA();
    if (gone) return;
    f_0C6AAC();
    const auto v = u32(r8(lng(0xCU) + 0x5FU));
    if (u8(v) == 1U) {
        leave();
        return;
    }
    const auto v_2 = u32(byte(0x97U));
    byte(0x97U) = u8(v);
    if (u8(v) != u8(v_2)) {
        if (u8(v) == 2U) {
            anim(0xC5A0AU, 0x100U);
            const auto got = spawn(0xC6960U, 0x2CU);
            const auto a0 = u32(got.a0);
            const auto carry = got.made;
            if (carry) inherit(a0, 0U, 0U);
            const auto got_2 = spawn(0xC69CEU, 0x2CU);
            const auto a0_2 = u32(got_2.a0);
            const auto carry_2 = got_2.made;
            if (carry_2) inherit(a0_2, 0U, 0U);
            const auto got_3 = spawn(0xC662AU, 0x2CU);
            const auto a0_3 = u32(got_3.a0);
            const auto carry_3 = got_3.made;
            if (carry_3) inherit(a0_3, 0U, 0U);
        }
        if (u8(v) == 3U) anim(0xC5B46U, 0x100U);
    }
    refresh();
    f_002DD6();
    if (!tick()) return;
    const auto a0_4 = lng(0xCU);
    w8(a0_4 + 0x5EU, 1U);
    if (r8(a0_4 + 0x99U) == 0U) {
        leave();
        return;
    }
    anim(0xC59C6U, 0x100U);
}

// P1 0x0C6960..0x0C69AD, state
void CampaignActor::f_0C6960() {
    anim(0xC5CF4U, 0x100U);
    word(0x1EU, word(0x1EU) + 1U);
    f_0C6AAC();
    f_003076(u16(!bit(0x13U, 0U) ? 0xFFF0U : 0x10U), u16(s8(r8((byte(0x94U) & 7U) + 0xC6958U))));
    palette(0xAFU, 0U);
    set(0xC69AEU);
    f_0C69AE();
}

// P1 0x0C69AE..0x0C69C5, state
void CampaignActor::f_0C69AE() {
    advance();
    if (!tick()) return;
    leave();
}

// P1 0x0C69CE..0x0C6A3F, state
void CampaignActor::f_0C69CE() {
    anim(0xC5D5AU, 0x100U);
    word(0x1EU, word(0x1EU) - 1U);
    f_0C6AAC();
    f_003076(u16(!bit(0x13U, 0U) ? 0xBU : 0xFFF5U), u16(s8(r8((byte(0x94U) & 7U) + 0xC69C6U))));
    const auto v = r8((byte(0x94U) & 7U) + 0xC6240U);
    const auto got = polar(0x14000U, !bit(0x13U, 0U) ? v : u8(0U - v - 0x80U));
    const auto d0 = u32(got.x);
    const auto d1 = u32(got.y);
    lng(0x30U, d0);
    lng(0x34U, d1);
    palette(0xAFU, 0U);
    set(0xC69AEU);
    f_0C69AE();
}

// P1 0x0C6A40..0x0C6A77, state
void CampaignActor::f_0C6A40() {
    f_003076(u16(0U), u16(0U));
    palette(0x389U, 0U);
    flash_palette(0x38BU);
    anim(0xC5DA2U, 0x100U);
    set(0xC6A78U);
    f_0C6A78();
}

// P1 0x0C6A78..0x0C6AAB, state
void CampaignActor::f_0C6A78() {
    f_0C6AFA();
    if (gone) return;
    f_0C6AAC();
    refresh();
    byte(0x9DU) = u8(byte(0x9DU) + 1U);
    if (f_002DD6().carry) byte(0x9DU) = 1U;
    if (!bit(0x9DU, 0U)) return;
    tick();
}

// P1 0x0C6AAC..0x0C6AD1, routine
void CampaignActor::f_0C6AAC() {
    byte(0x94U) = r8(lng(0xCU) + 0x94U);
    byte(0x13U) &= 0xFEU;
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) return;
    byte(0x13U) |= 1U;
}

// P1 0x0C6AD2..0x0C6AF9, routine
void CampaignActor::f_0C6AD2() {
    palette(0x387U, 0U);
    palette(0x388U, 0U);
    flash_palette(0x38AU);
}

// P1 0x0C6AFA..0x0C6B0F, routine
void CampaignActor::f_0C6AFA() {
    if (r8(lng(0xCU) + 0x5FU) != 1U) return;
    leave();
}

// P1 0x0C6B10..0x0C6B41, routine
void CampaignActor::f_0C6B10() {
    if ((r16(0x10000EU) & 3U) != 0U) return;
    const auto a0 = u32(emitter(0xC6192U));
    w16(a0 + 0x28U, r16(a0 + 0x28U) + (!bit(0x13U, 0U) ? 0x28U : 0xFFD8U));
    w16(a0 + 0x2CU, r16(a0 + 0x2CU) - 0x18U);
}

// P1 0x0C6B42..0x0C6B9F, routine
bool CampaignActor::f_0C6B42() {
    if (sword(0x40U) < 0x1B0) return false;
    const auto got = spawn(0x5096U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0xFFF0U);
    emitter(0xC6140U);
    sound(0x102FU);
    stop_sound(0x10E8U);
    f_0C6C0A();
    return true;
}

// P1 0x0C6BA0..0x0C6BC3, routine
void CampaignActor::f_0C6BA0() {
    word(0x8EU, (word(0x70U) << 5) & 0x7FFFU);
    word(0x90U, (word(0x72U) << 4) & 0xFFFU);
    word(0x92U, r16(0x10E7A0U));
}

// P1 0x0C6BC4..0x0C6BE9, routine
bool CampaignActor::f_0C6BC4() {
    const auto v = word(0x8EU);
    word(0x8EU, v - 1U);
    if (s16(v - 1U) < 0 || s16(r16(0x10E7A0U) - word(0x92U)) > sword(0x90U)) return true;
    return false;
}

// P1 0x0C6BEA..0x0C6C09, routine
void CampaignActor::f_0C6BEA() {
    byte(0x12U) = (r16(0x10000EU) & 1U) != 0U ? byte(0x18U) : byte(0x17U);
}

// P1 0x0C6C0A..0x0C6C49, routine
void CampaignActor::f_0C6C0A() {
    if (bit(0x13U, 0U)) {
        f_05E520(u16(0xFFF0U), u16(0U), word(0x76U), u16(0U), u8(0U));
        return;
    }
    f_05E520(u16(0x10U), u16(0U), word(0x76U), u16(0U), u8(0U));
}

// P1 0x0C6C4A..0x0C6C5F, routine
bool CampaignActor::f_0C6C4A() {
    if (!hurt()) return !bit(0x14U, 7U);
    byte(0x58U) = 0U;
    return !bit(0x14U, 7U);
}

// P1 0x0C6C60..0x0C6C83, routine
void CampaignActor::f_0C6C60() {
    word(0x8AU, word(0x8AU) - 4U);
    word(0x8AU, u8(word(0x8AU)));
    const auto d1 = u32(polar(0x4000U, u8(word(0x8AU))).y);
    lng(0x30U, 0U);
    lng(0x34U, d1);
}

// P1 0x0C6C84..0x0C6CE9, state
void CampaignActor::f_0C6C84() {
    sound(0x109BU);
    palette(0x387U, 0U);
    anim(0xC60A2U, 0x100U);
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x82U, 0U - (u32(s16(u16(difficulty(0xF762CU)))) << 8));
    word(0x2CU, word(0x2CU) - 0x18U);
    word(0x1EU, word(0x1EU) - 1U);
    word(0x4EU, 0x3CU);
    lng(0x50U, 0xC6208U);
    set(0xC6CEAU);
    f_0C6CEA();
}

// P1 0x0C6CEA..0x0C6D85, state
void CampaignActor::f_0C6CEA() {
    if (u16(u32(strike(0xC6220U).hit_class)) == 0U) {
        if (hurt()) byte(0x58U) = 0U;
        if (!bit(0x13U, 6U) && r8(lng(0xCU) + 0x5FU) != 1U) {
            lng(0x34U, lng(0x34U) + lng(0x82U));
            lng(0x7EU, u32(s32(0U - lng(0x30U)) >> 4));
            collide_surface();
            tick();
            if (!offscreen(0xC61ECU)) return;
            leave();
            return;
        }
    }
    sound(0x1022U);
    const auto got = spawn(0x507EU, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (!carry) {
        leave();
        return;
    }
    inherit(a0, 0U, 0U);
    leave();
}

// P1 0x0C6D86..0x0C6DAD, state
void CampaignActor::f_0C6D86() {
    palette(0x389U, 0U);
    word(0x1EU, word(0x1EU) - 1U);
    anim(0xC610CU, 0x100U);
    set(0xC6DAEU);
    f_0C6DAE();
}

// P1 0x0C6DAE..0x0C6DD3, state
void CampaignActor::f_0C6DAE() {
    refresh();
    if (tick()) {
        leave();
        return;
    }
    if (!offscreen(0xC61ECU)) return;
    leave();
}

// P1 0x0C6DD4..0x0C6DE1, routine
void CampaignActor::f_0C6DD4() {
    const auto v = u32(word(0x6EU));
    if (u16(v) > 0x13U) {
        fail("trap");
        return;
    }
    word(0x88U, v * 0x10U + 0x100U);
    word(0x86U, 0xA0U);
    const auto got = f_003400();
    const u32 a0 = got.a0;
    const auto carry = got.carry;
    if (carry) return;
    word(0x86U, r16(a0 + 0x3CU));
}

// P1 0x0C6E16..0x0C6E97, routine
void CampaignActor::f_0C6E16() {
    const auto d0 = u8(heading(u16(s16(word(0x86U) - word(0x3CU)) >> 1), u16(s16(word(0x88U) - word(0x40U)) >> 1)));
    const auto v = u8(word(0x74U) & 0x1FU);
    word(0x8AU, u8(d0 + (!bit(0x13U, 0U) ? v : 0U - v)));
    const u16 d0_2 = f_00371C(word(0x3CU), word(0x40U), word(0x86U), word(0x88U));
    const auto d0_3 = u32(d0_2) << 16;
    const auto got = polar(byte(0x99U) != 0U ? d0_3 >> 4 : d0_3 >> 5, u8(word(0x8AU)));
    const auto d0_4 = u32(got.x);
    const auto d1 = u32(got.y);
    const auto v_2 = lng(0x34U);
    lng(0x30U, lng(0x30U) + (s32(d0_4 - lng(0x30U)) >> 3));
    lng(0x34U, lng(0x34U) + (s32(d1 - v_2) >> 4));
}

// P1 0x0C6E98..0x0C6F85, routine
void CampaignActor::f_0C6E98() {
    const auto d0 = lng(0x30U);
    const auto v = u32(byte(0x94U));
    const u32 v_2 = !bit(0x13U, 0U) ? (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? 6U : 5U) : 4U) : 3U) : 2U) : 1U) : 0U) : (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? 0U : 1U) : 2U) : 3U) : 4U) : 5U) : 6U);
    if ((!bit(0x13U, 0U) ? (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? 6U : 5U) : 4U) : 3U) : 2U) : 1U) : 0U) : (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? 0U : 1U) : 2U) : 3U) : 4U) : 5U) : 6U)) > u8(v)) {
        byte(0x94U) = u8(byte(0x94U) + 1U);
        return;
    }
    if ((!bit(0x13U, 0U) ? (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? 6U : 5U) : 4U) : 3U) : 2U) : 1U) : 0U) : (s32(d0) >= -0xC000 ? (s32(d0) >= -0x8000 ? (s32(d0) >= -0x4000 ? (s32(d0) >= 0x4000 ? (s32(d0) >= 0x8000 ? (s32(d0) >= 0xC000 ? 0U : 1U) : 2U) : 3U) : 4U) : 5U) : 6U)) >= u8(v)) {
        return;
    }
    byte(0x94U) = u8(byte(0x94U) - 1U);
}

// P1 0x0C6F86..0x0C6FAB, routine
void CampaignActor::f_0C6F86() {
    if (!offscreen(0xC61E4U)) return;
    byte(0x5FU) = 1U;
    stop_sound(0x10E8U);
    leave();
}

// P1 0x0C6FAC..0x0C6FD7, routine
bool CampaignActor::f_0C6FAC(u16 d0) {
    if (s16(f_00371C(word(0x3CU), word(0x40U), word(0x86U), word(0x88U))) > s16(d0)) return false;
    return true;
}

// P1 0x0C6FD8..0x0C7101, routine
bool CampaignActor::f_0C6FD8() {
    if (word(0x78U) != 0U && byte(0x9AU) >= 2U) {
        byte(0x9AU) = u8(byte(0x9AU) + 1U);
        if (byte(0x9AU) < 0x11U) return false;
        lng(0x7AU, 0U);
        auto d0_3 = u8(1U);
        while (ok) {
            const auto got_3 = f_0032A8(d0_3);
            const u32 a0_3 = got_3.a0;
            const auto carry_3 = got_3.carry;
            if (carry_3) {
                const auto v = u16(word(0x78U) + 0x100U);
                if (s16(v) >= s16(r16(a0_3 + 0x40U))) f_0C7188(v, a0_3);
            }
            const auto v_2 = u8(d0_3 - 1U);
            if (s8(v_2) < 0) break;
            d0_3 = v_2;
        }
        if (lng(0x7AU) == 0U) return false;
        return true;
    }
    if (sword(0x8CU) > 0) {
        word(0x8CU, word(0x8CU) - 1U);
        return false;
    }
    if (byte(0x96U) == 0xFFU) {
        byte(0x95U) = u8(difficulty(0xF75A8U));
        byte(0x96U) = u8(difficulty(0xF75EAU));
    }
    if (s8(byte(0x95U)) > 0) {
        byte(0x95U) = u8(byte(0x95U) - 1U);
        return false;
    }
    if (byte(0x96U) == 0U) {
        byte(0x96U) = 0xFFU;
        const auto d0_2 = u16(difficulty(0xF7524U));
        word(0x8CU, d0_2);
        byte(0x9AU) = u8(byte(0x9AU) + 1U);
        return false;
    }
    const auto got = spawn(0xC6C84U, 0x2CU);
    const auto a0 = u32(got.a0);
    const auto carry = got.made;
    if (carry) inherit(a0, 0U, 0U);
    const auto got_2 = spawn(0xC6D86U, 0x2CU);
    const auto a0_2 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (carry_2) inherit(a0_2, 0U, 0U);
    const auto d0 = u8(difficulty(0xF75A8U));
    byte(0x95U) = d0;
    byte(0x96U) = u8(byte(0x96U) - 1U);
    return false;
}

// P1 0x0C7102..0x0C7187, routine
void CampaignActor::f_0C7102() {
    if (sword(0x8CU) > 0) {
        word(0x8CU, word(0x8CU) - 1U);
        return;
    }
    if (byte(0x96U) == 0xFFU) {
        byte(0x95U) = u8(difficulty(0xF83A6U));
        byte(0x96U) = u8(difficulty(0xF8364U));
    }
    if (s8(byte(0x95U)) > 0) {
        byte(0x95U) = u8(byte(0x95U) - 1U);
        return;
    }
    if (byte(0x96U) == 0U) {
        byte(0x9CU) = 1U;
        return;
    }
    byte(0x5FU) = 2U;
    anim(0xC5900U, 0x100U);
    const auto d0 = u8(difficulty(0xF8322U));
    byte(0x95U) = d0;
    byte(0x96U) = u8(byte(0x96U) - 1U);
}

// P1 0x0C7188..0x0C71C9, routine
void CampaignActor::f_0C7188(u16 d1, u32 a0) {
    const auto d3 = lng(0x7AU);
    const auto v = u16(peek16(d3 + 0x40U) - d1);
    const auto v_2 = u16(peek16(a0 + 0x40U) - d1);
    if (d3 != 0U && s16(v) >= s16(v_2)) {
        if (v != v_2) return;
        if (s8(u8(rng())) >= 0) return;
    }
    lng(0x7AU, a0);
    byte(0x9BU) = u8(s16(r16(a0 + 0x3CU)) <= 0xA0 ? 0xFFU : 0U);
}

// P1 0x0C72B6..0x0C72EF, routine
void CampaignActor::f_0C72B6() {
    f_085EC8();
    f_07905C();
    f_085E56(0x7902EU);
    f_085E56(0xC71D2U);
    scene_sprites(0xC71CAU);
    f_085F4E(u16(0U), u16(0U), u16(0U), u8(1U));
}

// P1 0x0C72F0..0x0C7389, routine
u16 CampaignActor::f_0C72F0() {
    u16 d1{};
    u16 d0{};
    if (r8(sword(0x72U) + 0x10FDB6U) == 0U) {
        d1 = u16(0xFFFFU);
        d0 = u16(0xFFFFU);
    } else {
        const auto zero = word(0x72U) == 0U;
        const u32 a0 = zero ? 0x10E86EU : 0x10E878U;
        const auto got = f_0CBC5A(a0);
        const u16 d0_2 = got.d0;
        const u16 d1_2 = got.d1;
        const auto flag = d1_2 >= 0xAU;
        const u32 d2 = peek32(zero ? 0x10E878U : 0x10E86EU);
        const u32 v = peek32(a0);
        const auto flag_2 = d2 != v;
        const auto flag_3 = peek8(s16(word(0x72U) == 0U ? 1U : 0U) + 0x10FDB6U) == 0U || d2 < v;
        d1 = flag ? d1_2 : (flag_3 ? d1_2 : (flag_2 ? u16(d1_2 + 1U) : (word(0x72U) == 0U ? d1_2 : u16(d1_2 + 1U))));
        d0 = flag ? u16(d0_2 - 1U) : (flag_3 ? u16(d0_2 - 1U) : (flag_2 ? u16(d0_2 - 1U + 1U) : u16(d0_2 - 1U)));
    }
    return u16(d1 < 0xAU ? u32(d0) : 0x3E7U);
}

// P1 0x0C738A..0x0C73CF, state
void CampaignActor::f_0C738A() {
    f_0C72B6();
    sound(0x2EU);
    spawn(0xC792AU, 0U);
    word(0x72U, 1U);
    word(0x7AU, f_0C72F0());
    word(0x72U, 0U);
    word(0x78U, f_0C72F0());
    word(0x70U, 0x1EU);
    set(0xC73D0U);
    f_0C73D0();
}

// P1 0x0C73D0..0x0C73F3, state
void CampaignActor::f_0C73D0() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    spawn(0xC7886U, 0U);
    byte(0x5EU) = 0U;
    set(0xC73F4U);
    f_0C73F4();
}

// P1 0x0C73F4..0x0C7409, state
void CampaignActor::f_0C73F4() {
    if (byte(0x5EU) == 0U) return;
    word(0x70U, 0x1EU);
    set(0xC740AU);
    f_0C740A();
}

// P1 0x0C740A..0x0C742D, state
void CampaignActor::f_0C740A() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    spawn(0xC781AU, 0U);
    byte(0x5EU) = 0U;
    set(0xC742EU);
    f_0C742E();
}

// P1 0x0C742E..0x0C7443, state
void CampaignActor::f_0C742E() {
    if (byte(0x5EU) == 0U) return;
    word(0x70U, 0xFU);
    set(0xC7444U);
    f_0C7444();
}

// P1 0x0C7444..0x0C7499, state
void CampaignActor::f_0C7444() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    const auto a0 = u32(spawn(0xC7574U, 0U).a0);
    const auto a0_2 = u32(spawn(0xC7574U, 0U).a0);
    const auto flag = r32(0x10E86EU) >= r32(0x10E878U);
    w16(a0_2 + 0x72U, flag ? 0U : 1U);
    w16(a0 + 0x72U, flag ? 1U : 0U);
    byte(0x5EU) = 0U;
    set(0xC749AU);
    f_0C749A();
}

// P1 0x0C749A..0x0C74C9, state
void CampaignActor::f_0C749A() {
    if (byte(0x5EU) != 2U) return;
    f_085F4E(u16(0xFFE1U), u16(0xFFE1U), u16(0xFFE1U), u8(0x10U));
    f_002790(u8(0x80U));
    word(0x70U, 0x14U);
    set(0xC74CAU);
    f_0C74CA();
}

// P1 0x0C74CA..0x0C74E1, state
void CampaignActor::f_0C74CA() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave();
}

// P1 0x0C74E2..0x0C7501, routine
void CampaignActor::f_0C74E2(u16 d1, u16 d2, u32 a2) {
    f_078FEA(u16(word(0x72U) == 0U ? 0x706DU : 0x72ADU), d1, d2, 0xC7250U, 0x798FEU, a2);
}

// P1 0x0C7502..0x0C7525, routine
auto CampaignActor::f_0C7502(u16 d1, u16 d2, u32 a2) -> R0C7502 {
    const auto zero = word(0x72U) == 0U;
    const auto got = f_078FEA(u16(zero ? 0x706AU : 0x72AAU), d1, d2, zero ? 0xC7228U : 0xC723CU, 0x798FEU, a2);
    const u16 d1_2 = got.d1;
    const u16 d2_2 = got.d2;
    const u32 a2_2 = got.a2;
    return {d1_2, d2_2, a2_2};
}

// P1 0x0C7526..0x0C7545, routine
void CampaignActor::f_0C7526(u16 d1, u16 d2, u32 a2) {
    f_078FEA(u16(word(0x72U) == 0U ? 0x7074U : 0x72B4U), d1, d2, 0xC728EU, 0x798FEU, a2);
}

// P1 0x0C7546..0x0C7573, routine
void CampaignActor::f_0C7546(u16 d1, u16 d2, u32 a2) {
    f_078FEA(u16(word(0x72U) == 0U ? 0x7070U : 0x72B0U), d1, d2, r8(0x100000U) == 0U ? 0xC7260U : 0xC7272U, 0x798FEU, a2);
}

// P1 0x0C7574..0x0C75B3, state
void CampaignActor::f_0C7574(u16 d1, u16 d2, u32 a2) {
    if (r8((word(0x72U) & 1U) + 0x10FDB6U) == 0U) {
        const auto a0 = lng(0xCU);
        w8(a0 + 0x5EU, r8(a0 + 0x5EU) + 1U);
        leave();
        return;
    }
    const auto a0_2 = lng(0xCU);
    word(0x76U, word(0x72U) == 0U ? r16(a0_2 + 0x78U) : r16(a0_2 + 0x7AU));
    const auto got = f_0C7502(d1, d2, a2);
    const u16 d1_2 = got.d1;
    const u16 d2_2 = got.d2;
    const u32 a2_2 = got.a2;
    word(0x70U, 0xFU);
    set(0xC75B4U);
    f_0C75B4(d1_2, d2_2, a2_2);
}

// P1 0x0C75B4..0x0C75CD, state
void CampaignActor::f_0C75B4(u16 d1, u16 d2, u32 a2) {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    f_0C74E2(d1, d2, a2);
    word(0x70U, 8U);
    set(0xC75CEU);
    f_0C75CE();
}

// P1 0x0C75CE..0x0C75E3, state
void CampaignActor::f_0C75CE() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    word(0x70U, 0x1EU);
    set(0xC75E4U);
    f_0C75E4();
}

// P1 0x0C75E4..0x0C7647, state
void CampaignActor::f_0C75E4() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    u16 d0{};
    if (u16(v) == 1U) {
        set(0xC7648U);
        const u16 d1 = f_08708E(u8(word(0x72U))).d1;
        d0 = u16(d1 <= 0x3E7U ? u32(d1) : 0x3E7U);
    } else {
        const auto d0_2 = u16(random(0x3E8U));
        d0 = d0_2;
    }
    word(0x6CU, f_0C78C6(d0));
    f_078BF2(u16(word(0x72U) == 0U ? 0x71EDU : 0x742DU), u16(0x461U), u8(0U), u16(3U), a + 0x6CU, 0x798FEU);
}

// P1 0x0C7648..0x0C7653, state
void CampaignActor::f_0C7648(u16 d1, u16 d2, u32 a2) {
    word(0x70U, 0xFU);
    set(0xC7654U);
    f_0C7654(d1, d2, a2);
}

// P1 0x0C7654..0x0C766D, state
void CampaignActor::f_0C7654(u16 d1, u16 d2, u32 a2) {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    f_0C7546(d1, d2, a2);
    word(0x70U, 8U);
    set(0xC766EU);
    f_0C766E();
}

// P1 0x0C766E..0x0C7683, state
void CampaignActor::f_0C766E() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    word(0x70U, 0x1EU);
    set(0xC7684U);
    f_0C7684();
}

// P1 0x0C7684..0x0C76E7, state
void CampaignActor::f_0C7684() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    u16 d0{};
    if (u16(v) == 1U) {
        set(0xC76E8U);
        const u16 d2 = f_08708E(u8(word(0x72U))).d2;
        d0 = u16(d2 <= 0x3E7U ? u32(d2) : 0x3E7U);
    } else {
        const auto d0_2 = u16(random(0x3E8U));
        d0 = d0_2;
    }
    word(0x6CU, f_0C78C6(d0));
    f_078BF2(u16(word(0x72U) == 0U ? 0x71F0U : 0x7430U), u16(0x461U), u8(0U), u16(3U), a + 0x6CU, 0x798FEU);
}

// P1 0x0C76E8..0x0C76F3, state
void CampaignActor::f_0C76E8(u16 d1, u16 d2, u32 a2) {
    word(0x70U, 0xFU);
    set(0xC76F4U);
    f_0C76F4(d1, d2, a2);
}

// P1 0x0C76F4..0x0C773D, state
void CampaignActor::f_0C76F4(u16 d1, u16 d2, u32 a2) {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    f_0C7526(d1, d2, a2);
    const auto zero = word(0x72U) == 0U;
    f_078BF2(u16(zero ? 0x7154U : 0x7394U), u16(0x461U), u8(0U), u16(8U), zero ? 0x10E86EU : 0x10E878U, 0x798FEU);
    word(0x70U, 0x1EU);
    set(0xC773EU);
    f_0C773E();
}

// P1 0x0C773E..0x0C776D, state
void CampaignActor::f_0C773E() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    const auto a0 = u32(spawn(0xC7786U, 0U).a0);
    w16(a0 + 0x72U, word(0x72U));
    w16(a0 + 0x76U, word(0x76U));
    byte(0x5EU) = 0U;
    set(0xC776EU);
    f_0C776E();
}

// P1 0x0C776E..0x0C7785, state
void CampaignActor::f_0C776E() {
    if (byte(0x5EU) == 0U) return;
    const auto a0 = lng(0xCU);
    w8(a0 + 0x5EU, r8(a0 + 0x5EU) + 1U);
    leave();
}

// P1 0x0C7786..0x0C779B, state
void CampaignActor::f_0C7786() {
    if (word(0x76U) >= 0xAU) {
        word(0x70U, 0x3CU);
        set(0xC779CU);
        f_0C779C();
        return;
    }
    const u32 a0 = f_0CC1F8(word(0x76U));
    const auto v = u32(word(0x72U));
    w16(a0 + 0x6CU, v);
    const auto flag = u16(v) != 0U;
    w16(a0 + 0x6EU, flag ? 0x7318U : 0x70D8U);
    w32(a0 + 0x70U, flag ? 0x10E87CU : 0x10E872U);
    byte(0x5EU) = 0U;
    set(0xC77E8U);
    f_0C77E8();
}

// P1 0x0C779C..0x0C77A9, state
void CampaignActor::f_0C779C() {
    const auto v = u32(word(0x70U));
    word(0x70U, v - 1U);
    if (u16(v) != 1U) return;
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave();
}

// P1 0x0C77E8..0x0C7819, state
void CampaignActor::f_0C77E8() {
    if (byte(0x5EU) == 0U) return;
    f_0CBD98(word(0x72U) == 0U ? 0x10E86EU : 0x10E878U);
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave();
}

// P1 0x0C781A..0x0C782B, state
void CampaignActor::f_0C781A(u16 d1, u16 d2, u32 a2) {
    word(0x28U, 4U);
    word(0x2CU, 0xFU);
    set(0xC782CU);
    f_0C782C(d1, d2, a2);
}

// P1 0x0C782C..0x0C7885, state
void CampaignActor::f_0C782C(u16 d1, u16 d2, u32 a2) {
    const auto got = f_078FEA(u16((word(0x28U) << 5) + word(0x2CU) + 0x7000U), d1, d2, 0xC7210U, 0x798FEU, a2);
    const u16 d1_2 = got.d1;
    const u16 d2_2 = got.d2;
    const u32 a2_2 = got.a2;
    word(0x2CU, word(0x2CU) - 1U);
    f_078FEA(u16((word(0x28U) << 5) + word(0x2CU) + 0x7000U), d1_2, d2_2, 0xC71ECU, 0x798FEU, a2_2);
    if (word(0x2CU) != 5U) return;
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave();
}

// P1 0x0C7886..0x0C78A5, state
void CampaignActor::f_0C7886(u16 d1, u16 d2, u32 a2) {
    f_078ECA(u16(0x708FU), d1, 0xC71ECU, 0x798FEU, a2, 0x10E7F8U);
    set(0xC78A6U);
    f_0C78A6(d2);
}

// P1 0x0C78A6..0x0C78C5, state
void CampaignActor::f_0C78A6(u16 d2) {
    if (!f_078EE8(d2, 0U, 0x10E7F8U).carry) return;
    w8(lng(0xCU) + 0x5EU, 0xFFU);
    leave();
}

// P1 0x0C78C6..0x0C7929, routine
u16 CampaignActor::f_0C78C6(u16 d0) {
    const u32 d0_2 = divu(d0, 0xAU);
    const u32 v = d0_2 << 16;
    const u32 d0_3 = v >> 16;
    const auto d0_4 = u16((d0_2 >> 16) & 0xFU);
    const u32 d0_5 = divu(d0_3, 0xAU);
    const u32 d0_6 = (d0_5 << 16) | ((d0_5 >> 16) & 0xFU);
    const auto v_2 = u16(d0_6 << 4);
    const u32 d0_7 = ((d0_6 & 0xFFFF0000U) | v_2) >> 16;
    const auto v_3 = u16(d0_4 | v_2);
    const u32 d0_8 = divu(d0_7, 0xAU);
    const u32 d0_9 = (d0_8 << 16) | ((d0_8 >> 16) & 0xFU);
    const auto v_4 = u16(d0_9 << 8);
    return u16(d0 == 0U ? 0U : u32(d0_3 == 0U ? d0_4 : (d0_7 == 0U ? v_3 : u16(v_3 | v_4 | ((((divu(((d0_9 & 0xFFFF0000U) | v_4) >> 16, 0xAU) >> 16) & 0xFU) << 8) << 4)))));
}

// P1 0x0CD326..0x0CD34F, state
void CampaignActor::f_0CD326() {
    snap_to_floor();
    word(0x76U, 0U);
    byte(0x8DU) = 0U;
    refresh();
    if (sword(0x3CU) >= 0xA0) {
        f_0CD3C2();
        return;
    }
    byte(0x13U) |= 1U;
    f_0CD3C2();
}

// P1 0x0CD350..0x0CD363, state
void CampaignActor::f_0CD350() {
    snap_to_floor();
    word(0x76U, 1U);
    byte(0x8DU) = 0U;
    f_0CD3C2();
}

// P1 0x0CD364..0x0CD391, state
void CampaignActor::f_0CD364() {
    snap_to_floor();
    word(0x76U, 3U);
    byte(0x8DU) = 0U;
    refresh();
    const auto v = word(0x3CU);
    byte(0x90U) = u8(s16(v) > 0xA0 ? 0xFFU : 0U);
    if (s16(v) >= 0xA0) {
        f_0CD3C2();
        return;
    }
    byte(0x13U) |= 1U;
    f_0CD3C2();
}

// P1 0x0CD392..0x0CD3C1, state
void CampaignActor::f_0CD392() {
    snap_to_floor();
    word(0x76U, 2U);
    byte(0x8DU) = 0xFFU;
    refresh();
    byte(0x90U) = u8(sword(0x6EU) > 0xA0 ? 0xFFU : 0U);
    if (sword(0x3CU) >= 0xA0) {
        f_0CD3C2();
        return;
    }
    byte(0x13U) |= 1U;
    f_0CD3C2();
}

// P1 0x0CD3C2..0x0CD3CD, routine
void CampaignActor::f_0CD3C2() {
    if (sword(0x6CU) > 1) {
        fail("trap");
        return;
    }
    if (sword(0x6EU) > 0x200) {
        fail("trap");
        return;
    }
    if (sword(0x70U) > 1) {
        fail("trap");
        return;
    }
    lng(0x7AU, 0xCC7FEU);
    byte(0x8EU) = 0U;
    byte(0x91U) = 0U;
    byte(0x8FU) = 0U;
    byte(0x92U) = 0U;
    word(0x64U, 0x8800U);
    word(0x1EU, 0x8800U);
    word(0x4EU, u16(difficulty(0xF7B22U)));
    lng(0x50U, 0xCC73AU);
    registry(0xCC752U);
    palette(0x1CU, 0U);
    flash_palette(0x30BU);
    lng(0x60U, 0U);
    slide_surface();
    refresh();
    if (word(0x76U) != 2U) spawn(0xCDDCAU, 0xEU);
    if (word(0x76U) != 1U) {
        set(0xCD526U);
        water_wake(3U);
        return;
    }
    word(0x84U, 1U);
    if (word(0x72U) != word(0x74U)) {
        set(0xCD84AU);
    } else {
        refresh();
        if (sword(0x3CU) < 0xA0) byte(0x13U) |= 1U;
        set(0xCD526U);
    }
    water_wake(3U);
}

// P1 0x0CD526..0x0CD55D, state
void CampaignActor::f_0CD526() {
    word(0x7EU, 0U);
    f_0CE3F0();
    if (!bit(0x13U, 0U)) {
        lng(0x80U, 0xFFFF8000U);
    } else {
        lng(0x80U, 0x8000U);
    }
    sound(0x105EU);
    set(0xCD55EU);
    f_0CD55E();
}

// P1 0x0CD55E..0x0CD633, state
void CampaignActor::f_0CD55E() {
    const u32 d7 = lng(0x60U) + lng(0x80U);
    u32 d7_2{};
    if (s32(d7) >= 0) {
        const auto d0 = u32(difficulty(0xF7BA6U));
        const u32 d6 = d0 << 8;
        d7_2 = s32(d7) <= s32(d6) ? d7 : d6;
    } else {
        const auto d0_2 = u32(difficulty(0xF7BA6U));
        const u32 d6_2 = 0U - (d0_2 << 8);
        d7_2 = s32(d7) >= s32(d6_2) ? d7 : d6_2;
    }
    lng(0x60U, d7_2);
    f_0CDD18();
    if (gone) return;
    if (word(0x76U) != 2U) {
        const auto v = word(0x3CU);
        if (bit(0x13U, 0U)) {
            if (s16(v) > sword(0x6EU)) set(0xCD7BAU);
        } else {
            if (s16(v) < sword(0x6EU)) set(0xCD7BAU);
        }
    } else {
        const auto v_2 = word(0x3CU);
        if (bit(0x13U, 0U)) {
            if (s16(v_2) > sword(0x74U)) set(0xCD7BAU);
        } else {
            if (s16(v_2) < sword(0x72U)) set(0xCD7BAU);
        }
    }
    if (!bit(0x14U, 0U)) {
        f_0CDD9E();
        return;
    }
    set(0xCD7BAU);
    f_0CDD9E();
}

// P1 0x0CD678..0x0CD70F, state
void CampaignActor::f_0CD678() {
    const u32 d7 = lng(0x60U) + lng(0x80U);
    u32 d7_2{};
    if (s32(d7) >= 0) {
        const auto d0 = u32(difficulty(0xF7BA6U));
        const u32 d6 = d0 << 8;
        d7_2 = s32(d7) <= s32(d6) ? d7 : d6;
    } else {
        const auto d0_2 = u32(difficulty(0xF7BA6U));
        const u32 d6_2 = 0U - (d0_2 << 8);
        d7_2 = s32(d7) >= s32(d6_2) ? d7 : d6_2;
    }
    lng(0x60U, d7_2);
    f_0CDD18();
    if (gone) return;
    const auto v = word(0x3CU);
    if (s32(lng(0x60U)) >= 0) {
        if (s16(v) > sword(0x74U)) set(0xCD7BAU);
    } else {
        if (s16(v) < sword(0x72U)) set(0xCD7BAU);
    }
    if (!bit(0x14U, 0U)) {
        f_0CDD9E();
        return;
    }
    set(0xCD7BAU);
    f_0CDD9E();
}

// P1 0x0CD74E..0x0CD7B9, state
void CampaignActor::f_0CD74E() {
    const u32 d7 = lng(0x60U) + lng(0x80U);
    if (s32(d7) >= 0) {
        const auto d0 = u32(difficulty(0xF7BA6U));
        const u32 d6 = d0 << 7;
        if (s32(d7) > s32(d6)) {
            lng(0x60U, d6);
            set(0xCD7BAU);
        }
    } else {
        const auto d0_2 = u32(difficulty(0xF7BA6U));
        const u32 d6_2 = 0U - (d0_2 << 7);
        if (s32(d7) < s32(d6_2)) {
            lng(0x60U, d6_2);
            set(0xCD7BAU);
        }
    }
    lng(0x60U, d7);
    f_0CDD18();
    if (gone) return;
    f_0CDD9E();
}

// P1 0x0CD7BA..0x0CD7F1, state
void CampaignActor::f_0CD7BA() {
    word(0x7EU, 1U);
    f_0CE3F0();
    if (!bit(0x13U, 0U)) {
        lng(0x80U, 0x5000U);
    } else {
        lng(0x80U, 0xFFFFB000U);
    }
    sound(0x1060U);
    set(0xCD7F2U);
    f_0CD7F2();
}

// P1 0x0CD7F2..0x0CD849, state
void CampaignActor::f_0CD7F2() {
    const auto d7 = lng(0x60U);
    u32 d7_3{};
    if (!bit(0x13U, 0U)) {
        const u32 d7_2 = d7 + lng(0x80U);
        if (s32(d7_2) < 0) {
            d7_3 = d7_2;
        } else {
            lng(0x80U, 0U);
            d7_3 = 0U;
        }
    } else {
        const u32 d7_4 = d7 + lng(0x80U);
        u32 d7_5{};
        if (s32(d7_4) >= 0) {
            d7_5 = d7_4;
        } else {
            lng(0x80U, 0U);
            d7_5 = 0U;
        }
        d7_3 = d7_5;
    }
    lng(0x60U, d7_3);
    f_0CDD18();
    if (gone) return;
    if (byte(0x8BU) == 0U || lng(0x80U) != 0U) {
        f_0CDD9E();
        return;
    }
    word(0x84U, 1U);
    set(0xCD84AU);
    f_0CDD9E();
}

// P1 0x0CD84A..0x0CD86F, state
void CampaignActor::f_0CD84A() {
    word(0x7EU, 2U);
    f_0CE3F0();
    lng(0x60U, 0U);
    word(0x78U, u16(random(0U)) + 1U);
    set(0xCD870U);
    f_0CD870();
}

// P1 0x0CD870..0x0CD8AB, state
void CampaignActor::f_0CD870() {
    u32 v_2{};
    u32 v{};
    u16 d0{};
    bool carry{};
    u16 d0_2{};
    bool carry_2{};
    u32 v_3{};
    f_0CDD18();
    if (gone) return;
    if (word(0x76U) != 3U) {
        if (byte(0x8DU) == 0U) {
            if (word(0x76U) != 1U) {
                v_2 = u32(word(0x84U));
                word(0x84U, v_2 - 1U);
                if (u16(v_2) < 1U) set(0xCD94CU);
            } else {
                if (sword(0x3CU) < 0x130) set(0xCD94CU);
            }
            f_0CDD9E();
            return;
        }
        if (word(0x76U) == 0U || word(0x76U) == 1U) {
            f_0CDD9E();
            return;
        }
        v = u32(word(0x78U));
        word(0x78U, v - 1U);
        if (u16(v) >= 1U) {
            f_0CDD9E();
            return;
        }
        word(0x78U, 0U);
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        set(0xCD526U);
        f_0CDD9E();
        return;
    }
    if (byte(0x91U) == 0U) {
        const auto got = f_0CE638(0xCC776U);
        d0 = got.d0;
        carry = got.carry;
        if (!carry) {
            const auto got_2 = f_0CE638(0xCC77EU);
            d0_2 = got_2.d0;
            carry_2 = got_2.carry;
            if (carry_2) {
                if (d0_2 == 0U) goto at_0CD710;
                v_3 = u32(word(0x84U));
                word(0x84U, v_3 - 1U);
                if (u16(v_3) < 1U) {
                    f_0CD94C();
                    return;
                }
            }
            f_0CDD9E();
            return;
        }
        if (d0 == 0U) {
            byte(0x13U) = u8(byte(0x13U) ^ 1U);
            goto at_0CD634;
        }
        byte(0x91U) = 0xFFU;
    at_0CD710:
        sound(0x105EU);
        byte(0x13U) = u8(byte(0x13U) ^ 1U);
        word(0x7EU, 0U);
        f_0CE3F0();
        if (!bit(0x13U, 0U)) {
            lng(0x80U, 0xFFFF8000U);
            set(0xCD74EU);
            f_0CD74E();
            return;
        }
        lng(0x80U, 0x8000U);
        set(0xCD74EU);
        f_0CD74E();
        return;
    }
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
at_0CD634:
    sound(0x105EU);
    word(0x7EU, 0U);
    f_0CE3F0();
    if (!bit(0x13U, 0U)) {
        lng(0x80U, 0xFFFF8000U);
    } else {
        lng(0x80U, 0x8000U);
    }
    byte(0x90U) = u8(byte(0x90U) == 0U ? 0xFFU : 0U);
    byte(0x91U) = 0U;
    set(0xCD678U);
    f_0CD678();
}

// P1 0x0CD94C..0x0CD95F, state
void CampaignActor::f_0CD94C() {
    word(0x7EU, 3U);
    f_0CE3F0();
    word(0x84U, 0U);
    set(0xCD960U);
    f_0CD960();
}

// P1 0x0CD960..0x0CD981, state
void CampaignActor::f_0CD960() {
    f_0CDD18();
    if (gone) return;
    if (byte(0x8BU) != 0U) {
        set(0xCD9BCU);
        word(0x84U, 0x1EU);
    }
    f_0CDD02();
    f_0CDD9E();
}

// P1 0x0CD982..0x0CD995, state
void CampaignActor::f_0CD982() {
    word(0x7EU, 8U);
    f_0CE3F0();
    word(0x84U, 0U);
    set(0xCD996U);
    f_0CD996();
}

// P1 0x0CD996..0x0CD9BB, state
void CampaignActor::f_0CD996() {
    f_0CDD18();
    if (gone) return;
    if (byte(0x8BU) != 0U) {
        word(0x84U, 0xFU);
        byte(0x8EU) = 0U;
        set(0xCD84AU);
    }
    f_0CDD02();
    f_0CDD9E();
}

// P1 0x0CD9BC..0x0CD9D3, state
void CampaignActor::f_0CD9BC() {
    word(0x7EU, 4U);
    f_0CE3F0();
    lng(0x60U, 0U);
    byte(0x8EU) = 0xFFU;
    set(0xCD9D4U);
    f_0CD9D4();
}

// P1 0x0CD9D4..0x0CDA87, state
void CampaignActor::f_0CD9D4() {
    f_0CDD18();
    if (gone) return;
    if (word(0x76U) == 3U) {
        if (!f_0CE638(0xCC776U).carry) {
            const auto got = f_0CE638(0xCC77EU);
            const u16 d0 = got.d0;
            const auto carry = got.carry;
            if (carry && d0 == 0U) set(0xCD982U);
        } else {
            set(0xCD982U);
        }
    }
    const auto v = u32(word(0x84U));
    word(0x84U, v - 1U);
    if (u16(v) < 1U) {
        byte(0x8CU) = 0U;
        set(0xCDA88U);
    }
    if (byte(0x8DU) != 0U) {
        const auto v_2 = u32(word(0x78U));
        word(0x78U, v_2 - 1U);
        if (u16(v_2) < 1U) {
            word(0x78U, 0U);
            const auto got_2 = f_003462(0U, 0U, 0xCC786U);
            const u32 a0 = got_2.a0;
            const auto carry_2 = got_2.carry;
            if (!carry_2) {
                if (sword(0x3CU) >= 0xA0) {
                    if (s16(r16(a0 + 0x3CU)) > 0xA0) {
                        byte(0x13U) = u8(byte(0x13U) ^ 1U);
                        set(0xCD526U);
                    }
                } else {
                    if (s16(r16(a0 + 0x3CU)) < 0xA0) {
                        byte(0x13U) = u8(byte(0x13U) ^ 1U);
                        set(0xCD526U);
                    }
                }
            }
        }
    }
    f_0CDD02();
    f_0CDD9E();
}

// P1 0x0CDA88..0x0CDAD5, state
void CampaignActor::f_0CDA88() {
    word(0x7EU, 5U);
    f_0CE3F0();
    u32 a0_2{};
    if (bit(0x8CU, 0U)) {
        const auto a0 = u32(spawn(0xCE336U, 0x1DU).a0);
        a0_2 = a0;
    } else {
        const auto a0_3 = u32(spawn(0xCE312U, 0x1DU).a0);
        a0_2 = a0_3;
    }
    if (!bit(0x13U, 0U)) {
        set(0xCDAD6U);
        f_0CDAD6();
        return;
    }
    w8(a0_2 + 0x13U, r8(a0_2 + 0x13U) | 1U);
    set(0xCDAD6U);
    f_0CDAD6();
}

// P1 0x0CDAD6..0x0CDAF1, state
void CampaignActor::f_0CDAD6() {
    f_0CDD18();
    if (gone) return;
    if (byte(0x8BU) != 0U) set(0xCDAF2U);
    f_0CDD02();
    f_0CDD9E();
}

// P1 0x0CDAF2..0x0CDB7D, state
void CampaignActor::f_0CDAF2() {
    word(0x84U, u16(difficulty(0xF7C70U)));
    word(0x7EU, 6U);
    word(0x84U, u16(difficulty(0xF7C70U)));
    f_0CE3F0();
    u32 a0_2{};
    u16 d0{};
    if (bit(0x8CU, 0U)) {
        const auto a0 = u32(spawn(0xCDF4AU, 0x1DU).a0);
        a0_2 = a0;
        d0 = u16(!bit(0x13U, 0U) ? 0xFFF0U : 0x10U);
    } else {
        const auto a0_3 = u32(spawn(0xCDF2CU, 0x1DU).a0);
        a0_2 = a0_3;
        d0 = u16(!bit(0x13U, 0U) ? 0xFFF0U : 0x10U);
    }
    place(a0_2, d0, 0x30U);
    set(0xCDB7EU);
    f_0CDB7E();
}

// P1 0x0CDB7E..0x0CDBD3, state
void CampaignActor::f_0CDB7E() {
    f_0CDD18();
    if (gone) return;
    const auto v = u32(word(0x84U));
    word(0x84U, v - 1U);
    if (u16(v) == 1U) {
        byte(0x8CU) = u8(byte(0x8CU) + 1U);
        const auto d0 = u8(difficulty(0xF7C0CU));
        if (byte(0x8CU) < d0) {
            set(0xCDA88U);
        } else {
            byte(0x8FU) = 0U;
            word(0x84U, u16(difficulty(0xF7C2EU)));
            set(0xCD9BCU);
        }
    }
    f_0CDD02();
    f_0CDD9E();
}

// P1 0x0CDBD4..0x0CDC43, state
void CampaignActor::f_0CDBD4() {
    byte(0x8FU) = 0U;
    word(0x7EU, 7U);
    f_0CE3F0();
    lng(0x60U, 0U);
    slide_surface();
    const auto a0 = u32(spawn(0xCE3A8U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0U, 0U);
    f_090670();
    if (word(0x6CU) == 0U) registry(0U);
    sound(0x1021U);
    set(0xCDC44U);
    f_0CDC44();
}

// P1 0x0CDC44..0x0CDD01, state
void CampaignActor::f_0CDC44() {
    if (byte(0x92U) != 0U) registry(0U);
    if (bit(0x13U, 6U)) {
        slide_surface();
    } else {
        fall_surface();
    }
    const auto carry = tick();
    if (carry && word(0x6CU) == 0U) {
        sound(0x102FU);
        f_0062AA();
        const auto a0 = u32(spawn(0xCE3A8U, 0x2CU, 0x1013ECU).a0);
        place(a0, 0U, 0U);
        leave();
        return;
    }
    if (word(0x6CU) == 0U) {
        free_terrain_slot();
        return;
    }
    if (!bit(0x13U, 0U)) {
        terrain_slot(0xCC702U);
    } else {
        terrain_slot(0xCC71EU);
    }
    byte(0x92U) = 0xFFU;
}

// P1 0x0CDD02..0x0CDD17, routine
void CampaignActor::f_0CDD02() {
    if (byte(0x8DU) == 0U) return;
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
    set(0xCD526U);
}

// P1 0x0CDD18..0x0CDD9D, routine
void CampaignActor::f_0CDD18() {
    if (bit(0x13U, 6U)) {
        slide_surface();
    } else {
        fall_surface();
    }
    if (offscreen(0xCC76EU)) {
        leave();
        return;
    }
    if (word(0x70U) != 0U && word(0x7EU) == 0U) strike(0xCC7C6U);
    if (hurt()) f_0CE410();
    byte(0x58U) = 0U;
    const auto carry = tick();
    byte(0x8BU) = u8(carry ? 0xFFU : 0U);
    if (!carry || byte(0x8AU) == 0U) return;
    anim(lng(0x86U), 0x100U);
    byte(0x8AU) = 0U;
}

// P1 0x0CDD9E..0x0CDDC9, routine
void CampaignActor::f_0CDD9E() {
    if (!bit(0x14U, 7U) || word(0x7EU) == 1U) return;
    set(0xCDBD4U);
    if (word(0x7EU) >= 1U) return;
    byte(0x13U) = u8(byte(0x13U) ^ 1U);
}

// P1 0x0CDDCA..0x0CDE13, state
void CampaignActor::f_0CDDCA() {
    f_003076(u16(0U), u16(0U));
    lng(0x7AU, 0xCC822U);
    word(0x4EU, 0x32U);
    palette(0x1CU, 0U);
    lng(0x50U, 0xCC746U);
    registry(0xCC760U);
    flash_palette(0x30BU);
    set(0xCDE14U);
}

// P1 0x0CDE14..0x0CDE4F, state
void CampaignActor::f_0CDE14() {
    if ((r8(lng(0xCU) + 0x13U) & 1U) == 0U) {
        byte(0x13U) &= 0xFEU;
    } else {
        byte(0x13U) |= 1U;
    }
    word(0x7EU, r16(lng(0xCU) + 0x7EU));
    if (word(0x7EU) == 7U) {
        set(0xCDE50U);
        f_0CDE50();
        return;
    }
    f_0CE3F0();
    set(0xCDE50U);
    f_0CDE50();
}

// P1 0x0CDE50..0x0CDF2B, state
void CampaignActor::f_0CDE50() {
    if ((r8(lng(0xCU) + 0x14U) & 0x80U) == 0U) {
        if (r16(lng(0xCU) + 0x7EU) != word(0x7EU)) {
            f_0CDE14();
            return;
        }
        refresh();
        if (r16(lng(0xCU) + 0x76U) != 1U) {
            hurt();
            byte(0x58U) = 0U;
        }
        if (!bit(0x14U, 7U)) {
            word(0x1EU, r16(lng(0xCU) + 0x1EU));
            word(0x1EU, word(0x1EU) + 1U);
            f_002DD6();
            tick();
            if (f_0022C2().carry) return;
        }
    }
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) + 1U);
    f_002DD6();
    tick();
    if (r8(lng(0xCU) + 0x8FU) != 0U) return;
    const auto a4 = lng(0xCU);
    w8(a4 + 0x8DU, 0xFFU);
    w16(a4 + 0x76U, 2U);
    w8(a4 + 0x90U, s16(r16(a4 + 0x3CU)) > 0xA0 ? 0xFFU : 0U);
    const auto a0 = u32(spawn(0x5066U, 0x2CU, 0x1013ECU).a0);
    place(a0, 0U, 0x20U);
    w16(a0 + 0x64U, 0xE0EDU);
    w16(a0 + 0x1EU, 0xE0EDU);
    leave();
}

// P1 0x0CDF2C..0x0CDF49, state
void CampaignActor::f_0CDF2C() {
    anim(0xCCDA4U, 0x100U);
    byte(0x7BU) = 0U;
    word(0x78U, 0x17U);
    f_0CDF64();
}

// P1 0x0CDF4A..0x0CDF63, state
void CampaignActor::f_0CDF4A() {
    anim(0xCCEE4U, 0x100U);
    byte(0x7BU) = 0xFFU;
    word(0x78U, 0x14U);
    f_0CDF64();
}

// P1 0x0CDF64..0x0CE013, routine
void CampaignActor::f_0CDF64() {
    sound(0x10A3U);
    refresh();
    if ((r8(lng(0xCU) + 0x13U) & 1U) != 0U) byte(0x13U) |= 1U;
    byte(0x13U) |= 0x20U;
    byte(0x80U) = 0U;
    lng(0x30U, 0U);
    lng(0x34U, 0U);
    lng(0x6CU, 0U);
    lng(0x70U, 0U);
    word(0x74U, 0U);
    byte(0x7CU) = 0U;
    byte(0x7DU) = 0U;
    byte(0x7EU) = 0U;
    byte(0x7FU) = 0U;
    word(0x76U, r16(lng(0xCU) + 0x40U));
    word(0x76U, word(0x76U) + 0x18U);
    word(0x64U, 0xE0EFU);
    word(0x1EU, 0xE0EFU);
    word(0x4EU, u16(difficulty(0xF7CB2U)));
    palette(0x1EU, 0U);
    if (byte(0x7BU) != 0U) {
        lng(0x50U, 0xCC7BAU);
        set(0xCE014U);
        f_0CE014();
        return;
    }
    lng(0x50U, 0xCC7AEU);
    set(0xCE014U);
    f_0CE014();
}

// P1 0x0CE014..0x0CE165, state
void CampaignActor::f_0CE014() {
    collide_surface();
    hurt();
    byte(0x58U) = 0U;
    if (bit(0x14U, 7U)) {
        f_0CE23C();
        leave();
        return;
    }
    if (r8(lng(0xCU) + 0x8DU) != 0U) {
        f_0CE23C();
        leave();
        return;
    }
    tick();
    if (byte(0x80U) != 0U) {
        const u32 v = byte(0x7FU) & 1U;
        byte(0x7FU) = u8(v);
        if (u8(v) == 0U) {
            const auto d0 = u16(byte(0x7BU) == 0U ? 0x16U : 4U);
            f_0CE5D4(!bit(0x13U, 0U) ? d0 : u16(0U - d0), u16(0U));
        }
        byte(0x7FU) = u8(byte(0x7FU) + 1U);
    }
    if (bit(0x13U, 6U)) {
        f_0CE23C();
        leave();
        return;
    }
    if (bit(0x14U, 0U)) {
        f_0CE23C();
        leave();
        return;
    }
    if (byte(0x7CU) != 0U) {
        if (sword(0x76U) > sword(0x40U)) f_0CE20E();
        const auto got = f_003462(0U, 0U, 0xCC786U);
        const u32 a0 = got.a0;
        const auto carry = got.carry;
        if (!carry && s16(r16(a0 + 0x40U) + 0x14U) > sword(0x40U)) f_0CE20E();
    }
    const auto d0_2 = u32(difficulty(0xF7B64U));
    const u32 d6 = d0_2 << 8;
    const u32 d7 = lng(0x30U) + lng(0x6CU);
    const u32 d6_2 = 0U - d6;
    lng(0x30U, s32(d7) >= 0 ? (s32(d7) <= s32(d6) ? d7 : d6) : (s32(d7) >= s32(d6_2) ? d7 : d6_2));
    lng(0x34U, lng(0x34U) + lng(0x70U));
    if (word(0x78U) != 0U) {
        word(0x78U, word(0x78U) - 1U);
    } else {
        u32 a0_3{};
        u16 d0_4{};
        if (byte(0x7BU) != 0U) {
            const auto got_2 = strike(0xCC79EU);
            const auto d0_3 = u16(got_2.hit_class);
            const auto a0_2 = u32(got_2.target);
            a0_3 = a0_2;
            d0_4 = d0_3;
        } else {
            const auto got_3 = strike(0xCC78EU);
            const auto d0_5 = u16(got_3.hit_class);
            const auto a0_4 = u32(got_3.target);
            a0_3 = a0_4;
            d0_4 = d0_5;
        }
        if (a0_3 != 0U) {
            f_0CE23C();
            leave();
            return;
        }
        if (d0_4 != 0U && d0_4 != 1U) {
            f_0CE23C();
            leave();
            return;
        }
    }
    if (!offscreen(0xCC76EU)) return;
    leave();
}

// P1 0x0CE1A0..0x0CE20D, animation callback
void CampaignActor::f_0CE1A0() {
    byte(0x80U) = 0xFFU;
    byte(0x7CU) = 0xFFU;
    lng(0x70U, 0U - (u32(difficulty(0xF7BEAU)) << 8));
    if (bit(0x13U, 0U)) {
        lng(0x6CU, 0x4000U);
        lng(0x30U, u32(difficulty(0xF7BC8U)) << 8);
        return;
    }
    lng(0x6CU, 0xFFFFC000U);
    lng(0x30U, 0U - (u32(difficulty(0xF7BC8U)) << 8));
}

// P1 0x0CE20E..0x0CE23B, routine
void CampaignActor::f_0CE20E() {
    if (byte(0x7DU) != 0U) return;
    byte(0x7DU) = 0xFFU;
    if (bit(0x13U, 0U)) {
        lng(0x6CU, 0x10000U);
        return;
    }
    lng(0x6CU, 0xFFFF0000U);
}

// P1 0x0CE23C..0x0CE281, routine
void CampaignActor::f_0CE23C() {
    sound(0x1022U);
    const auto a0 = u32(spawn(0xCE282U, 0x2CU, 0x1013ECU).a0);
    place(a0, u16(!bit(0x13U, 0U) ? 0xFFF0U : 0x10U), 0U);
}

// P1 0x0CE282..0x0CE2E1, state
void CampaignActor::f_0CE282() {
    word(0x64U, 0xE0EDU);
    word(0x1EU, 0xE0EDU);
    anim(0x67F0U, 0x100U);
    palette(0x204U, 0U);
    if ((u8(rng()) & 1U) != 0U) {
        byte(0x13U) |= 1U;
    } else {
        byte(0x13U) &= 0xFEU;
    }
    byte(0x13U) &= 0xFDU;
    byte(0x1CU) = 0xFFU;
    byte(0x1DU) = 0xFFU;
    lng(0x50U, 0U);
    set(0xCE2E2U);
    f_0CE2E2();
}

// P1 0x0CE2E2..0x0CE311, state
void CampaignActor::f_0CE2E2() {
    refresh();
    if (tick()) {
        leave();
        return;
    }
    if (!offscreen(0xCC76EU)) return;
    leave();
}

// P1 0x0CE312..0x0CE335, state
void CampaignActor::f_0CE312() {
    anim(0xCCD2AU, 0x100U);
    f_003076(u16(bit(0x13U, 0U) ? 0x10U : 0xFFF0U), u16(0x30U));
    palette(0x1EU, 0U);
    set(0xCE370U);
    f_0CE370();
}

// P1 0x0CE336..0x0CE36F, state
void CampaignActor::f_0CE336() {
    anim(0xCCE6AU, 0x100U);
    f_003076(u16(bit(0x13U, 0U) ? 0x10U : 0xFFF0U), u16(0x30U));
    palette(0x1EU, 0U);
    set(0xCE370U);
    f_0CE370();
}

// P1 0x0CE370..0x0CE3A7, state
void CampaignActor::f_0CE370() {
    if (r8(lng(0xCU) + 0x8DU) != 0U) {
        leave();
        return;
    }
    refresh();
    word(0x1EU, r16(lng(0xCU) + 0x1EU));
    word(0x1EU, word(0x1EU) + 2U);
    if (!tick()) return;
    leave();
}

// P1 0x0CE3A8..0x0CE3D7, state
void CampaignActor::f_0CE3A8() {
    anim(0xCD192U, 0x100U);
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x1DU, 0U);
    set(0xCE3D8U);
    f_0CE3D8();
}

// P1 0x0CE3D8..0x0CE3EF, state
void CampaignActor::f_0CE3D8() {
    refresh();
    if (!tick()) return;
    leave();
}

// P1 0x0CE3F0..0x0CE40F, routine
void CampaignActor::f_0CE3F0() {
    byte(0x8AU) = 0U;
    const auto v = word(0x7EU);
    const auto v_2 = u16(v + v);
    anim(r32(lng(0x7AU) + s16(v_2 + v_2)), 0x100U);
}

// P1 0x0CE410..0x0CE445, routine
void CampaignActor::f_0CE410() {
    const auto v = word(0x7EU);
    const auto v_2 = u16(v + v);
    const auto v_3 = u16(v_2 + v_2);
    if (byte(0x8AU) != 0U || r32(s16(v_3) + 0xCC7DAU) == 0U) return;
    lng(0x86U, lng(0x20U));
    byte(0x8AU) = 0xFFU;
    anim(r32(s16(v_3) + 0xCC7DAU), 0x100U);
}

// P1 0x0CE61C..0x0CE637, routine
void CampaignActor::f_0CE61C(u16 d0, u16 d1) {
    const auto a0 = u32(spawn(0xCE56CU, 0x2CU, 0x1013ECU).a0);
    const auto d0_2 = lng(0x30U);
    w32(a0 + 0x6CU, u32(s32(d0_2) >> 5));
    w32(a0 + 0x30U, 0U - d0_2);
    const auto d0_3 = lng(0x34U);
    w32(a0 + 0x70U, u32(s32(d0_3) >> 5));
    w32(a0 + 0x34U, 0U - d0_3);
    place(a0, d0, d1);
}

// P1 0x0CE638..0x0CE683, routine
auto CampaignActor::f_0CE638(u32 a0) -> R0CE638 {
    const auto got = f_003462(0U, 0U, a0);
    const u16 d0 = got.d0;
    const auto carry = got.carry;
    if (carry) return {d0, false};
    const auto v = word(0x3CU);
    return {u16(bit(0x13U, 0U) ? (s16(v) <= 0xA0 ? 0xFFFFU : 0U) : (s16(v) >= 0xA0 ? 0xFFFFU : 0U)), true};
}

// P1 0x0D5F94..0x0D6035, state
void CampaignActor::f_0D5F94() {
    lng(0x30U, lng(0x30U) + lng(0x74U));
    lng(0x34U, lng(0x34U) + lng(0x78U));
    collide_surface();
    const auto got = offscreen(0xD6512U);
    const auto d2 = u32((lng(0x44U) - lng(0x3CU)));
    const auto d3 = u32((lng(0x48U) - lng(0x40U)));
    const auto carry = got;
    if (carry) {
        leave();
        return;
    }
    if (byte(0x80U) == 0U) byte(0x80U) = u8(f_076E24(d2, d3) ? 0xFFU : 0U);
    if (bit(0x13U, 7U)) {
        if (byte(0x80U) == 0U) {
            f_0D603E();
            return;
        }
        leave();
        return;
    }
    if (u16(u32(strike(0xD64FAU).hit_class)) != 0U) {
        f_0D603E();
        return;
    }
    f_0D60CC();
    tick();
    const auto v = u32(byte(0x7FU));
    byte(0x7FU) = u8(v - 0x38U);
    if (u8(v) >= 0x38U) return;
    const auto got_2 = spawn(0xD6068U, 0x1DU);
    const auto a0 = u32(got_2.a0);
    const auto carry_2 = got_2.made;
    if (!carry_2) return;
    inherit(a0, 0U, 0U);
}

// P1 0x0D603E..0x0D6067, state
void CampaignActor::f_0D603E() {
    sound(0x1022U);
    release_palettes();
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    lng(0x50U, 0U);
    f_00507E();
}

// P1 0x0D6068..0x0D606D, state
void CampaignActor::f_0D6068() {
    stop();
    f_0D606E();
}

// P1 0x0D606E..0x0D609D, state
void CampaignActor::f_0D606E() {
    word(0x64U, 0x1001U);
    word(0x1EU, 0x1001U);
    palette(0x37CU, 0U);
    anim(0xD6442U, 0x100U);
    set(0xD609EU);
    f_0D609E();
}

// P1 0x0D609E..0x0D60CB, state
void CampaignActor::f_0D609E() {
    advance();
    if (tick()) {
        leave();
        return;
    }
    if (!offscreen(0xD650AU)) return;
    leave();
}

// P1 0x0D60CC..0x0D60E7, routine
void CampaignActor::f_0D60CC() {
    byte(0x7EU) = u8(u8(heading(u16((s32(lng(0x30U)) >> 8) >> 4), u16((s32(lng(0x34U)) >> 8) >> 4))) >> 3);
}

}  // namespace mslug2::recomp
