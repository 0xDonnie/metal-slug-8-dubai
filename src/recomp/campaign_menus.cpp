// Generated from the original code by the drafting tool described in docs/reconstruction.md ("Later missions"), then
// compared with MAME state by state.
// The game's menus and what they open: the memory card questions of the arcade machine, the set-up menu of the home
// console, and the menu and test rooms of the game's developers, which no retail arcade machine shows.
#include "campaign_actor.h"

namespace mslug2::recomp {

// --- Written by hand ---

// The memory card calls of the system ROM (0xC00468, 0xC0046E).
void CampaignActor::memory_card() {
    if (host.card != nullptr) host.card->call(r);
    else w8(0x10FDC6U, 0x80U);   // no card
}
void CampaignActor::memory_card_error() {
    if (host.card != nullptr) host.card->handle_error(r);
    else w8(0x10FDC7U, r8(0x10FDC6U));
}

// D1 behind 0x002624: the command without its low byte if the sound is refused, else the place in the queue. Only the high
// byte is ever used.
u16 CampaignActor::sound_d1(u16 id) {
    const bool muted = r8(0x100088U) == 1U && ((r8(0x10FD82U) != 0U && host.bios_d00046 != 0U) || r8(0x10FD8DU) == 0U);
    if (muted || (r8(0x105AFFU) != 0U && id >= 0x1000U)) return u16(id & 0xFF00U);
    return r8(0x105AFCU) == 0xFFU ? r16(0x105AF8U) : r16(0x105AFAU);
}

// P1 0x002434..0x00245B, routine
void CampaignActor::free_object(u32 a0) {
    if (word(0x10U) != 0U || r16(a0 + 0x10U) != 0U) {
        fail("trap");
        return;
    }
    const auto self = std::exchange(a, a0);
    free_children();
    a = self;
    ok &= unlink_and_free_object_in_work_ram(r, a0).valid;
}

// P1 0x086D16..0x086D3F, routine
// An empty record. The loop behind the name counts one too many: it also clears the byte behind the 32.
void CampaignActor::default_card_data() {
    constexpr u32 kRecord = 0x10C248U, kName = 0x086CDEU, kBytes = 32U;
    u32 at = 0U;
    while (at < kBytes && r8(kName + at) != 0U) {
        w8(kRecord + at, r8(kName + at));
        ++at;
    }
    if (at < kBytes) {
        for (; at <= kBytes; ++at) w8(kRecord + at, 0U);
    }
    w16(0x10C266U, f_086CF4());
}

// P1 0x078E62..0x078E7B, routine
u16 CampaignActor::menu_text_width(u32 a0) {
    u16 width = 0U;
    auto got = f_078DF0(0U, 0U, 0U, 0U, a0);
    while (ok && u8(got.d2) != 0U) {
        ++width;
        got = f_078DF0(got.d0, got.d1, got.d2, got.d3, got.a0);
    }
    return width;
}

// P1 0x07A004..0x07A14F, routine
// The title and the lines of the window at 0x106648, letter by letter with the writer in A1. A window in front (0x07A230) hides the
// rules that it covers, and the letters if the writer looks for that too (0x07A220).
void CampaignActor::draw_menu_text(u32 writer) {
    const auto window = r32(0x106648U);
    const auto menu = r32(window);
    const auto choice = r8(window + 5U);
    const auto width = r8(window + 8U);
    const auto front = [&] { return window == r32(0x106644U); };
    auto row = u16(u16((u16(r8(window + 6U) << 5U) & 0xFF00U) | u8((r8(window + 6U) << 5U) + r8(window + 7U))) + 0x7000U);
    u16 d1 = 0U;
    if (const auto title = r32(menu); title != 0U) {
        const auto indent = s8(u8(width - menu_text_width(title))) >> 1;
        d1 = f_078E92(u16(row + (indent << 5)), front() ? 0x103U : 0xF03U, title, writer).d1;
    }
    row = u16(row + 1U);
    w8(window + 5U, 0U);
    for (u32 line = menu + 0xCU; ok && r32(line) != 0xFFFFFFFFU; line += 8U) {
        const auto text = r32(line);
        if (text == 0xFFFFFFFEU) {
            // A rule across the window. The place moves on only where a piece is drawn.
            auto at = u16(row + 0x20U);
            const auto piece = [&](u16 tile) {
                if (f_07A230(at)) return;
                w32(0x3C0000U, u32(at) << 16U | tile);
                at = u16(at + 0x20U);
            };
            if (width >= 2U) {
                piece(0xBF8U);
                auto left = u8(width - 3U);
                for (; ok && left >= 2U; --left) piece(0xBF9U);
                if (left == 1U) piece(0xBFAU);
            }
        } else if (text != 0U) {
            d1 = f_078E92(u16(row + 0x60U), front() ? 3U : 0xF03U, text, writer).d1;
        }
        const auto index = r8(window + 5U);
        f_079E8E(5U, d1, window, line);
        w8(window + 5U, u8(index + 1U));
        row = u16(row + 1U);
    }
    w8(window + 5U, choice);
}

// --- Drafted ---

// P1 0x00083C..0x000847, routine
void CampaignActor::f_00083C() {
    w8(0x100000U, r8(0x10FD92U));
}

// P1 0x000B86..0x000B95, routine
void CampaignActor::f_000B86(u8 d0) {
    w8(0x10FDAFU, 2U);
    w8(0x10F004U, r8(0x10F004U) | d0);
}

// P1 0x0013B2..0x0013C9, routine
bool CampaignActor::f_0013B2() {
    if ((r8(0x10FD91U) & 2U) == 0U) return false;
    return true;
}

// P1 0x001776..0x0017F7, routine
u8 CampaignActor::f_001776() {
    const auto d0 = u8(r16(0x106528U) & 5U);
    const u8 d0_2 = (r8(0x10652DU) & 0x80U) == 0U ? d0 : u8(d0 | 2U);
    const auto d0_3 = u8(r16(0x106528U) & 5U);
    const u8 d0_4 = (r8(0x10652DU) & 0x80U) == 0U ? d0_3 : u8(d0_3 | 2U);
    return u8(r8(0x100088U) != 2U ? (r8(0x101099U) == 0U ? 0U : u32((r8(0x106533U) & 0x80U) == 0U ? d0_2 : u8(d0_2 | 8U))) : (r8(0x10FD82U) != 0U ? (r8(0x101099U) == 0U ? 0U : u32(((r8(0x106533U) & 0x80U) == 0U ? d0_4 : u8(d0_4 | 8U)) & r8(0x106528U))) : u32(u8(r16(0x106528U)))));
}

// P1 0x001A94..0x001ABF, routine
void CampaignActor::f_001A94() {
    if (r16(0x10109EU) == 1U) {
        w16(0x10109EU, 1U);
        f_07A3B4();
        return;
    }
    const u8 d0 = f_001776();
    if ((d0 & 2U) == 0U && (d0 & 8U) == 0U) return;
    w16(0x10109EU, 1U);
    f_07A3B4();
}

// P1 0x001AC0..0x001AD1, routine
u32 CampaignActor::f_001AC0(u16 d0, u32 a2) {
    if (d0 != 3U) return f_001B26(d0, a2);
    return f_07A3B4();
}

// P1 0x001AD2..0x001AED, routine
auto CampaignActor::f_001AD2(u16 d0, u16 d1, u32 a2) -> R001AD2 {
    if (d0 != 3U) {
        const u32 a2_2 = f_001B26(d0, a2);
        return {d1, a2_2};
    }
    const auto got = f_07A1B4();
    const auto d0_2 = u8(got.d0);
    const u16 d1_2 = got.d1;
    const u32 a2_3 = f_07A2A2(d0_2, u8(d1_2), 0x1C5CU);
    return {d1_2, a2_3};
}

// P1 0x001AEE..0x001B09, routine
auto CampaignActor::f_001AEE(u16 d0, u16 d1, u32 a2) -> R001AEE {
    if (d0 != 3U) {
        const u32 a2_2 = f_001B26(d0, a2);
        return {d1, a2_2};
    }
    const auto got = f_07A1B4();
    const auto d0_2 = u8(got.d0);
    const u16 d1_2 = got.d1;
    const u32 a2_3 = f_07A2A2(d0_2, u8(d1_2), 0x1E4AU);
    return {d1_2, a2_3};
}

// P1 0x001B0A..0x001B25, routine
auto CampaignActor::f_001B0A(u16 d0, u16 d1, u32 a2) -> R001B0A {
    if (d0 != 3U) {
        const u32 a2_2 = f_001B26(d0, a2);
        return {d1, a2_2};
    }
    const auto got = f_07A1B4();
    const auto d0_2 = u8(got.d0);
    const u16 d1_2 = got.d1;
    const u32 a2_3 = f_07A2A2(d0_2, u8(d1_2), 0x1FD4U);
    return {d1_2, a2_3};
}

// P1 0x001B26..0x001B3F, routine
u32 CampaignActor::f_001B26(u16 d0, u32 a2) {
    if (d0 != 4U) return f_07A206(d0, a2);
    w16(0x10109EU, 1U);
    return f_07A3B4();
}

// P1 0x001B40..0x001B69, routine
auto CampaignActor::f_001B40(u16 d0, u16 d1, u32 a2) -> R001B40 {
    if (d0 != 3U) {
        const u32 a2_2 = f_07A206(d0, a2);
        return {d1, a2_2};
    }
    w16(0x10109EU, 1U);
    restart(0x10114CU, 0x8E9EEU);
    const auto d1_2 = u16(0xFFFFFFFFU);
    const u32 a2_3 = f_07A3B4();
    return {d1_2, a2_3};
}

// P1 0x001B6A..0x001B93, routine
auto CampaignActor::f_001B6A(u16 d0, u16 d1, u32 a2) -> R001B6A {
    if (d0 != 3U) {
        const u32 a2_2 = f_07A206(d0, a2);
        return {d1, a2_2};
    }
    w16(0x10109EU, 1U);
    restart(0x10114CU, 0x8EA5CU);
    const auto d1_2 = u16(0xFFFFFFFFU);
    const u32 a2_3 = f_07A3B4();
    return {d1_2, a2_3};
}

// P1 0x001CAC..0x001D9F, routine
auto CampaignActor::f_001CAC(u16 d0, u16 d1, u32 a2) -> R001CAC {
    if (d0 == 3U) {
        w16(0x10109EU, 1U);
        const u16 d1_7 = f_07A1B4().d1;
        f_08F04E(u16(r8(0x1010A0U)), u16((d1_7 & 0xFF00U) | r8(0x1010A1U)));
        restart(0x10114CU, 0x8E9BEU);
        const auto d1_8 = u16(0xFFFFFFFFU);
        const u32 a2_4 = f_07A3B4();
        return {d1_8, a2_4};
    }
    if (d0 != 1U) {
        if (d0 != 2U) {
            if (d0 != 5U) {
                const u32 a2_2 = f_07A206(d0, a2);
                return {d1, a2_2};
            }
        } else {
            w8(0x1010A1U, r8(0x1010A1U) + 1U);
            const auto d0_2 = u16(r8(0x1010A0U));
            const u8 d1_2 = f_08F0E4(d0_2);
            if (d1_2 <= r8(0x1010A1U)) {
                w8(0x1010A1U, 0U);
                w8(0x1010A0U, u8(d0_2 + 1U) < 6U ? d0_2 + 1U : 0U);
            }
        }
    } else {
        const auto v = u32(r8(0x1010A1U));
        w8(0x1010A1U, v - 1U);
        if (u8(v) < 1U) {
            const auto d0_3 = u32(r8(0x1010A0U));
            const auto d0_4 = u16(u8(d0_3) >= 1U ? u32(u8(d0_3 - 1U)) : 5U);
            const u8 d1_3 = f_08F0E4(d0_4);
            w8(0x1010A0U, d0_4);
            w8(0x1010A1U, d1_3 - 1U);
        }
    }
    const auto got = f_07A1B4();
    const u16 d0_5 = got.d0;
    const auto d1_4 = u8(got.d1);
    const u16 d2 = got.d2;
    const auto v_2 = u16((d0_5 + 7U) << 5);
    const u16 d1_5 = f_07A1E2().d1;
    w16(0x1010A0U, r16(0x1010A0U) + 0x101U);
    const auto got_2 = f_078FEA(u16(((v_2 & 0xFF00U) | u8(v_2 + d1_4)) + 0x7000U), u16((d1_5 & 0xFF00U) | 3U), d2, 0x1C4CU, 0x78BD2U, 0x1C54U);
    const u16 d1_6 = got_2.d1;
    const u32 a2_3 = got_2.a2;
    w16(0x1010A0U, r16(0x1010A0U) - 0x101U);
    return {d1_6, a2_3};
}

// P1 0x001E9A..0x001ED7, routine
auto CampaignActor::f_001E9A(u16 d0, u16 d1, u32 a2) -> R001E9A {
    if (d0 != 3U) {
        const u32 a2_2 = f_07A206(d0, a2);
        return {d1, a2_2};
    }
    w16(0x10109EU, 1U);
    const auto d2 = u8(f_07A1B4().d2);
    f_08F042(u16(u8(d2 + 7U)));
    restart(0x10114CU, 0x8E9BEU);
    const auto d1_2 = u16(0xFFFFFFFFU);
    const u32 a2_3 = f_07A3B4();
    return {d1_2, a2_3};
}

// P1 0x002048..0x0020C5, routine
auto CampaignActor::f_002048(u16 d0, u16 d1, u32 a2) -> R002048 {
    if (d0 == 3U || d0 == 1U || d0 == 2U) {
        const u16 d2 = f_07A1B4().d2;
        w16(0x10F000U, r16(0x10F000U) ^ shl(1U, r8(s16(d2) + 0x203CU) & 0x1FU));
    } else if (d0 != 5U) {
        const u32 a2_2 = f_07A206(d0, a2);
        return {d1, a2_2};
    }
    const auto got = f_07A1B4();
    const u16 d0_2 = got.d0;
    const auto d1_2 = u8(got.d1);
    const auto d2_2 = u8(got.d2);
    const u32 d7 = got.d7;
    const auto v = u16((d0_2 + 0x12U) << 5);
    const auto v_2 = r8(d2_2 + 0x203CU);
    const auto v_3 = r16(0x10F000U);
    const auto got_2 = f_07A1E2();
    const u16 d1_3 = got_2.d1;
    const u32 a2_3 = got_2.a2;
    const u16 d1_4 = f_078E92(u16(((v & 0xFF00U) | u8(v + d1_2)) + 0x7000U), u16((d1_3 & 0xFF00U) | 3U), (shr((d7 & 0xFFFF0000U) | v_3, v_2 & 0x1FU) & 1U) == 0U ? 0x1FCEU : 0x1FCAU, 0x19E4U).d1;
    return {d1_4, a2_3};
}

// P1 0x002478..0x0024B7, routine
void CampaignActor::f_002478(u16 d0, u16 d1, u16 d2) {
    const u32 a1 = r8(0x10FD82U) != 0U ? (r8(0x10FE80U) == 0U ? 0xD00034U : 0x10FE00U) : 0x100004U;
    if (r8(0x100002U) == 0U) {
        f_0024B8(d2, d1, a1);
        return;
    }
    const u16 d1_2 = f_0024B8(d0, d1, a1);
    f_0024B8(d2, d1_2, a1 + 1U);
}

// P1 0x0024B8..0x0024DF, routine
u16 CampaignActor::f_0024B8(u16 d0, u16 d1, u32 a1) {
    const auto got = f_078E7C(d0, d1, r8(a1) >= 2U ? 0x24EBU : 0x24E0U);
    const auto d0_2 = u16(got);
    const auto d1_2 = u16(d1);
    u32 a0 = a1;
    auto d4 = u16(2U);
    auto d3 = u8(0U);
    auto d0_3 = u16(d0_2 - 0x40U);
    while (ok) {
        const auto v = u32(r8(a0));
        const u32 v_2 = ((d4 & 1U) != 0U ? v : v >> 4) & 0xFU;
        const auto d3_2 = u8(u16(v_2) != 0U || d4 == 1U ? 0xFFU : u32(d3));
        u16 d0_4{};
        if (d3_2 == 0U) {
            d0_4 = d0_3;
        } else {
            const auto d0_5 = u16(f_078BD2(d0_3, d1_2, r8(v_2 + 0x78C8EU)));
            d0_4 = d0_5;
        }
        if (d4 == 1U) break;
        a0 = (d4 & 1U) != 0U ? a0 + 1U : a0;
        d4 = u16(d4 - 1U);
        d3 = d3_2;
        d0_3 = d0_4;
    }
    return d1_2;
}

// P1 0x058DCE..0x058E2D, state
void CampaignActor::f_058DCE() {
    f_078E7C(0x7072U, 3U, 0x59234U);
    f_078E7C(0x72D2U, 3U, 0x592D0U);
    word(0x6CU, 0x20U);
    word(0x6EU, 0x20U);
    word(0x70U, 0x20U);
    word(0x72U, 0x20U);
    word(0x74U, 0U);
    word(0x76U, 0U);
    word(0x78U, 0U);
    word(0x7AU, 0U);
    word(0x7CU, 0U);
    set(0x58E2EU);
    f_058E2E();
}

// P1 0x058E2E..0x059113, state
void CampaignActor::f_058E2E() {
    const auto d0 = u32(f_078E7C(0x71E8U, 3U, 0x59222U));
    const auto v = r8(0x10651FU);
    const u32 d0_2 = (d0 & 0xFFFFFF00U) | v;
    u32 d0_3{};
    if ((v & 0x40U) == 0U) {
        if ((v & 0x80U) == 0U) {
            if ((v & 1U) == 0U) {
                if ((v & 2U) == 0U) {
                    if ((v & 4U) == 0U) {
                        if ((v & 8U) != 0U) {
                            const auto v_2 = word(0x7CU);
                            const auto v_3 = u16(v_2 + v_2);
                            const u32 v_4 = a + 0x6CU + s16(v_3);
                            w16(v_4, r16(v_4) + 0x10U);
                            if (s16(r16(a + 0x6CU + s16(v_3))) > 0xFF) {
                                const u32 v_5 = a + 0x6CU + s16(v_3);
                                w16(v_5, r16(v_5) & 0xFU);
                                const u32 v_6 = a + 0x6CU + s16(v_3);
                                w16(v_6, r16(v_6) + 0x20U);
                            }
                        }
                    } else {
                        const auto v_7 = word(0x7CU);
                        const auto v_8 = u16(v_7 + v_7);
                        const u32 v_9 = a + 0x6CU + s16(v_8);
                        w16(v_9, r16(v_9) - 0x10U);
                        if (s16(r16(a + 0x6CU + s16(v_8))) < 0x20) {
                            const u32 v_10 = a + 0x6CU + s16(v_8);
                            w16(v_10, r16(v_10) & 0xFU);
                            const u32 v_11 = a + 0x6CU + s16(v_8);
                            w16(v_11, r16(v_11) + 0xF0U);
                        }
                    }
                } else {
                    const auto v_12 = word(0x7CU);
                    const auto v_13 = u16(v_12 + v_12);
                    const u32 v_14 = a + 0x6CU + s16(v_13);
                    w16(v_14, r16(v_14) - 1U);
                    if (s16(r16(a + 0x6CU + s16(v_13))) < 0x20) w16(a + 0x6CU + s16(v_13), 0xFFU);
                }
            } else {
                const auto v_15 = word(0x7CU);
                const auto v_16 = u16(v_15 + v_15);
                const u32 v_17 = a + 0x6CU + s16(v_16);
                w16(v_17, r16(v_17) + 1U);
                if (s16(r16(a + 0x6CU + s16(v_16))) > 0xFF) w16(a + 0x6CU + s16(v_16), 0x20U);
            }
            if ((v & 0x20U) != 0U) {
                const auto v_18 = word(0x7CU);
                const auto v_19 = u16(v_18 + v_18);
                const u32 v_20 = a + 0x74U + s16(v_19);
                w16(v_20, r16(v_20) + 1U);
                if (s16(r16(a + 0x74U + s16(v_19))) >= 3) w16(a + 0x74U + s16(v_19), 0U);
            }
            if ((v & 0x10U) == 0U) {
                d0_3 = d0_2;
            } else {
                word(0x7CU, word(0x7CU) + 1U);
                word(0x7CU, word(0x7CU) & 3U);
                d0_3 = d0_2;
            }
        } else {
            f_0025DA(u8(6U));
            d0_3 = (d0 & 0xFFFFFF00U) | 6U;
        }
    } else {
        f_0025DA(u8(5U));
        d0_3 = (d0 & 0xFFFFFF00U) | 5U;
    }
    const auto v_21 = r8(0x106525U);
    const u32 d0_4 = (d0_3 & 0xFFFFFF00U) | v_21;
    u32 d0_7{};
    if ((v_21 & 1U) == 0U) {
        if ((v_21 & 2U) == 0U) {
            const auto v_22 = r8(0x106526U);
            const u32 d0_5 = (d0_3 & 0xFFFFFF00U) | v_22;
            if ((v_22 & 8U) == 0U) {
                if ((v_22 & 4U) == 0U) {
                    const auto v_23 = r8(0x106525U);
                    const u32 d0_6 = (d0_3 & 0xFFFFFF00U) | v_23;
                    if ((v_23 & 0x10U) == 0U) {
                        d0_7 = d0_6;
                    } else {
                        sound(u16(word(0x6CU) + r16(s16(word(0x74U) << 1) + 0x5922EU)));
                        d0_7 = d0_6;
                    }
                } else {
                    const auto v_24 = word(0x7CU);
                    const auto v_25 = u16(v_24 + v_24);
                    const u32 v_26 = a + 0x6CU + s16(v_25);
                    w16(v_26, r16(v_26) - 1U);
                    if (s16(r16(a + 0x6CU + s16(v_25))) >= 0x20) {
                        d0_7 = d0_5;
                    } else {
                        w16(a + 0x6CU + s16(v_25), 0xFFU);
                        d0_7 = d0_5;
                    }
                }
            } else {
                const auto v_27 = word(0x7CU);
                const auto v_28 = u16(v_27 + v_27);
                const u32 v_29 = a + 0x6CU + s16(v_28);
                w16(v_29, r16(v_29) + 1U);
                if (s16(r16(a + 0x6CU + s16(v_28))) <= 0xFF) {
                    d0_7 = d0_5;
                } else {
                    w16(a + 0x6CU + s16(v_28), 0x20U);
                    d0_7 = d0_5;
                }
            }
        } else {
            word(0x7CU, word(0x7CU) + 1U);
            word(0x7CU, word(0x7CU) & 3U);
            d0_7 = d0_4;
        }
    } else {
        word(0x7CU, word(0x7CU) - 1U);
        word(0x7CU, word(0x7CU) & 3U);
        d0_7 = d0_4;
    }
    if ((d0_7 & 0x20U) != 0U) sound(u16(word(0x6EU) + r16(s16(word(0x76U) << 1) + 0x5922EU)));
    if ((d0_7 & 0x40U) != 0U) sound(u16(word(0x70U) + r16(s16(word(0x78U) << 1) + 0x5922EU)));
    if ((d0_7 & 0x80U) != 0U) sound(u16(word(0x72U) + r16(s16(word(0x7AU) << 1) + 0x5922EU)));
    const u32 d0_8 = f_059126((d0_7 & 0xFFFF0000U) | u16(word(0x6CU) + r16(s16(word(0x74U) << 1) + 0x5922EU)), 0x724AU);
    const u32 d0_9 = f_059126((d0_8 & 0xFFFF0000U) | u16(word(0x6EU) + r16(s16(word(0x76U) << 1) + 0x5922EU)), 0x724CU);
    const u32 d0_10 = f_059126((d0_9 & 0xFFFF0000U) | u16(word(0x70U) + r16(s16(word(0x78U) << 1) + 0x5922EU)), 0x724EU);
    f_059126((d0_10 & 0xFFFF0000U) | u16(word(0x72U) + r16(s16(word(0x7AU) << 1) + 0x5922EU)), u16(0x7250U));
    const auto v_30 = word(0x7CU);
    const auto v_31 = u16(v_30 + v_30);
    f_078E7C(0x720AU, 3U, r32(s16(v_31 + v_31) + 0x5935EU));
}

// P1 0x059126..0x05917F, routine
u32 CampaignActor::f_059126(u32 d0, u32 a1) {
    u32 d2 = 0xCU;
    u32 a2 = 0x105C5AU;
    while (ok) {
        w16(a2, shr(d0, d2 & 0x3FU) & 0xFU);
        if (d2 == 4U) break;
        d2 = d2 - 4U;
        a2 = a2 + 2U;
    }
    w16(a2 + 2U, d0 & 0xFU);
    u32 a3 = 0x105C5AU;
    u32 d0_2 = a1;
    auto d3 = u16(3U);
    u32 d0_3{};
    while (ok) {
        const auto v = u16(r8(s16(r16(a3)) + 0x59180U));
        w16(0x3C0000U, d0_2);
        w16(0x3C0002U, v + 0U);
        d0_3 = (d0_2 & 0xFFFF0000U) | u16(d0_2 + 0x20U);
        if (u16(d3 - 1U) == 0xFFFFU) break;
        a3 = a3 + 2U;
        d0_2 = d0_3;
        d3 = u16(d3 - 1U);
    }
    return d0_3;
}

// P1 0x07870A..0x078771, routine
void CampaignActor::f_07870A(u16 d0) {
    w32(0x10651CU, 0U);
    w16(0x106520U, 0U);
    w32(0x106522U, 0U);
    w16(0x106526U, 0U);
    if (d0 >= 3U) {
        w8(0x106544U, 0U);
        return;
    }
    w8(0x106544U, 1U);
    const auto v = u16(d0 + d0);
    w32(0x106538U, r32(s16(v + v) + 0x78B3EU));
    w16(0x10653CU, 0U);
    w16(0x10653EU, 0U);
    w16(0x106536U, 0U);
    w8(0x106540U, 0U);
    if (r16(0x180U) == 0U) return;
    auto a0 = r32(0x106538U);
    auto d7 = u16(0x1FFU);
    while (ok) {
        w8(a0, 0xFFU);
        if (u16(d7 - 1U) == 0xFFFFU) break;
        a0 = a0 + 1U;
        d7 = u16(d7 - 1U);
    }
}

// P1 0x079E1A..0x079E41, routine
u16 CampaignActor::f_079E1A(u16 d1) {
    if (r8(0x106650U) == 0U) return d1;
    w8(0x106650U, 0U);
    const u16 d0 = f_078BD2(r16(0x106652U), u16(0x103U), u8(0x20U));
    f_078BD2(d0, u16(0x103U), u8(0x20U));
    return u16(0x103U);
}

// P1 0x079E42..0x079E79, routine
void CampaignActor::f_079E42() {
    w8(0x106650U, 0xFFU);
    const auto a2 = r32(0x106644U);
    const auto v = u16(u8(r8(a2 + 6U) + 1U) << 5);
    const auto v_2 = u16(((v & 0xFF00U) | u8(v + r8(a2 + 7U) + r8(a2 + 5U) + 1U)) + 0x7000U);
    w16(0x106652U, v_2);
    u16 d0 = v_2;
    auto d1 = u16(0x313U);
    auto d2 = u16(2U);
    while (ok) {
        u32 d7 = (u32(d0) << 16) | d1;
        auto d6 = u16(1U);
        while (ok) {
            if (d7 >= 0x75000000U) {
                fail("trap");
                return;
            }
            w32(0x3C0000U, d7);
            if (d6 == 1U) break;
            d7 = ((d7 + 0x10000U) & 0xFFFFFF00U) | u8(d7 + 0x10U);
            d6 = u16(d6 - 1U);
        }
        if (d2 == 1U) break;
        d0 = u16(d0 + 0x20U);
        d1 = u16((d1 & 0xFF00U) | u8(d1 + 1U));
        d2 = u16(d2 - 1U);
    }
    w16(0x3C0000U, 0x8200U);
}

// P1 0x079E7A..0x079E8D, routine
u32 CampaignActor::f_079E7A(u32 a2) {
    return r32(a2) + 0xCU + s16(r8(a2 + 5U) * 8U);
}

// P1 0x079E8E..0x079E9D, routine
auto CampaignActor::f_079E8E(u16 d0, u16 d1, u32 a2, u32 a3) -> R079E8E {
    const auto a0 = r32(a3 + 4U);
    if (a0 == 0U) return {d1, a2};
    switch (a0) {
    case 0x1AC0U: {
        const u32 a2_2 = f_001AC0(d0, a2);
        return {d1, a2_2};
    }
    case 0x1AD2U: {
        const auto got = f_001AD2(d0, d1, a2);
        const u16 d1_2 = got.d1;
        const u32 a2_3 = got.a2;
        return {d1_2, a2_3};
    }
    case 0x1AEEU: {
        const auto got_2 = f_001AEE(d0, d1, a2);
        const u16 d1_3 = got_2.d1;
        const u32 a2_4 = got_2.a2;
        return {d1_3, a2_4};
    }
    case 0x1B0AU: {
        const auto got_3 = f_001B0A(d0, d1, a2);
        const u16 d1_4 = got_3.d1;
        const u32 a2_5 = got_3.a2;
        return {d1_4, a2_5};
    }
    case 0x1B40U: {
        const auto got_4 = f_001B40(d0, d1, a2);
        const u16 d1_5 = got_4.d1;
        const u32 a2_6 = got_4.a2;
        return {d1_5, a2_6};
    }
    case 0x1B6AU: {
        const auto got_5 = f_001B6A(d0, d1, a2);
        const u16 d1_6 = got_5.d1;
        const u32 a2_7 = got_5.a2;
        return {d1_6, a2_7};
    }
    case 0x1CACU: {
        const auto got_6 = f_001CAC(d0, d1, a2);
        const u16 d1_7 = got_6.d1;
        const u32 a2_8 = got_6.a2;
        return {d1_7, a2_8};
    }
    case 0x1E9AU: {
        const auto got_7 = f_001E9A(d0, d1, a2);
        const u16 d1_8 = got_7.d1;
        const u32 a2_9 = got_7.a2;
        return {d1_8, a2_9};
    }
    case 0x2048U: {
        const auto got_8 = f_002048(d0, d1, a2);
        const u16 d1_9 = got_8.d1;
        const u32 a2_10 = got_8.a2;
        return {d1_9, a2_10};
    }
    case 0x86280U: {
        const u16 d1_10 = f_086280(d0, d1);
        return {d1_10, a2};
    }
    case 0x862A2U: {
        const u16 d1_11 = f_0862A2(d0, d1);
        return {d1_11, a2};
    }
    case 0x862BAU: {
        const auto got_9 = f_0862BA(d0, d1, a2);
        const u16 d1_12 = got_9.d1;
        const u32 a2_11 = got_9.a2;
        return {d1_12, a2_11};
    }
    case 0x863DCU: {
        const auto got_10 = f_0863DC(d0, d1, a2);
        const u16 d1_13 = got_10.d1;
        const u32 a2_12 = got_10.a2;
        return {d1_13, a2_12};
    }
    case 0x864EEU: {
        const auto got_11 = f_0864EE(d0, d1, a2);
        const u16 d1_14 = got_11.d1;
        const u32 a2_13 = got_11.a2;
        return {d1_14, a2_13};
    }
    case 0x86568U: {
        const auto got_12 = f_086568(d0, d1, a2);
        const u16 d1_15 = got_12.d1;
        const u32 a2_14 = got_12.a2;
        return {d1_15, a2_14};
    }
    case 0x865F4U: {
        const auto got_13 = f_0865F4(d0, d1, a2);
        const u16 d1_16 = got_13.d1;
        const u32 a2_15 = got_13.a2;
        return {d1_16, a2_15};
    }
    case 0x8693EU: {
        const auto got_14 = f_08693E(d0, d1, a2);
        const u16 d1_17 = got_14.d1;
        const u32 a2_16 = got_14.a2;
        return {d1_17, a2_16};
    }
    case 0x86968U: {
        const auto got_15 = f_086968(d0, d1, a2);
        const u16 d1_18 = got_15.d1;
        const u32 a2_17 = got_15.a2;
        return {d1_18, a2_17};
    }
    case 0x86A42U: {
        const auto got_16 = f_086A42(d0, d1, a2);
        const u16 d1_19 = got_16.d1;
        const u32 a2_18 = got_16.a2;
        return {d1_19, a2_18};
    }
    case 0x86ADAU: {
        const auto got_17 = f_086ADA(d0, d1, a2);
        const u16 d1_20 = got_17.d1;
        const u32 a2_19 = got_17.a2;
        return {d1_20, a2_19};
    }
    case 0x86BACU: {
        const auto got_18 = f_086BAC(d0, d1, a2);
        const u16 d1_21 = got_18.d1;
        const u32 a2_20 = got_18.a2;
        return {d1_21, a2_20};
    }
    default: fail();
    }
    return {};
}

// P1 0x079E9E..0x079EA5, routine
void CampaignActor::f_079E9E() {
    f_079EA6(r8(r32(0x106648U) + 9U));
}

// P1 0x079EA6..0x07A003, routine
u16 CampaignActor::f_079EA6(u8 d7) {
    const auto a2 = r32(0x106648U);
    const u32 d0 = (a2 != r32(0x106644U) ? 0xFB00U : 0xB00U) << 16;
    const u32 d0_2 = d0 | u16(((d0 & 0xFF00U) | r8(a2 + 6U)) << 5);
    const auto v = u16(((d0_2 & 0xFF00U) | u8(d0_2 + r8(a2 + 7U))) + 0x7000U);
    const u32 d0_3 = (d0_2 & 0xFFFF0000U) | v;
    const auto carry = f_07A230(v);
    u32 d0_4{};
    if (carry) {
        d0_4 = d0_3;
    } else {
        const u32 d0_5 = (((u32(v) << 16) | (d0_3 >> 16)) & 0xFFFFFF00U) | 0xF4U;
        w32(0x3C0000U, d0_5);
        const u32 v_2 = d0_5 << 16;
        d0_4 = v_2 | u16((d0_5 >> 16) + 0x20U);
    }
    auto d6 = r8(a2 + 8U);
    u32 d0_6 = d0_4;
    while (ok) {
        if (d6 <= 2U) break;
        const auto carry_2 = f_07A230(u16(d0_6));
        u32 d0_7{};
        if (carry_2) {
            d0_7 = d0_6;
        } else {
            const u32 d0_8 = (((d0_6 << 16) | (d0_6 >> 16)) & 0xFFFFFF00U) | 0xF0U;
            w32(0x3C0000U, d0_8);
            const u32 v_3 = d0_8 << 16;
            d0_7 = v_3 | u16((d0_8 >> 16) + 0x20U);
        }
        d6 = u8(d6 - 1U);
        d0_6 = d0_7;
    }
    const auto carry_3 = f_07A230(u16(d0_6));
    u8 d7_2{};
    u16 d3{};
    u32 d0_9{};
    if (carry_3) {
        d7_2 = d7;
        d3 = v;
        d0_9 = d0_6;
    } else {
        const u32 d0_10 = (((d0_6 << 16) | (d0_6 >> 16)) & 0xFFFFFF00U) | 0xF5U;
        w32(0x3C0000U, d0_10);
        const u32 v_4 = d0_10 << 16;
        d7_2 = d7;
        d3 = v;
        d0_9 = v_4 | u16((d0_10 >> 16) + 0x20U);
    }
    while (ok) {
        if (d7_2 <= 2U) break;
        const u32 d0_11 = (d0_9 & 0xFFFF0000U) | u16(d3 + 1U);
        const auto carry_4 = f_07A230(u16(d3 + 1U));
        u32 d0_12{};
        if (carry_4) {
            d0_12 = d0_11;
        } else {
            const u32 d0_13 = ((((d3 + 1U) << 16) | (d0_11 >> 16)) & 0xFFFFFF00U) | 0xF2U;
            w32(0x3C0000U, d0_13);
            const u32 v_5 = d0_13 << 16;
            d0_12 = v_5 | u16((d0_13 >> 16) + 0x20U);
        }
        auto d6_2 = r8(a2 + 8U);
        u32 d0_14 = d0_12;
        while (ok) {
            if (d6_2 <= 2U) break;
            const auto carry_5 = f_07A230(u16(d0_14));
            u32 d0_15{};
            if (carry_5) {
                d0_15 = d0_14;
            } else {
                const u32 d0_16 = (((d0_14 << 16) | (d0_14 >> 16)) & 0xFFFFFF00U) | 0x60U;
                w32(0x3C0000U, d0_16);
                const u32 v_6 = d0_16 << 16;
                d0_15 = v_6 | u16((d0_16 >> 16) + 0x20U);
            }
            d6_2 = u8(d6_2 - 1U);
            d0_14 = d0_15;
        }
        const auto carry_6 = f_07A230(u16(d0_14));
        u32 d0_17{};
        if (carry_6) {
            d0_17 = d0_14;
        } else {
            const u32 d0_18 = (((d0_14 << 16) | (d0_14 >> 16)) & 0xFFFFFF00U) | 0xF3U;
            w32(0x3C0000U, d0_18);
            const u32 v_7 = d0_18 << 16;
            d0_17 = v_7 | u16((d0_18 >> 16) + 0x20U);
        }
        d7_2 = u8(d7_2 - 1U);
        d3 = u16(d3 + 1U);
        d0_9 = d0_17;
    }
    const u32 d0_19 = (d0_9 & 0xFFFF0000U) | u16(d3 + 1U);
    const auto carry_7 = f_07A230(u16(d3 + 1U));
    u32 d0_20{};
    if (carry_7) {
        d0_20 = d0_19;
    } else {
        const u32 d0_21 = ((((d3 + 1U) << 16) | (d0_19 >> 16)) & 0xFFFFFF00U) | 0xF6U;
        w32(0x3C0000U, d0_21);
        const u32 v_8 = d0_21 << 16;
        d0_20 = v_8 | u16((d0_21 >> 16) + 0x20U);
    }
    auto d6_3 = r8(a2 + 8U);
    u32 d0_22 = d0_20;
    while (ok) {
        if (d6_3 <= 2U) break;
        const auto carry_8 = f_07A230(u16(d0_22));
        u32 d0_23{};
        if (carry_8) {
            d0_23 = d0_22;
        } else {
            const u32 d0_24 = (((d0_22 << 16) | (d0_22 >> 16)) & 0xFFFFFF00U) | 0xF1U;
            w32(0x3C0000U, d0_24);
            const u32 v_9 = d0_24 << 16;
            d0_23 = v_9 | u16((d0_24 >> 16) + 0x20U);
        }
        d6_3 = u8(d6_3 - 1U);
        d0_22 = d0_23;
    }
    if (f_07A230(u16(d0_22))) return u16(d3 + 1U + 1U);
    w32(0x3C0000U, (((d0_22 << 16) | (d0_22 >> 16)) & 0xFFFFFF00U) | 0xF7U);
    return u16(d3 + 1U + 1U);
}

// P1 0x07A150..0x07A1A1, routine
void CampaignActor::f_07A150() {
    const auto a2 = r32(0x106648U);
    const auto v = u16(r8(a2 + 6U) << 5);
    const auto v_2 = u16(((v & 0xFF00U) | u8(v + r8(a2 + 7U))) + 0x7000U);
    auto d7 = r8(a2 + 9U);
    u16 d0 = v_2;
    u16 d3 = v_2;
    while (ok) {
        if (d7 == 0U) break;
        auto d6 = r8(a2 + 8U);
        u32 d0_2 = (u32(d0) << 16) | 0xFFU;
        while (ok) {
            if (d6 == 0U) break;
            w32(0x3C0000U, d0_2);
            d6 = u8(d6 - 1U);
            d0_2 = d0_2 + 0x200000U;
        }
        d7 = u8(d7 - 1U);
        d0 = u16(d3 + 1U);
        d3 = u16(d3 + 1U);
    }
}

// P1 0x07A1B4..0x07A1E1, routine
auto CampaignActor::f_07A1B4() -> R07A1B4 {
    const auto a2 = r32(0x106648U);
    const auto d2 = u32(r8(a2 + 5U));
    const u32 d7 = d2 * 8U;
    return {u16(u8(r8(a2 + 6U) + 3U)), u16(u8(r8(a2 + 7U) + 1U + d2)), u16(d2), d7, r32(r32(a2) + 0xCU + s16(d7)), a2};
}

// P1 0x07A1E2..0x07A1FB, routine
auto CampaignActor::f_07A1E2() -> R07A1E2 {
    const auto a2 = r32(0x106648U);
    return {u16(a2 != r32(0x106644U) ? 0xF00U : 0U), a2};
}

// P1 0x07A1FC..0x07A205, routine
void CampaignActor::f_07A1FC(u8 d0) {
    w8(r32(0x106648U) + 0xBU, d0);
}

// P1 0x07A206..0x07A215, routine
u32 CampaignActor::f_07A206(u16 d0, u32 a2) {
    if (d0 != 4U) return a2;
    return f_07A3B4();
}

// P1 0x07A216..0x07A21F, routine
void CampaignActor::f_07A216(u8 d0) {
    w8(r32(0x106648U) + 0xCU, d0);
}

// P1 0x07A230..0x07A283, routine
bool CampaignActor::f_07A230(u16 d0) {
    const auto v = u16(d0 - 0x7000U);
    const auto a1 = r32(0x106644U);
    auto a0 = r32(0x106648U) - 0xEU;
    bool carry{};
    while (ok) {
        if (a1 > a0) {
            carry = false;
            break;
        }
        const auto carry_2 = u8((v >> 5) - r8(a0 + 6U)) < r8(a0 + 8U);
        if (carry_2) {
            carry = carry_2;
            break;
        }
        const auto carry_3 = u8((v & 0x1FU) - r8(a0 + 7U)) < r8(a0 + 9U);
        if (carry_3) {
            carry = carry_3;
            break;
        }
        a0 = a0 - 0xEU;
    }
    return carry;
}

// P1 0x07A284..0x07A289, routine
void CampaignActor::f_07A284(u32 a0) {
    w32(0x10664CU, a0);
}

// P1 0x07A28A..0x07A2A1, routine
void CampaignActor::f_07A28A(u8 d0, u8 d1, u32 a0) {
    w32(0x10664CU, 0x78BD2U);
    w8(0x106650U, 0U);
    w32(0x106644U, 0x106644U);
    f_07A2A2(d0, d1, a0);
}

// P1 0x07A2A2..0x07A3B3, routine
u32 CampaignActor::f_07A2A2(u8 d0, u8 d1, u32 a0) {
    const auto a2 = r32(0x106644U);
    if (a2 - 0xEU < 0x106564U) return a2 - 0xEU;
    w32(0x106644U, a2 - 0xEU);
    w8(a2 - 8U, 0xFFU);
    w8(a2 - 7U, 0xFFU);
    w8(a2 - 6U, 0U);
    w8(a2 - 5U, 0U);
    if (a2 < 0x106644U) {
        w32(0x106648U, a2);
        f_079E9E();
        draw_menu_text(r32(0x10664CU));
    }
    const auto a2_2 = r32(0x106644U);
    w32(0x106648U, a2_2);
    w32(a2_2, a0);
    w8(a2_2 + 6U, d0);
    w8(a2_2 + 7U, d1);
    w8(a2_2 + 5U, 0U);
    w8(a2_2 + 0xAU, 0U);
    w8(a2_2 + 0xBU, 3U);
    w8(a2_2 + 0xCU, 0xFFU);
    w8(a2_2 + 8U, r8(a0 + 4U));
    w8(a2_2 + 9U, r8(a0 + 5U));
    w8(a2_2 + 4U, 0U);
    const auto d0_2 = u16(menu_text_width(r32(a0)));
    auto a0_2 = r32(a0 + 0xCU);
    auto kept = u16(d0_2 + 2U);
    u32 a3 = a0 + 0xCU;
    while (ok) {
        if (a0_2 == 0xFFFFFFFFU) break;
        u16 kept_2{};
        if (a0_2 == 0U || a0_2 == 0xFFFFFFFEU) {
            kept_2 = kept;
        } else {
            const auto d0_3 = u16(menu_text_width(a0_2));
            const auto v = u16(d0_3 + 4U);
            kept_2 = v <= kept ? kept : v;
        }
        w8(a2_2 + 4U, r8(a2_2 + 4U) + 1U);
        a0_2 = r32(a3 + 8U);
        kept = kept_2;
        a3 = a3 + 8U;
    }
    if (u8(kept) > r8(a2_2 + 8U)) w8(a2_2 + 8U, kept);
    const auto v_2 = u8(r8(a2_2 + 4U) + 2U);
    if (v_2 > r8(a2_2 + 9U)) w8(a2_2 + 9U, v_2);
    w8(0x106655U, 1U);
    w8(0x106654U, 2U);
    return a2_2;
}

// P1 0x07A3B4..0x07A3C5, routine
u32 CampaignActor::f_07A3B4() {
    w8(0x106655U, 2U);
    const auto a2 = r32(0x106644U);
    w8(0x106654U, r8(a2 + 9U));
    return a2;
}

// P1 0x07A3C6..0x07A3FB, routine
auto CampaignActor::f_07A3C6(u16 d1) -> R07A3C6 {
    const auto a2 = r32(0x106648U);
    if (s8(r8(a2 + 0xAU)) >= 0) {
        const auto v_3 = u8(r8(a2 + 5U) + 1U);
        w8(a2 + 5U, v_3 < r8(a2 + 4U) ? v_3 : 0U);
        const auto got_2 = f_07A3FC(d1, a2);
        const u16 d1_3 = got_2.d1;
        const u32 a2_3 = got_2.a2;
        return {d1_3, a2_3};
    }
    const auto v = u32(r8(a2 + 5U));
    const auto v_2 = u8(v - 1U);
    w8(a2 + 5U, u8(v) >= 1U ? u32(v_2) : u32(v_2 + r8(a2 + 4U)));
    const auto got = f_07A3FC(d1, a2);
    const u16 d1_2 = got.d1;
    const u32 a2_2 = got.a2;
    return {d1_2, a2_2};
}

// P1 0x07A3FC..0x07A411, routine
auto CampaignActor::f_07A3FC(u16 d1, u32 a2) -> R07A3FC {
    const u32 a3 = f_079E7A(a2);
    if (r32(a3 + 4U) == 0U) {
        const auto got = f_07A3C6(d1);
        const u16 d1_2 = got.d1;
        const u32 a2_2 = got.a2;
        return {d1_2, a2_2};
    }
    const auto got_2 = f_079E8E(u16(0U), d1, a2, a3);
    const u16 d1_3 = got_2.d1;
    const u32 a2_3 = got_2.a2;
    return {d1_3, a2_3};
}

// P1 0x07A428..0x07A651, routine
u8 CampaignActor::f_07A428(u16 d1) {
    const u16 d1_2 = f_079E1A(d1);
    u16 d1_3 = d1_2;
    u32 a2{};
    while (ok) {
        a2 = r32(0x106644U);
        if (a2 >= 0x106644U) return u8(0xFFU);
        const auto v = u32(r8(0x106655U));
        if (u8(v) == 1U) break;
        if (u8(v) == 2U) {
            w32(0x106648U, a2);
            const auto v_2 = u8(r8(0x106654U) - 1U);
            w8(0x106654U, v_2);
            if (v_2 >= 2U) {
                const u16 d3 = f_079EA6(v_2);
                auto d7 = r8(r32(0x106648U) + 8U);
                u16 d0 = d3;
                while (ok) {
                    if (d7 == 0U) break;
                    const auto d0_2 = u16(f_078BD2(d0, u16((d1_3 & 0xFF00U) | 3U), 0x20U));
                    d7 = u8(d7 - 1U);
                    d0 = d0_2;
                }
                return u8(0U);
            }
            w8(0x106655U, 0U);
            f_07A150();
            w32(0x106644U, r32(0x106644U) + 0xEU);
            u32 a2_2 = 0x106636U;
            while (ok) {
                if (a2_2 < r32(0x106644U)) break;
                w32(0x106648U, a2_2);
                f_079E9E();
                draw_menu_text(0x7A220U);
                a2_2 = r32(0x106648U) - 0xEU;
            }
            return u8(0U);
        }
        if (u8(v) != 0U) return u8(0xFFU);
        const auto a3 = r32(r32(a2) + 6U);
        u16 d1_4{};
        if (a3 == 0U) {
            d1_4 = d1_3;
        } else {
            const u16 d1_5 = f_F7A476(d1_3, a3);
            d1_4 = d1_5;
        }
        const u32 a3_2 = f_079E7A(a2);
        const auto d0_3 = u16(r8(a2 + 0xCU));
        w8(a2 + 0xCU, 0xFFU);
        u32 a2_3{};
        u16 d1_6{};
        if (s8(d0_3) < 0) {
            a2_3 = a2;
            d1_6 = d1_4;
        } else {
            const auto got = f_079E8E(d0_3, d1_4, a2, a3_2);
            const u16 d1_7 = got.d1;
            const u32 a2_4 = got.a2;
            a2_3 = a2_4;
            d1_6 = d1_7;
        }
        const auto d0_4 = u8((r8(a2_3 + 0xBU) & 1U) == 0U ? 0U : u32(r8(0x10652EU)));
        const u8 d0_5 = (r8(a2_3 + 0xBU) & 2U) == 0U ? d0_4 : u8(d0_4 | r8(0x106534U));
        u16 d1_8{};
        if ((d0_5 & 1U) == 0U) {
            if ((d0_5 & 2U) == 0U) {
                const u32 a3_3 = f_079E7A(a2_3);
                if ((d0_5 & 0x10U) == 0U) {
                    if ((d0_5 & 0x20U) == 0U) {
                        if ((d0_5 & 4U) == 0U) {
                            if ((d0_5 & 8U) == 0U) {
                                d1_8 = d1_6;
                            } else {
                                const u16 d1_9 = f_079E8E(u16(2U), d1_6, 0U, a3_3).d1;
                                d1_8 = d1_9;
                            }
                        } else {
                            const u16 d1_10 = f_079E8E(u16(1U), d1_6, 0U, a3_3).d1;
                            d1_8 = d1_10;
                        }
                    } else {
                        const u16 d1_11 = f_079E8E(u16(4U), d1_6, 0U, a3_3).d1;
                        d1_8 = d1_11;
                    }
                } else {
                    const u16 d1_12 = f_079E8E(u16(3U), d1_6, 0U, a3_3).d1;
                    d1_8 = d1_12;
                }
            } else {
                w8(a2_3 + 0xAU, 0U);
                const u16 d1_13 = f_07A3C6(d1_6).d1;
                d1_8 = d1_13;
            }
        } else {
            w8(a2_3 + 0xAU, 0xFFU);
            const u16 d1_14 = f_07A3C6(d1_6).d1;
            d1_8 = d1_14;
        }
        if (r8(0x106655U) == 0U) {
            f_079E42();
            return u8(0U);
        }
        d1_3 = d1_8;
    }
    w32(0x106648U, a2);
    const auto v_3 = u32(r8(0x106654U));
    if (u8(v_3) < r8(a2 + 9U)) {
        f_079EA6(u8(v_3));
        w8(0x106654U, r8(0x106654U) + 1U);
        return u8(0U);
    }
    w8(0x106655U, 0U);
    f_079E9E();
    draw_menu_text(r32(0x10664CU));
    const auto a2_5 = r32(0x106648U);
    const auto a3_4 = r32(a2_5);
    if (r32(a3_4 + 0xCU) == 0xFFFFFFFFU) {
        fail("trap");
        return {};
    }
    w8(a2_5 + 5U, 0U);
    u32 a3_5 = a3_4 + 0xCU;
    while (ok) {
        if (r32(a3_5 + 4U) != 0U) break;
        const auto v_4 = u8(r8(a2_5 + 5U) + 1U);
        if (v_4 >= r8(a2_5 + 4U)) {
            fail("trap");
            return {};
        }
        w8(a2_5 + 5U, v_4);
        a3_5 = a3_5 + 8U;
    }
    f_079E8E(u16(6U), 0U, 0U, a3_5);
    return u8(0U);
}

// P1 0x0861B6..0x0861C5, routine
auto CampaignActor::f_0861B6() -> R0861B6 {
    sound(0x10E2U);
    const auto d1 = u16(sound_d1(0x10E2U));
    const u32 a2 = f_07A3B4();
    return {d1, a2};
}

// P1 0x0861C6..0x0861D7, routine
auto CampaignActor::f_0861C6(u8 d0, u8 d1, u32 a0) -> R0861C6 {
    const u32 a2 = f_07A2A2(d0, d1, a0);
    sound(0x10E3U);
    const auto d1_2 = u16(sound_d1(0x10E3U));
    return {d1_2, a2};
}

// P1 0x0861D8..0x0861F3, routine
auto CampaignActor::f_0861D8(u16 d0, u16 d1) -> R0861D8 {
    u16 d1_2{};
    if (d0 != 0U) {
        d1_2 = d1;
    } else {
        sound(0x10FCU);
        const auto d1_3 = u16(sound_d1(0x10FCU));
        d1_2 = d1_3;
    }
    return {d0, d1_2};
}

// P1 0x086246..0x08627F, routine
u16 CampaignActor::f_086246(u16 d1) {
    const auto v = u32(r8(0x10FDB6U));
    const auto d0 = u8(u8(v) == 1U || u8(v) == 3U ? 1U : 0U);
    const auto v_2 = u32(r8(0x10FDB7U));
    f_07A1FC(u8(v_2) == 1U || u8(v_2) == 3U ? u8(d0 | 2U) : d0);
    return u16((d1 & 0xFF00U) | u8(v_2));
}

// P1 0x086280..0x0862A1, routine
u16 CampaignActor::f_086280(u16 d0, u16 d1) {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    u16 d1_3{};
    if (d0_2 != 3U) {
        d1_3 = d1_2;
    } else {
        sound(0x1124U);
        const auto d1_4 = u16(sound_d1(0x1124U));
        w8(lng(0xCU) + 0x5EU, 1U);
        d1_3 = d1_4;
    }
    return d1_3;
}

// P1 0x0862A2..0x0862B9, routine
u16 CampaignActor::f_0862A2(u16 d0, u16 d1) {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 != 3U) return d1_2;
    w8(lng(0xCU) + 0x5EU, 2U);
    return d1_2;
}

