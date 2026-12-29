#include "support.h"

int stage_lockstep() {
    {
        // Lockstep slice 2645..2955 tests (allocated on the heap to avoid growing main()'s stack frame):
        // 1. Overrun wait VBlank IRQs in run_native_frame_in_work_ram (two during_wait IRQs before wait exit).
        // 2. SV-001 boarding (0x06ADA2 -> 0x0D4070 / 0x0D414A -> 0x06AE5A -> turret 0x06B594 + 0x06B00A/0x06B020)
        //    and player vehicle-ride entry (0x094804 -> 0x092A48 -> 0x09482E).
        // 3. Charging rebel attack 0x08C566 (+0x72 == 0 decline, +0x72 != 0 -> script 0x08C1E4, opcode 0x14 0x08B720,
        //    state 0x08C58A, and 0x08C61A death reaction).
        // 4. Armoured prop destroy 0x053FB2 (SFX 0x1035, 16 debris, emitter 0x0541FA, 0x054138 map rect redraw, 0x053FFE).
        // 5. Effect setups 0x073C70 and 0x0D04F0 -> fallthrough ticks 0x073C94 and 0x0D0520.
        auto ram = std::make_unique<CartridgeRam>();
        std::vector<std::uint8_t> lp1(0x100000U, 0U);
        std::vector<std::uint8_t> lp2(0x200000U, 0U);
        auto banks = std::make_unique<NeoGeoPaletteBanks>();
        const auto pw16 = [&](std::uint32_t off, std::uint16_t v) {
            lp1[off] = static_cast<std::uint8_t>(v >> 8U);
            lp1[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto pw32 = [&](std::uint32_t off, std::uint32_t v) {
            pw16(off, static_cast<std::uint16_t>(v >> 16U));
            pw16(off + 2U, static_cast<std::uint16_t>(v));
        };
        const auto rw16 = [&](CartridgeRam& r, std::uint32_t addr, std::uint16_t v) {
            const auto off = addr - 0x00100000U;
            r.bytes[off] = static_cast<std::uint8_t>(v >> 8U);
            r.bytes[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto rw32 = [&](CartridgeRam& r, std::uint32_t addr, std::uint32_t v) {
            rw16(r, addr, static_cast<std::uint16_t>(v >> 16U));
            rw16(r, addr + 2U, static_cast<std::uint16_t>(v));
        };
        const auto rg16 = [&](const CartridgeRam& r, std::uint32_t addr) {
            const auto off = addr - 0x00100000U;
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(r.bytes[off]) << 8U) | r.bytes[off + 1U]);
        };
        const auto rg32 = [&](const CartridgeRam& r, std::uint32_t addr) {
            return (static_cast<std::uint32_t>(rg16(r, addr)) << 16U) | rg16(r, addr + 2U);
        };
        const auto reset_env = [&](CartridgeRam& r) {
            r.bytes.fill(0U);
            init_all_object_pools_in_work_ram(r, lp1);
            init_palette_system_in_work_ram(r);
            init_combat_system_in_work_ram(r);
            initialize_sound_queue(r);
            rw32(r, kP2RngCursorPtrAddress, kP2RngTableBaseAddress);
            rw32(r, 0x001013ECU + 0x04U, 0x001013ECU);
            rw32(r, 0x001013ECU + 0x08U, 0x001013ECU);
            rw32(r, 0x00101494U, 0x0000214AU);
            rw32(r, 0x0010153CU, 0x0000214AU);
            rw32(r, 0x0010E76AU + 0x28U, 0U);
            rw32(r, 0x0010E76AU + 0x2CU, 0U);
        };

        // Hold animation script (0x0005), wide cull box, empty hurtbox (0x8000), RTS callback (0x0DAC).
        const auto write_hold = [&](std::uint32_t off) { pw16(off, 0x0005U); };
        const auto write_wide_cull = [&](std::uint32_t off) {
            const std::uint8_t box[8] = {0xFEU, 0x00U, 0xFFU, 0x00U, 0x04U, 0x00U, 0x02U, 0x00U};
            std::copy_n(box, 8U, lp1.begin() + off);
        };
        const auto write_empty_hurt = [&](std::uint32_t off) {
            lp1[off] = 0x01U; lp1[off + 1U] = 0x02U; lp1[off + 2U] = 0x80U; lp1[off + 3U] = 0x00U;
        };
        pw16(0x000DACU, 0x4E75U);
        pw16(0x000100U, 0x0100U);
        pw16(0x000128U, 0x0200U);
        const std::array<std::uint8_t, 8> builtin_list{0x00U, 0x10U, 0xC5U, 0x38U, 0x00U, 0x10U, 0xD5U, 0xBEU};
        std::copy(builtin_list.begin(), builtin_list.end(), lp1.begin() + kBuiltinTerrainListAddress);
        lp1[0x052007U] = 1U;

        // 1. Two overrun wait VBlank IRQs in run_native_frame_in_work_ram -> both increment 10008A before wait ends.
        {
            ram->bytes.fill(0U);
            ram->bytes[kBiosUserFlagAddress - 0x00100000U] = 0x80U;
            rw32(*ram, 0x00100006U, 0x00000DACU);
            rw32(*ram, 0x0010000AU, 0x00000DACU);
            rw32(*ram, 0x00105B02U, 0x00000DACU);
            rw32(*ram, 0x00105B06U, 0x00000DACU);
            ram->bytes[0x008AU] = 0x01U;
            ram->bytes[0x008DU] = 0x7FU;
            ram->bytes[0x008EU] = 0x01U;
            ram->bytes[0x5B00U] = 0x01U;
            ram->bytes[0x5B0AU] = 0x01U;
            rw32(*ram, 0x00101092U, 0x00101092U);
            rw32(*ram, kFrameRootActorAddress, kFrameRootActorTickAddress);
            rw32(*ram, kFrameRootActorAddress + 0x04U, kFrameRootActorTickAddress);
            rw32(*ram, kFrameRootActorAddress + 0x08U, kFrameRootActorAddress);
            rw32(*ram, kFrameRootActorAddress + 0x0CU, kFrameRootActorAddress);
            ram->bytes[0x7C2EU + 0x15D4U] = 0xFFU;
            rw16(*ram, kLspcRenderBuffer0BaseAddress + kLspcRenderBufferSortCountOffset, 0x0008U);
            const auto world = std::make_unique<CartridgeRam>(*ram);
            NativeVblankIrqInputs irq0{};
            irq0.during_wait = true;
            irq0.interrupted_a6 = kFrameRootActorAddress;
            irq0.interrupted_pc = 0x00001656U;
            irq0.system_io = [](CartridgeRam&) { return true; };
            NativeVblankIrqInputs irq1 = irq0;
            NativeFrameInputs inputs{};
            inputs.irqs = {irq0, irq1};
            inputs.ports = HardwareInputPorts{0xFFU, 0xFFU, 0xFFU};
            inputs.dispatch_limit = 64U;
            const auto fr = run_native_frame_in_work_ram(*ram, lp1, lp2, *banks, inputs);
            if (!fr.ok || ram->bytes[0x008AU] != 0U || ram->bytes[0x008BU] != 3U) {
                std::cerr << "lockstep subtest1 failed stage=" << static_cast<int>(fr.failed_stage)
                          << " 8A=" << static_cast<int>(ram->bytes[0x008AU])
                          << " 8B=" << static_cast<int>(ram->bytes[0x008BU]) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }

            // The same frame once the last one has been shown: whole, in two parts, and with the wait at P1 0x07F994.
            constexpr std::size_t kOtherListReady = 0x7C2EU + 0x15D4U;
            world->bytes[0x008AU] = 0x02U;
            world->bytes[0x008DU] = 0xFFU;
            inputs.irqs.clear();
            const auto same = [](const NativeFrameVideoWrite& a, const NativeFrameVideoWrite& b) {
                return a.address == b.address && a.value == b.value && a.width == b.width;
            };
            std::vector<NativeFrameVideoWrite> writes, expected;
            *ram = *world;
            ram->bytes[kOtherListReady] = 0U;
            const auto whole = run_native_frame_in_work_ram(*ram, lp1, lp2, *banks, inputs, expected);
            if (!whole.ok || whole.list_wait_d0 || expected.empty()) return stage_failure(__FILE__, __LINE__);
            const auto finished = std::make_unique<CartridgeRam>(*ram);

            *ram = *world;
            ram->bytes[kOtherListReady] = 0U;
            inputs.stop_before_render = true;
            if (!run_native_frame_in_work_ram(*ram, lp1, lp2, *banks, inputs, writes).ok || ram->bytes == finished->bytes)
                return stage_failure(__FILE__, __LINE__);
            const auto rest = render_native_frame_in_work_ram(*ram, lp1, lp2, *banks, writes);
            if (!rest.ok || rest.list_wait_d0 || rest.staging_cycles != whole.staging_cycles || ram->bytes != finished->bytes ||
                !std::equal(writes.begin(), writes.end(), expected.begin(), expected.end(), same)) return stage_failure(__FILE__, __LINE__);

            *ram = *world;
            writes.clear();
            inputs.stop_before_render = false;
            const auto waits = run_native_frame_in_work_ram(*ram, lp1, lp2, *banks, inputs, writes);
            if (!waits.ok || !waits.list_wait_d0 || ram->bytes[0x6656U] != world->bytes[0x6656U] ||
                finish_native_list_wait_in_work_ram(*ram, *waits.list_wait_d0, writes)) return stage_failure(__FILE__, __LINE__);
            ram->bytes[kOtherListReady] = 0U;       // the VBlank interrupt has shown that list
            if (!finish_native_list_wait_in_work_ram(*ram, *waits.list_wait_d0, writes) || ram->bytes != finished->bytes ||
                !std::equal(writes.begin(), writes.end(), expected.begin(), expected.end(), same)) return stage_failure(__FILE__, __LINE__);
        }

        // 2. SV-001 boarding -> 0x06AE5A -> turret 0x06B594 + 0x06B00A/0x06B020 + player 0x094804.
        {
            reset_env(*ram);
            // SV-001 tables in P1: cull box 0x069B9C, board box 0x069BB4, rider hull/turret palettes, turret anims.
            write_wide_cull(0x069B9CU);
            pw16(0x069BB4U + 0U, 0xFFE0U); pw16(0x069BB4U + 2U, 0xFFD0U);
            pw16(0x069BB4U + 4U, 0x0040U); pw16(0x069BB4U + 6U, 0x0050U);
            pw16(0x069BBCU, 0x03FFU);
            pw16(0x069BC4U, 0x0376U);
            pw16(0x069BCCU, 0x0376U);
            pw16(0x069BD4U + 0x06U, 0x0000U);
            pw32(0x069B4CU + 0x1CU, 0x069B90U);
            write_empty_hurt(0x069B90U);
            pw32(0x069BFCU + 12U, 0x069E00U); // sv001 anim index 3 -> 0x069E00
            pw32(0x06A0E4U, 0x06A104U);
            for (std::uint32_t k = 0U; k < 8U; ++k) pw32(0x06A104U + k * 4U, 0x06A200U);
            write_hold(0x069E00U);
            write_hold(0x06A200U);

            rw32(*ram, kPrimaryTerrainGridObjectAddress + 0x2CU, 0x00052000U);
            ram->bytes[kPrimaryTerrainGridObjectAddress + terrain_grid_offset(0x0080U, 0x00B0U) - 0x100000U] = 0x01U;
            ram->bytes[kPrimaryTerrainGridObjectAddress + terrain_grid_offset(0x0080U, 0x00C0U) - 0x100000U] = 0x01U;
            rw16(*ram, 0x0010E7D6U, 0x0002U);
            const std::uint32_t tank = 0x00103954U;
            const std::uint32_t p1a = 0x00101494U;
            rw32(*ram, p1a, 0x00094804U);
            rw16(*ram, p1a + 0x6EU, 0U);
            rw16(*ram, p1a + 0x6CU, 0U);
            ram->bytes[p1a + 0x9CU - 0x100000U] = 1U;
            rw32(*ram, p1a + 0x28U, 0x00800000U); rw32(*ram, p1a + 0x2CU, 0x00C00000U);
            rw16(*ram, p1a + 0x3CU, 0x0080U); rw16(*ram, p1a + 0x40U, 0x00C0U);
            rw16(*ram, p1a + 0x44U, 0x0080U); rw16(*ram, p1a + 0x48U, 0x00C0U);

            rw32(*ram, tank, 0x0006ADA2U);
            rw32(*ram, tank + 0x38U, kPrimaryTerrainGridObjectAddress);
            rw32(*ram, tank + 0x70U, 0x00069BFCU);
            rw16(*ram, tank + 0x4EU, 0x0030U);
            ram->bytes[tank + 0x13U - 0x100000U] = 0x40U;
            rw16(*ram, tank + 0x7AU, 0x0380U);
            rw32(*ram, tank + 0x28U, 0x00800000U); rw32(*ram, tank + 0x2CU, 0x00C00000U);
            rw16(*ram, tank + 0x3CU, 0x0080U); rw16(*ram, tank + 0x40U, 0x00C0U);
            rw16(*ram, tank + 0x44U, 0x0080U); rw16(*ram, tank + 0x48U, 0x00C0U);
            write_hold(0x069D00U);
            init_actor_animation_in_work_ram(*ram, tank, 0x00069D00U, 0x0100U);

            const auto b_res = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, tank, 0U);
            if (!b_res.ok || rg32(*ram, tank) != 0x0006AE5AU || rg16(*ram, tank + 0x6EU) != 0U ||
                rg16(*ram, tank + 0x7CU) != 0x001EU || rg16(*ram, 0x0010E882U) != static_cast<std::uint16_t>(tank) ||
                rg16(*ram, 0x0010E882U + 0x18U) != 0x0030U ||
                rg32(*ram, 0x0010C314U) != 0x0008ED2CU) {
                std::cerr << "subtest2 board failed ok=" << b_res.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            // Player vehicle-ride entry 0x094804 -> 0x092A48 -> 0x09482E (clears vehicle +0x1C for next SV-001 claim).
            pw32(0x092D00U, 0U);
            for (std::uint32_t k = 0U; k < 20U; ++k) pw32(0x094EF0U + k * 4U, 0x06A200U);
            rw32(*ram, 0x0010E7D4U, 0U);
            const auto p_res = run_player_actor_in_work_ram(*ram, lp1, lp2, p1a, 0U);
            if (!p_res.ok || rg32(*ram, p1a) != 0x0009482EU || ram->bytes[p1a + 0x9CU - 0x100000U] != 0U ||
                ram->bytes[p1a + 0x79U - 0x100000U] != 0xFFU || ram->bytes[p1a + 0x78U - 0x100000U] != 0xFFU ||
                rg32(*ram, p1a + 0x7AU) != 0x00094EF0U) {
                std::cerr << "subtest2 player 0x94804 failed ok=" << p_res.ok << " h=" << std::hex << rg32(*ram, p1a) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            // Crouching attacks 0x093DDA / 0x093DEC: a grenade keeps the follow-up window +0x7E at 0, a shot sets 0xFF.
            {
                auto crouch = std::make_unique<CartridgeRam>(*ram);
                pw32(0x00091114U, 0x06A200U);
                pw32(0x000910D4U, 0x06A200U);
                for (const bool grenade : {true, false}) {
                    *crouch = *ram;
                    rw32(*crouch, p1a, grenade ? 0x00093DDAU : 0x00093DECU);
                    crouch->bytes[p1a + 0x13U - 0x100000U] = 0x40U;
                    crouch->bytes[p1a + 0x7EU - 0x100000U] = 0x33U;
                    for (const auto field : {0x91U, 0x98U, 0x99U}) crouch->bytes[p1a + field - 0x100000U] = 0U;
                    crouch->bytes[p1a + 0x9AU - 0x100000U] = 0xFFU;
                    rw32(*crouch, 0x0010E7D6U, 0x00020000U);   // down stays held
                    const auto result = run_player_actor_in_work_ram(*crouch, lp1, lp2, p1a, 0U);
                    if (!result.ok || rg32(*crouch, p1a) != 0x00093F00U ||
                        crouch->bytes[p1a + 0x7EU - 0x100000U] != (grenade ? 0x00U : 0xFFU)) {
                        std::cerr << "subtest2 crouch attack failed ok=" << result.ok << " h=" << std::hex << rg32(*crouch, p1a)
                                  << " window=" << static_cast<int>(crouch->bytes[p1a + 0x7EU - 0x100000U]) << "\n";
                        return stage_failure(__FILE__, __LINE__);
                    }
                }
            }
            rw16(*ram, tank + 0x7EU, 0x0055U);
            const auto s_res = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, tank, 0U);
            if (!s_res.ok || (rg32(*ram, tank) != 0x0006B020U && rg32(*ram, tank) != 0x0006B17EU) ||
                rg16(*ram, tank + 0x7EU) != 1U || rg16(*ram, tank + 0x74U) != 3U ||
                rg16(*ram, tank + 0x7AU) != 0x0380U) {
                std::cerr << "subtest2 boarded setup failed ok=" << s_res.ok << " h=" << std::hex << rg32(*ram, tank) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            std::uint32_t turret = 0U;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x0006B594U && rg32(*ram, a + 0x0CU) == tank) {
                    turret = a;
                    break;
                }
            }
            if (turret == 0U) return stage_failure(__FILE__, __LINE__);
            const auto t_res = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, turret, 0U);
            if (!t_res.ok || rg32(*ram, turret) != 0x0006B60EU || rg32(*ram, turret + 0x70U) != 0x0006A104U ||
                rg32(*ram, turret + 0x38U) != tank + 0x28U) {
                std::cerr << "subtest2 turret failed ok=" << t_res.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 3. Charging rebel attack 0x08C566, opcode 0x14 0x08B720, and 0x08C61A death reaction.
        {
            reset_env(*ram);
            write_wide_cull(0x08C03CU);
            // Script 0x08C1E4 starts with opcode 0x14 callback 0x08B720 then hold (0x0005).
            lp1[0x08C1E4U] = 0x14U; lp1[0x08C1E5U] = 0x06U; pw32(0x08C1E6U, 0x0008B720U);
            write_hold(0x08C1EAU);
            const std::uint32_t reb = 0x0010210CU;
            rw32(*ram, reb, 0x0008C566U);
            rw32(*ram, reb + 0x38U, kPrimaryTerrainGridObjectAddress);
            rw16(*ram, reb + 0x70U, 0x005AU);
            rw16(*ram, reb + 0x72U, 0U);
            ram->bytes[reb + 0x13U - 0x100000U] = 0x40U;
            // Word +0x72 == 0 declines to untranslated 0x08C5E6.
            if (run_attached_part_actor_in_work_ram(*ram, lp1, lp2, reb, 0U).ok) return stage_failure(__FILE__, __LINE__);
            rw16(*ram, reb + 0x72U, 0xFFFFU);
            const auto atk = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, reb, 0U);
            if (!atk.ok || rg32(*ram, reb) != 0x0008C58AU || rg16(*ram, reb + 0x6EU) != 0x0059U) {
                std::cerr << "subtest3 atk failed ok=" << atk.ok << " h=" << std::hex << rg32(*ram, reb) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            // Death reaction in 0x08C61A tail (+0x14 bit 7 + hit class +0x58 = 1 -> 0x08BD66 launch).
            ram->bytes[reb + 0x14U - 0x100000U] |= 0x80U;
            ram->bytes[reb + 0x58U - 0x100000U] = 1U;
            const auto die = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, reb, 0U);
            if (!die.ok || rg32(*ram, reb) != 0x0008BDDEU || ram->bytes[reb + 0x58U - 0x100000U] != 0U) {
                std::cerr << "subtest3 die failed ok=" << die.ok << " h=" << std::hex << rg32(*ram, reb) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 4. Armoured prop destroy 0x053FB2 -> 0x054138 + 16 debris + emitter 0x0541FA + 0x053FFE.
        {
            reset_env(*ram);
            write_hold(0x054348U);
            write_wide_cull(0x0541A2U);
            // Minimal stage map descriptor at 0x05430C pointing inside P1/P2 (clipped out via 0x10E6CA/0x10D5BE window 0).
            pw16(0x05430CU + 8U, 0x0040U);
            pw16(0x05430CU + 10U, 0x0020U);
            rw16(*ram, 0x0010E6CAU + 0x34U, 0x0100U);
            rw16(*ram, 0x0010D5BEU + 0x34U, 0x0100U);
            const std::uint32_t prop = 0x0010264CU;
            rw32(*ram, prop, 0x00053FB2U);
            rw16(*ram, prop + 0x64U, 0x87E8U);
            const auto d_res = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, prop, 0U);
            int debris_count = 0;
            bool emitter_found = false;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                const auto h = rg32(*ram, a);
                if (h == 0x00005C10U && rg32(*ram, a + 0x0CU) == prop) ++debris_count;
                if (h == 0x00005EECU && rg32(*ram, a + 0x0CU) == prop && rg32(*ram, a + 0x84U) == 0x000541FAU) {
                    emitter_found = true;
                }
            }
            if (!d_res.ok || rg32(*ram, prop) != 0x00053FFEU ||
                (ram->bytes[prop + 0x14U - 0x100000U] & 0x80U) == 0U ||
                ram->bytes[prop + 0x67U - 0x100000U] != 0xFFU ||
                debris_count != 16 || !emitter_found) {
                std::cerr << "subtest4 failed ok=" << d_res.ok << " debris=" << debris_count << " emit=" << emitter_found << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 5. Effect setups 0x073C70 -> 0x073C94 and 0x0D04F0 -> 0x0D0520.
        {
            reset_env(*ram);
            write_hold(0x073828U);
            write_hold(0x0BA578U);
            const std::uint32_t e1 = 0x00102F7CU, e2 = 0x0010192CU;
            rw32(*ram, e1, 0x00073C70U);
            rw32(*ram, e2, 0x000D04F0U);
            const auto r1 = run_small_effect_actor_in_work_ram(*ram, lp1, lp2, e1, 0U);
            const auto r2 = run_small_effect_actor_in_work_ram(*ram, lp1, lp2, e2, 0U);
            if (!r1.ok || rg32(*ram, e1) != 0x00073C94U ||
                !r2.ok || rg32(*ram, e2) != 0x000D0520U ||
                rg16(*ram, e2 + 0x64U) != 0x1001U || rg16(*ram, e2 + 0x1EU) != 0x1001U) {
                std::cerr << "subtest5 failed r1=" << r1.ok << " r2=" << r2.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 6. Bomb crate 0x05D260 via 0x05DDB4 while riding SV-001 (type 2 allowed via 0x0D41A8; type 1 declined).
        {
            reset_env(*ram);
            rw32(*ram, kPrimaryTerrainGridObjectAddress + 0x2CU, 0x00052000U);
            const std::uint32_t crate = 0x00103D44U, p1a = 0x00101494U;
            const std::uint32_t desc = 0x0005F200U;
            pw32(desc + 0x10U, 0x0005D260U);
            pw32(desc + 0x14U, 0x0005D51EU);
            pw16(0x0005EFF6U, 0xFFF0U); pw16(0x0005EFF8U, 0xFFF0U);
            pw16(0x0005EFFAU, 0x0020U); pw16(0x0005EFFCU, 0x0020U);
            write_wide_cull(0x0005EFFEU);
            pw32(0x0005F15CU + 3U * 4U, 0x0005F300U);
            write_hold(0x0005F240U);

            rw32(*ram, p1a, 0x0009482EU);
            rw16(*ram, p1a + 0x6EU, 0U);
            rw16(*ram, p1a + 0x3CU, 0x0080U); rw16(*ram, p1a + 0x40U, 0x00B0U);
            rw16(*ram, 0x00105CC6U, 0xFFF0U); rw16(*ram, 0x00105CC8U, 0xFFF0U);
            rw16(*ram, 0x00105CCAU, 0x0020U); rw16(*ram, 0x00105CCCU, 0x0020U);
            ram->bytes[kPrimaryTerrainGridObjectAddress + terrain_grid_offset(0x0080U, 0x00B0U) - 0x100000U] = 0x01U;
            ram->bytes[kPrimaryTerrainGridObjectAddress + terrain_grid_offset(0x0080U, 0x00C0U) - 0x100000U] = 0x01U;
            rw16(*ram, 0x0010E7D6U, 0x0002U);
            rw16(*ram, 0x0010153CU + 0x3CU, 0x0500U); rw16(*ram, 0x0010153CU + 0x40U, 0x0500U);
            rw32(*ram, 0x00105C7AU, 0x00001000U);
            rw16(*ram, 0x0010E882U, 0x3954U);
            ram->bytes[0xC348U] = 5U;
            ram->bytes[0xC34AU] = 0U;

            rw32(*ram, crate, 0x0005DDB4U);
            rw32(*ram, crate + 0x38U, kPrimaryTerrainGridObjectAddress);
            rw32(*ram, crate + 0x28U, 0x00800000U); rw32(*ram, crate + 0x2CU, 0x00B00000U);
            rw16(*ram, crate + 0x3CU, 0x0080U); rw16(*ram, crate + 0x40U, 0x00B0U);
            rw16(*ram, crate + 0x44U, 0x0080U); rw16(*ram, crate + 0x48U, 0x00B0U);
            rw32(*ram, crate + 0x80U, desc);
            rw16(*ram, crate + 0x6EU, 0xFFFFU);
            rw16(*ram, crate + 0x84U, 0x0010U);
            ram->bytes[crate + 0x1CU - 0x100000U] = 0xFFU;
            ram->bytes[crate + 0x8BU - 0x100000U] = 0xFFU;
            init_actor_animation_in_work_ram(*ram, crate, 0x0005F240U, 0x0100U);

            ram->bytes[0x0010E882U + 0x21U - 0x100000U] = 1U;  // non-SV-001 type declines
            if (run_attached_part_actor_in_work_ram(*ram, lp1, lp2, crate, 0U).ok) {
                std::cerr << "subtest6 expected type 1 decline\n";
                return stage_failure(__FILE__, __LINE__);
            }
            ram->bytes[0x0010E882U + 0x21U - 0x100000U] = 2U;  // SV-001 type 2 allowed
            const auto ok6 = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, crate, 0U);
            if (!ok6.ok || ram->bytes[0xC348U] != 15U || rg32(*ram, 0x00105C7AU) != 0U ||
                rg32(*ram, crate) != 0x0005DEE8U) {
                std::cerr << "subtest6 SV-001 bomb crate grant failed ok=" << ok6.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            bool popup_found = false;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x0005DF48U && rg32(*ram, a + 0x70U) == 0x0005F300U) popup_found = true;
            }
            if (!popup_found) {
                std::cerr << "subtest6 text popup not spawned\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 7. Auto-animated scenery 0x053CEA (+76 = 1) / 0x053CF0 (+76 unchanged) -> 0x053D10 -> 0x053D5A.
        {
            reset_env(*ram);
            write_hold(0x054384U);
            write_hold(0x054424U);
            rw16(*ram, 0x0010C578U, 2U);
            const std::uint32_t s1 = 0x00103024U, s2 = 0x001030CCU;
            rw32(*ram, s1, 0x00053CEAU);
            rw32(*ram, s2, 0x00053CF0U);
            const auto r1 = run_ambient_effect_actor_in_work_ram(*ram, lp1, lp2, s1, 0U);
            const auto r2 = run_ambient_effect_actor_in_work_ram(*ram, lp1, lp2, s2, 0U);
            if (!r1.ok || !r2.ok || rg32(*ram, s1) != 0x00053D5AU || rg32(*ram, s2) != 0x00053D5AU ||
                ram->bytes[s1 + 0x76U - 0x100000U] != 1U || ram->bytes[s2 + 0x76U - 0x100000U] != 0U ||
                rg16(*ram, s1 + 0x64U) != 0U || rg16(*ram, s1 + 0x1EU) != 0U) {
                std::cerr << "subtest7 failed r1=" << r1.ok << " r2=" << r2.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 8. Debris 0x0056B8 -> 0x005A48 and prisoner alt setup 0x00AE3A -> 0x00AF00.
        {
            reset_env(*ram);
            pw32(0x006694U + 0x4CU, 0x0006600U);
            pw32(0x006620U + 0x4CU, 0x0006700U);
            write_hold(0x006700U);
            write_wide_cull(0x006600U);
            const std::uint32_t d = 0x00101DC4U;
            rw32(*ram, d, 0x000056B8U);
            const auto dr = run_debris_actor_in_work_ram(*ram, lp1, lp2, d, 0U);
            if (!dr.ok || rg32(*ram, d) != 0x00005A48U || ram->bytes[d + 0x8FU - 0x100000U] != 0x4CU ||
                ram->bytes[d + 0x1CU - 0x100000U] != 0xFFU) {
                std::cerr << "subtest8 debris 0x56B8 failed ok=" << dr.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }

            const std::uint32_t pow_a = 0x001026F4U;
            rw32(*ram, pow_a, 0x0000AE3AU);
            ram->bytes[pow_a + 0x17U - 0x100000U] = 0x11U;
            const auto set_diff = [&](std::uint32_t tbl, std::uint16_t v) {
                lp1[tbl] = 0U; lp1[tbl + 1U] = 1U; pw16(tbl + 2U, v);
            };
            set_diff(0x000F8F76U, 5U);
            set_diff(0x000F8F88U, 6U);
            set_diff(0x000F8F9AU, 7U);
            const auto pr = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, pow_a, 0U);
            if (!pr.ok || rg32(*ram, pow_a) != 0x0000AF00U || rg16(*ram, pow_a + 0x64U) != 0x8800U ||
                ram->bytes[pow_a + 0x91U - 0x100000U] != 1U || ram->bytes[pow_a + 0x93U - 0x100000U] != 0xFFU ||
                rg16(*ram, pow_a + 0x4EU) != 5U) {
                std::cerr << "subtest8 pow 0xAE3A failed ok=" << pr.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 9. Centipede chain: 0x0AC8F0 -> 0x0AC9F8 -> 0x0ACB6E (+ 0x0ABE08) -> 0x0ACDA2 (+ 0x0AD13E..B2 + 0x005096).
        {
            reset_env(*ram);
            const auto set_diff = [&](std::uint32_t tbl, std::uint16_t v) {
                lp1[tbl] = 0U; lp1[tbl + 1U] = 1U; pw16(tbl + 2U, v);
            };
            set_diff(0x000F7F2AU, 0x0020U);
            set_diff(0x000F7E64U, 0x0012U);
            write_empty_hurt(0x000AE4D8U);
            write_hold(0x000AEE12U);
            write_hold(0x000AE794U);
            write_hold(0x000068B0U);
            write_wide_cull(0x000065C8U);
            pw32(0x0005EF60U, 0x00000100U);
            pw32(0x0005E7AEU, 0x0005E7F0U);
            write_hold(0x0005E7F0U);
            pw32(0x0005EF78U, 0x0005EF90U);
            pw16(0x0005EF90U, 0x0022U); pw16(0x0005EF92U, 0x0023U);

            const std::uint32_t mgr = 0x001026F4U;
            rw32(*ram, mgr, 0x000AC8F0U);
            rw16(*ram, mgr + 0x70U, 2U);
            ram->bytes[mgr + 0x5BU - 0x100000U] = 0x04U;
            const auto mres = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, mgr, 0U);
            if (!mres.ok || rg32(*ram, mgr) != 0x000AC960U || ram->bytes[mgr + 0x94U - 0x100000U] != 2U) {
                std::cerr << "subtest9 manager failed ok=" << mres.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            std::uint32_t head0 = 0U, head1 = 0U;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x000AC9F8U && rg32(*ram, a + 0x0CU) == mgr) {
                    if (ram->bytes[a + 0x5FU - 0x100000U] == 0U) head0 = a;
                    else if (ram->bytes[a + 0x5FU - 0x100000U] == 1U) head1 = a;
                }
            }
            if (head0 == 0U || head1 == 0U) {
                std::cerr << "subtest9 head children missing\n";
                return stage_failure(__FILE__, __LINE__);
            }
            const auto hres = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, head1, 0U);
            if (!hres.ok || rg32(*ram, head1) != 0x000ACA08U || ram->bytes[head1 + 0x92U - 0x100000U] != 0x0FU) {
                std::cerr << "subtest9 head1 spawn init failed ok=" << hres.ok << " h=" << std::hex << rg32(*ram, head1) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }

            // Head0 enters 0xACA08 with +0x92 = 0 -> spawns body 0xACB6E; run 0xACB6E and its mirrored part 0xABE08.
            rw32(*ram, head0, 0x000ACA08U);
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, head0, 0U).ok) return stage_failure(__FILE__, __LINE__);
            std::uint32_t body = 0U;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x000ACB6EU && rg32(*ram, a + 0x0CU) == head0) body = a;
            }
            if (body == 0U) return stage_failure(__FILE__, __LINE__);
            rw16(*ram, body + 0x70U, 3U);
            const auto bres = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, body, 0U);
            if (!bres.ok || rg32(*ram, body) != 0x000ACC2AU || rg16(*ram, body + 0x84U) != 0x0060U ||
                rg16(*ram, body + 0x4EU) != 0x0012U) {
                std::cerr << "subtest9 body wait setup failed ok=" << bres.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            std::uint32_t mirror = 0U;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x000ABE08U && rg32(*ram, a + 0x0CU) == body) mirror = a;
            }
            if (mirror == 0U || !run_attached_part_actor_in_work_ram(*ram, lp1, lp2, mirror, 0U).ok ||
                rg32(*ram, mirror) != 0x000ABE58U || rg16(*ram, mirror + 0x64U) != 0x8600U) {
                std::cerr << "subtest9 mirrored part failed\n";
                return stage_failure(__FILE__, __LINE__);
            }

            // Body segment destroy 0xACDA2 -> bonus mark 0x5E7F4 + vent 0x5EEC + 4 blasts 0xAD13E..B2 + 0x5096 -> 0x535E.
            rw32(*ram, body, 0x000ACDA2U);
            const auto dres = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, body, 0U);
            if (!dres.ok || rg32(*ram, body) != 0x0000535EU || ram->bytes[mgr + 0x94U - 0x100000U] != 1U ||
                ram->bytes[body + 0x5FU - 0x100000U] != 0xFFU) {
                std::cerr << "subtest9 destroy failed ok=" << dres.ok << " h=" << std::hex << rg32(*ram, body) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
            int blast_children = 0;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                const auto h = rg32(*ram, a);
                if (rg32(*ram, a + 0x0CU) == body &&
                    (h == 0x000AD13EU || h == 0x000AD162U || h == 0x000AD18AU || h == 0x000AD1B2U)) {
                    ++blast_children;
                    if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, a, 0U).ok ||
                        rg32(*ram, a) != 0x000AD1F0U || rg16(*ram, a + 0x8AU) != 4U) {
                        std::cerr << "subtest9 blast child setup failed\n";
                        return stage_failure(__FILE__, __LINE__);
                    }
                }
            }
            if (blast_children != 4) {
                std::cerr << "subtest9 expected 4 blast launchers, got " << blast_children << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 10. Boss entry: 0x09F3C0 -> 0x0D7AA8, 0x09F3D6 -> 0x0A1166 + 0x0A1222 + 0x0A022E/0x0A0320, 0x0A061A, 0x0A0040.
        {
            reset_env(*ram);
            pw16(0x000D7B42U, 0x0060U); pw16(0x000D7B44U, 0x00C0U);
            pw32(0x000A287AU, 0x00200000U); pw32(0x000A287EU, 0U);
            pw16(0x000A2882U, 1U); pw16(0x000A2884U, 1U);
            pw16(0x000A28B6U, 0U); pw16(0x000A28B8U, 0x0001U);
            const auto set_diff = [&](std::uint32_t tbl, std::uint16_t v) {
                lp1[tbl] = 0U; lp1[tbl + 1U] = 1U; pw16(tbl + 2U, v);
            };
            set_diff(0x000F0012U, 0x0050U);
            set_diff(0x000F0054U, 0x0020U);
            set_diff(0x000F0066U, 0x0028U);
            pw32(0x000A280AU, 0x000A2812U); pw32(0x000A280EU, 0x000A2812U);
            pw32(0x000A1688U, 0x000A2812U); pw32(0x000A1694U, 0x000A2812U);
            write_hold(0x000A2812U);
            write_hold(0x000A22DAU);
            write_empty_hurt(0x000A2722U);
            write_empty_hurt(0x000A2736U);
            rw16(*ram, 0x0010C538U + 0x2AU, 0U);

            const std::uint32_t boss = 0x00103564U;
            rw32(*ram, boss, 0x0009F3C0U);
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, boss, 0U).ok ||
                rg32(*ram, boss) != 0x0009F3D6U) {
                std::cerr << "subtest10 boss entry wait failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            std::uint32_t bgm = 0U;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x000D7AA8U && rg32(*ram, a + 0x0CU) == boss) bgm = a;
            }
            if (bgm == 0U || rg16(*ram, bgm + 0x70U) != 0x002CU ||
                !run_attached_part_actor_in_work_ram(*ram, lp1, lp2, bgm, 0U).ok ||
                rg32(*ram, bgm) != 0x000D7ADAU) {
                std::cerr << "subtest10 boss BGM setup failed\n";
                return stage_failure(__FILE__, __LINE__);
            }

            const auto sres = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, boss, 0U);
            if (!sres.ok || rg32(*ram, boss) != 0x0009F46CU || rg32(*ram, boss + 0x6CU) != boss ||
                rg16(*ram, boss + 0x4EU) != 0x0050U || rg32(*ram, 0x0010E762U) != 0x00003030U ||
                sres.lspc_writes.size() < 2048U) {
                std::cerr << "subtest10 boss spawn setup failed ok=" << sres.ok << " h=" << std::hex << rg32(*ram, boss) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }

            std::uint32_t wing_l = 0U, eng_l = 0U;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a + 0x0CU) != boss) continue;
                if (rg32(*ram, a) == 0x000A022EU) wing_l = a;
                if (rg32(*ram, a) == 0x000A0320U) eng_l = a;
            }
            if (wing_l == 0U || eng_l == 0U ||
                !run_attached_part_actor_in_work_ram(*ram, lp1, lp2, wing_l, 0U).ok ||
                rg32(*ram, wing_l) != 0x000A027EU ||
                !run_attached_part_actor_in_work_ram(*ram, lp1, lp2, eng_l, 0U).ok ||
                rg32(*ram, eng_l) != 0x000A0398U || rg16(*ram, eng_l + 0x4EU) != 0x0020U) {
                std::cerr << "subtest10 wing/engine child setup failed\n";
                return stage_failure(__FILE__, __LINE__);
            }

            // 0x0A061A ambient setup -> 0x0A063C, and 0x0A0040 door setup -> 0x0A0074.
            const std::uint32_t amb = 0x001028ECU, door = 0x00101E6CU;
            rw32(*ram, amb, 0x000A061AU);
            rw32(*ram, amb + 0x0CU, boss);
            rw32(*ram, amb + 0x7CU, 0x000A2812U);
            rw16(*ram, amb + 0x80U, 0x0050U);
            rw16(*ram, amb + 0x82U, 0x0090U);
            const auto ares = run_ambient_effect_actor_in_work_ram(*ram, lp1, lp2, amb, 0U);
            rw32(*ram, door, 0x000A0040U);
            rw32(*ram, door + 0x0CU, boss);
            rw32(*ram, door + 0x6CU, boss);
            const auto dores = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, door, 0U);
            if (!ares.ok || rg32(*ram, amb) != 0x000A063CU || rg16(*ram, amb + 0x28U) != 0x0050U ||
                !dores.ok || rg32(*ram, door) != 0x000A0074U) {
                std::cerr << "subtest10 ambient/door failed a=" << ares.ok << " d=" << dores.ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // 11. Boss mid-fight batch: door open/spawn/close/gate (0x0A0092..0x0A01C2, 0x0A0E74, 0x0A0936, 0x0A09CC),
        //     boss hull damage-bit break (0x09FE44 -> 0x0A13CC -> 4x 0x0A06AC, 0x09FFAA -> 0x09FFF2, 0x0A12BA),
        //     and SV-001 exit check (0x06B76A -> 0x0D410C -> 0x06AD62 -> 0x06ADA2).
        {
            reset_env(*ram);
            const auto set_diff = [&](std::uint32_t tbl, std::uint16_t v) {
                lp1[tbl] = 0U; lp1[tbl + 1U] = 1U; pw16(tbl + 2U, v);
            };
            const std::uint32_t boss = 0x00103564U, door = 0x00101E6CU;
            rw32(*ram, boss, 0x0009F4E6U);
            rw32(*ram, boss + 0x6CU, boss);
            rw16(*ram, boss + 0x4EU, 0x0040U);
            rw16(*ram, boss + 0x70U, 0x0040U);
            rw16(*ram, boss + 0x8CU, 0x0010U);
            ram->bytes[boss + 0x67U - 0x100000U] = 0U;
            ram->bytes[boss + 0x66U - 0x100000U] = 0U;
            ram->bytes[0xC32EU] = 1U;   // remaining_count() = 0

            pw32(0x000A2A6AU, 0x000F0540U); set_diff(0x000F0540U, 0U);   // kind = 0 -> 0x040CE0
            pw32(0x000A2A72U, 0x000F0604U); set_diff(0x000F0604U, 1U);   // sub = 1 -> +0x70 = 2
            pw32(0x000A2A7AU, 0x000F06C8U); set_diff(0x000F06C8U, 1U);   // count = 1
            pw32(0x000A2A82U, 0x000F078CU); set_diff(0x000F078CU, 5U);   // param = 5
            pw32(0x000A2A8AU, 0x000F0850U); set_diff(0x000F0850U, 0U);   // thresh = 0
            pw32(0x000A2A92U, 0x000F0914U); set_diff(0x000F0914U, 7U);   // extra = 7
            pw32(0x000A2A9AU, 0x00040CE0U);
            set_diff(0x000F09D8U, 0x0010U);
            set_diff(0x000F0A1AU, 0x0020U);
            write_hold(0x000A2242U);
            write_hold(0x000A2294U);
            write_hold(0x000A22DAU);
            write_hold(0x000A23ECU);

            rw32(*ram, door, 0x000A0092U);
            rw32(*ram, door + 0x0CU, boss);
            rw32(*ram, door + 0x6CU, boss);
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, door, 0U).ok ||
                rg32(*ram, door) != 0x000A0122U ||
                ram->bytes[door + 0x7EU - 0x100000U] != 1U) {
                std::cerr << "subtest11 boss door open init failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            rw16(*ram, door + 0x7CU, 0U);
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, door, 0U).ok ||
                rg32(*ram, door) != 0x000A0168U) {
                std::cerr << "subtest11 boss door normal spawn failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            bool spawned_soldier = false;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x00040CE0U && rg16(*ram, a + 0x70U) == 2U && rg16(*ram, a + 0x72U) == 5U &&
                    rg16(*ram, a + 0x74U) == 7U) {
                    spawned_soldier = true;
                }
            }
            if (!spawned_soldier) {
                std::cerr << "subtest11 boss door soldier child missing\n";
                return stage_failure(__FILE__, __LINE__);
            }
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, door, 0U).ok ||
                rg32(*ram, door) != 0x000A0174U || rg16(*ram, door + 0x7CU) != 0x001DU) {
                std::cerr << "subtest11 boss door close wait init failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            rw32(*ram, door, 0x000A0192U);
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, door, 0U).ok ||
                rg32(*ram, door) != 0x000A01A8U) {
                std::cerr << "subtest11 boss door close anim init failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            rw32(*ram, door, 0x000A01C2U);
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, door, 0U).ok ||
                (ram->bytes[boss + 0x98U - 0x100000U] & 0x30U) != 0x30U ||
                rg32(*ram, door) != 0x000A0200U) {
                std::cerr << "subtest11 boss door closed gate init failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            // Low-HP (+0x99 == 8) turret pair spawner 0x0A0936 + turret init 0x0A09CC
            ram->bytes[boss + 0x99U - 0x100000U] = 8U;
            rw32(*ram, door, 0x000A0122U);
            rw16(*ram, door + 0x7CU, 0U);
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, door, 0U).ok ||
                rg32(*ram, door) != 0x000A0168U) {
                std::cerr << "subtest11 boss door turret spawn failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            int turrets_ok = 0;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a) == 0x000A09CCU && rg16(*ram, a + 0x7CU) == 0x0010U &&
                    rg16(*ram, a + 0x7EU) == 0x0020U) {
                    if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, a, 0U).ok ||
                        (rg32(*ram, a) != 0x000A09EEU && rg32(*ram, a) != 0x000A09D6U)) {
                        std::cerr << "subtest11 turret init failed\n";
                        return stage_failure(__FILE__, __LINE__);
                    }
                    ++turrets_ok;
                }
            }
            if (turrets_ok != 2) {
                std::cerr << "subtest11 expected 2 turrets, got " << turrets_ok << "\n";
                return stage_failure(__FILE__, __LINE__);
            }

            // Boss hull damage-bit break (bit 0 -> 4 sparks 0x0A06AC + smoke 0x09FFAA -> 0x09FFF2 + grouped map redraw)
            reset_env(*ram);
            rw32(*ram, boss, 0x0009F4E6U);
            rw32(*ram, boss + 0x6CU, boss);
            rw32(*ram, boss + 0x7CU, 0x0D900000U);
            rw32(*ram, boss + 0x80U, 0x00400000U);
            rw16(*ram, boss + 0x4EU, 0x0040U);
            rw16(*ram, boss + 0x70U, 0x0040U);
            rw16(*ram, boss + 0x72U, 0x0001U);
            rw16(*ram, boss + 0x74U, 0x0000U);
            pw32(0x000A2836U, 0x000A2850U);
            pw32(0x000A2850U, 0x0009FAAAU);
            pw32(0x000A2854U, 0x0009FAE6U);
            write_hold(0x000A2812U);
            init_actor_animation_in_work_ram(*ram, boss, 0x000A2812U, 0x0100U);
            lp1[0x000A2A21U] = 0U; lp1[0x000A2A22U] = 0xFFU;
            lp1[0x000A2A26U] = 0xFFU;
            pw32(0x000A287AU, 0x00200000U); pw32(0x000A287EU, 0U);
            pw16(0x000A2882U, 1U); pw16(0x000A2884U, 1U);
            for (const std::uint32_t idx : {8U, 10U}) {
                const std::uint32_t rec = 0x000A2916U + idx * 10U;
                pw32(rec, 0x000A287AU);
                lp1[rec + 4U] = 0U; lp1[rec + 5U] = 0U;
                lp1[rec + 6U] = 1U; lp1[rec + 7U] = 1U;
                lp1[rec + 8U] = 0U; lp1[rec + 9U] = 0U;
            }
            for (std::uint32_t k = 0U; k < 5U; ++k) {
                pw32(0x000A2BDEU + k * 4U, 0x000A2812U);
                pw16(0x000A2BF2U + k * 2U, 0x020AU);
            }
            for (std::uint32_t k = 0x1E0086U; k + 1U < 0x1E0306U; k += 2U) {
                lp2[k] = 0x40U;
                lp2[k + 1U] = 0x00U;
            }
            write_hold(0x000A1FB0U);
            lp1[0x000A2B0AU] = 0x01U; lp1[0x000A2B0BU] = 0xFFU;
            rw16(*ram, 0x0010C538U + 0x2AU, 0U);
            const auto hres = run_attached_part_actor_in_work_ram(*ram, lp1, lp2, boss, 0U);
            if (!hres.ok || rg16(*ram, boss + 0x74U) != 1U) {
                std::cerr << "subtest11 boss hull break failed\n";
                return stage_failure(__FILE__, __LINE__);
            }
            int sparks = 0, smokes = 0;
            for (std::uint32_t a = 0x0010114CU; a <= 0x00104000U; a += 0xA8U) {
                if (rg32(*ram, a + 0x0CU) != boss) continue;
                if (rg32(*ram, a) == 0x000A06ACU) {
                    ++sparks;
                    if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, a, 0U).ok ||
                        rg32(*ram, a) != 0x000A070AU) {
                        std::cerr << "subtest11 homing spark init failed\n";
                        return stage_failure(__FILE__, __LINE__);
                    }
                } else if (rg32(*ram, a) == 0x0009FFAAU) {
                    ++smokes;
                    if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, a, 0U).ok ||
                        rg32(*ram, a) != 0x0009FFF2U) {
                        std::cerr << "subtest11 wing smoke init failed\n";
                        return stage_failure(__FILE__, __LINE__);
                    }
                    rw16(*ram, a + 0x7CU, 0U);
                    if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, a, 0U).ok ||
                        rg16(*ram, a + 0x7CU) != 0x0014U) {
                        std::cerr << "subtest11 wing smoke tick failed\n";
                        return stage_failure(__FILE__, __LINE__);
                    }
                }
            }
            if (sparks != 4 || smokes != 1) {
                std::cerr << "subtest11 expected 4 sparks and 1 smoke, got " << sparks << " / " << smokes << "\n";
                return stage_failure(__FILE__, __LINE__);
            }

            // SV-001 exit check 0x06B76A -> 0x0D410C -> 0x06AD62 -> 0x06ADA2 (destroyed hull reason 0)
            reset_env(*ram);
            write_wide_cull(0x069B9CU);
            pw16(0x069BB4U, 0U); pw16(0x069BB6U, 0U); pw16(0x069BB8U, 0x0010U); pw16(0x069BBAU, 0x0010U);
            pw16(0x069BD4U + 0x06U, 0U);
            pw32(0x069B4CU + 0x1CU, 0x069B90U);
            write_empty_hurt(0x069B90U);
            pw32(0x069BFCU + 8U, 0x069D00U);
            write_hold(0x069D00U);
            const std::uint32_t tank = 0x00103954U;
            rw32(*ram, tank, 0x0006B020U);
            rw32(*ram, tank + 0x38U, kPrimaryTerrainGridObjectAddress);
            rw32(*ram, tank + 0x70U, 0x00069BFCU);
            rw16(*ram, tank + 0x6CU, 0U);
            rw16(*ram, tank + 0x7CU, 0U);
            ram->bytes[tank + 0x13U - 0x100000U] = 0x40U;
            ram->bytes[tank + 0x14U - 0x100000U] = 0x80U;
            ram->bytes[tank + 0x58U - 0x100000U] = 0x02U;
            rw16(*ram, tank + 0x7AU, 0x0380U);
            rw16(*ram, 0x0010E882U, static_cast<std::uint16_t>(tank & 0xFFFFU));
            ram->bytes[0xF000U] = 0U;
            if (!run_attached_part_actor_in_work_ram(*ram, lp1, lp2, tank, 0U).ok ||
                rg32(*ram, tank) != 0x0006ADA2U ||
                rg16(*ram, 0x0010E882U) != 0U ||
                ram->bytes[0xE882U + 0x1CU] != 2U ||
                ram->bytes[0xE882U + 0x1DU] != 0U ||
                ram->bytes[0xE882U + 0x1EU] != 2U) {
                std::cerr << "subtest11 SV-001 exit 0x0D410C failed h=" << std::hex << rg32(*ram, tank) << "\n";
                return stage_failure(__FILE__, __LINE__);
            }
        }
    }
    return EXIT_SUCCESS;
}
