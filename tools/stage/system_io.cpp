#include "support.h"

int stage_system_io() {

    {
        // Slice W: Core Actor Pool Lifecycle, Z80 Sound Controls, Hit-Flash & Parity.
        auto w_ram_storage = std::make_unique<CartridgeRam>();
        auto& w_ram = *w_ram_storage;
        if (tick_object_dead_handler_in_work_ram(w_ram) != 1U ||
            tick_object_dead_handler_in_work_ram(w_ram) != 2U ||
            w_ram.bytes[0x5AD2U] != 0U || w_ram.bytes[0x5AD3U] != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w_ram.bytes[0x5AD2U] = 0xFFU; w_ram.bytes[0x5AD3U] = 0xFFU;
        if (tick_object_dead_handler_in_work_ram(w_ram) != 0U || w_ram.bytes[0x5AD2U] != 0U ||
            w_ram.bytes[0x5AD3U] != 0U) return stage_failure(__FILE__, __LINE__);
        const auto callbacks = get_object_cleanup_callbacks();
        if (callbacks.first_callee != 0x0008617CU || callbacks.second_callee != 0x0008E57EU) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (reset_object_slot_fields_in_work_ram(w_ram, 0x000FFFFFU) ||
            reset_object_slot_fields_in_work_ram(w_ram, 0x0010FFF0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::fill_n(w_ram.bytes.begin() + 0x2000, kObjectPoolSlotStride, std::uint8_t{0xAA});
        if (!reset_object_slot_fields_in_work_ram(w_ram, 0x00102000U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (w_ram.bytes[0x2013U] != 0U || w_ram.bytes[0x2014U] != 0U ||
            w_ram.bytes[0x201BU] != 0U ||
            w_ram.bytes[0x205EU] != 0U || w_ram.bytes[0x205FU] != 0U ||
            w_ram.bytes[0x201CU] != 0xFFU || w_ram.bytes[0x201DU] != 0xFFU ||
            w_ram.bytes[0x201EU] != 0xFFU || w_ram.bytes[0x201FU] != 0xFFU ||
            w_ram.bytes[0x2028U] != 0U || w_ram.bytes[0x204DU] != 0U ||
            w_ram.bytes[0x204EU] != 0U || w_ram.bytes[0x205AU] != 0xFFU ||
            w_ram.bytes[0x205BU] != 0U || w_ram.bytes[0x205CU] != 0xFFU ||
            w_ram.bytes[0x205DU] != 0xFFU || w_ram.bytes[0x2060U] != 0U ||
            w_ram.bytes[0x2066U] != 0U || w_ram.bytes[0x2067U] != 0xFFU ||
            w_ram.bytes[0x2068U] != 0xFFU || w_ram.bytes[0x2069U] != 0xFFU ||
            w_ram.bytes[0x206CU] != 0U || w_ram.bytes[0x20A7U] != 0U ||
            w_ram.bytes[0x207FU] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Verify init_all_object_pools_in_work_ram rejects short ROM and succeeds with valid P1 table.
        std::vector<std::uint8_t> short_p1(kObjectRootActorInitTableOffset + 10U, 0U);
        if (init_all_object_pools_in_work_ram(w_ram, short_p1).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::vector<std::uint8_t> p1_rom(kObjectRootActorInitTableOffset + kObjectRootActorInitTableSize, 0U);
        const auto write_be_u32 = [](std::vector<std::uint8_t>& buf, std::size_t off, std::uint32_t val) {
            buf[off] = static_cast<std::uint8_t>(val >> 24U);
            buf[off + 1U] = static_cast<std::uint8_t>(val >> 16U);
            buf[off + 2U] = static_cast<std::uint8_t>(val >> 8U);
            buf[off + 3U] = static_cast<std::uint8_t>(val);
        };
        const std::array<std::uint32_t, 8> handlers{
            0x0000159EU, 0x0008E734U, 0x0000214AU, 0x0000214AU,
            0x0000214AU, 0x0000214AU, 0x0000214AU, 0x0000214AU};
        for (std::size_t i = 0; i < 8U; ++i) {
            const std::size_t entry = kObjectRootActorInitTableOffset + i * 16U;
            write_be_u32(p1_rom, entry, static_cast<std::uint32_t>(0x001010A4U + i * kObjectPoolSlotStride));
            write_be_u32(p1_rom, entry + 4U, handlers[i]);
        }
        auto pool_ram_storage = std::make_unique<CartridgeRam>();
        auto& pool_ram = *pool_ram_storage;
        std::fill_n(pool_ram.bytes.begin() + 0x15E4, kObjectPoolSlotStride, std::uint8_t{0x55});
        const auto pool_res = init_all_object_pools_in_work_ram(pool_ram, p1_rom);
        if (!pool_res.valid || pool_res.root_actor_count != 8U ||
            pool_res.free_slot_count != 0x68U ||
            pool_res.free_list_head != 0x0010168CU ||
            pool_res.dummy_slot_address != 0x001015E4U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto read_ram_u32 = [](const CartridgeRam& ram, std::uint32_t addr) {
            const std::uint32_t off = addr - kWorkRamBaseAddress;
            return (static_cast<std::uint32_t>(ram.bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 2U]) << 8U) |
                   static_cast<std::uint32_t>(ram.bytes[off + 3U]);
        };
        // Check circular root doubly-linked list root0 <-> root1 ... <-> root7 <-> root0 and dummy/tail links.
        if (read_ram_u32(pool_ram, 0x001010A4U) != 0x0000159EU ||
            read_ram_u32(pool_ram, 0x0010114CU) != 0x0008E734U ||
            read_ram_u32(pool_ram, 0x001010A4U + 0x04U) != 0x0010153CU ||
            read_ram_u32(pool_ram, 0x001010A4U + 0x08U) != 0x0010114CU ||
            read_ram_u32(pool_ram, 0x0010153CU + 0x08U) != 0x001010A4U ||
            read_ram_u32(pool_ram, 0x001015E4U) != 0x0000214AU ||
            read_ram_u32(pool_ram, 0x001015E4U + 0x04U) != 0x001015E4U ||
            read_ram_u32(pool_ram, 0x001015E4U + 0x08U) != 0x001015E4U ||
            read_ram_u32(pool_ram, 0x001015E4U + 0x0CU) != 0x001015E4U ||
            read_ram_u32(pool_ram, 0x0010168CU + 0x08U) != 0x00101734U ||
            read_ram_u32(pool_ram, 0x00105ACCU - kObjectPoolSlotStride + 0x08U) != 0U ||
            read_ram_u32(pool_ram, 0x00105ACCU) != 0x0010168CU ||
            pool_ram.bytes[0x5AD0U] != 0x00U || pool_ram.bytes[0x5AD1U] != 0x68U ||
            pool_ram.bytes[0x5AD2U] != 0x00U || pool_ram.bytes[0x5AD3U] != 0x00U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Verify Z80 sound controls, clamping, and mute flag.
        auto s_ram_storage = std::make_unique<CartridgeRam>();
        auto& s_ram = *s_ram_storage;
        reset_sound_queue_entry(s_ram);
        if (s_ram.bytes[0x5AD8U] != 0x03U || s_ram.bytes[0x5AFBU] != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (enable_sound_mute_flag_in_work_ram(s_ram) != 0xFFU || s_ram.bytes[0x5AFFU] != 0xFFU ||
            disable_sound_mute_flag_in_work_ram(s_ram) != 0x00U || s_ram.bytes[0x5AFFU] != 0x00U) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (enqueue_sound_cmd_01(s_ram) != QueueResult::queued ||
            enqueue_sound_cmd_06(s_ram) != QueueResult::queued ||
            enqueue_sound_cmd_05(s_ram) != QueueResult::queued) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto pref = request_sound_with_prefix_0c(s_ram, 0x0044U, 0x00U);
        if (pref.prefix_0c_result != QueueResult::queued ||
            pref.request_result != SoundRequestResult::processed) {
            return stage_failure(__FILE__, __LINE__);
        }
        auto fade_ram_storage = std::make_unique<CartridgeRam>();
        auto& fade_ram = *fade_ram_storage;
        fade_ram.bytes[0x5AFCU] = 0xFFU;
        const auto fade = enqueue_sound_fade_in_out(fade_ram, 0xF0U, 0x10U);
        if (fade.clamped_fade_in_step != 0xFFU || fade.clamped_fade_out_step != 0x20U ||
            fade_ram.bytes[0x5AD8U] != 0x07U || fade_ram.bytes[0x5AD9U] != 0xFFU ||
            fade_ram.bytes[0x5ADAU] != 0x08U || fade_ram.bytes[0x5ADBU] != 0x20U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto s0a = enqueue_sound_cmd_0a_or_0b(fade_ram, false, 0x15U);
        const auto s0b = enqueue_sound_cmd_0a_or_0b(fade_ram, true, 0xE0U);
        if (s0a.command != 0x0AU || s0a.clamped_step != 0x35U ||
            s0b.command != 0x0BU || s0b.clamped_step != 0xFFU ||
            fade_ram.bytes[0x5ADCU] != 0x0AU || fade_ram.bytes[0x5ADDU] != 0x35U ||
            fade_ram.bytes[0x5ADEU] != 0x0BU || fade_ram.bytes[0x5ADFU] != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        auto bgm_ram_storage = std::make_unique<CartridgeRam>();
        auto& bgm_ram = *bgm_ram_storage;
        bgm_ram.bytes[0x5AFCU] = 0xFFU;
        if (enqueue_sound_bgm_cmd_09(bgm_ram, 0x12U, 0x34U).active) {
            return stage_failure(__FILE__, __LINE__);
        }
        bgm_ram.bytes[0x0088U] = 1U;
        const auto bgm = enqueue_sound_bgm_cmd_09(bgm_ram, 0x12U, 0xEEU);
        if (!bgm.active || bgm.clamped_d1_step != 0xFFU ||
            bgm_ram.bytes[0x5AD8U] != 0x09U || bgm_ram.bytes[0x5AD9U] != 0xFFU ||
            bgm_ram.bytes[0x5ADAU] != 0x00U || bgm_ram.bytes[0x5ADBU] != 0x12U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Verify hit-flash family, parity toggle, and actor motion node clear.
        auto hf_ram_storage = std::make_unique<CartridgeRam>();
        auto& hf_ram = *hf_ram_storage;
        const std::uint32_t parent_addr = 0x00102000U;
        const std::uint32_t child_addr = 0x00102100U;
        hf_ram.bytes[0x210CU] = 0x00U;
        hf_ram.bytes[0x210DU] = 0x10U;
        hf_ram.bytes[0x210EU] = 0x20U;
        hf_ram.bytes[0x210FU] = 0x00U;
        if (step_actor_hit_flash_from_parent_in_work_ram(hf_ram, child_addr).active) {
            return stage_failure(__FILE__, __LINE__);
        }
        hf_ram.bytes[0x205AU] = 0x01U;
        const auto hf_pos = step_actor_hit_flash_from_parent_in_work_ram(hf_ram, child_addr);
        hf_ram.bytes[0x205AU] = 0x81U;
        const auto hf_neg = step_actor_hit_flash_from_parent_in_work_ram(hf_ram, child_addr);
        if (!hf_pos.valid || !hf_pos.active || hf_pos.child_flash_value != 2U || hf_pos.carry_flash_tint ||
            !hf_neg.valid || !hf_neg.active || hf_neg.child_flash_value != 0x81U || !hf_neg.carry_flash_tint) {
            return stage_failure(__FILE__, __LINE__);
        }
        hf_ram.bytes[0x2112U] = 0x2AU;
        hf_ram.bytes[0x215AU] = 0x05U;
        const auto tint_odd = plan_actor_hit_flash_palette_tint_in_work_ram(hf_ram, child_addr, 0x0105U, 0x0040U);
        const auto dec1 = decrement_actor_hit_flash_in_work_ram(hf_ram, child_addr);
        const auto tint_even = plan_actor_hit_flash_palette_tint_in_work_ram(hf_ram, child_addr, 0x0105U, 0x0040U);
        if (!tint_odd.dispatched || tint_odd.source_palette_d1 != 0x0105U || tint_odd.tint_level_d2 != 0x20U ||
            !dec1.decremented || dec1.remaining_flash != 4U ||
            !tint_even.dispatched || tint_even.source_palette_d1 != 0x0040U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto beg = begin_actor_hit_flash_with_palette_in_work_ram(hf_ram, child_addr, 0x0900U);
        if (!beg.valid || beg.external_callee != 0x00086098U || beg.copied_backup_palette_0x15 != 0x2AU ||
            hf_ram.bytes[0x2112U] != 0x2AU || hf_ram.bytes[0x2115U] != 0x2AU || hf_ram.bytes[0x215AU] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        hf_ram.bytes[0x2112U] = 0x33U;
        hf_ram.bytes[0x215AU] = 0x07U;
        if (!reset_actor_hit_flash_palette_copy_in_work_ram(hf_ram, child_addr) ||
            hf_ram.bytes[0x2115U] != 0x33U || hf_ram.bytes[0x215AU] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (tick_global_parity_toggle_in_work_ram(hf_ram) != 1U ||
            tick_global_parity_toggle_in_work_ram(hf_ram) != 2U ||
            tick_global_parity_toggle_in_work_ram(hf_ram) != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        for (unsigned value=0; value<256; ++value) {
            hf_ram.bytes[0x5B0AU]=static_cast<std::uint8_t>(value);
            if (tick_global_parity_toggle_in_work_ram(hf_ram)!=(value&1U)+1U) return stage_failure(__FILE__, __LINE__);
        }
        std::fill_n(hf_ram.bytes.begin() + 0x2028, 0x2AU, std::uint8_t{0x99});
        if (!clear_actor_motion_node_in_work_ram(hf_ram, parent_addr) ||
            hf_ram.bytes[0x2028U] != 0U || hf_ram.bytes[0x204DU] != 0U ||
            hf_ram.bytes[0x204EU] != 0x99U || hf_ram.bytes[0x2051U] != 0x99U) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::fill(hf_ram.bytes.end() - 0x26, hf_ram.bytes.end(), std::uint8_t{0x99});
        if (!clear_actor_motion_node_in_work_ram(hf_ram, 0x0010FFB2U) ||
            hf_ram.bytes[0xFFDAU] != 0U || hf_ram.bytes[0xFFFFU] != 0U ||
            clear_actor_motion_node_in_work_ram(hf_ram, 0x0010FFB4U)) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    {
        // Slice X: Bootleg Warning Halt, LSPC Sprite Config Pool, Offscreen Culling & Flip Toggles.
        auto x_ram_storage = std::make_unique<CartridgeRam>();
        auto& x_ram = *x_ram_storage;
        std::vector<std::uint8_t> short_rom(kBootlegWarningTextOffset + 10U, 0U);
        if (enter_bootleg_warning_halt_in_work_ram(x_ram, short_rom).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::vector<std::uint8_t> fake_p1(kBootlegWarningTextOffset + kBootlegWarningTextSize, 0U);
        fake_p1[kBootlegWarningPaletteOffset] = 0x80U;
        fake_p1[kBootlegWarningPaletteOffset + 1U] = 0x00U;
        fake_p1[kBootlegWarningPaletteOffset + 2U] = 0x0FU;
        fake_p1[kBootlegWarningPaletteOffset + 3U] = 0xFFU;
        x_ram.bytes[0xFDAFU] = 0x02U;
        const auto bootleg = enter_bootleg_warning_halt_in_work_ram(x_ram, fake_p1);
        if (!bootleg.valid || bootleg.user_mode_10fdaf != 0U || x_ram.bytes[0xFDAFU] != 0U ||
            bootleg.palette_words_400000[0] != 0x8000U || bootleg.palette_words_400000[1] != 0x0FFFU ||
            bootleg.fix_clear_callee != 0x00000FBAU || bootleg.text_draw_callee != 0x00078E7CU ||
            bootleg.first_fix_vram_d0 != 0x7065U || bootleg.second_fix_vram_d0 != 0x7066U ||
            !bootleg.halts_forever) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Verify LSPC pool alloc (low-up and high-down + shortfall clamping) and claim_remaining.
        auto lspc_ram_storage = std::make_unique<CartridgeRam>();
        auto& lspc_ram = *lspc_ram_storage;
        finish_sprite_attribute_reset_in_work_ram(lspc_ram);
        lspc_ram.bytes[kLspcSpritePoolDirectionFlagAddress - kWorkRamBaseAddress] = 0xFFU;
        const auto hi_ok = alloc_lspc_sprite_pool_range_in_work_ram(lspc_ram, 0x0020U);
        lspc_ram.bytes[kLspcSpritePoolDirectionFlagAddress - kWorkRamBaseAddress] = 0x00U;
        const auto lo_ok = alloc_lspc_sprite_pool_range_in_work_ram(lspc_ram, 0x0010U);
        const auto rem = claim_remaining_lspc_sprite_pool_in_work_ram(lspc_ram);
        if (hi_ok.shortfall_d0 != 0U || hi_ok.start_slot_d1 != 0x015CU || hi_ok.end_slot_d2 != 0x017CU ||
            lo_ok.shortfall_d0 != 0U || lo_ok.start_slot_d1 != 0U || lo_ok.end_slot_d2 != 0x0010U ||
            rem.shortfall_d0 != 0x014CU || rem.start_slot_d1 != 0x0010U || rem.end_slot_d2 != 0x015CU) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto lo_over = alloc_lspc_sprite_pool_range_in_work_ram(lspc_ram, 5U);
        if (lo_over.shortfall_d0 != 5U || lo_over.start_slot_d1 != 0x015CU || lo_over.end_slot_d2 != 0x015CU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Verify single config entry error/trap handling and 2-pass LIFO execution.
        const std::array<std::uint8_t, 4> bad_op{0x00, 0x04, 0x00, 0x09};
        const auto bad_act = apply_lspc_sprite_config_entry_in_work_ram(lspc_ram, bad_op, 0U);
        if (!bad_act.valid || !bad_act.trapped ||
            apply_lspc_sprite_config_entry_in_work_ram(lspc_ram, bad_op, 2U).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::array<std::uint8_t, 28> script{
            0x00, 0x06, 0x00, 0x01, 0x00, 0x10,
            0x00, 0x04, 0x00, 0x00,
            0x00, 0x08, 0x00, 0x02, 0x00, 0x04, 0xE1, 0xD0,
            0x00, 0x06, 0x00, 0x01, 0x00, 0x14,
            0x00, 0x00, 0x00, 0x03,
        };
        const auto run = run_lspc_sprite_config_script_in_work_ram(lspc_ram, script);
        if (!run.valid || run.trapped || run.actions.size() != 3U ||
            run.actions[0].opcode != 1U || run.actions[0].d1 != 0x016CU || run.actions[0].d2 != 0x017CU ||
            run.actions[1].opcode != 1U || run.actions[1].d1 != 0U || run.actions[1].d2 != 0x0014U ||
            run.actions[2].opcode != 2U || run.actions[2].d1 != 0x0014U || run.actions[2].d2 != 0x0034U ||
            run.actions[2].a0_descriptor != 0x0004E1D0U ||
            run.remaining_count_d0 != 0x0138U || run.remaining_start_d1 != 0x0034U ||
            run.remaining_end_d2 != 0x016CU) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto vram_clr = clear_lspc_vram_and_reset_sprite_pool_in_work_ram(lspc_ram);
        if (vram_clr.scb1_word_count != 0x8000U || !vram_clr.config_run.valid ||
            !vram_clr.config_run.actions.empty() || vram_clr.config_run.remaining_count_d0 != 0x017CU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Verify offscreen moving-away, offscreen static, H/V flip culling, and bit toggles.
        auto cull_ram_storage = std::make_unique<CartridgeRam>();
        auto& cull_ram = *cull_ram_storage;
        constexpr std::uint32_t actor = 0x00102000U;
        const std::uint32_t abase = actor - kWorkRamBaseAddress;
        const auto set_fp = [&](std::uint32_t off, std::int16_t hi) {
            cull_ram.bytes[abase + off] = static_cast<std::uint8_t>(static_cast<std::uint16_t>(hi) >> 8U);
            cull_ram.bytes[abase + off + 1U] = static_cast<std::uint8_t>(hi);
            cull_ram.bytes[abase + off + 2U] = 0U;
            cull_ram.bytes[abase + off + 3U] = 0U;
        };
        const ActorOffscreenCullBox box{-16, -16, 32, 32};
        // On left edge x=-32 (right=+0, so x+box.off+box.w = -16 < 0): moving left -> offscreen, moving right -> kept.
        set_fp(0x3CU, -32); set_fp(0x40U, 0x0140); set_fp(0x44U, -16); set_fp(0x48U, 0x0140);
        if (!check_actor_offscreen_moving_away_in_work_ram(cull_ram, actor, box).offscreen_carry ||
            !check_actor_offscreen_static_in_work_ram(cull_ram, actor, box).offscreen_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        set_fp(0x44U, -48); // Moving right (entering screen)
        if (check_actor_offscreen_moving_away_in_work_ram(cull_ram, actor, box).offscreen_carry ||
            !check_actor_offscreen_static_in_work_ram(cull_ram, actor, box).offscreen_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Toggle H-flip and V-flip bits at +0x13 and verify flipped offscreen edge.
        if (!toggle_actor_hflip_bit_in_work_ram(cull_ram, actor).valid ||
            cull_ram.bytes[abase + 0x13U] != 0x01U ||
            !toggle_actor_vflip_bit_in_work_ram(cull_ram, actor).valid ||
            cull_ram.bytes[abase + 0x13U] != 0x03U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Centered at x=160, y=384 -> on-screen under H+V flip too.
        set_fp(0x3CU, 160); set_fp(0x40U, 0x0180); set_fp(0x44U, 160); set_fp(0x48U, 0x0180);
        if (check_actor_offscreen_moving_away_in_work_ram(cull_ram, actor, box).offscreen_carry ||
            check_actor_offscreen_static_in_work_ram(cull_ram, actor, box).offscreen_carry ||
            toggle_actor_hflip_bit_in_work_ram(cull_ram, 0x0010FFF0U).valid ||
            check_actor_offscreen_static_in_work_ram(cull_ram, 0x000FFFF0U, box).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        // CMPI.W / BMI takes the sign of the wrapped difference: Y = -0x7F86 less 0x200 is positive, which reads as below the screen.
        cull_ram.bytes[abase + 0x13U] = 0U;
        set_fp(0x40U, -0x7F86); set_fp(0x48U, 0);
        if (check_actor_offscreen_moving_away_in_work_ram(cull_ram, actor, box).offscreen_carry ||
            !check_actor_offscreen_static_in_work_ram(cull_ram, actor, box).offscreen_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        set_fp(0x48U, 0x7FFF);      // moving down: it leaves
        if (!check_actor_offscreen_moving_away_in_work_ram(cull_ram, actor, box).offscreen_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    {
        // Slice Y: Soft-DIP Controls, Player Slot/State Queries & Target Selection.
        auto dip_ram_storage = std::make_unique<CartridgeRam>();
        auto& dip_ram = *dip_ram_storage;
        dip_ram.bytes[0xFD91U] = 0x00U;
        if (test_soft_dip_credit_level_bit0_in_work_ram(dip_ram) ||
            test_soft_dip_credit_level_bit1_in_work_ram(dip_ram)) {
            return stage_failure(__FILE__, __LINE__);
        }
        dip_ram.bytes[0xFD91U] = 0x01U;
        if (!test_soft_dip_credit_level_bit0_in_work_ram(dip_ram) ||
            test_soft_dip_credit_level_bit1_in_work_ram(dip_ram)) {
            return stage_failure(__FILE__, __LINE__);
        }
        dip_ram.bytes[0xFD91U] = 0x02U;
        if (test_soft_dip_credit_level_bit0_in_work_ram(dip_ram) ||
            !test_soft_dip_credit_level_bit1_in_work_ram(dip_ram)) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::vector<std::uint8_t> short_dip(kSoftDipPlayTimeTableOffset + 4U, 0U);
        if (read_soft_dip_play_time_seconds_in_work_ram(dip_ram, short_dip).has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::vector<std::uint8_t> dip_rom(kSoftDipPlayTimeTableOffset + kSoftDipPlayTimeTableSize, 0U);
        const std::array<std::uint8_t, 8> expected_times{60U, 70U, 80U, 90U, 90U, 90U, 90U, 90U};
        std::copy(expected_times.begin(), expected_times.end(), dip_rom.begin() + kSoftDipPlayTimeTableOffset);
        for (std::uint8_t idx = 0U; idx < 16U; ++idx) {
            dip_ram.bytes[0xFD8CU] = idx;
            const auto sec = read_soft_dip_play_time_seconds_in_work_ram(dip_ram, dip_rom);
            if (!sec || *sec != expected_times[idx & 7U]) {
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // Player slot/actor queries.
        auto q_ram_storage = std::make_unique<CartridgeRam>();
        auto& q_ram = *q_ram_storage;
        const auto init_slot = [&](std::uint32_t addr, std::uint32_t handler, std::uint8_t f13, std::uint8_t f14,
                                   std::uint16_t slot6e, std::int16_t x, std::int16_t y) {
            const std::uint32_t b = addr - kWorkRamBaseAddress;
            q_ram.bytes[b] = static_cast<std::uint8_t>(handler >> 24U);
            q_ram.bytes[b + 1U] = static_cast<std::uint8_t>(handler >> 16U);
            q_ram.bytes[b + 2U] = static_cast<std::uint8_t>(handler >> 8U);
            q_ram.bytes[b + 3U] = static_cast<std::uint8_t>(handler);
            q_ram.bytes[b + 0x13U] = f13;
            q_ram.bytes[b + 0x14U] = f14;
            q_ram.bytes[b + 0x6EU] = static_cast<std::uint8_t>(slot6e >> 8U);
            q_ram.bytes[b + 0x6FU] = static_cast<std::uint8_t>(slot6e);
            q_ram.bytes[b + 0x3CU] = static_cast<std::uint8_t>(static_cast<std::uint16_t>(x) >> 8U);
            q_ram.bytes[b + 0x3DU] = static_cast<std::uint8_t>(x);
            q_ram.bytes[b + 0x40U] = static_cast<std::uint8_t>(static_cast<std::uint16_t>(y) >> 8U);
            q_ram.bytes[b + 0x41U] = static_cast<std::uint8_t>(y);
        };
        init_slot(kPlayer1ActorSlotAddress, 0x0009390AU, 0x40U, 0x80U, 0U, 0x0040, 0x0140);
        init_slot(kPlayer2ActorSlotAddress, 0x0009390AU, 0x00U, 0x00U, 1U, 0x0090, 0x0140);
        init_slot(0x00102000U, 0x0009390AU, 0x00U, 0x00U, 0U, 0x0060, 0x0140);

        if (!query_player_slot_playable_by_index_in_work_ram(q_ram, 0U, 0x0002U).active_carry ||
            query_player_slot_playable_by_index_in_work_ram(q_ram, 0U, 0x0000U).active_carry ||
            query_player_slot_playable_by_index_in_work_ram(q_ram, 1U, 0x0002U).active_carry ||
            !query_player_actor_playable_in_work_ram(q_ram, kPlayer1ActorSlotAddress, 0x0002U).active_carry ||
            query_player_actor_playable_in_work_ram(q_ram, 0x00102000U, 0x0002U).active_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        // P1 has f14=0x80 (untargetable), P2 has f14=0 & f13=0 (targetable + alive_unhidden + active_raw).
        if (query_player_slot_targetable_in_work_ram(q_ram, 0U).active_carry ||
            !query_player_slot_active_raw_in_work_ram(q_ram, 0U).active_carry ||
            !query_player_actor_active_raw_in_work_ram(q_ram, kPlayer1ActorSlotAddress).active_carry ||
            query_player_actor_active_raw_in_work_ram(q_ram, 0x00102000U).active_carry ||
            !query_player_slot_targetable_in_work_ram(q_ram, 1U).active_carry ||
            !query_player_slot_alive_unhidden_in_work_ram(q_ram, 1U).active_carry ||
            !query_player_actor_alive_unhidden_in_work_ram(q_ram, kPlayer2ActorSlotAddress).active_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        q_ram.bytes[0x153CU + 0x13U] = 0x40U; // Hide P2 bit 6 while keeping bit 7 of +0x14 clear
        if (query_player_slot_alive_unhidden_in_work_ram(q_ram, 1U).active_carry ||
            !query_player_slot_targetable_in_work_ram(q_ram, 1U).active_carry) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Mask & selection: P1 only -> P2 only -> none -> both (nearest, box-filtered, random).
        q_ram.bytes[0x1494U + 0x14U] = 0x00U;
        const auto m_both = build_player_targetable_mask_in_work_ram(q_ram);
        if (m_both.mask_d0 != 3U || m_both.none_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        // self.x = 0x60 (32 px from P1=0x40, 48 px from P2=0x90) -> P1 closer.
        const auto near_p1 = select_nearest_targetable_player_in_work_ram(q_ram, 0x00102000U);
        if (!near_p1.valid || near_p1.none_carry || near_p1.target_actor_address != kPlayer1ActorSlotAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        // self.x = 0x70 (48 px from P1=0x40, 32 px from P2=0x90) -> P2 closer.
        q_ram.bytes[0x203CU] = 0x00U; q_ram.bytes[0x203DU] = 0x70U;
        const auto near_p2 = select_nearest_targetable_player_in_work_ram(q_ram, 0x00102000U);
        if (!near_p2.valid || near_p2.none_carry || near_p2.target_actor_address != kPlayer2ActorSlotAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Tie: self.x = 0x68 (40 px from both P1=0x40 and P2=0x90) -> P1 wins tie.
        q_ram.bytes[0x203DU] = 0x68U;
        const auto near_tie = select_nearest_targetable_player_in_work_ram(q_ram, 0x00102000U);
        if (!near_tie.valid || near_tie.target_actor_address != kPlayer1ActorSlotAddress) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Relative box & H/V flip checks + select_nearest_player_in_box.
        const ActorRelativeBox rel_box{-48, -16, 48, 32}; // x in [-48..0], y in [-16..+16] (in front of left-facing actor)
        // self.x=0x68, H-flip=0 -> dx(P1=0x40)=-0x28 in [-48..0] (inside), dx(P2=0x90)=+0x28 (outside!).
        const auto box_p1 = test_actor_target_in_relative_box_in_work_ram(q_ram, 0x00102000U, kPlayer1ActorSlotAddress, rel_box);
        const auto box_p2 = test_actor_target_in_relative_box_in_work_ram(q_ram, 0x00102000U, kPlayer2ActorSlotAddress, rel_box);
        if (!box_p1.valid || box_p1.outside_carry || !box_p2.valid || !box_p2.outside_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Moving P2 inside dx=0x78 (+0x10) while P1 stays -0x28: still P1 inside, P2 outside, so box picks P1 even if self.x=0x70 makes P2 closer!
        q_ram.bytes[0x203DU] = 0x70U;
        const auto in_box_p1 = select_nearest_player_in_box_in_work_ram(q_ram, 0x00102000U, rel_box);
        if (!in_box_p1.valid || in_box_p1.none_carry || in_box_p1.target_actor_address != kPlayer1ActorSlotAddress ||
            in_box_p1.mask_d0 != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Flip H-bit (bit 0) -> mirror reverses [-48..0] to [0..+48], so P2 (+0x20) is inside and P1 (-0x30 -> +0x30... wait P1 at 0x40 vs self 0x70 is dx=-0x30 -> mirrored +0x30 > +0 -> outside!).
        q_ram.bytes[0x2013U] = 0x01U;
        const auto in_box_p2 = select_nearest_player_in_box_in_work_ram(q_ram, 0x00102000U, rel_box);
        if (!in_box_p2.valid || in_box_p2.none_carry || in_box_p2.target_actor_address != kPlayer2ActorSlotAddress ||
            in_box_p2.mask_d0 != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Random targetable selection (only consumes RNG when mask == 3).
        P2RngState rng{};
        rng.words.fill(0U);
        rng.words[0] = 0x1234U; // wait next_p2_rng_word increments cursor and uses XOR-lag-23
        rng.words[24] = 0x0001U; // odd word when cursor advances
        const auto rnd_both = select_random_targetable_player_in_work_ram(q_ram, rng);
        if (!rnd_both.valid || !rnd_both.rng_consumed || rnd_both.none_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        q_ram.bytes[0x153CU + 0x14U] = 0x80U; // P1 only -> RNG NOT consumed
        const auto saved_cursor = rng.cursor;
        const auto rnd_p1 = select_random_targetable_player_in_work_ram(q_ram, rng);
        if (!rnd_p1.valid || rnd_p1.rng_consumed || rng.cursor != saved_cursor ||
            rnd_p1.target_actor_address != kPlayer1ActorSlotAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        q_ram.bytes[0x1494U + 0x14U] = 0x80U; // neither targetable
        const auto rnd_none = select_random_targetable_player_in_work_ram(q_ram, rng);
        if (!rnd_none.valid || rnd_none.rng_consumed || !rnd_none.none_carry) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    {
        // Slice Z: AI Front/Box/Angle/Distance Helpers & Surface Queries.
        auto z_ram_storage = std::make_unique<CartridgeRam>();
        auto& z_ram = *z_ram_storage;
        const auto set_actor = [&](std::uint32_t addr, std::uint32_t handler, std::uint8_t f13, std::uint8_t f14,
                                   std::int16_t x, std::int16_t y) {
            const std::uint32_t b = addr - kWorkRamBaseAddress;
            z_ram.bytes[b] = static_cast<std::uint8_t>(handler >> 24U);
            z_ram.bytes[b + 1U] = static_cast<std::uint8_t>(handler >> 16U);
            z_ram.bytes[b + 2U] = static_cast<std::uint8_t>(handler >> 8U);
            z_ram.bytes[b + 3U] = static_cast<std::uint8_t>(handler);
            z_ram.bytes[b + 0x13U] = f13;
            z_ram.bytes[b + 0x14U] = f14;
            z_ram.bytes[b + 0x3CU] = static_cast<std::uint8_t>(static_cast<std::uint16_t>(x) >> 8U);
            z_ram.bytes[b + 0x3DU] = static_cast<std::uint8_t>(x);
            z_ram.bytes[b + 0x40U] = static_cast<std::uint8_t>(static_cast<std::uint16_t>(y) >> 8U);
            z_ram.bytes[b + 0x41U] = static_cast<std::uint8_t>(y);
        };
        constexpr std::uint32_t enemy = 0x00102000U;
        constexpr std::uint32_t child = 0x00102200U;
        set_actor(enemy, 0x0009390AU, 0x00U, 0x00U, 100, 320);
        set_actor(kPlayer1ActorSlotAddress, 0x0009390AU, 0x00U, 0x00U, 150, 320);
        set_actor(kPlayer2ActorSlotAddress, 0x0009390AU, 0x00U, 0x00U, 180, 320);

        if (!is_actor_target_in_front_in_work_ram(z_ram, enemy, kPlayer1ActorSlotAddress).carry ||
            !are_all_targetable_players_in_front_in_work_ram(z_ram, enemy).carry ||
            is_no_targetable_player_in_front_in_work_ram(z_ram, enemy).carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Flip enemy facing left -> neither P1 (150) nor P2 (180) is in front (< 100).
        z_ram.bytes[0x2013U] = 0x01U;
        if (is_actor_target_in_front_in_work_ram(z_ram, enemy, kPlayer1ActorSlotAddress).carry ||
            are_all_targetable_players_in_front_in_work_ram(z_ram, enemy).carry ||
            !is_no_targetable_player_in_front_in_work_ram(z_ram, enemy).carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        z_ram.bytes[0x2013U] = 0x00U;

        // Angle & hitbox center resolution (target == 0 default 160,384 + mirrored hitbox).
        std::vector<std::uint8_t> p2_tables(kP2Atan2TablesSize, 0U);
        const auto hb_null = compute_actor_target_hitbox_center_in_work_ram(z_ram, enemy, 0U);
        if (!hb_null.valid || hb_null.x_pixels != 160 || hb_null.y_pixels != 384) {
            return stage_failure(__FILE__, __LINE__);
        }
        z_ram.bytes[0x1494U + 0x50U] = 0x00U; z_ram.bytes[0x1494U + 0x51U] = 0x08U;
        z_ram.bytes[0x1494U + 0x52U] = 0x00U; z_ram.bytes[0x1494U + 0x53U] = 0x00U;
        const ActorRelativeBox hb_box{-10, -20, 20, 40}; // center offset (0, 0); try asymmetric (-6, -24, 20, 12) -> (+4, -18)
        const ActorRelativeBox hb_asym{-6, -24, 20, 12};
        const auto hb_ok = compute_actor_target_hitbox_center_in_work_ram(z_ram, enemy, kPlayer1ActorSlotAddress, hb_asym);
        z_ram.bytes[0x2013U] = 0x03U; // flip H+V
        const auto hb_flip = compute_actor_target_hitbox_center_in_work_ram(z_ram, enemy, kPlayer1ActorSlotAddress, hb_asym);
        if (!hb_ok.valid || hb_ok.x_pixels != 154 || hb_ok.y_pixels != 302 ||
            !hb_flip.valid || hb_flip.x_pixels != 146 || hb_flip.y_pixels != 338) {
            return stage_failure(__FILE__, __LINE__);
        }
        z_ram.bytes[0x2013U] = 0x00U;
        const auto ang_origin = compute_actor_angle_to_target_origin_in_work_ram(z_ram, p2_tables, enemy, kPlayer1ActorSlotAddress);
        const auto ang_hb = compute_actor_angle_to_target_hitbox_center_in_work_ram(z_ram, p2_tables, enemy, 0U);
        const auto ang_off = compute_actor_angle_to_target_offset_in_work_ram(z_ram, p2_tables, enemy, kPlayer1ActorSlotAddress, 0, 0);
        if (!ang_origin.valid || ang_origin.angle_byte != 0U ||
            !ang_hb.valid || !ang_off.valid || ang_off.angle_byte != ang_origin.angle_byte ||
            compute_actor_angle_to_target_origin_in_work_ram(z_ram, {}, enemy, kPlayer1ActorSlotAddress).valid) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Zero velocities/accel, clear carry noop, terrain slope 0x09..0x0E, surface type 3.
        std::fill_n(z_ram.bytes.begin() + 0x2030, 8U, std::uint8_t{0x12});
        std::fill_n(z_ram.bytes.begin() + 0x2060, 4U, std::uint8_t{0x34});
        if (!zero_actor_velocities_and_accel_in_work_ram(z_ram, enemy) ||
            z_ram.bytes[0x2030U] != 0U || z_ram.bytes[0x2037U] != 0U || z_ram.bytes[0x2063U] != 0U ||
            actor_clear_carry_noop()) {
            return stage_failure(__FILE__, __LINE__);
        }
        for (std::uint8_t s = 0U; s <= 0x10U; ++s) {
            z_ram.bytes[0x2058U] = s;
            const auto slp = is_actor_terrain_surface_slope_in_work_ram(z_ram, enemy);
            if (!slp.valid || slp.carry != (s >= 0x09U && s <= 0x0EU)) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        z_ram.bytes[0x206AU] = 2U;
        if (is_actor_surface_type_3_in_work_ram(z_ram, enemy).carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        z_ram.bytes[0x206AU] = 3U;
        if (!is_actor_surface_type_3_in_work_ram(z_ram, enemy).carry) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Inherit visual + flip flags and spawn child offset motion (0x0036A0 + 0x0036C2).
        z_ram.bytes[0x201EU] = 0x12U; z_ram.bytes[0x201FU] = 0x34U;
        z_ram.bytes[0x2064U] = 0x56U; z_ram.bytes[0x2065U] = 0x78U;
        z_ram.bytes[0x2013U] = 0x85U; // bits 0..2 = 0x05 (bit 0 + bit 2)
        z_ram.bytes[0x2213U] = 0x08U;
        const auto inh = spawn_child_inherit_and_offset_motion_in_work_ram(z_ram, enemy, child, 12, -8);
        if (!inh.valid || inh.applied_offset_x != -12 || inh.applied_offset_y != -8 ||
            inh.child_flags_13 != 0x0DU || z_ram.bytes[0x221EU] != 0x12U || z_ram.bytes[0x2265U] != 0x78U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Octagonal approx distance, demo sound flag, and all/any/slot box checks.
        if (compute_octagonal_approx_distance(0, 0, 10, 4) != 12 ||
            compute_octagonal_approx_distance(10, 4, 0, 0) != 12 ||
            compute_octagonal_approx_distance(2, 10, 0, 0) != 11) {
            return stage_failure(__FILE__, __LINE__);
        }
        z_ram.bytes[0xFD8FU] = 0U;
        if (is_soft_dip_demo_sound_flag_set_in_work_ram(z_ram)) return stage_failure(__FILE__, __LINE__);
        z_ram.bytes[0xFD8FU] = 1U;
        if (!is_soft_dip_demo_sound_flag_set_in_work_ram(z_ram)) return stage_failure(__FILE__, __LINE__);

        z_ram.bytes[0x2013U] = 0x00U;
        // enemy at (100, 320); P1 at (150, 320), P2 at (180, 320) -> only P1 in box [0..60, -20..+20].
        const ActorRelativeBox range_box{0, -20, 60, 40};
        if (are_all_targetable_players_in_box_in_work_ram(z_ram, enemy, range_box).carry ||
            !is_any_targetable_player_in_box_in_work_ram(z_ram, enemy, range_box).carry ||
            !is_player_slot_targetable_and_in_box_in_work_ram(z_ram, enemy, 0U, range_box).carry ||
            is_player_slot_targetable_and_in_box_in_work_ram(z_ram, enemy, 1U, range_box).carry) {
            return stage_failure(__FILE__, __LINE__);
        }
        z_ram.bytes[0x153CU + 0x14U] = 0x80U; // Make P2 untargetable -> P1 is the only targetable player & inside
        if (!are_all_targetable_players_in_box_in_work_ram(z_ram, enemy, range_box).carry) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    {
        // Slice AA: Developer Debug Pause Menu (P1 0x0019E2..0x0020C5).
        debug_menu_rts_noop();
        const auto c3 = remap_debug_menu_draw_char_color(3U);
        const auto c5 = remap_debug_menu_draw_char_color(5U);
        if (c3.color_d1 != 0x6BU || c3.tail_callee != 0x000798FEU ||
            c5.color_d1 != 5U || c5.tail_callee != 0x000798FEU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Build initialized root object pool so replace_root_object_handler works cleanly on 0x0010114C.
        std::vector<std::uint8_t> aa_rom(kObjectRootActorInitTableOffset + kObjectRootActorInitTableSize, 0U);
        const auto put_u32 = [&](std::size_t off, std::uint32_t val) {
            aa_rom[off] = static_cast<std::uint8_t>(val >> 24U);
            aa_rom[off + 1U] = static_cast<std::uint8_t>(val >> 16U);
            aa_rom[off + 2U] = static_cast<std::uint8_t>(val >> 8U);
            aa_rom[off + 3U] = static_cast<std::uint8_t>(val);
        };
        const std::array<std::uint32_t, 8> root_handlers{
            0x0000159EU, 0x0008E734U, 0x0000214AU, 0x0000214AU,
            0x0000214AU, 0x0000214AU, 0x0000214AU, 0x0000214AU};
        for (std::size_t i = 0; i < 8U; ++i) {
            put_u32(kObjectRootActorInitTableOffset + i * 16U, static_cast<std::uint32_t>(0x001010A4U + i * kObjectPoolSlotStride));
            put_u32(kObjectRootActorInitTableOffset + i * 16U + 4U, root_handlers[i]);
        }
        const std::array<std::uint8_t, 12> dip_map{
            0x0FU, 0x08U, 0x09U, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x02U, 0x03U, 0x01U, 0x00U, 0x00U};
        std::copy(dip_map.begin(), dip_map.end(), aa_rom.begin() + kDebugDipBitMapOffset);

        auto dbg_ram_storage = std::make_unique<CartridgeRam>();
        auto& dbg_ram = *dbg_ram_storage;
        if (!init_all_object_pools_in_work_ram(dbg_ram, aa_rom).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Poll close: exit word == 1 closes immediately; else checks Select/Start buttons.
        if (poll_debug_menu_close_in_work_ram(dbg_ram).closing) {
            return stage_failure(__FILE__, __LINE__);
        }
        dbg_ram.bytes[0x109EU] = 0U; dbg_ram.bytes[0x109FU] = 1U;
        const auto pc1 = poll_debug_menu_close_in_work_ram(dbg_ram);
        if (!pc1.closing || pc1.tail_callee != 0x0007A3B4U) {
            return stage_failure(__FILE__, __LINE__);
        }
        dbg_ram.bytes[0x109FU] = 0U;
        dbg_ram.bytes[0x0088U] = 0U;
        dbg_ram.bytes[0x1099U] = 1U;
        dbg_ram.bytes[0x652CU] = 0x00U;
        dbg_ram.bytes[0x652DU] = 0x80U; // P1 Select/Coin bit -> sets bit 1 (0x0002)
        const auto pc2 = poll_debug_menu_close_in_work_ram(dbg_ram);
        if (!pc2.closing || pc2.tail_callee != 0x0007A3B4U || dbg_ram.bytes[0x109FU] != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Root menu actions.
        dbg_ram.bytes[0x109FU] = 0U;
        const auto act_close = handle_debug_menu_close_pause_in_work_ram(dbg_ram, 3U);
        const auto act_cancel = handle_debug_menu_cancel_or_default_in_work_ram(dbg_ram, 4U);
        const auto act_ss = handle_debug_menu_open_stage_select_in_work_ram(dbg_ram, 3U);
        const auto act_ts = handle_debug_menu_open_test_stage_in_work_ram(dbg_ram, 3U);
        const auto act_dp = handle_debug_menu_open_debug_dip_in_work_ram(dbg_ram, 3U);
        if (act_close.tail_callee != 0x0007A3B4U || act_close.set_exit_flag_10109e ||
            act_cancel.tail_callee != 0x0007A3B4U || !act_cancel.set_exit_flag_10109e ||
            dbg_ram.bytes[0x109FU] != 1U ||
            act_ss.submenu_table_a0 != kDebugStageSelectMenuTableOffset || act_ss.tail_callee != 0x0007A2A2U ||
            act_ts.submenu_table_a0 != kDebugTestStageMenuTableOffset ||
            act_dp.submenu_table_a0 != kDebugDipMenuTableOffset) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Sound test & Color bar root handler launches.
        auto sound_ram_storage = std::make_unique<CartridgeRam>(dbg_ram);
        auto& sound_ram = *sound_ram_storage;
        const auto act_snd = handle_debug_menu_launch_sound_test_in_work_ram(sound_ram, 3U);
        auto color_ram_storage = std::make_unique<CartridgeRam>(dbg_ram);
        auto& color_ram = *color_ram_storage;
        const auto act_clr = handle_debug_menu_launch_color_bar_in_work_ram(color_ram, 3U);
        if (!act_snd.valid || act_snd.replaced_root_handler != 0x0008E9EEU || act_snd.tail_callee != 0x0007A3B4U ||
            !act_clr.valid || act_clr.replaced_root_handler != 0x0008EA5CU || act_clr.tail_callee != 0x0007A3B4U ||
            handle_debug_menu_launch_sound_test_in_work_ram(sound_ram, 5U).tail_callee != 0x0007A206U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Stage select: wrap left from 0:0 -> 5:3, wrap right from 5:3 -> 0:0, confirm event 3 -> 0x0008F04E.
        dbg_ram.bytes[0x10A0U] = 0U; dbg_ram.bytes[0x10A1U] = 0U;
        const auto ss_left = handle_debug_stage_select_item_in_work_ram(dbg_ram, 1U, 4U, 2U, 4U);
        if (dbg_ram.bytes[0x10A0U] != 5U || dbg_ram.bytes[0x10A1U] != 3U ||
            ss_left.stage_display_1based != 6U || ss_left.area_display_1based != 4U ||
            ss_left.external_setup_callee != 0x00078FEAU || ss_left.fix_vram_d0 != 0x7124U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto ss_right = handle_debug_stage_select_item_in_work_ram(dbg_ram, 2U, 4U, 0U, 0U);
        if (dbg_ram.bytes[0x10A0U] != 0U || dbg_ram.bytes[0x10A1U] != 0U ||
            ss_right.stage_display_1based != 1U || ss_right.area_display_1based != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        auto ss_exec_ram_storage = std::make_unique<CartridgeRam>(dbg_ram);
        auto& ss_exec_ram = *ss_exec_ram_storage;
        const auto ss_go = handle_debug_stage_select_item_in_work_ram(ss_exec_ram, 3U);
        if (!ss_go.valid || ss_go.external_setup_callee != 0x0008F04EU ||
            ss_go.replaced_root_handler != 0x0008E9BEU || ss_go.tail_callee != 0x0007A3B4U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Test stage: event 3 -> 0x0008F042 with setup_d0 = item + 7.
        auto ts_exec_ram_storage = std::make_unique<CartridgeRam>(dbg_ram);
        auto& ts_exec_ram = *ts_exec_ram_storage;
        const auto ts_go = handle_debug_test_stage_item_in_work_ram(ts_exec_ram, 3U, 4U);
        if (!ts_go.valid || ts_go.external_setup_callee != 0x0008F042U || ts_go.setup_d0 != 11U ||
            ts_go.replaced_root_handler != 0x0008E9BEU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Debug DIP: item 0 maps to bit 15 (0x8000); toggle OFF->ON->OFF and verify VRAM coords & string ptr.
        dbg_ram.bytes[0xF000U] = 0U; dbg_ram.bytes[0xF001U] = 0U;
        const auto dip_on = handle_debug_dip_item_in_work_ram(dbg_ram, aa_rom, 3U, 0U, 1U, 3U);
        const auto dip_off = handle_debug_dip_item_in_work_ram(dbg_ram, aa_rom, 3U, 0U, 1U, 3U);
        if (!dip_on.valid || !dip_on.dip_bit_set || dip_on.string_a0 != kDebugDipOnStringAddress ||
            dip_on.fix_vram_d0 != 0x7263U || dip_on.tail_callee != 0x00078E92U ||
            !dip_off.valid || dip_off.dip_bit_set || dip_off.string_a0 != kDebugDipOffStringAddress ||
            dbg_ram.bytes[0xF000U] != 0U ||
            handle_debug_dip_item_in_work_ram(dbg_ram, aa_rom, 5U, 12U).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AB: Debug Player Coords HUD & Palette Manager / RGB Fade / 256-Slot Dynamic Allocator
    {
        auto ram_storage = std::make_unique<CartridgeRam>();
        auto& ram = *ram_storage;
        const auto put16 = [&](std::uint32_t addr, std::uint16_t val) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram.bytes[off] = static_cast<std::uint8_t>(val >> 8U);
            ram.bytes[off + 1U] = static_cast<std::uint8_t>(val);
        };
        const auto put32 = [&](std::uint32_t addr, std::uint32_t val) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram.bytes[off] = static_cast<std::uint8_t>(val >> 24U);
            ram.bytes[off + 1U] = static_cast<std::uint8_t>(val >> 16U);
            ram.bytes[off + 2U] = static_cast<std::uint8_t>(val >> 8U);
            ram.bytes[off + 3U] = static_cast<std::uint8_t>(val);
        };
        const auto get16 = [&](std::uint32_t addr) -> std::uint16_t {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[off]) << 8U) | ram.bytes[off + 1U]);
        };
        const auto get32 = [&](std::uint32_t addr) -> std::uint32_t {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return (static_cast<std::uint32_t>(ram.bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 2U]) << 8U) |
                   static_cast<std::uint32_t>(ram.bytes[off + 3U]);
        };

        // 1. P1 0x0037F4..0x0038AD: debug_draw_player_coords_hud & "1P2P" labels
        std::vector<std::uint8_t> ab_p1(0x004000U, 0U);
        ab_p1[kDebugPlayerCoordLabelsRomAddress + 0U] = '1';
        ab_p1[kDebugPlayerCoordLabelsRomAddress + 1U] = 'P';
        ab_p1[kDebugPlayerCoordLabelsRomAddress + 2U] = '2';
        ab_p1[kDebugPlayerCoordLabelsRomAddress + 3U] = 'P';
        const auto labels = read_debug_player_coord_labels(ab_p1);
        if (!labels || (*labels != std::array<char, 4>{'1', 'P', '2', 'P'}) ||
            read_debug_player_coord_labels(std::span<const std::uint8_t>{ab_p1}.first(kDebugPlayerCoordLabelsRomAddress + 3U)).has_value() ||
            plan_debug_draw_player_coords_hud_in_work_ram(ram, std::span<const std::uint8_t>{ab_p1}.first(kDebugPlayerCoordLabelsRomAddress + 3U)).has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }
        put32(kPlayer1ActorSlotAddress, kObjectDeadHandlerAddress);
        put32(kPlayer2ActorSlotAddress, kObjectDeadHandlerAddress);
        const auto hud_none = plan_debug_draw_player_coords_hud_in_work_ram(ram, ab_p1);
        if (!hud_none || !hud_none->valid || hud_none->draw_call_count != 0U ||
            hud_none->players[0].active || hud_none->players[1].active) {
            return stage_failure(__FILE__, __LINE__);
        }
        put32(kPlayer1ActorSlotAddress, 0x0009390AU);
        put16(kPlayer1ActorSlotAddress + 0x28U, 0x0123U);
        put16(kPlayer1ActorSlotAddress + 0x2CU, 0x00A4U);
        put32(kPlayer2ActorSlotAddress, 0x0009390AU);
        put16(kPlayer2ActorSlotAddress + 0x28U, 0x0245U);
        put16(kPlayer2ActorSlotAddress + 0x2CU, 0x00B8U);
        const auto hud_both = plan_debug_draw_player_coords_hud_in_work_ram(ram, ab_p1);
        if (!hud_both || hud_both->draw_call_count != 6U ||
            !hud_both->players[0].active || hud_both->players[0].x_value != 0x0123U || hud_both->players[0].y_value != 0x00A4U ||
            hud_both->players[0].x_vram_d0 != 0x7291U || hud_both->players[0].y_vram_d0 != 0x7331U || hud_both->players[0].label_vram_d0 != 0x7231U ||
            !hud_both->players[1].active || hud_both->players[1].x_value != 0x0245U || hud_both->players[1].y_value != 0x00B8U ||
            hud_both->players[1].x_vram_d0 != 0x7292U || hud_both->players[1].y_vram_d0 != 0x7332U || hud_both->players[1].label_vram_d0 != 0x7232U) {
            return stage_failure(__FILE__, __LINE__);
        }
        ram.bytes[(kPlayer1ActorSlotAddress - kWorkRamBaseAddress) + 0x14U] = 0x80U; // hide P1
        const auto hud_p2_only = plan_debug_draw_player_coords_hud_in_work_ram(ram, ab_p1);
        if (!hud_p2_only || hud_p2_only->draw_call_count != 3U ||
            hud_p2_only->players[0].active || !hud_p2_only->players[1].active) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. P1 0x085E2E..0x085E55: backdrop color translation & control flag
        std::vector<std::uint8_t> ab_p2(0x11C000U, 0U);
        // Raw word 0x0015 -> +0x002A from 0x114000; raw word 0x7001 -> -0x1FFE (0x112002).
        ab_p2[0x11402AU] = 0x12U; ab_p2[0x11402BU] = 0x34U;
        ab_p2[0x112002U] = 0xABU; ab_p2[0x112003U] = 0xCDU;
        const auto bg1 = set_palette_backdrop_fill_color_in_work_ram(ram, ab_p2, 0x0015U);
        if (!bg1 || *bg1 != 0x1234U || get16(kPaletteBackdropColorWorkRamAddress) != 0x1234U ||
            read_palette_backdrop_fill_pending_in_work_ram(ram) != 0x2000U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto bg2 = set_palette_backdrop_fill_color_in_work_ram(ram, ab_p2, 0x7001U);
        if (!bg2 || *bg2 != 0xABCDU ||
            set_palette_backdrop_fill_color_in_work_ram(ram, std::span<const std::uint8_t>{ab_p2}.first(0x11BFFEU), 0U).has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }
        write_palette_control_flag_in_work_ram(ram, 0x5AU);
        if (read_palette_control_flag_in_work_ram(ram) != 0x5AU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. P1 0x085E56..0x085EFF: static palette loader & free_pinned_palette_slots
        const std::size_t tbl = 0x003900U;
        // Entry 0: slot 16, pal 0x0402, flags 0x04 -> sets +0x00=0xFFFF, +0x02=0x00208040, +0x06=0, +0x0B=0x04, +0x0C|=1
        ab_p1[tbl + 0U] = 0x00U; ab_p1[tbl + 1U] = 0x10U; ab_p1[tbl + 2U] = 0x04U; ab_p1[tbl + 3U] = 0x02U; ab_p1[tbl + 4U] = 0x04U; ab_p1[tbl + 5U] = 0x00U;
        // Entry 1: slot 17, pal 0xFFFF, flags 0x00 -> sets +0x00=0xFFFF, +0x02=0, +0x06=0, +0x0B=0x00, NO dirty bit
        ab_p1[tbl + 6U] = 0x00U; ab_p1[tbl + 7U] = 0x11U; ab_p1[tbl + 8U] = 0xFFU; ab_p1[tbl + 9U] = 0xFFU; ab_p1[tbl + 10U] = 0x00U; ab_p1[tbl + 11U] = 0x00U;
        // Terminator: 0xFFFF
        ab_p1[tbl + 12U] = 0xFFU; ab_p1[tbl + 13U] = 0xFFU;
        const std::uint32_t slot16 = kPaletteSlotTableWorkRamAddress + 16U * 16U;
        const std::uint32_t slot17 = kPaletteSlotTableWorkRamAddress + 17U * 16U;
        const std::uint32_t slot18 = kPaletteSlotTableWorkRamAddress + 18U * 16U;
        ram.bytes[(slot17 - kWorkRamBaseAddress) + 0x0CU] = 0U;
        put16(slot18, 0x0001U); // dynamic slot should survive free_pinned_palette_slots
        const auto static_res = load_static_palette_table_in_work_ram(ram, ab_p1, tbl);
        if (!static_res || !static_res->valid || static_res->entries_loaded != 2U || static_res->next_rom_address != tbl + 14U ||
            get16(slot16) != 0xFFFFU || get32(slot16 + 0x02U) != 0x00208040U || get32(slot16 + 0x06U) != 0U ||
            ram.bytes[(slot16 - kWorkRamBaseAddress) + 0x0BU] != 0x04U ||
            (ram.bytes[(slot16 - kWorkRamBaseAddress) + 0x0CU] & 1U) == 0U ||
            get16(slot17) != 0xFFFFU || get32(slot17 + 0x02U) != 0U ||
            (ram.bytes[(slot17 - kWorkRamBaseAddress) + 0x0CU] & 1U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::uint16_t freed_pinned = free_pinned_palette_slots_in_work_ram(ram);
        if (freed_pinned != 2U || get16(slot16) != 0U || get32(slot16 + 0x02U) != 0U ||
            ram.bytes[(slot16 - kWorkRamBaseAddress) + 0x0BU] != 2U ||
            ram.bytes[(slot16 - kWorkRamBaseAddress) + 0x0CU] != 0U ||
            get16(slot18) != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. P1 0x085F00..0x085FFB: RGB fade backup, restore (both paths), start (clamp/immediate/deltas), active check
        put16(0x0010C21AU, 0x0400U); put16(0x0010C21CU, 0x0200U); put16(0x0010C21EU, 0x0100U);
        put16(0x0010C226U, 0x0055U); put16(0x0010C228U, 0x0066U); put16(0x0010C22AU, 0x0077U);
        ram.bytes[kPaletteFadeRemainingStepsAddress - kWorkRamBaseAddress] = 0U;
        if (is_palette_rgb_fade_active_in_work_ram(ram)) return stage_failure(__FILE__, __LINE__);
        backup_palette_rgb_fade_state_in_work_ram(ram);
        // Modify current RGB bytes, then restore when backup steps == 0 -> returns true (1-step snap keeping modified current RGB)
        ram.bytes[0xC21AU] = 0xE1U; ram.bytes[0xC21CU] = 0xE2U; ram.bytes[0xC21EU] = 0xE3U;
        if (!restore_palette_rgb_fade_state_in_work_ram(ram) ||
            !is_palette_rgb_fade_active_in_work_ram(ram) ||
            ram.bytes[kPaletteFadeRemainingStepsAddress - kWorkRamBaseAddress] != 1U ||
            ram.bytes[0xC21AU] != 0xE1U || ram.bytes[0xC21CU] != 0xE2U || ram.bytes[0xC21EU] != 0xE3U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Now backup with steps = 5 -> restore returns false (restores backed-up R/G/B and steps=5)
        ram.bytes[kPaletteFadeRemainingStepsAddress - kWorkRamBaseAddress] = 5U;
        backup_palette_rgb_fade_state_in_work_ram(ram);
        ram.bytes[0xC21AU] = 0x11U;
        if (restore_palette_rgb_fade_state_in_work_ram(ram) ||
            ram.bytes[0xC21AU] != 0xE1U ||
            ram.bytes[kPaletteFadeRemainingStepsAddress - kWorkRamBaseAddress] != 5U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Immediate fade (steps < 2): leaves deltas at 0x10C226/8/A untouched and clamps target_r > 31 -> 31, target_g < -31 -> -31
        const auto fade_imm = start_palette_rgb_fade_in_work_ram(ram, 40, -50, 10, 0U);
        if (!fade_imm.immediate_snap || fade_imm.target_r != 0x1F00 ||
            fade_imm.target_g != static_cast<std::int16_t>(0xE100U) || fade_imm.target_b != 0x0A00 ||
            fade_imm.delta_r != 0x0055 || fade_imm.remaining_steps != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Multi-step fade: current (0, 0, 0) -> target (16, -8, 4) over 4 steps => deltas (0x0400, 0xFE00, 0x0100)
        put16(0x0010C21AU, 0U); put16(0x0010C21CU, 0U); put16(0x0010C21EU, 0U);
        const auto fade_multi = start_palette_rgb_fade_in_work_ram(ram, 16, -8, 4, 4U);
        if (fade_multi.immediate_snap || fade_multi.delta_r != 0x0400 ||
            fade_multi.delta_g != static_cast<std::int16_t>(0xFE00U) || fade_multi.delta_b != 0x0100 ||
            fade_multi.remaining_steps != 4U ||
            get16(0x0010C226U) != 0x0400U || get16(0x0010C228U) != 0xFE00U || get16(0x0010C22AU) != 0x0100U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. P1 0x085FFC..0x08608F: slot tint & slot base updates
        const std::uint32_t slot5 = kPaletteSlotTableWorkRamAddress + 5U * 16U;
        ram.bytes[(slot5 - kWorkRamBaseAddress) + 0x0CU] = 0U;
        const auto t1 = set_palette_slot_tint_in_work_ram(ram, 5U, 0x0012U, 0x80U);
        const auto t2 = set_palette_slot_tint_in_work_ram(ram, 5U, 0x0012U, 0x80U);
        if (!t1.dirty_set || t1.rom_address != 0x00200240U || (ram.bytes[(slot5 - kWorkRamBaseAddress) + 0x0CU] & 1U) == 0U ||
            t2.dirty_set) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto b1 = set_palette_slot_base_in_work_ram(ram, 5U, 0x0020U);
        const auto b2 = set_palette_slot_base_in_work_ram(ram, 5U, 0x0020U);
        if (!b1.dirty_set || get32(slot5 + 0x02U) != 0x00200400U || get32(slot5 + 0x06U) != 0U || b2.dirty_set) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. P1 0x086090..0x0861B5: actor palette slot allocator & releaser
        auto alloc_ram_storage = std::make_unique<CartridgeRam>();
        auto& alloc_ram = *alloc_ram_storage;
        constexpr std::uint32_t kPalActor = 0x00101400U;
        constexpr std::uint32_t kPalActor2 = 0x00101500U;
        alloc_ram.bytes[(kPalActor - kWorkRamBaseAddress) + 0x1BU] = 0x77U;
        if (!clear_actor_palette_slot_count_in_work_ram(alloc_ram, kPalActor) ||
            clear_actor_palette_slot_count_in_work_ram(alloc_ram, 0x0010FFF0U) ||
            alloc_ram.bytes[(kPalActor - kWorkRamBaseAddress) + 0x1BU] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Palette 0x002D hashes to ((0x2D << 5) & 0xFF) = (0xA0 & 0xFF) = 0xA0 -> slot 160 (0x0A00).
        const auto a_first = allocate_actor_palette_slot_in_work_ram(alloc_ram, kPalActor, 0x002DU, 0x00U);
        if (!a_first.valid || a_first.trapped || !a_first.allocated || a_first.reused_existing ||
            a_first.slot_index != 0xA0U || a_first.slot_offset != 0x0A00U ||
            a_first.refcount != 1U || a_first.actor_slot_count != 1U ||
            alloc_ram.bytes[(kPalActor - kWorkRamBaseAddress) + 0x12U] != 0xA0U ||
            alloc_ram.bytes[(kPalActor - kWorkRamBaseAddress) + 0x17U] != 0xA0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Shared alloc by second actor reuses slot 0xA0 with refcount 2.
        const auto a_shared = allocate_actor_palette_slot_in_work_ram(alloc_ram, kPalActor2, 0x002DU, 0x00U);
        if (!a_shared.allocated || !a_shared.reused_existing || a_shared.slot_index != 0xA0U || a_shared.refcount != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Exclusive alloc (flags = 0x01) skips occupied slot 0xA0 and steps by +0x1F (slot 0xA0 + 0x1F = 0xBF, offset 0x0BF0).
        const auto a_excl = allocate_actor_palette_slot_in_work_ram(alloc_ram, kPalActor, 0x002DU, 0x01U);
        if (!a_excl.allocated || a_excl.reused_existing || a_excl.slot_index != 0xBFU ||
            a_excl.refcount != 1U || a_excl.actor_slot_count != 2U ||
            alloc_ram.bytes[(kPalActor - kWorkRamBaseAddress) + 0x12U] != 0xBFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Trap when palette_id >= 0x0800 or actor already owns 4 slots.
        if (!allocate_actor_palette_slot_in_work_ram(alloc_ram, kPalActor, 0x0800U, 0x00U).trapped ||
            !allocate_actor_palette_slot_in_work_ram(alloc_ram, kPalActor, 0x0001U, 0x00U).allocated ||
            !allocate_actor_palette_slot_in_work_ram(alloc_ram, kPalActor, 0x0002U, 0x00U).allocated ||
            !allocate_actor_palette_slot_in_work_ram(alloc_ram, kPalActor, 0x0003U, 0x00U).trapped) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Release decrements actor's 4 slots (0xA0 2->1, 0xBF 1->0, 0x20 1->0, 0x40 1->0) and zeroes +0x1B.
        const auto rel1 = release_actor_palette_slots_in_work_ram(alloc_ram, kPalActor);
        const std::uint32_t slotA0_addr = kPaletteSlotTableWorkRamAddress + 0x0A00U;
        const std::uint32_t slotBF_addr = kPaletteSlotTableWorkRamAddress + 0x0BF0U;
        const auto r16_alloc = [&](std::uint32_t addr) -> std::uint16_t {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(alloc_ram.bytes[off]) << 8U) | alloc_ram.bytes[off + 1U]);
        };
        if (!rel1.valid || rel1.slots_checked != 4U || rel1.decremented_slots != 4U ||
            alloc_ram.bytes[(kPalActor - kWorkRamBaseAddress) + 0x1BU] != 0U ||
            r16_alloc(slotA0_addr) != 1U || r16_alloc(slotBF_addr) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AC: Fix-Layer Stacked Menu UI Engine & LSPC Sprite Buffer / Layer Range Config
    {
        auto ram_storage = std::make_unique<CartridgeRam>();
        auto& ram = *ram_storage;
        const auto put16 = [&](std::uint32_t addr, std::uint16_t val) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram.bytes[off] = static_cast<std::uint8_t>(val >> 8U);
            ram.bytes[off + 1U] = static_cast<std::uint8_t>(val);
        };
        const auto get16 = [&](std::uint32_t addr) -> std::uint16_t {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[off]) << 8U) | ram.bytes[off + 1U]);
        };
        const auto get32 = [&](std::uint32_t addr) -> std::uint32_t {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return (static_cast<std::uint32_t>(ram.bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 2U]) << 8U) |
                   static_cast<std::uint32_t>(ram.bytes[off + 3U]);
        };

        // Construct synthetic P1 menu tables and NUL-terminated ASCII strings.
        std::vector<std::uint8_t> ac_p1(0x004000U, 0U);
        const auto write_str = [&](std::uint32_t addr, const char* s) {
            std::size_t p = addr;
            for (; *s != '\0'; ++s, ++p) ac_p1[p] = static_cast<std::uint8_t>(*s);
            ac_p1[p] = 0U;
        };
        const auto write_be32 = [&](std::uint32_t addr, std::uint32_t v) {
            ac_p1[addr + 0U] = static_cast<std::uint8_t>(v >> 24U);
            ac_p1[addr + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ac_p1[addr + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ac_p1[addr + 3U] = static_cast<std::uint8_t>(v);
        };
        write_str(0x002000U, "MAIN");         // len 4 -> title width = 6
        write_str(0x002010U, "ITEM ONE");     // len 8 -> item width = 12 (wins!)
        write_str(0x002020U, "EXIT");         // len 4 -> item width = 8
        const std::uint32_t kRootTable = 0x002100U;
        write_be32(kRootTable + 0x00U, 0x00002000U); // title
        ac_p1[kRootTable + 0x04U] = 0x0AU;           // min_width = 10
        ac_p1[kRootTable + 0x05U] = 0x04U;           // min_height = 4
        // item 0: valid callback 0x00081111
        write_be32(kRootTable + 0x0CU, 0x00002010U);
        write_be32(kRootTable + 0x10U, 0x00081111U);
        // item 1: separator (0xFFFFFFFE, null handler -> skipped by step_menu_cursor)
        write_be32(kRootTable + 0x14U, 0xFFFFFFFEU);
        write_be32(kRootTable + 0x18U, 0x00000000U);
        // item 2: valid callback 0x00082222
        write_be32(kRootTable + 0x1CU, 0x00002020U);
        write_be32(kRootTable + 0x20U, 0x00082222U);
        // terminator
        write_be32(kRootTable + 0x24U, 0xFFFFFFFFU);

        // 1. reset_and_push_menu_window_in_work_ram -> height = max(4, 3+2) = 5, width = max(10, 12) = 12.
        const auto p0 = reset_and_push_menu_window_in_work_ram(ram, ac_p1, kRootTable, 5U, 4U);
        if (!p0.pushed || p0.overflow || p0.dimmed_previous_window ||
            p0.window_address != kMenuStackBaseAddress - kMenuWindowByteSize ||
            p0.item_count != 3U || p0.width != 12U || p0.height != 5U ||
            p0.anim_state != 1U || p0.anim_counter != 2U ||
            get32(kMenuCharDrawCallbackAddress) != kMenuDefaultCharDrawCallback ||
            get_menu_active_palette_word_in_work_ram(ram) != 0x0000U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto org = get_menu_window_origin_in_work_ram(ram);
        const auto cpos = get_menu_cursor_pos_and_item_ptr_in_work_ram(ram, ac_p1);
        if (!org || org->col != 5U || org->row != 4U ||
            !cpos.valid || cpos.col_d0 != 8U || cpos.row_d1 != 5U || cpos.cursor_d2 != 0U ||
            cpos.item_label_ptr_a0 != 0x00002010U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Active rectangle Fix clear (12 x 5 -> 60 column-major writes of 0x00FF starting at 0x70A4).
        const auto clr_plan = plan_menu_clear_window_fix_rect_in_work_ram(ram);
        if (!clr_plan || clr_plan->start_vram != 0x70A4U || clr_plan->writes.size() != 60U ||
            clr_plan->writes[0].vram_address != 0x70A4U || clr_plan->writes[1].vram_address != 0x70C4U ||
            clr_plan->writes[12].vram_address != 0x70A5U || clr_plan->writes[59].tile_word != 0x00FFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. Input mask, cancel item, custom char callback, item resolution & cursor stepping/indexing.
        set_menu_char_draw_callback_in_work_ram(ram, 0x00079999U);
        if (!set_menu_input_mask_in_work_ram(ram, 0x07U) ||
            !set_menu_cancel_item_index_in_work_ram(ram, 0x02U) ||
            ram.bytes[(p0.window_address - kWorkRamBaseAddress) + 0x0BU] != 0x07U ||
            ram.bytes[(p0.window_address - kWorkRamBaseAddress) + 0x0CU] != 0x02U ||
            get32(kMenuCharDrawCallbackAddress) != 0x00079999U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto step1 = step_menu_cursor_in_work_ram(ram, ac_p1); // skips separator index 1 -> lands on index 2!
        const auto step2 = step_menu_cursor_in_work_ram(ram, ac_p1); // wraps 2 -> 0
        if (!step1.valid || !step1.dispatched || step1.cursor_index != 2U || step1.handler_address != 0x00082222U ||
            !step2.valid || !step2.dispatched || step2.cursor_index != 0U || step2.handler_address != 0x00081111U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Negative direction (-1 at +0x0A) wraps 0 -> 2; set_menu_cursor_index(1) hits null handler -> steps.
        ram.bytes[(p0.window_address - kWorkRamBaseAddress) + 0x0AU] = 0x80U;
        const auto step_rev = step_menu_cursor_in_work_ram(ram, ac_p1);
        ram.bytes[(p0.window_address - kWorkRamBaseAddress) + 0x0AU] = 0U;
        const auto set_null = set_menu_cursor_index_in_work_ram(ram, ac_p1, 1U);
        const auto set_direct = set_menu_cursor_index_in_work_ram(ram, ac_p1, 2U);
        if (step_rev.cursor_index != 2U || set_null.cursor_index != 2U ||
            set_direct.cursor_index != 2U || set_direct.handler_address != 0x00082222U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Nested window push dims previous window, OR-band occlusion clips Fix VRAM writes, default cancel closes top.
        const auto p1_win = push_menu_window_in_work_ram(ram, ac_p1, kRootTable, 12U, 8U);
        if (!p1_win.pushed || !p1_win.dimmed_previous_window ||
            p1_win.previous_window_address != p0.window_address ||
            p1_win.window_address != kMenuStackBaseAddress - 2U * kMenuWindowByteSize) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Point active window to lower window (p0) to test dimming palette & upper-window occlusion guard.
        put16(kMenuActiveWindowPtrAddress + 2U, static_cast<std::uint16_t>(p0.window_address & 0xFFFFU));
        if (get_menu_active_palette_word_in_work_ram(ram) != 0x0F00U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Upper window p1_win is at (col=12, row=8, w=12, h=5): col=2..2 (vram 0x7042) -> unoccluded; col=13,row=2 (vram 0x71A2) -> occluded via col OR-band!
        const auto g_ok = plan_menu_clip_fix_vram_write_guard_in_work_ram(ram, 0x7042U);
        const auto g_occ = plan_menu_clip_fix_vram_write_guard_in_work_ram(ram, 0x71A2U);
        if (g_ok.occluded_skip || g_ok.callback_address != 0x00079999U || !g_occ.occluded_skip) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Cancel event 4 triggers close animation (state=2, counter=height=5); event 3 does nothing.
        if (handle_menu_default_cancel_in_work_ram(ram, 3U) ||
            !handle_menu_default_cancel_in_work_ram(ram, 4U) ||
            ram.bytes[kMenuAnimStateAddress - kWorkRamBaseAddress] != 2U ||
            ram.bytes[kMenuAnimCounterAddress - kWorkRamBaseAddress] != 5U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Push until stack floor overflow (16 slots total: already pushed 2, push 14 more, 17th must report overflow).
        for (int k = 0; k < 14; ++k) {
            if (!push_menu_window_in_work_ram(ram, ac_p1, kRootTable, 1U, 1U).pushed) return stage_failure(__FILE__, __LINE__);
        }
        if (!push_menu_window_in_work_ram(ram, ac_p1, kRootTable, 1U, 1U).overflow) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. P1 0x07A802..0x07A87D: LSPC sprite buffer reset & layer range config
        put16(kLspcSpriteLayer0DescAddress + 0x06U, 0xBEEFU); // sentinel word +6 (0x10920A) preserved by 0x07A802
        put16(kLspcSpriteLayer1DescAddress + 0x06U, 0xCAFEU); // sentinel word +6 (0x109214) preserved by 0x07A802
        ram.bytes[0x7C2CU] = 0x55U;
        put16(0x00107828U, 0x1234U);
        put16(0x00107C2AU, 0x5678U);
        reset_lspc_sprite_buffers_in_work_ram(ram);
        if (ram.bytes[0x7C2CU] != 0U || get16(0x00107828U) != 0U || get16(0x00107C2AU) != 0U ||
            get16(kLspcSpriteLayer0DescAddress + 0x06U) != 0xBEEFU ||
            get16(kLspcSpriteLayer1DescAddress + 0x06U) != 0xCAFEU) {
            return stage_failure(__FILE__, __LINE__);
        }
        ram.bytes[kLspcSpriteReverseOrderFlagAddress - kWorkRamBaseAddress] = 0x00U;
        set_lspc_sprite_layer_range_in_work_ram(ram, 0U, 0x0010U, 0x0150U);
        if (get16(kLspcSpriteLayer0DescAddress) != 0x0010U ||
            get16(kLspcSpriteLayer0DescAddress + 0x02U) != 0x0150U ||
            get16(kLspcSpriteLayer0DescAddress + 0x08U) != 0x0150U) {
            return stage_failure(__FILE__, __LINE__);
        }
        ram.bytes[kLspcSpriteReverseOrderFlagAddress - kWorkRamBaseAddress] = 0x80U;
        set_lspc_sprite_layer_range_in_work_ram(ram, 1U, 0x0020U, 0x0180U);
        if (get16(kLspcSpriteLayer1DescAddress) != 0x0020U ||
            get16(kLspcSpriteLayer1DescAddress + 0x02U) != 0x0180U ||
            get16(kLspcSpriteLayer1DescAddress + 0x08U) != 0x0020U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