// P1 0x0862BA..0x0862D3, routine
auto CampaignActor::f_0862BA(u16 d0, u16 d1, u32 a2) -> R0862BA {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 != 3U) return {d1_2, a2};
    const auto got_2 = f_0861C6(u8(7U), u8(4U), 0x86394U);
    const u16 d1_3 = got_2.d1;
    const u32 a2_2 = got_2.a2;
    return {d1_3, a2_2};
}

// P1 0x0863DC..0x086475, routine
auto CampaignActor::f_0863DC(u16 d0, u16 d1, u32 a2) -> R0863DC {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 != 1U) {
        if (d0_2 != 2U) {
            if (d0_2 != 5U) {
                const auto got_2 = f_086476(d0_2, d1_2, a2);
                const u16 d1_3 = got_2.d1;
                const u32 a2_2 = got_2.a2;
                return {d1_3, a2_2};
            }
        } else {
            sound(0x10FCU);
            const auto v = u8(r8(0x10FD88U) + 1U);
            w8(0x10FD88U, s8(v) <= 5 ? v : 1U);
        }
    } else {
        sound(0x10FCU);
        const auto v_2 = u8(r8(0x10FD88U) - 1U);
        w8(0x10FD88U, s8(v_2) >= 1 ? v_2 : 5U);
    }
    const auto got_3 = f_07A1B4();
    const u16 d0_3 = got_3.d0;
    const u16 d1_4 = got_3.d1;
    const auto got_4 = f_07A1E2();
    const u16 d1_5 = got_4.d1;
    const u32 a2_3 = got_4.a2;
    f_078C3C(u16(((d0_3 + 0xDU) << 5) + d1_4 + 0x7000U), u16((d1_5 & 0xFF00U) | 3U), 1U, 2U, 0x10FD88U);
    const auto d1_6 = u16(u16((d1_5 & 0xFF00U) | 3U));
    return {d1_6, a2_3};
}

