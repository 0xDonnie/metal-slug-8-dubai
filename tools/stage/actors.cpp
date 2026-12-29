#include "support.h"

int stage_actors() {
    // Slice AR: Title Screen Logo Slam / Zoom / Sparkle Scene (P1 0x077172..0x077AA3) + P2 PRNG Seeder (P2 0x1E0000..0x1E0085)
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>(
                (static_cast<std::uint16_t>(ram->bytes[off]) << 8U) | ram->bytes[off + 1U]);
        };
        const auto r32 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return (static_cast<std::uint32_t>(ram->bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 2U]) << 8U) |
                   ram->bytes[off + 3U];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[addr - kWorkRamBaseAddress] = v;
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[addr - kWorkRamBaseAddress];
        };

        // 1. P2 PRNG Work-RAM seed / draw / bounded Parity against P2RngState across 64 draws.
        if (seed_p2_rng_in_work_ram(*ram, 0U) != 0U ||
            r16(kP2RngSeedCounterAddress) != 0U ||
            r32(kP2RngCursorPtrAddress) != kP2RngTableBaseAddress + 108U) {
            return stage_failure(__FILE__, __LINE__);
        }
        P2RngState ref_rng{};
        for (std::size_t i = 0U; i < 55U; ++i) {
            ref_rng.words[i] = r16(kP2RngTableBaseAddress + static_cast<std::uint32_t>(i) * 2U);
        }
        ref_rng.cursor = 54U;
        for (int i = 0; i < 64; ++i) {
            const auto rw = next_p2_rng_word_in_work_ram(*ram);
            const auto sw = next_p2_rng_word(ref_rng);
            if (!rw || !sw || *rw != *sw) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        if (seed_p2_rng_in_work_ram(*ram, 0xFFFFU) != 1U || r16(kP2RngSeedCounterAddress) != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto bd = next_p2_rng_bounded_in_work_ram(*ram, 3U);
        if (!bd || *bd >= 3U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Build synthetic P1 ROM (zero disk reads) and synthetic P2 metasprite at 0x04FCC4 (CPU 0x14FCC4).
        std::vector<std::uint8_t> ar_p1(0x077AA4U, 0U);
        const auto pw16 = [&](std::size_t off, std::uint16_t v) {
            ar_p1[off] = static_cast<std::uint8_t>(v >> 8U);
            ar_p1[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto pw32 = [&](std::size_t off, std::uint32_t v) {
            ar_p1[off + 0U] = static_cast<std::uint8_t>(v >> 24U);
            ar_p1[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ar_p1[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ar_p1[off + 3U] = static_cast<std::uint8_t>(v);
        };
        // Root actor init table terminator (0x00000000) so init_all_object_pools creates clean 104 free nodes + dummy root.
        pw32(kObjectRootActorInitTableOffset, 0U);

        // Minimal valid LSPC sprite config scripts at 0x077172 and 0x07717A: [stride=4, opcode=3] terminators.
        pw16(kTitleLogoInitSpriteConfigOffset + 0U, 4U);
        pw16(kTitleLogoInitSpriteConfigOffset + 2U, 3U);
        pw16(kTitleLogoPostFlashSpriteConfigOffset + 0U, 4U);
        pw16(kTitleLogoPostFlashSpriteConfigOffset + 2U, 3U);

        // 10 letter target positions (0x07742C) and timing pairs (flight_frames=12, delay=6 for 0..8; flight=12, delay=6 for 9).
        for (std::uint16_t i = 0U; i < kTitleLogoLetterCount; ++i) {
            pw16(kTitleLogoLetterTargetPosTableOffset + i * 4U + 0U, static_cast<std::uint16_t>(0x0044U + i * 0x10U));
            pw16(kTitleLogoLetterTargetPosTableOffset + i * 4U + 2U, 0x0180U);
            pw16(kTitleLogoLetterTimingTableOffset + i * 4U + 0U, 12U);
            pw16(kTitleLogoLetterTimingTableOffset + i * 4U + 2U, 6U);
        }
        // Sparkle anim script ptrs at 0x07796C.
        pw32(kTitleLogoSparkleAnimPtrTableOffset + 0U, 0x0007747CU);
        pw32(kTitleLogoSparkleAnimPtrTableOffset + 4U, 0x0007751EU);
        pw32(kTitleLogoSparkleAnimPtrTableOffset + 8U, 0x000775C0U);

        std::vector<std::uint8_t> ar_p2(0x050000U, 0U);
        ar_p2[0x04FCC4U + 0U] = 1U;     // num_rects = 1
        ar_p2[0x04FCC4U + 1U] = 0x10U;  // attr_byte
        ar_p2[0x04FCC4U + 6U] = 1U;     // width = 1 tile
        ar_p2[0x04FCC4U + 7U] = 1U;     // height = 1 tile
        ar_p2[0x04FCC4U + 8U] = 0x10U;
        ar_p2[0x04FCC4U + 9U] = 0x20U;

        if (!init_all_object_pools_in_work_ram(*ram, ar_p1).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        init_palette_system_in_work_ram(*ram);
        reset_lspc_sprite_buffers_in_work_ram(*ram);
        initialize_sound_queue(*ram);

        constexpr std::uint32_t kSceneActor = kObjectDummySlotAddress;

        // 3. init_title_logo_scene seeds RNG, runs LSPC script 0x077172, spawns letter 0 immediately.
        const auto init_scene = init_title_logo_scene_in_work_ram(*ram, ar_p1, kSceneActor);
        if (!init_scene.valid ||
            init_scene.rng_seed_used != 2U ||
            !init_scene.sprite_config.valid ||
            !init_scene.first_tick.valid ||
            !init_scene.first_tick.spawned_letter ||
            init_scene.first_tick.spawned_letter_index != 0U ||
            init_scene.first_tick.letter_flight_frames != 12U ||
            init_scene.first_tick.next_spawn_delay != 6U ||
            init_scene.first_tick.next_handler != kTitleLogoSceneSpawnTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint32_t letter0 = init_scene.first_tick.spawned_letter_actor;

        // Spawn remaining letters 1..9 across 9 * 7 ticks -> transitions to WaitLettersHandler (0x0776E4).
        std::uint32_t letter9 = 0U;
        TitleLogoSceneSpawnTickResult sp_tick{};
        for (int s = 0; s < 63; ++s) {
            sp_tick = tick_title_logo_scene_spawn_in_work_ram(*ram, ar_p1, kSceneActor);
            if (!sp_tick.valid) {
                return stage_failure(__FILE__, __LINE__);
            }
            if (sp_tick.spawned_letter && sp_tick.spawned_letter_index == 9U) {
                letter9 = sp_tick.spawned_letter_actor;
            }
        }
        if (letter9 == 0U || r32(kSceneActor) != kTitleLogoSceneWaitLettersHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Letter 0 init, mid-flight tick, and slam landing (0x10E1 + 32 sparkles).
        const auto l0_init = init_title_logo_letter_in_work_ram(*ram, letter0);
        if (!l0_init.valid || l0_init.next_handler != kTitleLogoLetterFlyTickHandler ||
            !l0_init.palette_alloc_0.valid || !l0_init.palette_alloc_1.valid || !l0_init.tint_update.valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        TitleLogoLetterFlyTickResult l0_tick{};
        for (int t = 1; t <= 12; ++t) {
            l0_tick = tick_title_logo_letter_fly_in_work_ram(*ram, ar_p1, letter0, 0U);
            if (!l0_tick.valid) {
                return stage_failure(__FILE__, __LINE__);
            }
            if (t == 6 && (l0_tick.landed || !l0_tick.anim_vm_called ||
                           l0_tick.anim_vm_callee != kTitleLogoAnimVmCallee || l0_tick.shrink_1c == 0xFFU)) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        if (!l0_tick.landed || l0_tick.sound_request != kTitleLogoLetterSlamSfx ||
            l0_tick.sparkles_spawned != kTitleLogoSparkleBurstCount ||
            l0_tick.shrink_1c != 0xFFU || l0_tick.pos_x_3c != 0x0044U || l0_tick.pos_y_40 != 0x0180U ||
            l0_tick.next_handler != kTitleLogoLetterLandedTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto l0_landed = tick_title_logo_letter_landed_in_work_ram(*ram, letter0);
        if (!l0_landed.valid || l0_landed.anim_vm_callee != kTitleLogoAnimVmCallee) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. Sparkle init & tick (3 sub-particles + preserved anim_speed_26 + despawn on bit 7 of +0x14).
        const std::uint32_t sparkle0 = l0_tick.spawned_sparkle_actors[0];
        const auto spk_init = init_title_logo_sparkle_in_work_ram(*ram, ar_p1, sparkle0, false);
        if (!spk_init.valid || spk_init.next_handler != kTitleLogoSparkleTickHandler ||
            spk_init.first_tick.sub_particles_stepped != 3U || spk_init.first_tick.anim_vm_calls != 3U ||
            r16(sparkle0 + 0x26U) != spk_init.anim_speed_26) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto spk_end = tick_title_logo_sparkle_in_work_ram(*ram, sparkle0, true);
        if (!spk_end.valid || !spk_end.anim_finished_flag_set ||
            !spk_end.despawn_yield || !spk_end.despawn_yield->unlink.valid ||
            spk_end.despawn_yield->resume_address != kObjectFrameLoopAdvanceAddress) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. Final letter 9 slam (0x10E5 + parent +0x5E = 0xFF + 0 sparkles) -> wait flash -> flash setup -> backdrop -> hold!
        if (!init_title_logo_letter_in_work_ram(*ram, letter9).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        TitleLogoLetterFlyTickResult l9_tick{};
        for (int t = 1; t <= 12; ++t) {
            l9_tick = tick_title_logo_letter_fly_in_work_ram(*ram, ar_p1, letter9, 0U);
            if (!l9_tick.valid) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        if (!l9_tick.landed || l9_tick.sound_request != kTitleLogoFinalLetterSlamSfx ||
            l9_tick.sparkles_spawned != 0U || !l9_tick.notified_parent ||
            r8(kSceneActor + 0x5EU) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto wait_hit = tick_title_logo_scene_wait_letters_in_work_ram(*ram, kSceneActor);
        if (!wait_hit.valid || !wait_hit.flash_started ||
            wait_hit.next_handler != kTitleLogoSceneFlashSetupHandler ||
            !wait_hit.fade_result || wait_hit.fade_result->remaining_steps != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto flash_setup = setup_title_logo_scene_flash_in_work_ram(*ram, ar_p1, kSceneActor);
        if (!flash_setup.valid || !flash_setup.freed_descendants.valid ||
            flash_setup.scene_script_callee != kTitleLogoSceneScriptCallee ||
            flash_setup.scene_script_a0 != kTitleLogoSceneScriptAddress ||
            flash_setup.next_handler != kTitleLogoSceneHoldInitHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (flash_setup.freed_descendants.freed_descendants != 41U) { // 10 letters + 31 remaining sparkles
            return stage_failure(__FILE__, __LINE__);
        }

        const auto bd_init = init_title_logo_backdrop_in_work_ram(
            *ram, ar_p1, ar_p2, flash_setup.spawned_backdrop_actor);
        if (!bd_init.valid || bd_init.next_handler != kTitleLogoBackdropTickHandler ||
            (r8(flash_setup.spawned_backdrop_actor + 0x13U) & 0x04U) == 0U ||
            r16(flash_setup.spawned_backdrop_actor + 0x3CU) != 0x00A0U ||
            r16(flash_setup.spawned_backdrop_actor + 0x40U) != 0x0160U ||
            !bd_init.first_tick.submit.committed) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Hold init (on dedicated child so it can notify kSceneActor and self-despawn via 0x0023B0).
        const auto hold_alloc = allocate_object_in_work_ram(*ram, 0U, 0U, kTitleLogoSceneHoldInitHandler, kSceneActor);
        if (!hold_alloc || !hold_alloc->carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kSceneActor + 0x5EU, 0U);
        const auto hold_init = init_title_logo_scene_hold_in_work_ram(*ram, hold_alloc->a0);
        if (!hold_init.valid || !hold_init.palette_alloc.valid ||
            r16(hold_alloc->a0 + 0x3CU) != 0x0120U ||
            r16(hold_alloc->a0 + 0x40U) != 0x0130U ||
            hold_init.fade_in.remaining_steps != 0x10U ||
            hold_init.first_tick.finished) {
            return stage_failure(__FILE__, __LINE__);
        }
        TitleLogoSceneHoldTickResult hold_tick{};
        for (int h = 0; h < 120; ++h) {
            hold_tick = tick_title_logo_scene_hold_in_work_ram(*ram, hold_alloc->a0);
            if (!hold_tick.valid) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        if (!hold_tick.finished || hold_tick.notified_parent != kSceneActor ||
            r8(kSceneActor + 0x5EU) != 0xFFU ||
            !hold_tick.despawn_yield || !hold_tick.despawn_yield->unlink.valid ||
            hold_tick.despawn_yield->resume_address != kObjectFrameLoopAdvanceAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AS: Stage Water Palette Selector (P1 0x08FD76..0x08FE43) & Water Wake / Splash Actors (P1 0x076A1E..0x077171)
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[addr - kWorkRamBaseAddress];
        };
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>(
                (static_cast<std::uint16_t>(ram->bytes[off]) << 8U) | ram->bytes[off + 1U]);
        };
        const auto r32 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return (static_cast<std::uint32_t>(ram->bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 2U]) << 8U) |
                   ram->bytes[off + 3U];
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto w32 = [&](std::uint32_t addr, std::uint32_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off + 0U] = static_cast<std::uint8_t>(v >> 24U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ram->bytes[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 3U] = static_cast<std::uint8_t>(v);
        };

        // 1. All 8 branches of select_stage_water_palettes_in_work_ram.
        struct WaterPalCase { std::uint16_t m, v, s; bool c; std::uint16_t d0, d1; };
        constexpr WaterPalCase kPalCases[8] = {
            {1U, 0U, 0x0000U, true,  0x014BU, 0x0151U},
            {1U, 1U, 0x0000U, false, 0x0210U, 0x020CU},
            {2U, 3U, 0x0000U, true,  0x014CU, 0x0152U},
            {3U, 0U, 0x0000U, true,  0x014AU, 0x0150U},
            {4U, 2U, 0x0000U, true,  0x014DU, 0x0153U},
            {5U, 0U, 0x06FFU, true,  0x014EU, 0x0154U},
            {5U, 0U, 0x0700U, true,  0x0165U, 0x0166U},
            {5U, 1U, 0x0000U, true,  0x014FU, 0x0155U},
        };
        for (const auto& tc : kPalCases) {
            w16(kStageWaterModeWordAddress, tc.m);
            w16(kStageWaterVariantWordAddress, tc.v);
            w16(kStageWaterScrollWordAddress, tc.s);
            const auto sel = select_stage_water_palettes_in_work_ram(*ram);
            if (sel.carry != tc.c || sel.palette_d0 != tc.d0 || sel.palette_d1 != tc.d1) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        w16(kStageWaterModeWordAddress, 6U);
        if (select_stage_water_palettes_in_work_ram(*ram).carry) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Synthetic P1 ROM with 4-entry pointer tables (zero disk reads).
        std::vector<std::uint8_t> as_p1(0x077172U, 0U);
        const auto pw32 = [&](std::size_t off, std::uint32_t v) {
            as_p1[off + 0U] = static_cast<std::uint8_t>(v >> 24U);
            as_p1[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            as_p1[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            as_p1[off + 3U] = static_cast<std::uint8_t>(v);
        };
        pw32(kObjectRootActorInitTableOffset, 0U);
        for (std::size_t i = 0U; i < 4U; ++i) {
            pw32(kWaterWakeEnterAnimPtrTableOffset + i * 4U, static_cast<std::uint32_t>(0x00076B40U + i * 0x20U));
            pw32(kWaterWakeLoopAnimPtrTableOffset + i * 4U, static_cast<std::uint32_t>(0x00076A1EU + i * 0x2EU));
            pw32(kWaterWakeExitAnimPtrTableOffset + i * 4U, static_cast<std::uint32_t>(0x00076B40U + i * 0x30U));
            pw32(kWaterSplashAnimPtrTableOffset + i * 4U, static_cast<std::uint32_t>(0x000079EEU + i * 0x40U));
        }

        if (!init_all_object_pools_in_work_ram(*ram, as_p1).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        init_palette_system_in_work_ram(*ram);
        seed_p2_rng_in_work_ram(*ram, 0U);

        // Self-link explicit parent 0x001013EC as a root slot for water splash spawning.
        w32(kWaterSplashExplicitParent, 0x00080000U);
        w32(kWaterSplashExplicitParent + 0x04U, kWaterSplashExplicitParent);
        w32(kWaterSplashExplicitParent + 0x08U, kWaterSplashExplicitParent);
        w32(kWaterSplashExplicitParent + 0x0CU, kWaterSplashExplicitParent);
        w16(kWaterSplashExplicitParent + 0x10U, 0U);

        constexpr std::uint32_t kParent = kObjectDummySlotAddress;
        w32(kParent, 0x00080000U);
        w32(kParent + 0x28U, 0x00A00000U);
        w32(kParent + 0x2CU, 0x01040000U);
        w32(kParent + 0x3CU, 0x00A00000U);
        w32(kParent + 0x40U, 0x01040000U);
        w16(kParent + 0x1EU, 0x2345U);

        // 3. spawn_water_wake_for_size: mode 6 misses; mode 5 area 0 >= 0x700 spawns wake under 0x076E88.
        const auto wake_dry = spawn_water_wake_for_size_in_work_ram(*ram, kParent, 3U);
        if (!wake_dry.valid || wake_dry.carry || wake_dry.spawned) {
            return stage_failure(__FILE__, __LINE__);
        }
        w16(kStageWaterModeWordAddress, 5U);
        w16(kStageWaterVariantWordAddress, 0U);
        w16(kStageWaterScrollWordAddress, 0x0800U);
        const auto wake_sp = spawn_water_wake_for_size_in_work_ram(*ram, kParent, 3U);
        if (!wake_sp.valid || wake_sp.carry || !wake_sp.spawned ||
            r16(wake_sp.child_address + 0x6CU) != 3U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint32_t wake = wake_sp.child_address;

        // 4. probe_water_surface_column: miss after 3 calls; hit on 2nd attempt climbing to top edge - 1.
        const WaterSurfaceQuery miss_query = [](std::uint32_t d0, std::uint32_t d1, std::uint32_t, std::uint16_t) {
            return WaterSurfaceProbeResult{false, d0, d1, 0U};
        };
        const auto col_miss = probe_water_surface_column_in_work_ram(*ram, kParent, miss_query);
        if (!col_miss.valid || col_miss.carry || col_miss.query_calls != 3U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const WaterSurfaceQuery band_query = [](std::uint32_t d0, std::uint32_t d1, std::uint32_t, std::uint16_t) {
            // Valid only in [0x01080000, 0x01180000) -> parent_y-1 = 0x01030000 misses, +8px = 0x010B0000 hits,
            // climbs +8px to 0x01130000 (hit) then 0x011B0000 (miss -> exits with d1 = 0x0117FFFF).
            const bool inside = (d1 >= 0x01080000U && d1 < 0x01180000U);
            return WaterSurfaceProbeResult{inside, d0, d1, 0U};
        };
        const auto col_hit = probe_water_surface_column_in_work_ram(*ram, kParent, band_query);
        if (!col_hit.valid || !col_hit.carry || col_hit.d1 != 0x0117FFFFU || col_hit.query_calls != 4U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. Full Wake Lifecycle: init -> idle miss -> idle hit (enter) -> enter tick -> moving loop -> exit -> parent death.
        const auto wi_miss = init_water_wake_actor_in_work_ram(*ram, as_p1, wake, miss_query);
        if (!wi_miss.valid || wi_miss.surface_found || wi_miss.next_handler != kWaterWakeIdleHandler ||
            !wi_miss.palette_alloc ||
            wi_miss.palette_alloc->palette_rom_address != (kPaletteRomBankedBaseAddress + (0x0165U << 5U)) ||
            r16(wake + 0x1EU) != 0x1001U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Dynamic terrain origin delta test: surface at y in [0x01000000, 0x01080000), a0 = kDynTerrain.
        constexpr std::uint32_t kDynTerrain = 0x00101450U;
        w32(kDynTerrain + 0x14U, 0x00020000U); // +2 px terrain X origin
        const WaterSurfaceQuery wake_band = [&](std::uint32_t d0, std::uint32_t d1, std::uint32_t, std::uint16_t) {
            const bool inside = (d1 >= 0x01000000U && d1 < 0x01080000U);
            return WaterSurfaceProbeResult{inside, d0, d1, kDynTerrain};
        };
        const auto wi_hit = tick_water_wake_idle_in_work_ram(*ram, as_p1, wake, wake_band);
        if (!wi_hit.valid || !wi_hit.surface_found || wi_hit.next_handler != kWaterWakeEnterTickHandler ||
            r32(wake + 0x20U) != 0x00076BA0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // parent+0x40 = 0x01040000, wake+0x40 = 0x0107FFFF -> raw_y = 0x0005FFFF (< 0xA0000 -> proportional shrink_1c < 0xFF).
        const auto we_mid = tick_water_wake_enter_in_work_ram(*ram, wake, wake_band, false);
        if (!we_mid.valid || !we_mid.on_surface_6e || !we_mid.anim_vm_called ||
            r8(wake + 0x1CU) >= 0xFFU || r16(wake + 0x1EU) != 0x2345U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Finish enter anim while on surface -> transitions to kWaterWakeLoopInitHandler.
        const auto we_fin = tick_water_wake_enter_in_work_ram(*ram, wake, wake_band, true);
        if (!we_fin.valid || we_fin.next_handler != kWaterWakeLoopInitHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Moving parent velocity selects kWaterWakeMovingLoopAnimScript (0x00076AD6) for size 3, RNG speed in [0x40..0xBF].
        w32(kParent + 0x30U, 0x00010000U);
        const auto wl_init = init_water_wake_loop_in_work_ram(*ram, as_p1, wake, wake_band);
        if (!wl_init.valid || !wl_init.on_surface_6e ||
            r32(wake + 0x20U) != kWaterWakeMovingLoopAnimScript ||
            wl_init.next_handler != kWaterWakeLoopTickHandler ||
            r16(wake + 0x26U) < 0x0040U || r16(wake + 0x26U) > 0x00BFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Leave water surface -> transitions to kWaterWakeExitInitHandler -> exit -> finishes back to idle -> parent death despawns.
        const auto wl_off = tick_water_wake_loop_in_work_ram(*ram, wake, miss_query);
        if (!wl_off.valid || wl_off.on_surface_6e || wl_off.next_handler != kWaterWakeExitInitHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto wex_init = init_water_wake_exit_in_work_ram(*ram, as_p1, wake, miss_query, true);
        if (!wex_init.valid || !wex_init.anim_vm_called || wex_init.next_handler != kWaterWakeIdleHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        w32(kParent, kObjectDeadHandlerAddress);
        const auto wake_dead = finish_water_wake_frame_in_work_ram(*ram, wake);
        if (!wake_dead.valid || !wake_dead.despawned ||
            !wake_dead.despawn_yield || !wake_dead.despawn_yield->unlink.valid) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. Water Splash spawn, init, surface follow, and despawn (both surface-miss & anim-finish).
        const auto sp_miss = spawn_water_splash_for_size_in_work_ram(*ram, kParent, 2U, miss_query);
        if (!sp_miss.valid || sp_miss.carry || sp_miss.spawned) {
            return stage_failure(__FILE__, __LINE__);
        }
        w32(kParent + 0x3CU, 0x00A00000U);
        w32(kParent + 0x40U, 0x01080000U);
        const auto sp_hit = spawn_water_splash_for_size_in_work_ram(*ram, kParent, 2U, band_query);
        if (!sp_hit.valid || !sp_hit.carry || !sp_hit.spawned ||
            r16(sp_hit.child_address + 0x6CU) != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint32_t splash = sp_hit.child_address;
        const auto si = init_water_splash_actor_in_work_ram(*ram, as_p1, splash, band_query, false);
        if (!si.valid || !si.surface_found || !si.palette_alloc ||
            si.palette_alloc->palette_rom_address != (kPaletteRomBankedBaseAddress + (0x0166U << 5U)) ||
            r16(splash + 0x26U) != 0x0108U || si.despawned ||
            r32(splash + 0x30U) != 0U || r32(splash + 0x34U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto s_fin = tick_water_splash_actor_in_work_ram(*ram, splash, band_query, true);
        if (!s_fin.valid || !s_fin.despawned ||
            !s_fin.despawn_yield || !s_fin.despawn_yield->unlink.valid) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AT: Rolling Bomb A/B & Hovering Water-Sensitive Missile Actors (P1 0x076214..0x076A1D)
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[addr - kWorkRamBaseAddress];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[addr - kWorkRamBaseAddress] = v;
        };
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>(
                (static_cast<std::uint16_t>(ram->bytes[off]) << 8U) | ram->bytes[off + 1U]);
        };
        const auto r32 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return (static_cast<std::uint32_t>(ram->bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 2U]) << 8U) |
                   ram->bytes[off + 3U];
        };
        const auto w32 = [&](std::uint32_t addr, std::uint32_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off + 0U] = static_cast<std::uint8_t>(v >> 24U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ram->bytes[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 3U] = static_cast<std::uint8_t>(v);
        };

        // Build synthetic P1 ROM covering 0x076214..0x077B1C + synthetic 512-byte P2 atan2 buffer (zero disk reads).
        std::vector<std::uint8_t> at_p1(kCombatDamageCompatibilityMatrixOffset + kCombatDamageCompatibilityMatrixSize, 0xFFU);
        std::vector<std::uint8_t> at_p2(kP2Atan2TablesSize, 0U);
        const auto pw16 = [&](std::size_t off, std::uint16_t v) {
            at_p1[off] = static_cast<std::uint8_t>(v >> 8U);
            at_p1[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto pw32 = [&](std::size_t off, std::uint32_t v) {
            at_p1[off + 0U] = static_cast<std::uint8_t>(v >> 24U);
            at_p1[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            at_p1[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            at_p1[off + 3U] = static_cast<std::uint8_t>(v);
        };
        pw32(kObjectRootActorInitTableOffset, 0U);
        const auto write_box = [&](std::size_t off) {
            pw16(off + 0U, static_cast<std::uint16_t>(-8));
            pw16(off + 2U, static_cast<std::uint16_t>(-8));
            pw16(off + 4U, 16U);
            pw16(off + 6U, 16U);
            pw16(off + 8U, 9U);
            pw16(off + 10U, 0xFFFFU);
        };
        write_box(kRollingBombBContactAttackBoxOffset);
        write_box(kRollingBombBBlastAttackBoxOffset);
        write_box(kRollingBombAContactAttackBoxOffset);
        write_box(kHoverMissileAttackBoxOffset);
        at_p1[kHoverMissileHurtboxOffset + 0U] = 0U;
        at_p1[kHoverMissileHurtboxOffset + 1U] = 1U;
        pw16(kHoverMissileHurtboxOffset + 2U, static_cast<std::uint16_t>(-8));
        pw16(kHoverMissileHurtboxOffset + 4U, static_cast<std::uint16_t>(-8));
        pw16(kHoverMissileHurtboxOffset + 6U, 16U);
        pw16(kHoverMissileHurtboxOffset + 8U, 16U);
        pw16(kHoverMissileHurtboxOffset + 10U, 0x8000U);

        if (!init_all_object_pools_in_work_ram(*ram, at_p1).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        init_palette_system_in_work_ram(*ram);
        init_combat_system_in_work_ram(*ram);
        initialize_sound_queue(*ram);

        w32(kOrdnanceExplicitParent, 0x00080000U);
        w32(kOrdnanceExplicitParent + 0x04U, kOrdnanceExplicitParent);
        w32(kOrdnanceExplicitParent + 0x08U, kOrdnanceExplicitParent);
        w32(kOrdnanceExplicitParent + 0x0CU, kOrdnanceExplicitParent);

        constexpr std::uint32_t kLauncher = kObjectDummySlotAddress;
        w32(kLauncher, 0x00080000U);
        w32(kLauncher + 0x3CU, 0x00A00000U);
        w32(kLauncher + 0x40U, 0x01600000U);
        w32(kLauncher + 0x44U, 0x00A00000U);
        w32(kLauncher + 0x48U, 0x01600000U);
        w8(kLauncher + 0x13U, 0x01U); // facing right
        w8(kLauncher + 0x66U, 0x5AU);

        // 1. Rolling Bomb A: spawn (+8, 0x1C), init (3 palettes, shrink 0x40), tick (cycle/shrink/spin), detonate (0x1085).
        const auto ba_sp = spawn_rolling_bomb_a_in_work_ram(*ram, kLauncher);
        if (!ba_sp.valid || !ba_sp.spawned || ba_sp.offset_x != 8 || ba_sp.offset_y != 0x1C ||
            r8(ba_sp.child_address + 0x66U) != 0x5AU) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint32_t ba = ba_sp.child_address;
        const auto ba_init = init_rolling_bomb_a_in_work_ram(*ram, at_p1, at_p2, ba, 5U);
        if (!ba_init.valid || ba_init.palette_allocs.size() != 3U || ba_init.assigned_hp_4e != 5U ||
            r8(ba + 0x1CU) != 0x48U || r8(ba + 0x1DU) != 0x48U || r32(ba + 0x34U) != 0xFFFE0000U ||
            ba_init.first_tick.next_handler != kRollingBombATickHandler || ba_init.first_tick.triggered_detonate) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Palette cycle 1->2->0 and grounded spin coupling + direction reversal trigger.
        w8(ba + 0x13U, static_cast<std::uint8_t>(r8(ba + 0x13U) | 0x40U));
        const auto ba_t2 = tick_rolling_bomb_a_in_work_ram(*ram, at_p1, at_p2, ba);
        if (!ba_t2.valid || r16(ba + 0x70U) != 2U || r8(ba + 0x12U) != r8(ba + 0x19U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        w32(ba + 0x30U, static_cast<std::uint32_t>(-0x00010000)); // reverse while facing right -> detonate
        const auto ba_rev = tick_rolling_bomb_a_in_work_ram(*ram, at_p1, at_p2, ba);
        if (!ba_rev.valid || !ba_rev.triggered_detonate || ba_rev.next_handler != kRollingBombADetonateHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto ba_det = detonate_rolling_bomb_a_in_work_ram(*ram, ba, 0U);
        if (!ba_det.valid || ba_det.sound_request != kRollingBombADetonateSfx ||
            ba_det.explosion_tail_callee != kOrdnanceExplosionAltCallee ||
            r16(ba + 0x1EU) != 0x1001U || !ba_det.palette_release.valid) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Rolling Bomb B: spawn (0, 0x14), init, buoyancy tick, wall detonate, blast 0x76230, offscreen cull.
        w8(kLauncher + 0x13U, 0x00U); // facing left
        const auto bb_sp = spawn_rolling_bomb_b_in_work_ram(*ram, kLauncher);
        if (!bb_sp.valid || !bb_sp.spawned || bb_sp.offset_x != 0 || bb_sp.offset_y != 0x14) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint32_t bb = bb_sp.child_address;
        const auto bb_init = init_rolling_bomb_b_in_work_ram(*ram, at_p1, at_p2, bb, 3U);
        if (!bb_init.valid || bb_init.palette_allocs.size() != 1U ||
            static_cast<std::int32_t>(r32(bb + 0x34U)) >= 0x00020000 ||
            bb_init.first_tick.next_handler != kRollingBombBTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(bb + 0x14U, static_cast<std::uint8_t>(r8(bb + 0x14U) | 0x01U));
        const auto bb_hit = tick_rolling_bomb_b_in_work_ram(*ram, at_p1, at_p2, bb);
        if (!bb_hit.valid || !bb_hit.triggered_detonate || bb_hit.next_handler != kRollingBombBDetonateHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto bb_det = detonate_rolling_bomb_b_in_work_ram(*ram, at_p1, at_p2, bb, 0U);
        if (!bb_det.valid || !bb_det.blast_attack_result || !bb_det.blast_attack_result->valid ||
            bb_det.sound_request != kOrdnanceStandardDetonateSfx ||
            bb_det.explosion_tail_callee != kOrdnanceExplosionSmallCallee) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. Hover Missile: spawn (0, 0x2C), init, PD altitude + tilt 0/1/2, hit bounce, water splash abort, detonate.
        w8(kLauncher + 0x13U, 0x01U);
        const auto hm_sp = spawn_hover_missile_in_work_ram(*ram, kLauncher);
        if (!hm_sp.valid || !hm_sp.spawned || hm_sp.offset_x != 0 || hm_sp.offset_y != 0x2C) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint32_t hm = hm_sp.child_address;
        const WaterSurfaceQuery dry_q = [](std::uint32_t d0, std::uint32_t d1, std::uint32_t, std::uint16_t) {
            return WaterSurfaceProbeResult{false, d0, d1, 0U};
        };
        const auto hm_init = init_hover_missile_in_work_ram(*ram, at_p1, at_p2, hm, dry_q, -24);
        if (!hm_init.valid || r32(hm + 0x60U) != 0x00060000U ||
            r32(hm + 0x50U) != kHoverMissileHurtboxOffset ||
            hm_init.first_tick.hit_water || !hm_init.first_tick.hurtbox_result ||
            hm_init.first_tick.next_handler != kHoverMissileTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Negative floor error -> tilt == 0.
        w32(hm + 0x34U, static_cast<std::uint32_t>(-0x00080000));
        const auto hm_up = tick_hover_missile_in_work_ram(*ram, at_p1, at_p2, hm, dry_q, std::nullopt);
        if (!hm_up.valid || hm_up.hover_tilt_6c != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Water surface hit -> splashes, releases palettes, sets next_handler == 0x507E.
        const WaterSurfaceQuery wet_q = [](std::uint32_t d0, std::uint32_t d1, std::uint32_t, std::uint16_t) {
            const bool inside = (d1 >= 0x01800000U && d1 < 0x01980000U);
            return WaterSurfaceProbeResult{inside, d0, d1, 0U};
        };
        const auto hm_wet = tick_hover_missile_in_work_ram(*ram, at_p1, at_p2, hm, wet_q, -24);
        if (!hm_wet.valid || !hm_wet.hit_water || hm_wet.next_handler != kOrdnanceExplosionSmallCallee ||
            !hm_wet.palette_release || !hm_wet.palette_release->valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Explicit detonate handler on a fresh missile.
        const auto hm_sp2 = spawn_hover_missile_in_work_ram(*ram, kLauncher);
        if (!hm_sp2.valid || !hm_sp2.spawned) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto hm2_det = detonate_hover_missile_in_work_ram(*ram, hm_sp2.child_address, 0U);
        if (!hm2_det.valid || hm2_det.sound_request != kOrdnanceStandardDetonateSfx ||
            hm2_det.explosion_tail_callee != kOrdnanceExplosionSmallCallee) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AU: Targeted Arcing Grenade (0x075DA0..0x076017) & Timed Landmine (0x076018..0x076213)
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[addr - kWorkRamBaseAddress];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[addr - kWorkRamBaseAddress] = v;
        };
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>(
                (static_cast<std::uint16_t>(ram->bytes[off]) << 8U) | ram->bytes[off + 1U]);
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off + 0U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto r32 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return (static_cast<std::uint32_t>(ram->bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram->bytes[off + 2U]) << 8U) |
                   ram->bytes[off + 3U];
        };
        const auto w32 = [&](std::uint32_t addr, std::uint32_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off + 0U] = static_cast<std::uint8_t>(v >> 24U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ram->bytes[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 3U] = static_cast<std::uint8_t>(v);
        };

        std::vector<std::uint8_t> au_p1(kCombatDamageCompatibilityMatrixOffset + kCombatDamageCompatibilityMatrixSize, 0xFFU);
        std::vector<std::uint8_t> au_p2(kP2Atan2TablesSize, 0U);
        const auto pw16 = [&](std::size_t off, std::uint16_t v) {
            au_p1[off] = static_cast<std::uint8_t>(v >> 8U);
            au_p1[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto pw32 = [&](std::size_t off, std::uint32_t v) {
            au_p1[off + 0U] = static_cast<std::uint8_t>(v >> 24U);
            au_p1[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            au_p1[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            au_p1[off + 3U] = static_cast<std::uint8_t>(v);
        };
        pw32(kObjectRootActorInitTableOffset, 0U);
        const auto write_box = [&](std::size_t off) {
            pw16(off + 0U, static_cast<std::uint16_t>(-8));
            pw16(off + 2U, static_cast<std::uint16_t>(-8));
            pw16(off + 4U, 16U);
            pw16(off + 6U, 16U);
            pw16(off + 8U, 9U);
            pw16(off + 10U, 0xFFFFU);
        };
        write_box(kArcGrenadeAttackBoxOffset);
        write_box(kLandmineBlastAttackBoxOffset);

        if (!init_all_object_pools_in_work_ram(*ram, au_p1).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        init_palette_system_in_work_ram(*ram);
        init_combat_system_in_work_ram(*ram);
        initialize_sound_queue(*ram);

        // Self-link explicit ordnance parent 0x1013EC (zero +0x10 for refresh_motion).
        w32(kOrdnanceExplicitParent, 0x00080000U);
        w32(kOrdnanceExplicitParent + 0x04U, kOrdnanceExplicitParent);
        w32(kOrdnanceExplicitParent + 0x08U, kOrdnanceExplicitParent);
        w32(kOrdnanceExplicitParent + 0x0CU, kOrdnanceExplicitParent);

        constexpr std::uint32_t kLauncher = kObjectDummySlotAddress;
        w32(kLauncher, 0x00080000U);
        w8(kLauncher + 0x13U, 0x01U); // facing right
        w32(kLauncher + 0x3CU, 0x00A00000U);
        w32(kLauncher + 0x40U, 0x01600000U);
        w32(kLauncher + 0x44U, 0x00A00000U);
        w32(kLauncher + 0x48U, 0x01600000U);

        // 1. Arc Grenade spawners type 0/1/2 + no-target fallback (d1=0x40, d0=0x20).
        const auto g0_sp = spawn_arc_grenade_type0_in_work_ram(*ram, kLauncher);
        const auto g1_sp = spawn_arc_grenade_type1_in_work_ram(*ram, kLauncher);
        const auto g2_sp = spawn_arc_grenade_type2_in_work_ram(*ram, kLauncher);
        if (!g0_sp.valid || !g0_sp.spawned || g0_sp.offset_y != 0x20 || r16(g0_sp.child_address + 0x6CU) != 0U ||
            !g1_sp.valid || !g1_sp.spawned || g1_sp.offset_y != 0x18 || r16(g1_sp.child_address + 0x6CU) != 1U ||
            !g2_sp.valid || !g2_sp.spawned || g2_sp.offset_y != 0x20 || r16(g2_sp.child_address + 0x6CU) != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto g0_init = init_arc_grenade_in_work_ram(*ram, au_p1, au_p2, g0_sp.child_address);
        if (!g0_init.valid || g0_init.palette_allocs.size() != 3U || g0_init.flipped_facing_for_type ||
            !g0_init.target_selection.none_carry ||
            g0_init.arc_vy_param_d1 != 0x0040U || g0_init.arc_vx_param_d0 != 0x0020U ||
            g0_init.initial_vx != static_cast<std::int32_t>(0x00200000U >> 5U) ||
            g0_init.initial_vy != static_cast<std::int32_t>(0x0040U * 0x1B33U) ||
            g0_init.first_tick.next_handler != kArcGrenadeTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Type 2 flips facing bit 0 -> negative vx; plus target in box with dy > 0x60 -> d1=0x70.
        w32(kPlayer1ActorSlotAddress, 0x0009390AU);
        w8(kPlayer1ActorSlotAddress + 0x14U, 0x00U);
        w32(kPlayer1ActorSlotAddress + 0x3CU, 0x00600000U); // dx = -0x40 (abs 0x40)
        w32(kPlayer1ActorSlotAddress + 0x40U, 0x01F00000U); // dy = 0x70 > 0x60 -> d1 = 0x70
        const auto g2_init = init_arc_grenade_in_work_ram(*ram, au_p1, au_p2, g2_sp.child_address);
        if (!g2_init.valid || !g2_init.flipped_facing_for_type || g2_init.target_selection.none_carry ||
            g2_init.arc_vy_param_d1 != 0x0070U || g2_init.initial_vx >= 0) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Test actor_y > 0x01A0 branch -> d1 = 0x0040U (place P1 at x=0x00E0 in front of right-facing type 1).
        w32(kLauncher + 0x40U, 0x01B00000U);
        const auto g3_sp = spawn_arc_grenade_type1_in_work_ram(*ram, kLauncher);
        w32(kPlayer1ActorSlotAddress + 0x3CU, 0x00E00000U);
        w32(kPlayer1ActorSlotAddress + 0x40U, 0x01D00000U);
        const auto g3_init = init_arc_grenade_in_work_ram(*ram, au_p1, au_p2, g3_sp.child_address);
        if (!g3_init.valid || g3_init.target_selection.none_carry || g3_init.arc_vy_param_d1 != 0x0040U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3-palette triangle wave (0x10000E & 3 -> 0, 1, 2, 1) + ground hit + freeze + detonate paths.
        const std::uint32_t g0 = g0_sp.child_address;
        w16(0x10000EU, 3U);
        const auto g0_pal3 = tick_arc_grenade_in_work_ram(*ram, au_p1, au_p2, g0);
        if (!g0_pal3.valid || g0_pal3.active_palette_12 != r8(g0 + 0x18U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(g0 + 0x13U, static_cast<std::uint8_t>(r8(g0 + 0x13U) | 0x80U)); // ground detonate bit 7
        const auto g0_ground = tick_arc_grenade_in_work_ram(*ram, au_p1, au_p2, g0);
        if (!g0_ground.valid || !g0_ground.triggered_ground_detonate ||
            g0_ground.next_handler != kArcGrenadeDetonateGroundHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto g0_det = detonate_arc_grenade_ground_in_work_ram(*ram, g0, 0U);
        if (!g0_det.valid || g0_det.sound_request != kArcGrenadeGroundDetonateSfx ||
            g0_det.explosion_tail_callee != kArcGrenadeExplosionTailCallee ||
            r16(g0 + 0x1EU) != 0x1001U || !g0_det.palette_release.valid) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Combat freeze active triggers 0x075FF6 detonate path (Z=0x8820, SFX=0x0000).
        w8(kCombatFreezeActiveFlagAddress, 1U);
        const auto g1_init = init_arc_grenade_in_work_ram(*ram, au_p1, au_p2, g1_sp.child_address);
        if (!g1_init.valid || !g1_init.first_tick.triggered_freeze_detonate ||
            g1_init.first_tick.next_handler != kArcGrenadeDetonateHitOrFreezeHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto g1_det = detonate_arc_grenade_hit_or_freeze_in_work_ram(*ram, g1_sp.child_address, 0U);
        if (!g1_det.valid || g1_det.sound_request != 0U ||
            g1_det.explosion_tail_callee != kArcGrenadeExplosionTailCallee ||
            r16(g1_sp.child_address + 0x1EU) != 0x8820U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kCombatFreezeActiveFlagAddress, 0U);

        // 2. Timed Landmine full lifecycle: spawn -> init -> fall -> armed -> preblast -> blast -> despawn.
        w32(kLauncher + 0x40U, 0x01600000U);
        w8(kLauncher + 0x13U, 0x01U);
        const auto lm_sp = spawn_landmine_in_work_ram(*ram, kLauncher);
        if (!lm_sp.valid || !lm_sp.spawned || lm_sp.offset_x != 0 || lm_sp.offset_y != 0) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint32_t lm = lm_sp.child_address;
        const std::int16_t pre_x28 = static_cast<std::int16_t>(r16(lm + 0x28U));
        const std::int16_t pre_y2c = static_cast<std::int16_t>(r16(lm + 0x2CU));
        const auto lm_init = init_landmine_in_work_ram(*ram, lm);
        if (!lm_init.valid || lm_init.palette_allocs.size() != 2U ||
            static_cast<std::int16_t>(r16(lm + 0x28U)) != static_cast<std::int16_t>(pre_x28 + 0x18) ||
            static_cast<std::int16_t>(r16(lm + 0x2CU)) != static_cast<std::int16_t>(pre_y2c + 0x18) ||
            r32(lm + 0x30U) != 0x00018000U || lm_init.first_tick.transitioned_to_armed ||
            lm_init.first_tick.next_handler != kLandmineFallTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Palette blink toggles +0x12 between +0x17 and +0x18 when (0x10000E & 3) == 0.
        w16(0x10000EU, 0U);
        const std::uint8_t before_pal = r8(lm + 0x12U);
        w8(lm + 0x13U, static_cast<std::uint8_t>(r8(lm + 0x13U) | 0x40U)); // grounded bit 6
        const auto lm_fall_land = tick_landmine_fall_in_work_ram(*ram, lm);
        if (!lm_fall_land.valid || !lm_fall_land.transitioned_to_armed ||
            lm_fall_land.next_handler != kLandmineArmedInitHandler || !lm_fall_land.blinked_palette ||
            lm_fall_land.active_palette_12 == before_pal) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Armed init zeroes velocity and sets fuse = 0x78, then armed tick branches grounded (0x99EE2) vs airborne.
        const auto lm_armed = init_landmine_armed_in_work_ram(*ram, lm, false);
        if (!lm_armed.valid || r32(lm + 0x30U) != 0U || r32(lm + 0x60U) != 0U ||
            lm_armed.remaining_fuse_6c != kLandmineArmedFuseCount ||
            lm_armed.terrain_collision_callee != kTerrainGroundedUnboundedEntryAddress ||
            lm_armed.next_handler != kLandmineArmedTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Decrement fuse from 0 -> 0xFFFF triggers preblast init 0x07618A.
        w16(lm + 0x6CU, 0U);
        const auto lm_arm_trig = tick_landmine_armed_in_work_ram(*ram, lm, true);
        if (!lm_arm_trig.valid || !lm_arm_trig.fuse_decremented || !lm_arm_trig.triggered_preblast ||
            lm_arm_trig.remaining_fuse_6c != 0xFFFFU ||
            lm_arm_trig.next_handler != kLandminePreblastInitHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Preblast hold (anim_vm_carry=false) -> remains in 0x0761A0; then anim_vm_carry=true -> SFX 0x1022,
        // blast attack 0x076A0A, palette release + alloc 0x036B, anim 0x075D3A, blast tick (despawn on carry).
        const auto lm_pre0 = init_landmine_preblast_in_work_ram(*ram, au_p1, au_p2, lm, false, false, 0U);
        if (!lm_pre0.valid || !lm_pre0.motion_refreshed || lm_pre0.triggered_blast ||
            lm_pre0.next_handler != kLandminePreblastTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto lm_pre1 = tick_landmine_preblast_in_work_ram(*ram, au_p1, au_p2, lm, true, true, 0U);
        if (!lm_pre1.valid || !lm_pre1.triggered_blast || !lm_pre1.sound_result ||
            *lm_pre1.sound_result == SoundRequestResult::invalid_index ||
            !lm_pre1.blast_attack_result || !lm_pre1.blast_attack_result->valid ||
            !lm_pre1.palette_release || !lm_pre1.palette_release->valid ||
            !lm_pre1.blast_palette_alloc || !lm_pre1.blast_palette_alloc->valid ||
            r16(lm + 0x1EU) != 0xFFFFU || !lm_pre1.despawned || lm_pre1.next_handler != kObjectDeadHandlerAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
