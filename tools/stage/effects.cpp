#include "support.h"

int stage_effects() {
    // Self-contained regression tests for 0x04A176/0x04A208, 0x042216, 0x06DEDE/0x06DFFC/0x061AA6/0x05D338,
    // grenadier weapon effect/projectile family (0x068724..0x06812E, 0x0CE446..0x0CE4C4), and debris thunks (0x0055D4..0x00597B).
    {
        auto wr16 = [](CartridgeRam& m, std::uint32_t a, std::uint16_t v) {
            const auto o = a - 0x00100000U;
            m.bytes[o] = static_cast<std::uint8_t>(v >> 8);
            m.bytes[o + 1U] = static_cast<std::uint8_t>(v);
        };
        auto wr32 = [](CartridgeRam& m, std::uint32_t a, std::uint32_t v) {
            const auto o = a - 0x00100000U;
            m.bytes[o] = static_cast<std::uint8_t>(v >> 24);
            m.bytes[o + 1U] = static_cast<std::uint8_t>(v >> 16);
            m.bytes[o + 2U] = static_cast<std::uint8_t>(v >> 8);
            m.bytes[o + 3U] = static_cast<std::uint8_t>(v);
        };
        auto rd16 = [](const CartridgeRam& m, std::uint32_t a) -> std::uint16_t {
            const auto o = a - 0x00100000U;
            return static_cast<std::uint16_t>((m.bytes[o] << 8) | m.bytes[o + 1U]);
        };
        auto rd32 = [](const CartridgeRam& m, std::uint32_t a) -> std::uint32_t {
            const auto o = a - 0x00100000U;
            return (static_cast<std::uint32_t>(m.bytes[o]) << 24) |
                   (static_cast<std::uint32_t>(m.bytes[o + 1U]) << 16) |
                   (static_cast<std::uint32_t>(m.bytes[o + 2U]) << 8) |
                   m.bytes[o + 3U];
        };
        auto put_b16 = [](std::vector<std::uint8_t>& b, std::uint32_t o, std::uint16_t v) {
            b[o] = static_cast<std::uint8_t>(v >> 8);
            b[o + 1U] = static_cast<std::uint8_t>(v);
        };
        auto put_b32 = [](std::vector<std::uint8_t>& b, std::uint32_t o, std::uint32_t v) {
            b[o] = static_cast<std::uint8_t>(v >> 24);
            b[o + 1U] = static_cast<std::uint8_t>(v >> 16);
            b[o + 2U] = static_cast<std::uint8_t>(v >> 8);
            b[o + 3U] = static_cast<std::uint8_t>(v);
        };
        std::vector<std::uint8_t> sp1(0x100000U, 0U), sp2(0x200000U, 0U);
        auto init_pool = [&](CartridgeRam& m) {
            wr32(m, 0x00105ACCU, 0x00101734U);
            wr32(m, 0x00101734U + 8U, 0x001017DCU);
            wr32(m, 0x001017DCU + 8U, 0x00101884U);
            wr16(m, 0x00105AD0U, 0x0040U);
            wr32(m, 0x001010A4U + 8U, 0x001013ECU);
            wr32(m, 0x001013ECU + 4U, 0x001010A4U);
            wr32(m, 0x001013ECU + 8U, 0x001010A4U);
            wr32(m, 0x001010A4U + 4U, 0x001013ECU);
            wr16(m, kCombatPool0BaseAddress + kCombatPoolCursorOffset, 0x0300U);
            wr16(m, kCombatPool1BaseAddress + kCombatPoolCursorOffset, 0x0300U);
            seed_p2_rng_in_work_ram(m, 0x1234U);
        };
        auto link_actor = [&](CartridgeRam& m, std::uint32_t parent, std::uint32_t a) {
            const auto next = rd32(m, parent + 8U);
            wr32(m, parent + 8U, a);
            wr32(m, a + 4U, parent);
            wr32(m, a + 8U, next);
            wr32(m, next + 4U, a);
            wr32(m, a + 0x0CU, parent);
        };
        auto hold_anim = [&](std::uint32_t off) {
            sp1[off] = 0x04U; sp1[off + 1U] = 0x40U;
            sp1[off + 8U] = 0x00U; sp1[off + 9U] = 0x04U;
            sp1[off + 10U] = 0x08U; sp1[off + 11U] = 0x00U;
            put_b32(sp1, off + 10U + 2U, off);
        };
        auto end_anim = [&](std::uint32_t off) {
            sp1[off] = 0x04U; sp1[off + 1U] = 0x40U;
            sp1[off + 8U] = 0x00U; sp1[off + 9U] = 0x02U;
            sp1[off + 10U] = 0x28U; sp1[off + 11U] = 0x00U;
        };
        // Breakable scenery (0x04A176/0x04A208).
        {
            put_b16(sp1, 0x04A6E0U, 0xFFC0U); put_b16(sp1, 0x04A6E2U, 0xFFC0U);
            put_b16(sp1, 0x04A6E4U, 0x0200U); put_b16(sp1, 0x04A6E6U, 0x0200U);
            put_b32(sp1, 0x04A700U, 0x04A722U);
            sp1[0x04A722U] = 1U; sp1[0x04A723U] = 2U; put_b16(sp1, 0x04A72CU, 0x8000U);
            auto bram = std::make_unique<CartridgeRam>();
            auto setup_sc = [&](CartridgeRam& m, std::uint32_t a, std::uint32_t h) {
                init_pool(m);
                const std::uint32_t root_ev = 0x001013ECU;
                wr32(m, root_ev + 8U, a); wr32(m, a + 4U, root_ev);
                wr32(m, a + 8U, 0x001010A4U); wr32(m, 0x001010A4U + 4U, a);
                seed_p2_rng_in_work_ram(m, 0xFFFFU);
                wr32(m, a, h); wr32(m, a + 0x28U, 0x00400000U); wr32(m, a + 0x2CU, 0x00800000U);
            };
            const std::uint32_t sc_a = 0x00101A7CU;
            setup_sc(*bram, sc_a, 0x0004A176U);
            wr16(*bram, sc_a + 0x6EU, 1U); wr16(*bram, sc_a + 0x70U, 2U);
            auto r0 = dispatch_native_actor_in_work_ram(*bram, sp1, sp2, sc_a, {});
            if (!r0.ok || rd32(*bram, sc_a) != 0x0004A1C0U || rd16(*bram, sc_a + 0x7AU) != 0U) { std::cerr << "rt 04A176\n"; return stage_failure(__FILE__, __LINE__); }
            wr32(*bram, sc_a, 0x0004A208U); wr16(*bram, sc_a + 0x6EU, 1U);
            wr16(*bram, sc_a + 0x72U, 0x000AU); wr16(*bram, sc_a + 0x74U, 0x0014U); wr16(*bram, sc_a + 0x76U, 3U);
            r0 = dispatch_native_actor_in_work_ram(*bram, sp1, sp2, sc_a, {});
            const auto pow_a = rd32(*bram, sc_a + 8U);
            if (!r0.ok || rd32(*bram, sc_a) != 0x0004A214U || rd32(*bram, pow_a) != 0x00049918U ||
                rd16(*bram, pow_a + 0x2CU) != 0x0084U || rd16(*bram, pow_a + 0x6CU) != 3U) { std::cerr << "rt 04A208 pow\n"; return stage_failure(__FILE__, __LINE__); }
            auto iram = std::make_unique<CartridgeRam>();
            setup_sc(*iram, sc_a, 0x0004A208U);
            wr16(*iram, sc_a + 0x7AU, 1U); wr16(*iram, sc_a + 0x6EU, 1U);
            wr16(*iram, sc_a + 0x72U, 5U); wr16(*iram, sc_a + 0x74U, 0x22U);
            r0 = dispatch_native_actor_in_work_ram(*iram, sp1, sp2, sc_a, {});
            const auto item_a = rd32(*iram, 0x001013ECU + 8U);
            if (!r0.ok || rd32(*iram, item_a) != 0x0005DC6EU || rd16(*iram, item_a + 0x6CU) != 5U) { std::cerr << "rt 04A208 item\n"; return stage_failure(__FILE__, __LINE__); }
        }
        // Arab soldier falling debris (0x042216 -> 0x04226E).
        {
            auto hram = std::make_unique<CartridgeRam>();
            const std::uint32_t ha = 0x00101A7CU;
            wr32(*hram, ha, 0x00042216U); wr32(*hram, ha + 0x28U, 0x00800000U); wr32(*hram, ha + 0x2CU, 0x00800000U);
            sp1[0x0435E6U] = 4U; sp1[0x0435E7U] = 0x40U; sp1[0x0435F1U] = 1U;
            put_b16(sp1, 0x042A2EU, 0xFFC0U); put_b16(sp1, 0x042A30U, 0xFFC0U);
            put_b16(sp1, 0x042A32U, 0x0200U); put_b16(sp1, 0x042A34U, 0x0200U);
            auto hr = dispatch_native_actor_in_work_ram(*hram, sp1, sp2, ha, {});
            if (!hr.ok || rd32(*hram, ha) != 0x0004226EU || rd32(*hram, ha + 0x70U) != 0xFFFF5C29U ||
                rd16(*hram, ha + 0x26U) != 0x00FCU) { std::cerr << "rt 042216\n"; return stage_failure(__FILE__, __LINE__); }
        }
        // Destructible wall stage 2 / destroy (0x06DEDE..0x06E024) & item callback 0x061AA6 & pickup 0x05D338.
        {
            auto wram = std::make_unique<CartridgeRam>();
            put_b16(sp1, 0x06DB4EU, 0xFFC0U); put_b16(sp1, 0x06DB50U, 0xFFC0U);
            put_b16(sp1, 0x06DB52U, 0x0200U); put_b16(sp1, 0x06DB54U, 0x0200U);
            sp1[0x06DBB8U] = 4U; sp1[0x06DBB9U] = 0x40U; sp1[0x06DBC3U] = 1U;
            sp1[0x06DC6EU] = 4U; sp1[0x06DC6FU] = 0x40U; sp1[0x06DC79U] = 1U;
            sp1[0x0F9718U] = 0U; sp1[0x0F9719U] = 1U; put_b16(sp1, 0x0F971AU + 8U, 3U);
            wr16(*wram, kCombatPool0BaseAddress + kCombatPoolCursorOffset, 0x0300U);
            wr16(*wram, kCombatPool1BaseAddress + kCombatPoolCursorOffset, 0x0300U);
            const std::uint32_t wa = 0x001021B4U;
            wr32(*wram, wa, 0x0006DEDEU); wr32(*wram, wa + 0x28U, 0x00800000U); wr32(*wram, wa + 0x2CU, 0x00800000U);
            wram->bytes[wa + 0x14U - 0x100000U] = 0x80U;
            auto wr = dispatch_native_actor_in_work_ram(*wram, sp1, sp2, wa, {});
            if (!wr.ok || rd32(*wram, wa) != 0x0006DF0EU || rd16(*wram, wa + 0x4EU) != 3U) { std::cerr << "rt 06DEDE\n"; return stage_failure(__FILE__, __LINE__); }
            wr32(*wram, wa, 0x0006DFFCU);
            wr = dispatch_native_actor_in_work_ram(*wram, sp1, sp2, wa, {});
            if (!wr.ok || rd32(*wram, wa) != 0x0006E024U) { std::cerr << "rt 06DFFC\n"; return stage_failure(__FILE__, __LINE__); }

            auto iram = std::make_unique<CartridgeRam>();
            const std::uint32_t ia = 0x00101E6CU;
            wr32(*iram, ia, 0x0005DDB4U); wr32(*iram, ia + 0x80U, 0x0005F6EAU);
            wr16(*iram, ia + 0x6CU, 0x36U); wr16(*iram, ia + 0x6EU, 0x10U);
            wr32(*iram, ia + 0x20U, 0x00061B8AU); wr16(*iram, ia + 0x26U, 0x0100U);
            wr32(*iram, ia + 0x28U, 0x00800000U); wr32(*iram, ia + 0x2CU, 0x00800000U);
            iram->bytes[ia + 0x13U - 0x100000U] = 0x40U; iram->bytes[ia + 0x8AU - 0x100000U] = 0xFFU;
            put_b32(sp1, 0x05F6EAU + 0x14U, 0x0005D51EU);
            sp1[0x061B8AU] = 0x14U; sp1[0x061B8BU] = 0x06U; put_b32(sp1, 0x061B8CU, 0x00061AA6U);
            sp1[0x061B90U] = 0x04U; sp1[0x061B91U] = 0x40U; sp1[0x061B99U] = 1U;
            put_b16(sp1, 0x05EFFEU, 0xFFC0U); put_b16(sp1, 0x05F000U, 0xFFC0U);
            put_b16(sp1, 0x05F002U, 0x0200U); put_b16(sp1, 0x05F004U, 0x0200U);
            auto ir = dispatch_native_actor_in_work_ram(*iram, sp1, sp2, ia, {});
            if (!ir.ok) { std::cerr << "rt 061AA6\n"; return stage_failure(__FILE__, __LINE__); }

            auto pram = std::make_unique<CartridgeRam>();
            init_pool(*pram);
            wr32(*pram, ia + 0x80U, 0x0005F6EAU); wr16(*pram, 0x00105C92U, 0x1234U);
            if (!run_item_pickup_callback_in_work_ram(*pram, sp1, ia, 0x0005D338U, 0U, 0U) ||
                pram->bytes[0x5C98U] != 0xFFU || rd16(*pram, 0x00105C92U) != 0U) { std::cerr << "rt 05D338\n"; return stage_failure(__FILE__, __LINE__); }
        }
        // Grenadier charge (0x068724 -> 0x06877C), muzzle flash (0x068578 -> 0x0685C4),
        // callbacks (0x066406/0x066508/0x067FCC), rocket (0x068096 -> 0x06812E -> 0x00507E), smoke (0x0CE446).
        {
            auto gm = std::make_unique<CartridgeRam>();
            init_pool(*gm);
            const std::uint32_t par = 0x001025A4U, chg = 0x00103564U;
            link_actor(*gm, 0x001013ECU, par);
            link_actor(*gm, par, chg);
            wr32(*gm, par, 0x00067A28U);
            wr32(*gm, chg, 0x00068724U);
            gm->bytes[chg + 0x86U - 0x100000U] = 0xFFU;
            wr16(*gm, chg + 0x7EU, 1U);
            wr16(*gm, chg + 0x80U, 0U);
            put_b32(sp1, 0x0685DCU + 4U, 0x068628U);
            hold_anim(0x068628U);
            auto gr = run_attached_part_actor_in_work_ram(*gm, sp1, sp2, chg, 0U);
            if (!gr.ok || !gr.despawned || rd32(*gm, chg) != 0x0000214AU) { std::cerr << "rt 068724 timer\n"; return stage_failure(__FILE__, __LINE__); }

            gm = std::make_unique<CartridgeRam>();
            init_pool(*gm);
            link_actor(*gm, 0x001013ECU, par);
            link_actor(*gm, par, chg);
            wr32(*gm, par, 0x0000214AU);
            wr32(*gm, chg, 0x0006877CU);
            wr16(*gm, chg + 0x80U, 5U);
            gr = run_attached_part_actor_in_work_ram(*gm, sp1, sp2, chg, 0U);
            if (!gr.ok || !gr.despawned || rd32(*gm, chg) != 0x0000214AU) { std::cerr << "rt 06877C parent\n"; return stage_failure(__FILE__, __LINE__); }

            auto fm = std::make_unique<CartridgeRam>();
            init_pool(*fm);
            const std::uint32_t fl = 0x001025A4U;
            link_actor(*fm, 0x001013ECU, fl);
            wr32(*fm, fl, 0x00068578U);
            fm->bytes[fl + 0x86U - 0x100000U] = 0U;
            end_anim(0x0684D6U);
            auto fr = run_attached_part_actor_in_work_ram(*fm, sp1, sp2, fl, 0U);
            if (!fr.ok || fr.despawned || rd32(*fm, fl) != 0x000685C4U) { std::cerr << "rt 068578\n"; return stage_failure(__FILE__, __LINE__); }
            fr = run_attached_part_actor_in_work_ram(*fm, sp1, sp2, fl, 0U);
            if (!fr.ok || !fr.despawned) { std::cerr << "rt 0685C4\n"; return stage_failure(__FILE__, __LINE__); }

            fm = std::make_unique<CartridgeRam>();
            init_pool(*fm);
            link_actor(*fm, 0x001013ECU, par);
            fm->bytes[par + 0x13U - 0x100000U] = 0x01U;
            fm->bytes[par + 0x86U - 0x100000U] = 0xFFU;
            wr16(*fm, par + 0x7EU, 2U);
            put_b16(sp1, 0x066BE6U + 8U, 0x000AU);
            put_b16(sp1, 0x066BE6U + 10U, 0x0012U);
            auto run_cb = [&](std::uint32_t cb) {
                const std::uint32_t scr = 0x066358U;
                sp1[scr] = 0x14U; sp1[scr + 1U] = 0x06U; put_b32(sp1, scr + 2U, cb);
                hold_anim(scr + 6U);
                wr32(*fm, par + 0x20U, scr);
                wr16(*fm, par + 0x24U, 0U);
                wr16(*fm, par + 0x26U, 0x0100U);
                return tick_actor_animation_in_work_ram(*fm, sp1, sp2, par, 0U).ok;
            };
            if (!run_cb(0x00066406U) || !run_cb(0x00066508U) || !run_cb(0x00067FCCU)) {
                std::cerr << "rt 066406/066508/067FCC\n"; return stage_failure(__FILE__, __LINE__);
            }
            const auto rk0 = rd32(*fm, 0x001013ECU + 8U);
            if (rd32(*fm, rk0) != 0x00068096U || rd16(*fm, rk0 + 0x6CU) != 2U ||
                fm->bytes[rk0 + 0x74U - 0x100000U] != 0xFFU ||
                (fm->bytes[rk0 + 0x13U - 0x100000U] & 1U) != 1U) {
                std::cerr << "rt 067FCC child\n"; return stage_failure(__FILE__, __LINE__);
            }

            auto rm = std::make_unique<CartridgeRam>();
            init_pool(*rm);
            const std::uint32_t rk = 0x001025A4U;
            link_actor(*rm, 0x001013ECU, rk);
            wr32(*rm, rk, 0x00068096U);
            wr32(*rm, rk + 0x28U, 0x00800000U); wr32(*rm, rk + 0x2CU, 0x00800000U);
            rm->bytes[rk + 0x74U - 0x100000U] = 0U;
            sp1[0x0F7DBEU] = 0U; sp1[0x0F7DBFU] = 1U; put_b16(sp1, 0x0F7DC0U + 8U, 2U);
            sp1[0x065B10U] = 1U; sp1[0x065B11U] = 2U; put_b16(sp1, 0x065B1AU, 0x8000U);
            put_b16(sp1, 0x065B2CU, 0xFFC0U); put_b16(sp1, 0x065B2EU, 0xFFC0U);
            put_b16(sp1, 0x065B30U, 0x0200U); put_b16(sp1, 0x065B32U, 0x0200U);
            hold_anim(0x0669E0U);
            hold_anim(0x0B8E44U);
            hold_anim(0x0067F0U);
            put_b16(sp1, 0x0065B8U, 0xFFC0U); put_b16(sp1, 0x0065BAU, 0xFFC0U);
            put_b16(sp1, 0x0065BCU, 0x0200U); put_b16(sp1, 0x0065BEU, 0x0200U);
            for (std::uint32_t k = 0U; k < 64U; ++k) put_b32(sp1, 0x06831EU + k * 4U, 0x06821EU);
            put_b16(sp1, 0x06821EU, 0xFFFFU);
            auto rr = dispatch_native_actor_in_work_ram(*rm, sp1, sp2, rk, {});
            const auto smoke = rd32(*rm, 0x001013ECU + 8U);
            if (!rr.ok || rd32(*rm, rk) != 0x0006812EU || rd32(*rm, rk + 0x34U) != 0xFFFFB000U ||
                rd32(*rm, smoke) != 0x000CE446U) {
                std::cerr << "rt 068096 flight\n"; return stage_failure(__FILE__, __LINE__);
            }
            auto sr = dispatch_native_actor_in_work_ram(*rm, sp1, sp2, smoke, {});
            if (!sr.ok || rd32(*rm, smoke) != 0x000CE49EU || rd16(*rm, smoke + 0x64U) != 0xE0EDU) {
                std::cerr << "rt 0CE446\n"; return stage_failure(__FILE__, __LINE__);
            }
            rm->bytes[rk + 0x14U - 0x100000U] |= 0x80U;
            rr = dispatch_native_actor_in_work_ram(*rm, sp1, sp2, rk, {});
            if (!rr.ok || rd32(*rm, rk) != 0x0000535EU) {
                std::cerr << "rt 06812E burst\n"; return stage_failure(__FILE__, __LINE__);
            }
        }
        // Debris variant thunks (P1 0x0055D4..0x00597B, including 0x0056AC).
        {
            if (!is_native_actor_handler(0x000056ACU) || !is_native_actor_handler(0x000055D4U) ||
                !is_native_actor_handler(0x0000582CU) || !is_native_actor_handler(0x00005910U) ||
                is_native_actor_handler(0x000055D6U)) {
                std::cerr << "rt 0056AC is_native\n"; return stage_failure(__FILE__, __LINE__);
            }
            auto dm = std::make_unique<CartridgeRam>();
            init_pool(*dm);
            const std::uint32_t db = 0x00103024U;
            link_actor(*dm, 0x001013ECU, db);
            wr32(*dm, db, 0x000056ACU);
            wr32(*dm, db + 0x28U, 0x00800000U); wr32(*dm, db + 0x2CU, 0x00800000U);
            put_b32(sp1, 0x006694U + 0x48U, 0x0065B8U);
            put_b32(sp1, 0x006620U + 0x48U, 0x0067F0U);
            hold_anim(0x0067F0U);
            put_b16(sp1, 0x0065B8U, 0xFFC0U); put_b16(sp1, 0x0065BAU, 0xFFC0U);
            put_b16(sp1, 0x0065BCU, 0x0200U); put_b16(sp1, 0x0065BEU, 0x0200U);
            auto dr = run_debris_actor_in_work_ram(*dm, sp1, sp2, db, 0U);
            if (!dr.ok || dm->bytes[db + 0x8FU - 0x100000U] != 0x48U || rd32(*dm, db) != 0x00005A48U) {
                std::cerr << "rt 0056AC dispatch\n"; return stage_failure(__FILE__, __LINE__);
            }
        }
        // Fio's dropped glasses (P1 0x0961E2..0x096277): velocity and spin easing, then blink and despawn by loop count.
        {
            auto gm = std::make_unique<CartridgeRam>();
            const std::uint32_t gl = 0x001025A4U;
            const auto at = [&](std::uint32_t offset) -> std::uint8_t& { return gm->bytes[gl + offset - 0x100000U]; };
            const auto setup = [&](std::uint16_t loops, std::uint8_t flags, std::uint32_t y) {
                *gm = CartridgeRam{};
                init_pool(*gm);
                link_actor(*gm, 0x001013ECU, gl);
                wr32(*gm, gl, 0x000961E2U);
                wr32(*gm, gl + 0x28U, 0x00800000U); wr32(*gm, gl + 0x2CU, y);
                wr32(*gm, gl + 0x20U, 0U);   // no script: every frame ends one
                wr16(*gm, gl + 0x7EU, loops);
                at(0x13U) = flags;
            };
            setup(0U, 0U, 0x01800000U);
            wr32(*gm, gl + 0x30U, 0x00100000U);
            auto gr = run_attached_part_actor_in_work_ram(*gm, sp1, sp2, gl, 0U);
            if (!gr.ok || gr.despawned || rd32(*gm, gl + 0x30U) != 0x000F0000U || rd32(*gm, gl + 0x34U) != 0x00018000U ||
                rd16(*gm, gl + 0x26U) != 0x0010U || rd16(*gm, gl + 0x7EU) != 1U || (at(0x14U) & 0x08U) != 0U) {
                std::cerr << "rt 0961E2 flight\n"; return stage_failure(__FILE__, __LINE__);
            }
            setup(0x000EU, 0U, 0x01800000U);
            gr = run_attached_part_actor_in_work_ram(*gm, sp1, sp2, gl, 0U);
            if (!gr.ok || gr.despawned || (at(0x14U) & 0x08U) == 0U) { std::cerr << "rt 0961E2 blink\n"; return stage_failure(__FILE__, __LINE__); }
            setup(0x001DU, 0U, 0x01800000U);
            gr = run_attached_part_actor_in_work_ram(*gm, sp1, sp2, gl, 0U);
            if (!gr.ok || !gr.despawned) { std::cerr << "rt 0961E2 expiry\n"; return stage_failure(__FILE__, __LINE__); }
            setup(0U, 0U, 0x00800000U);
            gr = run_attached_part_actor_in_work_ram(*gm, sp1, sp2, gl, 0U);
            if (!gr.ok || !gr.despawned) { std::cerr << "rt 0961E2 below\n"; return stage_failure(__FILE__, __LINE__); }
        }
        // The rebel's mine in a session (P1 0x076110..0x076189): set-up and first tick in one frame, fuse per script end.
        {
            auto mm = std::make_unique<CartridgeRam>();
            init_pool(*mm);
            const std::uint32_t mine = 0x001025A4U;
            link_actor(*mm, 0x001013ECU, mine);
            wr32(*mm, mine, kLandmineArmedInitHandler);
            wr32(*mm, mine + 0x28U, 0x00800000U); wr32(*mm, mine + 0x2CU, 0x01000000U);
            wr32(*mm, mine + 0x30U, 0x00012345U);
            put_b16(sp1, 0x075E2AU, 0xFF00U); put_b16(sp1, 0x075E2CU, 0xFF00U);
            put_b16(sp1, 0x075E2EU, 0x0400U); put_b16(sp1, 0x075E30U, 0x0400U);
            sp1[0x075AFCU] = 0x28U;   // the script ends at once
            auto mr = run_attached_part_actor_in_work_ram(*mm, sp1, sp2, mine, 0U);
            if (!mr.ok || mr.despawned || rd32(*mm, mine) != kLandmineArmedTickHandler || rd32(*mm, mine + 0x30U) != 0U ||
                rd32(*mm, mine + 0x34U) != 0xFFFFA000U || rd16(*mm, mine + 0x6CU) != kLandmineArmedFuseCount - 1U) {
                std::cerr << "rt 076110\n"; return stage_failure(__FILE__, __LINE__);
            }
            wr16(*mm, mine + 0x6CU, 0U);
            mr = run_attached_part_actor_in_work_ram(*mm, sp1, sp2, mine, 0U);
            if (!mr.ok || rd32(*mm, mine) != kLandminePreblastInitHandler) { std::cerr << "rt 076144\n"; return stage_failure(__FILE__, __LINE__); }
        }
        // High-score name entry (P1 0x0CC210..0x0CC691), default table (0x0CBC3E) and insert (0x0CBD98).
        {
            auto nm = std::make_unique<CartridgeRam>();
            const std::uint32_t entry = 0x001025A4U, hud = 0x001013ECU, record = 0x0010E86EU;
            const auto text = [&](std::size_t at, std::string_view chars) { std::copy(chars.begin(), chars.end(), sp1.begin() + static_cast<std::ptrdiff_t>(at)); };
            for (std::uint32_t row = 0U; row < 10U; ++row) {
                put_b32(sp1, 0x0CBAE8U + row * 10U, (10U - row) * 0x1000U);
                text(0x0CBAECU + row * 10U, "ABC");
                put_b32(sp1, 0x0CBB56U + row * 4U, 0x000CBB82U + row * 4U);
                text(0x0CBB82U + row * 4U, "1ST.");
            }
            text(0x0CC692U, std::string_view(" ABCDEFGHIJKLMNOPQRSTUVWXYZ.?!&\x7f\0\0A  \0SNK\0\x15\0", 44U));
            put_b32(sp1, 0x0CC6BEU, 0x000CC6E2U); put_b32(sp1, 0x0CC6C2U, 0U);
            text(0x0CC6E2U, "BBC");
            const auto name = [&] { return std::string(nm->bytes.begin() + 0xE872, nm->bytes.begin() + 0xE875); };
            const auto setup = [&](std::uint32_t handler) {
                *nm = CartridgeRam{};
                init_pool(*nm);
                link_actor(*nm, hud, entry);
                if (!load_default_high_scores_in_work_ram(*nm, sp1)) return false;
                wr32(*nm, entry, handler); wr16(*nm, entry + 0x6EU, 0x7083U); wr32(*nm, entry + 0x70U, record + 4U);
                wr32(*nm, record, 0x7000U);   // ties with the fourth row
                nm->bytes[0xC313U] = 0xFFU;
                return true;
            };
            NativeActorDispatchResult nr{};
            const auto frame = [&](std::uint8_t pressed, std::uint8_t repeated) {
                nm->bytes[0x651FU] = pressed; nm->bytes[0x6520U] = repeated;
                nr = dispatch_native_actor_in_work_ram(*nm, sp1, sp2, entry, NativeActorHost{});
                return nr.known && nr.ok;
            };
            if (!setup(0x000CC218U) || rd32(*nm, 0x0010F00AU) != 0xA000U || rd32(*nm, 0x0010F064U) != 0x1000U ||
                !frame(0U, 0U) || rd32(*nm, entry) != 0x000CC27AU || name() != "A  " || nm->bytes[0xE86CU] != 0xFFU ||
                rd16(*nm, 0x00106542U) != 0x2004U || rd16(*nm, entry + 0x7EU) != 0x0257U || nr.lspc_writes.empty() ||
                nr.lspc_writes[0] != LspcRegisterWrite{0x003C0000U, 0x7083U}) {
                std::cerr << "rt 0CC218\n"; return stage_failure(__FILE__, __LINE__);
            }
            // Right to B, A copies it to the next letter, left twice wraps through the space to END, right wraps back.
            if (!frame(0U, 0x08U) || name() != "B  " || !frame(0x10U, 0U) || name() != "BB " || rd16(*nm, entry + 0x76U) != 1U ||
                !frame(0U, 0x04U) || !frame(0U, 0x04U) || name() != "B  " || !frame(0U, 0x04U) || rd16(*nm, entry + 0x78U) != 0x1FU ||
                !frame(0U, 0x08U) || name() != "B  " || !frame(0x20U, 0U) || rd16(*nm, entry + 0x76U) != 0U || name() != "B  ") {
                std::cerr << "rt 0CC570\n"; return stage_failure(__FILE__, __LINE__);
            }
            // B B C is on the list of refused names; the fourth A confirms. The finished name then closes in 59
            // frames: the timer of 59 drops twice in the frame that enters 0x0CC47C, and the end needs one below zero.
            if (!frame(0x10U, 0U) || !frame(0x10U, 0U) || !frame(0U, 0x08U) || name() != "BBC" || !frame(0x10U, 0U) ||
                rd16(*nm, entry + 0x76U) != 3U || !frame(0x10U, 0U) || name() != "SNK" || rd32(*nm, entry) != 0x000CC432U ||
                rd16(*nm, entry + 0x7CU) != 0x003BU) {
                std::cerr << "rt 0CC3D0\n"; return stage_failure(__FILE__, __LINE__);
            }
            unsigned closing = 0U;
            while (nm->bytes[hud + 0x5EU - 0x100000U] == 0U && closing < 100U) {
                if (!frame(0U, 0U)) return stage_failure(__FILE__, __LINE__);
                ++closing;
            }
            if (closing != 59U || nm->bytes[hud + 0x5EU - 0x100000U] != 0xFFU || nm->bytes[0xE86CU] != 0U) {
                std::cerr << "rt 0CC47C " << closing << "\n"; return stage_failure(__FILE__, __LINE__);
            }
            // No input for 300 frames ends it too, and the END glyph takes back the letter it was chosen on.
            if (!setup(0x000CC218U) || !frame(0U, 0U)) return stage_failure(__FILE__, __LINE__);
            wr16(*nm, entry + 0x80U, 1U);
            if (!frame(0U, 0U) || rd32(*nm, entry) != 0x000CC432U || name() != "A  ") { std::cerr << "rt 0CC2F0\n"; return stage_failure(__FILE__, __LINE__); }
            if (!setup(0x000CC218U) || !frame(0U, 0x04U) || !frame(0U, 0x04U) || !frame(0x10U, 0U) || name() != "   ") {
                std::cerr << "rt 0CC4CC\n"; return stage_failure(__FILE__, __LINE__);
            }
            // The HUD puts the record above the row it ties with and does not wait before it moves on.
            if (!setup(0x000CC218U)) return stage_failure(__FILE__, __LINE__);
            wr32(*nm, hud, 0x00099704U); nm->bytes[hud + 0x5EU - 0x100000U] = 0xFFU;
            std::copy_n("NEW", 3U, nm->bytes.begin() + 0xE872);
            const auto hr = run_player_hud_actor_in_work_ram(*nm, sp1, hud, sp2);
            if (!hr.ok || rd32(*nm, hud) != 0x00099746U || rd16(*nm, hud + 0x7EU) != 0x001EU ||
                rd32(*nm, 0x0010F00AU + 20U) != 0x8000U || rd32(*nm, 0x0010F00AU + 30U) != 0x7000U ||
                nm->bytes[0xF00AU + 34U] != 'N' || rd32(*nm, 0x0010F00AU + 40U) != 0x7000U || nm->bytes[0xF00AU + 44U] != 'A' ||
                rd32(*nm, 0x0010F00AU + 90U) != 0x2000U) {
                std::cerr << "rt 0CBD98\n"; return stage_failure(__FILE__, __LINE__);
            }
            // A third player is a trap in the original: declined, with nothing written.
            if (!setup(0x000CC27AU)) return stage_failure(__FILE__, __LINE__);
            wr16(*nm, entry + 0x6CU, 2U);
            const auto before = std::make_unique<CartridgeRam>(*nm);
            nr = dispatch_native_actor_in_work_ram(*nm, sp1, sp2, entry, NativeActorHost{});
            if (!nr.known || nr.ok || nm->bytes != before->bytes) { std::cerr << "rt 0CC654\n"; return stage_failure(__FILE__, __LINE__); }
        }
        // The director hands the machine back to the system ROM (`jmp $C00444`) once the last score scene has ended.
        {
            auto dm = std::make_unique<CartridgeRam>();
            const std::uint32_t director = 0x0010114CU;
            for (const std::uint32_t handler : {0x0008E94AU, 0x0008ECE0U}) {
                *dm = CartridgeRam{};
                init_pool(*dm);
                dm->bytes[0xFD82U] = 0x80U;
                wr32(*dm, director, handler);
                auto dr = dispatch_native_actor_in_work_ram(*dm, sp1, sp2, director, NativeActorHost{});
                if (!dr.known || !dr.ok || dr.system_return || rd32(*dm, director) != handler) { std::cerr << "rt C00444 wait\n"; return stage_failure(__FILE__, __LINE__); }
                dm->bytes[director + 0x5EU - 0x100000U] = 0xFFU;
                dr = dispatch_native_actor_in_work_ram(*dm, sp1, sp2, director, NativeActorHost{});
                if (!dr.known || !dr.ok || !dr.system_return) { std::cerr << "rt C00444\n"; return stage_failure(__FILE__, __LINE__); }
            }
            // When the title logo has ended (0x08E818) the demo set-up 0x08E836 waits for the next frame.
            *dm = CartridgeRam{};
            init_pool(*dm);
            wr32(*dm, director, 0x0008E810U);
            dm->bytes[director + 0x6EU - 0x100000U] = 1U;   // between two prompt draws
            dm->bytes[director + 0x5EU - 0x100000U] = 0xFFU;
            dm->bytes[0xC312U] = 0x55U;
            const auto demo = dispatch_native_actor_in_work_ram(*dm, sp1, sp2, director, NativeActorHost{});
            if (!demo.known || !demo.ok || rd32(*dm, director) != 0x0008E836U || dm->bytes[0xC312U] != 0x55U) {
                std::cerr << "rt 08E818\n"; return stage_failure(__FILE__, __LINE__);
            }
        }
        // Breakable prop (P1 0x0658D8..0x06597B): destroyed, it frees its terrain slot and
        // throws sixteen debris, a blast and two pieces (0x0659F2).
        {
            auto pm = std::make_unique<CartridgeRam>();
            init_pool(*pm);
            const std::uint32_t prop = 0x001025A4U;
            link_actor(*pm, 0x001013ECU, prop);
            for (std::uint32_t free = 0x00101734U; free < prop - 0xA8U; free += 0xA8U) wr32(*pm, free + 8U, free + 0xA8U);   // 22 slots
            put_b16(sp1, 0x06521AU, 0xFFC0U); put_b16(sp1, 0x06521CU, 0xFFF0U);
            put_b16(sp1, 0x06521EU, 0x0080U); put_b16(sp1, 0x065220U, 0x0050U);
            wr32(*pm, prop, 0x00065864U);
            wr32(*pm, prop + 0x28U, 0x00800000U); wr32(*pm, prop + 0x2CU, 0x01000000U);
            pm->bytes[prop + 0x14U - 0x100000U] = 0x80U;
            pm->bytes[prop + 0x68U - 0x100000U] = 2U;
            const std::uint32_t slot = kDynamicTerrainSlotBaseAddress + 2U * kDynamicTerrainSlotStride;
            wr32(*pm, slot + 0x26U, 0x0006513CU);
            wr32(*pm, slot, 0x00770000U);
            const auto result = dispatch_native_actor_in_work_ram(*pm, sp1, sp2, prop, NativeActorHost{});
            if (!result.known || !result.ok || rd32(*pm, slot + 0x26U) != 0U || rd16(*pm, slot + 0x2AU) != 2U ||
                rd32(*pm, slot + 0x14U) != 0x00770000U) {
                std::cerr << "rt 0658D8\n"; return stage_failure(__FILE__, __LINE__);
            }
            unsigned debris = 0U, blasts = 0U;
            std::array<std::uint32_t, 2> pieces{};
            std::size_t found = 0U;
            for (std::uint32_t a = 0x00101494U; a < 0x00105A00U; a += 0xA8U) {
                const auto handler = rd32(*pm, a);
                debris += handler == 0x00005AA4U;
                blasts += handler == 0x000D04F0U;
                if (handler == 0x000659F2U && found < 2U) pieces[found++] = a;
            }
            if (debris != 16U || blasts != 1U || found != 2U || rd32(*pm, pieces[0] + 0x34U) + rd32(*pm, pieces[1] + 0x34U) != 0x0006C000U) {
                std::cerr << "rt 0658D8 children " << debris << ' ' << blasts << ' ' << found << '\n';
                return stage_failure(__FILE__, __LINE__);
            }
        }
        // Rebel, crowded: hopping off keeps the run speed as air speed (0x08DA0C) and eases into the fall (0x08CABA).
        {
            auto rm = std::make_unique<CartridgeRam>();
            const std::uint32_t rb = 0x001025A4U;
            const auto setup = [&](std::uint32_t handler) {
                *rm = CartridgeRam{};
                init_pool(*rm);
                link_actor(*rm, 0x001013ECU, rb);
                seed_p2_rng_in_work_ram(*rm, 0xFFFFU);
                wr32(*rm, rb, handler);
                wr32(*rm, rb + 0x28U, 0x00800000U); wr32(*rm, rb + 0x2CU, 0x01800000U);
                wr32(*rm, rb + 0x3CU, 0x00800000U); wr32(*rm, rb + 0x40U, 0x01800000U);
                wr16(*rm, rb + 0x1CU, 0xFFFFU);   // unscaled
            };
            put_b16(sp1, 0x08E170U, 0xFF00U); put_b16(sp1, 0x08E172U, 0xFF00U);
            put_b16(sp1, 0x08E174U, 0x0400U); put_b16(sp1, 0x08E176U, 0x0400U);
            put_b16(sp1, 0x08E178U, 0xFF00U); put_b16(sp1, 0x08E17AU, 0xFF00U);
            put_b16(sp1, 0x08E17CU, 0x0400U); put_b16(sp1, 0x08E17EU, 0x0400U);
            sp1[0x0F98E8U] = 0U; sp1[0x0F98E9U] = 1U;   // the sense threshold 0x0F98E8: one row of zeros
            for (const std::uint32_t script : {0x073E76U, 0x074984U}) hold_anim(script);
            setup(0x0008DA0CU);
            wr32(*rm, rb + 0x60U, 0x00020000U);
            auto rr = run_attached_part_actor_in_work_ram(*rm, sp1, sp2, rb, 0U);
            if (!rr.ok || rr.despawned || rd32(*rm, rb) != 0x0008DA30U || rd32(*rm, rb + 0x60U) != 0U ||
                rd32(*rm, rb + 0x30U) != 0x0001F000U || rd32(*rm, rb + 0x34U) != 0xFFFF8000U) {
                std::cerr << "rt 08DA0C\n"; return stage_failure(__FILE__, __LINE__);
            }
            // The retreat's air state and its tail 0x08E4C2: no player on screen leaves only the camera probe's defaults.
            setup(0x0008E412U);
            wr32(*rm, rb + 0x82U, 0x00800000U);
            wr32(*rm, rb + 0x86U, 0x00000040U);
            rr = run_attached_part_actor_in_work_ram(*rm, sp1, sp2, rb, 0U);
            const auto swing = rd32(*rm, rb + 0x86U);
            if (!rr.ok || rr.despawned || rd32(*rm, rb) != 0x0008E442U || rd32(*rm, rb + 0x60U) != 0xFFFE0000U ||
                rd16(*rm, rb + 0x8AU) != 0x0077U || rd32(*rm, rb + 0x82U) != 0x00800000U + swing) {
                std::cerr << "rt 08E412\n"; return stage_failure(__FILE__, __LINE__);
            }
            // The wave (2 * -0x77) only reaches the low word of the damping 0x40 >> 6 = 1: add.w gives 0x0000FF13.
            const auto players = probe_stage_camera_players(*rm);
            const auto pull = [](std::uint16_t x) { return static_cast<std::int16_t>(static_cast<std::uint16_t>(x - 0x0080U + 0x8000U)) * 256; };
            const auto push = (pull(players.d2) + pull(players.d0)) >> 6;
            if (swing != static_cast<std::uint32_t>(push - 0xFF13 + 0x40)) { std::cerr << "rt 08E4C2\n"; return stage_failure(__FILE__, __LINE__); }
            // Outside the box 0x08E178 the retreat ends.
            setup(0x0008E442U);
            wr32(*rm, rb + 0x20U, 0x00074984U);
            wr32(*rm, rb + 0x28U, 0x08000000U); wr32(*rm, rb + 0x3CU, 0x08000000U);
            rr = run_attached_part_actor_in_work_ram(*rm, sp1, sp2, rb, 0U);
            if (!rr.ok || !rr.despawned) { std::cerr << "rt 08E178\n"; return stage_failure(__FILE__, __LINE__); }
        }
    }
    return EXIT_SUCCESS;
}