// P1 0x086476..0x086483, routine
auto CampaignActor::f_086476(u16 d0, u16 d1, u32 a2) -> R086476 {
    if (d0 != 4U) return {d1, a2};
    const auto got = f_0861B6();
    const u16 d1_2 = got.d1;
    const u32 a2_2 = got.a2;
    return {d1_2, a2_2};
}

// P1 0x08649C..0x0864A3, routine
u16 CampaignActor::f_08649C(u16 d1) {
    return f_0864A8(d1, u8(1U));
}

// P1 0x0864A4..0x0864A7, routine
void CampaignActor::f_0864A4() {
    f_0864A8(0U, u8(0xFFU));
}

// P1 0x0864A8..0x0864C7, routine
u16 CampaignActor::f_0864A8(u16 d1, u8 d7) {
    auto d0 = u8(r8(0x10FD8BU) & 7U);
    u16 d1_2 = d1;
    u32 v{};
    u16 d1_3{};
    while (ok) {
        v = (d0 + d7) & 7U;
        const auto v_2 = r8(0x86494U + v);
        d1_3 = u16((d1_2 & 0xFF00U) | v_2);
        if (s8(v_2) >= 0) break;
        d0 = u8(v);
        d1_2 = d1_3;
    }
    w8(0x10FD8BU, v);
    return d1_3;
}

// P1 0x0864C8..0x0864ED, routine
u32 CampaignActor::f_0864C8() {
    const auto d1 = u16(r8((r8(0x10FD8BU) & 7U) + 0x86494U));
    u16 d1_2{};
    if (s8(d1) >= 0) {
        d1_2 = d1;
    } else {
        const u16 d1_3 = f_08649C(d1);
        d1_2 = d1_3;
    }
    const auto v = u16(d1_2 + d1_2);
    return r32(s16(v + v) + 0x86484U);
}

// P1 0x0864EE..0x08652D, routine
auto CampaignActor::f_0864EE(u16 d0, u16 d1, u32 a2) -> R0864EE {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    u32 a0{};
    u16 d1_4{};
    u32 a2_3{};
    if (d0_2 == 1U) {
        sound(0x10FCU);
        f_0864A4();
        a0 = f_0864C8();
        const auto got_5 = f_08652E(a0);
        d1_4 = got_5.d1;
        a2_3 = got_5.a2;
        return {d1_4, a2_3};
    }
    if (d0_2 == 2U) {
        sound(0x10FCU);
        f_08649C(0U);
        a0 = f_0864C8();
        const auto got_4 = f_08652E(a0);
        d1_4 = got_4.d1;
        a2_3 = got_4.a2;
        return {d1_4, a2_3};
    }
    if (d0_2 != 5U) {
        const auto got_2 = f_086476(d0_2, d1_2, a2);
        const u16 d1_3 = got_2.d1;
        const u32 a2_2 = got_2.a2;
        return {d1_3, a2_2};
    }
    a0 = f_0864C8();
    const auto got_3 = f_08652E(a0);
    d1_4 = got_3.d1;
    a2_3 = got_3.a2;
    return {d1_4, a2_3};
}

// P1 0x08652E..0x086553, routine
auto CampaignActor::f_08652E(u32 a0) -> R08652E {
    const auto got = f_07A1B4();
    const u16 d0 = got.d0;
    const u16 d1 = got.d1;
    const auto got_2 = f_07A1E2();
    const u16 d1_2 = got_2.d1;
    const u32 a2 = got_2.a2;
    f_078E7C(u16(((d0 + 0xDU) << 5) + d1 + 0x7000U), u16((d1_2 & 0xFF00U) | 3U), a0);
    const auto d1_3 = u16(u16((d1_2 & 0xFF00U) | 3U));
    return {d1_3, a2};
}

// P1 0x086568..0x0865F3, routine
auto CampaignActor::f_086568(u16 d0, u16 d1, u32 a2) -> R086568 {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 != 1U) {
        if (d0_2 != 2U) {
            if (d0_2 != 5U) {
                const auto got_2 = f_086476(d0_2, d1_2, a2);
                const u16 d1_3 = got_2.d1;
                const u32 a2_2 = got_2.a2;
                return {d1_3, a2_2};
            }
        } else {
            sound(0x10FCU);
            const auto v = u8(r8(0x10FD92U) + 1U);
            w8(0x10FD92U, v <= 3U ? v : 0U);
            f_00083C();
        }
    } else {
        sound(0x10FCU);
        const auto v_2 = u32(r8(0x10FD92U));
        w8(0x10FD92U, u8(v_2) >= 1U ? v_2 - 1U : 3U);
        f_00083C();
    }
    const auto d0_3 = u16(r8(0x10FD92U));
    const auto v_3 = u16(d0_3 + d0_3);
    const auto got_3 = f_08652E(r32(s16(v_3 + v_3) + 0x86558U));
    const u16 d1_4 = got_3.d1;
    const u32 a2_3 = got_3.a2;
    return {d1_4, a2_3};
}

// P1 0x0865F4..0x086607, routine
auto CampaignActor::f_0865F4(u16 d0, u16 d1, u32 a2) -> R0865F4 {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 != 3U) {
        const auto got_2 = f_086476(d0_2, d1_2, a2);
        const u16 d1_3 = got_2.d1;
        const u32 a2_2 = got_2.a2;
        return {d1_3, a2_2};
    }
    const auto got_3 = f_0861B6();
    const u16 d1_4 = got_3.d1;
    const u32 a2_3 = got_3.a2;
    return {d1_4, a2_3};
}

// P1 0x086608..0x086629, state
void CampaignActor::f_086608() {
    scene_sprites(0x866CCU);
    scene_camera(0x86730U);
    f_085F4E(u16(0xFFF8U), u16(0xFFF8U), u16(0xFFF8U), u8(8U));
    f_08662A();
}

// P1 0x08662A..0x086649, state
void CampaignActor::f_08662A() {
    f_07A28A(u8(0xCU), u8(0x14U), 0x8621EU);
    f_07A284(0x798FEU);
    set(0x8664AU);
    f_08664A(u16(0x14U));
}

// P1 0x08664A..0x08665D, state
void CampaignActor::f_08664A(u16 d1) {
    if (f_07A428(d1) == 0U) return;
    set(0x8662AU);
}

// P1 0x0868E0..0x08693D, routine
u16 CampaignActor::f_0868E0(u16 d1) {
    const auto v = u32(word(0x74U));
    word(0x74U, v - 1U);
    if (u16(v) == 1U) f_07A216(u8(3U));
    u8 d0_2{};
    u16 d1_2{};
    if (byte(0x76U) == 0U) {
        const auto v_2 = u32(r8(0x10FDB6U));
        const auto d0 = u8(u8(v_2) == 1U || u8(v_2) == 3U ? 1U : 0U);
        const auto v_3 = u32(r8(0x10FDB7U));
        d0_2 = u8(v_3) == 1U || u8(v_3) == 3U ? u8(d0 | 2U) : d0;
        d1_2 = u16((d1 & 0xFF00U) | u8(v_3));
    } else {
        const u16 d1_3 = f_0861B6().d1;
        d0_2 = u8(0U);
        d1_2 = d1_3;
    }
    f_07A1FC(d0_2);
    return d1_2;
}

// P1 0x08693E..0x086967, routine
auto CampaignActor::f_08693E(u16 d0, u16 d1, u32 a2) -> R08693E {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 == 6U) word(0x74U, 0x1EU);
    if (d0_2 != 3U) return {d1_2, a2};
    byte(0x76U) = 0xFFU;
    const auto got_2 = f_0861B6();
    const u16 d1_3 = got_2.d1;
    const u32 a2_2 = got_2.a2;
    return {d1_3, a2_2};
}

// P1 0x086968..0x086A11, routine
auto CampaignActor::f_086968(u16 d0, u16 d1, u32 a2) -> R086968 {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 == 6U) {
        word(0x74U, 0xA8CU);
        return {d1_2, a2};
    }
    if (d0_2 != 3U) return {d1_2, a2};
    w8(0x10FDC4U, 2U);
    w16(0x10FDCEU, 0x241U);
    w8(0x10FDD0U, 0U);
    w32(0x10FDC8U, 0x10C248U);
    w16(0x10FDCCU, 0x20U);
    memory_card();
    w8(0x10FDC2U, 0U);
    memory_card_error();
    if (r8(0x10FDC6U) == 0U) {
        const u16 d0_3 = f_086CF4();
        if (d0_3 == r16(0x10C266U)) {
            w8(0x10C25CU, 0xFFU);
            const auto got_2 = f_07A1B4();
            const auto d0_4 = u8(got_2.d0);
            const auto d1_3 = u8(got_2.d1);
            const auto got_3 = f_0861C6(d0_4, d1_3, 0x86A2AU);
            const u16 d1_4 = got_3.d1;
            const u32 a2_2 = got_3.a2;
            return {d1_4, a2_2};
        }
    }
    default_card_data();
    const auto got_4 = f_07A1B4();
    const auto d0_5 = u8(got_4.d0);
    const auto d1_5 = u8(got_4.d1);
    const auto got_5 = f_0861C6(d0_5, d1_5, 0x86A12U);
    const u16 d1_6 = got_5.d1;
    const u32 a2_3 = got_5.a2;
    return {d1_6, a2_3};
}

// P1 0x086A42..0x086A89, routine
auto CampaignActor::f_086A42(u16 d0, u16 d1, u32 a2) -> R086A42 {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 == 6U) word(0x74U, 0x1EU);
    if (d0_2 != 4U && d0_2 != 3U) return {d1_2, a2};
    if (r8(0x10C25DU) == 0U) {
        byte(0x76U) = 0xFFU;
        const auto got_2 = f_0861B6();
        const u16 d1_3 = got_2.d1;
        const u32 a2_2 = got_2.a2;
        return {d1_3, a2_2};
    }
    const auto got_3 = f_07A1B4();
    const auto d0_3 = u8(got_3.d0);
    const auto d1_4 = u8(got_3.d1);
    const auto got_4 = f_0861C6(d0_3, d1_4, 0x86A8AU);
    const u16 d1_5 = got_4.d1;
    const u32 a2_3 = got_4.a2;
    return {d1_5, a2_3};
}

// P1 0x086ADA..0x086B7B, routine
auto CampaignActor::f_086ADA(u16 d0, u16 d1, u32 a2) -> R086ADA {
    if (d0 == 6U) {
        word(0x74U, 0xA8CU);
        const auto v = u32(r8(0x10C25DU));
        const auto v_2 = u8((u8(v) < 6U ? v : 5U) + 2U);
        const auto a2_7 = r32(0x106648U);
        w8(a2_7 + 5U, v_2 < r8(a2_7 + 4U) ? v_2 : r8(a2_7 + 4U));
        const auto got_5 = f_07A3FC(d1, a2_7);
        const u16 d1_9 = got_5.d1;
        const u32 a2_8 = got_5.a2;
        return {d1_9, a2_8};
    }
    if (d0 == 0U) {
        const auto got_3 = f_07A1B4();
        const u16 d1_6 = got_3.d1;
        const auto d2_3 = u8(got_3.d2);
        const u32 a2_5 = got_3.a2;
        if (u8(d2_3 - 2U) <= r8(0x10C25DU)) {
            const u16 d1_7 = f_0861D8(u16(0U), d1_6).d1;
            return {d1_7, a2_5};
        }
        const auto got_4 = f_07A3C6(d1_6);
        const u16 d1_8 = got_4.d1;
        const u32 a2_6 = got_4.a2;
        return {d1_8, a2_6};
    }
    u16 d0_2{};
    u16 d1_2{};
    u32 a2_2{};
    if (d0 != 5U) {
        d0_2 = d0;
        d1_2 = d1;
        a2_2 = a2;
    } else {
        const auto got = f_07A1B4();
        const u16 d0_3 = got.d0;
        const u16 d1_3 = got.d1;
        const auto d2 = u8(got.d2);
        const u32 a0 = got.a0;
        const u32 a2_3 = got.a2;
        if (u8(d2 - 2U) > r8(0x10C25DU)) {
            const u16 d1_4 = f_078E92(u16((d0_3 << 5) + d1_3 + 0x7000U), u16(0xF30U), a0, 0x798FEU).d1;
            return {d1_4, a2_3};
        }
        d0_2 = d0_3;
        d1_2 = d1_3;
        a2_2 = a2_3;
    }
    if (d0_2 != 3U) return {d1_2, a2_2};
    const auto d2_2 = u8(f_07A1B4().d2);
    f_08F042(u16(u8(d2_2 - 2U)));
    byte(0x76U) = 0xFFU;
    const auto got_2 = f_0861B6();
    const u16 d1_5 = got_2.d1;
    const u32 a2_4 = got_2.a2;
    return {d1_5, a2_4};
}

// P1 0x086BAC..0x086C6B, routine
auto CampaignActor::f_086BAC(u16 d0, u16 d1, u32 a2) -> R086BAC {
    const auto got = f_0861D8(d0, d1);
    const u16 d0_2 = got.d0;
    const u16 d1_2 = got.d1;
    if (d0_2 == 6U) {
        word(0x74U, 0x12CU);
        const auto got_6 = f_07A3C6(d1_2);
        const u16 d1_8 = got_6.d1;
        const u32 a2_5 = got_6.a2;
        return {d1_8, a2_5};
    }
    u16 d1_3{};
    u32 a2_2{};
    if (d0_2 != 3U) {
        d1_3 = d1_2;
        a2_2 = a2;
    } else {
        w16(0x10C266U, f_086CF4());
        w8(0x10FDC4U, 4U);
        w16(0x10FDCEU, 0x241U);
        w8(0x10FDD0U, 0U);
        memory_card();
        w8(0x10FDC4U, 3U);
        w16(0x10FDCEU, 0x241U);
        w8(0x10FDD0U, 0U);
        w32(0x10FDC8U, 0x10C248U);
        w16(0x10FDCCU, 0x20U);
        memory_card();
        w8(0x10FDC2U, 0U);
        memory_card_error();
        if (r8(0x10FDC6U) != 0U) {
            const auto got_2 = f_07A1B4();
            const auto d0_3 = u8(got_2.d0);
            const auto d1_4 = u8(got_2.d1);
            const auto got_3 = f_0861C6(d0_3, d1_4, 0x86C84U);
            const u16 d1_5 = got_3.d1;
            const u32 a2_3 = got_3.a2;
            d1_3 = d1_5;
            a2_2 = a2_3;
        } else {
            const auto got_4 = f_07A1B4();
            const auto d0_4 = u8(got_4.d0);
            const auto d1_6 = u8(got_4.d1);
            const auto got_5 = f_0861C6(d0_4, d1_6, 0x86C6CU);
            const u16 d1_7 = got_5.d1;
            const u32 a2_4 = got_5.a2;
            d1_3 = d1_7;
            a2_2 = a2_4;
        }
    }
    return {d1_3, a2_2};
}

// P1 0x086C9C..0x086CC5, state
void CampaignActor::f_086C9C() {
    byte(0x76U) = 0U;
    const auto v = word(0x72U);
    f_07A28A(u8(word(0x70U)), u8(v), lng(0x6CU));
    f_07A284(0x798FEU);
    set(0x86CC6U);
    f_086CC6(v);
}

// P1 0x086CC6..0x086CDD, state
void CampaignActor::f_086CC6(u16 d1) {
    if (f_07A428(d1) == 0U) return;
    w8(lng(0xCU) + 0x5EU, 0xFFU);
}

// P1 0x086CF4..0x086D15, routine
u16 CampaignActor::f_086CF4() {
    u32 a0 = 0x10C248U;
    auto d0 = u16(0U);
    auto d7 = u16(0x1EU);
    u16 v_3{};
    while (ok) {
        const auto v = u16(d0 + s8(r8(a0)));
        const auto v_2 = u16(v + v);
        v_3 = u16((!carries<16>(v, v) ? u32(v_2) : u32(~v_2)) + 0x3C5BU);
        if (d7 == 1U) break;
        a0 = a0 + 1U;
        d0 = v_3;
        d7 = u16(d7 - 1U);
    }
    return v_3;
}

// P1 0x086D40..0x086DC1, routine
void CampaignActor::f_086D40() {
    default_card_data();
    w8(0x10FDC4U, 1U);
    w16(0x10FDCEU, 0x241U);
    memory_card();
    if (r8(0x10FDC6U) != 0U || r16(0x10FDD0U) == 0U) {
        byte(0x5EU) = 0xFFU;
        return;
    }
    scene_sprites(0x86E8CU);
    scene_camera(0x86EF0U);
    f_085F4E(u16(0xFFF8U), u16(0xFFF8U), u16(0xFFF8U), u8(4U));
    const auto a0 = u32(spawn(0x86C9CU, 0U).a0);
    w32(a0 + 0x6CU, 0x868B0U);
    w16(a0 + 0x70U, 4U);
    w16(a0 + 0x72U, 4U);
}

// P1 0x086DC2..0x086E1D, routine
void CampaignActor::f_086DC2() {
    w8(0x10FDC4U, 1U);
    w16(0x10FDCEU, 0x241U);
    memory_card();
    if (r8(0x10FDC6U) == 0x80U) {
        byte(0x5EU) = 0xFFU;
        return;
    }
    const auto a0 = u32(spawn(0x86C9CU, 0U).a0);
    w32(a0 + 0x6CU, 0x86B7CU);
    w16(a0 + 0x70U, 4U);
    w16(a0 + 0x72U, 4U);
}

// P1 0x08E9BE..0x08E9D7, state
void CampaignActor::f_08E9BE() {
    f_08ECEE();
    scene_sprites(0U);
    f_08E598();
    set(0x8E9D8U);
    f_08E9D8();
}

// P1 0x08E9D8..0x08E9ED, state
void CampaignActor::f_08E9D8() {
    if (r8(0x100088U) != 2U) {
        f_000B86(u8(1U));
        return;
    }
    w8(0x10C313U, 0xFFU);
    f_07870A(u16(0xFFFFU));
    f_2E0000(u16(0xFFFFU));
    f_001750();
    w8(0x10C312U, 0xFFU);
    f_08ECEE();
    f_08E598();
    f_002750();
    f_078B4A(u16(0x7000U), u16(0U), u16(0x28U), u16(3U), 0U);
    f_098D8E();
    f_098CD4();
    f_098C14();
    spawn(0x103CAU, 0x2CU);
    byte(0x5EU) = 0U;
    set(0x8EC64U);
    enter(0x8EC64U);
}

// P1 0x08E9EE..0x08EA0D, state
void CampaignActor::f_08E9EE() {
    f_000DAE();
    f_08ECEE();
    scene_sprites(0U);
    f_08E598();
    set(0x8EA0EU);
    f_08EA0E();
}

// P1 0x08EA0E..0x08EA39, state
void CampaignActor::f_08EA0E() {
    if (r8(0x100088U) != 2U) {
        f_000B86(u8(1U));
        return;
    }
    spawn(0x58DCEU, 0x2CU);
    set(0x8EA3AU);
    f_08EA3A();
}

// P1 0x08EA3A..0x08EA3B, state
void CampaignActor::f_08EA3A() {
}

// P1 0x08EA5C..0x08EABF, state
void CampaignActor::f_08EA5C() {
    f_08ECEE();
    if (r8(0x100088U) != 2U) f_000B86(u8(1U));
    f_000DAE();
    f_085E56(0x8EA3CU);
    scene_sprites(0U);
    f_08E598();
    f_08EAC0(u16(0x70E3U), u16(0x94DCU));
    f_08EAC0(u16(0x70EAU), u16(0xA4DCU));
    f_08EAC0(u16(0x70F1U), u16(0xB4DCU));
    f_08EAC0(u16(0x70F8U), u16(0x84DCU));
}

// P1 0x08EAC0..0x08EAEF, routine
void CampaignActor::f_08EAC0(u16 d0, u16 d1) {
    auto d7 = u16(0xFU);
    u16 d0_2 = d0;
    u16 d1_2 = d1;
    while (ok) {
        const u16 d0_3 = f_078B4A(d0_2, d1_2, u16(2U), u16(5U), 0U).d0;
        if (d7 == 1U) break;
        d7 = u16(d7 - 1U);
        d0_2 = d0_3;
        d1_2 = ((d1_2 + 1U) & 0xFU) != 0U ? u16((d1_2 & 0xFF00U) | u8(d1_2 + 1U)) : u16((d1_2 & 0xFF00U) | u8(d1_2 + 1U + 0xAU));
    }
    set(0x8EAF0U);
    f_08EAF0();
}

// P1 0x08EAF0..0x08EAF1, state
void CampaignActor::f_08EAF0() {
}

// P1 0x08EB0C..0x08EB2B, routine
void CampaignActor::f_08EB0C() {
    f_000DAE();
    f_08F042(host.initial_stage);   // 0 in the original
    f_07870A(u16(0xFFFFU));
    f_2E0000(u16(0xFFFFU));
    f_08EB2C();
}

// P1 0x08EB2C..0x08EB65, routine
void CampaignActor::f_08EB2C() {
    if (r8(0x10FD82U) != 0U) {
        f_08EB7C();
        return;
    }
    f_001746();
    f_08E598();
    f_002750();
    f_08ECEE();
    byte(0x5EU) = 0U;
    spawn(0x86608U, 0U);
    set(0x8EB66U);
    f_08EB66();
}

// P1 0x08EB66..0x08EB7B, state
void CampaignActor::f_08EB66() {
    const auto v = u32(byte(0x5EU));
    if (u8(v) == 0U) {
        const auto v_2 = u32(byte(0x70U));
        const auto v_3 = u32(r8(0x10C313U));
        byte(0x70U) = u8(v_3);
        if (u8(v_3) == 0U) return;
        if (u8(v_2) == 0U) level_label();
        if (!f_0013B2()) return;
        f_002478(u16(0x709DU), u16(3U), u16(0x737DU));
        return;
    }
    if (u8(v) != 2U) {
        f_001750();
        f_08EB7C();
        return;
    }
    w8(0x10C312U, 0U);
    f_098C24();
    f_08ECEE();
    f_08E598();
    f_002750();
    spawn(0xC537AU, 0x2CU);
    byte(0x5EU) = 0U;
    set(0x8EBF6U);
    enter(0x8EBF6U);
}

// P1 0x08EB7C..0x08EBA1, routine
void CampaignActor::f_08EB7C() {
    f_08E598();
    f_002750();
    f_08ECEE();
    f_001746();
    byte(0x5EU) = 0U;
    f_086D40();
    set(0x8EBA2U);
    enter(0x8EBA2U);
}

// P1 0x08ECEE..0x08ED2B, routine
void CampaignActor::f_08ECEE() {
    f_000DAE();
    f_085EC8();
    f_07905C();
    free_children();
    auto a0 = lng(8U);
    while (ok) {
        if (a0 == 0x1010A4U) break;
        free_object(a0);
        a0 = r32(a0 + 8U);
    }
    f_002410(a0);
}

// P1 0x08F042..0x08F04D, routine
void CampaignActor::f_08F042(u16 d0) {
    if (d0 < 0x10U) {
        f_08F04E(d0, u16(0U));
        return;
    }
    fail("trap");
}

// P1 0x08F04E..0x08F0E3, routine
void CampaignActor::f_08F04E(u16 d0, u16 d1) {
    w16(0x10C31EU, d0);
    w16(0x10C320U, d1);
    f_00171A();
    w8(0x10C324U, 0U);
    w8(0x10C325U, 0U);
    f_0CBAA6(u8(0U));
    f_0CBAA6(u8(1U));
    f_002750();
    w8(0x10C31CU, 0U);
    f_04A40E();
    f_092980();
    f_0D3E06();
    w8(0x10C322U, 0U);
    w8(0x10C323U, 0U);
    f_000DAE();
    w8(0x10C31DU, 0U);
    f_09F0B4();
    f_077B46();
    f_05D8FA();
    f_00848E();
    f_0873C8();
    f_098996();
    w8(0x10C35DU, 0U);
    w8(0x10C35EU, 0U);
    w32(0x10C314U, 0x8ED2CU);
    w32(0x10C318U, 0x8ED2CU);
}

// P1 0x08F0E4..0x08F10F, routine
u8 CampaignActor::f_08F0E4(u16 d0) {
    if (d0 >= 0x10U) {
        fail("trap");
        return {};
    }
    const auto v = u16(d0 + d0);
    auto a0 = r32(s16(v + v) + 0x8ED3CU);
    auto d1 = u8(0U);
    while (ok) {
        if (r16(a0) == 0xFFFFU) break;
        a0 = a0 + 0x16U;
        d1 = u8(d1 + 1U);
    }
    return d1;
}

// P1 0x098CD4..0x098D19, routine
void CampaignActor::f_098CD4() {
    w8(0x10C51CU, 0U);
    w8(0x10C51DU, 0U);
    w8(0x10C51EU, 0U);
    w8(0x10C520U, 0x30U);
    restart(0x1011F4U, 0x98FE6U);
    w16(0x101260U, 0U);
    restart(0x10129CU, 0x98FE6U);
    w16(0x101308U, 1U);
}

// The computed jump at P1 0x07A476, routine
u16 CampaignActor::f_F7A476(u16 d1, u32 a3) {
    switch (a3) {
    case 0x1A94U: {
        f_001A94();
        return d1;
    }
    case 0x86246U: {
        return f_086246(d1);
    }
    case 0x868E0U: {
        return f_0868E0(d1);
    }
    default: fail();
    }
    return {};
}

}  // namespace mslug2::recomp
