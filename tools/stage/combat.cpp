#include "support.h"

int stage_combat() {
    // Slice AN (P1 0x086E1E..0x087301): AES card stats, MVS US caution screen actor, and MVS backup SRAM save.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)] = v;
        };
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram->bytes[off]) << 8U) |
                                              ram->bytes[off + 1U]);
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 8U);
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
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 24U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ram->bytes[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 3U] = static_cast<std::uint8_t>(v);
        };

        // 1. reset_aes_card_player_stats_in_work_ram: bclr D0 clears bit (p&1)*2 -> bit 0 (P1) & bit 2 (P2).
        w8(kAesCardPlayerResetBitsAddress, 0x05U); // bit 0 and bit 2 set
        w16(kAesCardPlayer1StageTempCounterAddress, 11U);
        w16(kAesCardPlayer1StageSumAddress, 22U);
        w16(kAesCardPlayer1AltSumAddress, 77U);
        reset_aes_card_player_stats_in_work_ram(*ram, 0U);
        // Previously set -> bclr yields bne -> alt_sum (77) preserved, bit 0 cleared -> 0x04.
        if (r16(kAesCardPlayer1StageTempCounterAddress) != 0U ||
            r16(kAesCardPlayer1StageSumAddress) != 0U ||
            r16(kAesCardPlayer1AltSumAddress) != 77U ||
            r8(kAesCardPlayerResetBitsAddress) != 0x04U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Resetting P1 again when bit 0 is clear -> clears alt_sum as well.
        reset_aes_card_player_stats_in_work_ram(*ram, 0U);
        if (r16(kAesCardPlayer1AltSumAddress) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Reset P2 (bit 2 was set -> preserved, cleared -> 0x00).
        w16(kAesCardPlayer1StageTempCounterAddress + 2U, 33U);
        w16(kAesCardPlayer1StageSumAddress + 2U, 44U);
        w16(kAesCardPlayer1AltSumAddress + 2U, 88U);
        reset_aes_card_player_stats_in_work_ram(*ram, 1U);
        if (r16(kAesCardPlayer1StageTempCounterAddress + 2U) != 0U ||
            r16(kAesCardPlayer1StageSumAddress + 2U) != 0U ||
            r16(kAesCardPlayer1AltSumAddress + 2U) != 88U ||
            r8(kAesCardPlayerResetBitsAddress) != 0x00U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. increment / commit (max unlocked + clamping to 1000) / read.
        if (increment_aes_card_player_stage_counter_in_work_ram(*ram, 0U) != 1U ||
            increment_aes_card_player_stage_counter_in_work_ram(*ram, 0U) != 2U ||
            increment_aes_card_player_stage_counter_in_work_ram(*ram, 1U) != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kAesCardUnlockedStageByteAddress, 2U);
        w16(kAesCardCurrentStageWordAddress, 3U); // +1 = 4 >= 2 -> updates to 4
        w16(kAesCardPlayer1StageSumAddress, 999U);
        w16(kAesCardPlayer1AltSumAddress, 995U);
        w16(kAesCardPlayer1StageSumAddress + 2U, 0U);
        w16(kAesCardPlayer1AltIncrementAddress, 10U);
        w16(kAesCardPlayer2AltIncrementAddress, 15U);
        commit_aes_card_stage_clear_stats_in_work_ram(*ram);
        const auto p1_stats = read_aes_card_player_stats_in_work_ram(*ram, 0U);
        const auto p2_stats = read_aes_card_player_stats_in_work_ram(*ram, 1U);
        if (r8(kAesCardUnlockedStageByteAddress) != 4U ||
            r32(kAesCardPlayer1StageTempCounterAddress) != 0U ||
            p1_stats.stage_sum_d1 != 1000U || p1_stats.alt_sum_d2 != 1000U ||
            p2_stats.stage_sum_d1 != 1U || p2_stats.alt_sum_d2 != 103U) { // 88 + 15 = 103
            return stage_failure(__FILE__, __LINE__);
        }
        // Non-regression when current_stage + 1 < unlocked_stage
        w16(kAesCardCurrentStageWordAddress, 1U); // +1 = 2 < 4 -> stays 4
        commit_aes_card_stage_clear_stats_in_work_ram(*ram);
        if (r8(kAesCardUnlockedStageByteAddress) != 4U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. MVS Caution gate & full actor lifecycle (with synthetic ROM buffer; no disk reads).
        std::vector<std::uint8_t> an_p1(kMvsCautionFixBlockTableOffset + kMvsCautionFixBlockTableSize, 0U);
        const auto rom_w16 = [&](std::size_t off, std::uint16_t v) {
            an_p1[off] = static_cast<std::uint8_t>(v >> 8U);
            an_p1[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const auto rom_w32 = [&](std::size_t off, std::uint32_t v) {
            an_p1[off] = static_cast<std::uint8_t>(v >> 24U);
            an_p1[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            an_p1[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            an_p1[off + 3U] = static_cast<std::uint8_t>(v);
        };
        // Header backup RAM pointer/size for step 4.
        rom_w32(kRomBackupRamSourcePtrOffset, 0x0010F000U);
        rom_w16(kRomBackupRamSizeWordOffset, 0x0078U);
        // Synthetic static palette table at 0x079054: 2 pinned entries + 0xFFFF.
        rom_w16(kMvsCautionPaletteTableRomAddress, 0x0000U);
        rom_w16(kMvsCautionPaletteTableRomAddress + 2U, 0x0001U);
        an_p1[kMvsCautionPaletteTableRomAddress + 4U] = 0x02U;
        rom_w16(kMvsCautionPaletteTableRomAddress + 6U, 0x0001U);
        rom_w16(kMvsCautionPaletteTableRomAddress + 8U, 0x0002U);
        an_p1[kMvsCautionPaletteTableRomAddress + 10U] = 0x02U;
        rom_w16(kMvsCautionPaletteTableRomAddress + 12U, 0xFFFFU);
        // Synthetic caution fix block table at 0x0870D2 (6 entries + 0x0000).
        const std::array<std::array<std::uint16_t, 4>, 6> fix_rows{{
            {0x70C9U, 0x6690U, 16U, 3U},
            {0x72C9U, 0x66C0U, 12U, 3U},
            {0x71AEU, 0x6E00U, 14U, 2U},
            {0x70F0U, 0x6E20U, 16U, 3U},
            {0x72F0U, 0x6E50U, 10U, 3U},
            {0x7238U, 0x6E5AU, 6U, 3U},
        }};
        for (std::size_t i = 0U; i < fix_rows.size(); ++i) {
            const std::size_t base = kMvsCautionFixBlockTableOffset + i * 6U;
            rom_w16(base, fix_rows[i][0]);
            rom_w16(base + 2U, fix_rows[i][1]);
            an_p1[base + 4U] = static_cast<std::uint8_t>(fix_rows[i][2]);
            an_p1[base + 5U] = static_cast<std::uint8_t>(fix_rows[i][3]);
        }
        rom_w16(kMvsCautionFixBlockTableOffset + 36U, 0x0000U);

        constexpr std::uint32_t kParentActor = 0x00104000U;
        constexpr std::uint32_t kChildActor = 0x00104200U;
        w16(0x105AD0U, 4U);
        w32(0x105ACCU, kChildActor);
        w32(kParentActor + 0x08U, kParentActor);
        w32(kChildActor + 0x08U, 0x00104400U);

        // Non-MVS or non-US exits with 0xFF and no spawn.
        w8(kBiosMvsFlagAddress, 0U);
        w8(kBiosCountryCodeAddress, 1U);
        const auto gate_aes = gate_mvs_caution_scene_in_work_ram(*ram, kParentActor);
        if (!gate_aes.valid || gate_aes.spawned || gate_aes.actor_flag_5e != 0xFFU ||
            r8(kParentActor + 0x5EU) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kBiosMvsFlagAddress, 1U);
        w8(kBiosCountryCodeAddress, 0U);
        const auto gate_jp = gate_mvs_caution_scene_in_work_ram(*ram, kParentActor);
        if (!gate_jp.valid || gate_jp.spawned || gate_jp.actor_flag_5e != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Pool exhausted on US MVS -> scc writes 0xFF and spawned == false.
        w8(kBiosCountryCodeAddress, 1U);
        w16(0x105AD0U, 0U);
        const auto gate_full = gate_mvs_caution_scene_in_work_ram(*ram, kParentActor);
        if (!gate_full.valid || gate_full.spawned || gate_full.actor_flag_5e != 0xFFU ||
            r8(kParentActor + 0x5EU) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // US MVS with pool space -> spawns 0x0870F8 and scc writes 0x00.
        w16(0x105AD0U, 4U);
        const auto gate_us = gate_mvs_caution_scene_in_work_ram(*ram, kParentActor);
        if (!gate_us.valid || !gate_us.spawned || gate_us.spawned_child_address != kChildActor ||
            gate_us.actor_flag_5e != 0x00U || r8(kParentActor + 0x5EU) != 0x00U ||
            r32(kChildActor) != kMvsCautionActorInitAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Init -> Draw + Fade-In (fall through to Wait: 0x78 -> 0x77).
        const auto init_c = init_mvs_caution_actor_in_work_ram(*ram, an_p1, kChildActor);
        if (!init_c.valid || init_c.loaded_palette_entries != 2U ||
            init_c.clear_fix_callee != kMvsCautionClearFixCallee ||
            init_c.next_handler != kMvsCautionActorDrawAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto draw_c = draw_and_fade_in_mvs_caution_actor_in_work_ram(*ram, an_p1, kChildActor);
        if (!draw_c.valid || !draw_c.fell_through_to_wait ||
            draw_c.border_fills.size() != 8U || draw_c.text_blocks.size() != 6U ||
            draw_c.border_fills[1].next_vram_d0 != 0x7466U ||
            draw_c.border_fills[6].next_vram_d0 != 0x7475U ||
            draw_c.timer_6c != 0x0077U || draw_c.next_handler != kMvsCautionActorWaitAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Tick down 0x77 -> 0xFFFF (0x78 ticks after draw), falling through to Fade-Out Init -> 0x13.
        MvsCautionActorStepResult wait_res{};
        for (int i = 0; i < 0x78; ++i) {
            wait_res = tick_mvs_caution_wait_in_work_ram(*ram, kChildActor);
            if (!wait_res.valid) return stage_failure(__FILE__, __LINE__);
        }
        if (!wait_res.fell_through_to_fade_out || wait_res.timer_6c != 0x0013U ||
            wait_res.next_handler != kMvsCautionActorFadeOutTickAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Tick down 0x13 -> 0xFFFF (0x14 ticks), waking parent[+0x5E] = 0xFF and destroying child.
        MvsCautionActorStepResult exit_res{};
        for (int i = 0; i < 0x14; ++i) {
            exit_res = tick_mvs_caution_fade_out_and_exit_in_work_ram(*ram, kChildActor);
            if (!exit_res.valid) return stage_failure(__FILE__, __LINE__);
        }
        if (!exit_res.exited || exit_res.clear_fix_callee != kMvsCautionClearFixCallee ||
            exit_res.destroy_callee != kMvsCautionDestroyCallee ||
            r8(kParentActor + 0x5EU) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. MVS Backup SRAM routines (0x08723C..0x087301).
        std::vector<std::uint8_t> sram(kMvsBackupSramMinSize, 0U);
        if (!set_mvs_backup_sram_flag(sram) || sram[0x0101U] != 1U ||
            !clear_mvs_backup_sram_flag(sram) || sram[0x0101U] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Non-MVS early return leaves $D00100 = 0.
        w8(kBiosMvsFlagAddress, 0U);
        const auto save_aes = save_all_mvs_backup_sram(*ram, an_p1, sram);
        if (!save_aes.valid || save_aes.mvs_active || save_aes.final_flag_d00100 != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // MVS active save: slot_index=2, slot_word=0x0012 -> ror.w #4 = 0x2001 -> dst $D02321, header $D00340.
        w8(kBiosMvsFlagAddress, 1U);
        sram[kMvsBackupSramSlotIndexOffset] = 2U;
        sram[kMvsBackupSramSlotTableOffset + 2U * 4U + 2U] = 0x00U;
        sram[kMvsBackupSramSlotTableOffset + 2U * 4U + 3U] = 0x12U;
        // Slot 3: valid upper word (0x1234) + 0xFFFF -> cleared.
        sram[kMvsBackupSramSlotTableOffset + 3U * 4U + 0U] = 0x12U;
        sram[kMvsBackupSramSlotTableOffset + 3U * 4U + 1U] = 0x34U;
        sram[kMvsBackupSramSlotTableOffset + 3U * 4U + 2U] = 0xFFU;
        sram[kMvsBackupSramSlotTableOffset + 3U * 4U + 3U] = 0xFFU;
        // Slot 4: upper word 0 + 0xFFFF -> preserved.
        sram[kMvsBackupSramSlotTableOffset + 4U * 4U + 2U] = 0xFFU;
        sram[kMvsBackupSramSlotTableOffset + 4U * 4U + 3U] = 0xFFU;
        // Slot 5: non-0xFFFF low word -> preserved.
        sram[kMvsBackupSramSlotTableOffset + 5U * 4U + 0U] = 0x56U;
        sram[kMvsBackupSramSlotTableOffset + 5U * 4U + 1U] = 0x78U;
        sram[kMvsBackupSramSlotTableOffset + 5U * 4U + 2U] = 0x00U;
        sram[kMvsBackupSramSlotTableOffset + 5U * 4U + 3U] = 0x03U;

        for (std::size_t i = 0U; i < 16U; ++i) {
            ram->bytes[0xFD84U + i] = static_cast<std::uint8_t>(0xA0U + i);
        }
        for (std::size_t i = 0U; i < 0x78U; ++i) {
            ram->bytes[0xF000U + i] = static_cast<std::uint8_t>(0x30U + i);
        }
        const auto save_mvs = save_all_mvs_backup_sram(*ram, an_p1, sram);
        if (!save_mvs.valid || !save_mvs.mvs_active ||
            save_mvs.first_copy.dst_sram_address != 0x00D02321U ||
            save_mvs.first_copy.bytes_copied != 0x78U ||
            save_mvs.first_copy.watchdog_kicks != 0x78U ||
            save_mvs.header_dst_sram_address != 0x00D00340U ||
            save_mvs.cleared_slot_entries != 1U ||
            save_mvs.busy_wait_iterations != kMvsBackupSramBusyWaitIterations ||
            save_mvs.final_flag_d00100 != 1U ||
            sram[kMvsBackupSramBusyFlagOffset + 1U] != 1U ||
            sram[0x0340U] != 0xA0U || sram[0x034FU] != 0xAFU ||
            sram[0x2321U] != 0x30U || sram[0x2321U + 0x77U] != 0xA7U ||
            sram[kMvsBackupSramSlotTableOffset + 3U * 4U + 0U] != 0U ||
            sram[kMvsBackupSramSlotTableOffset + 3U * 4U + 2U] != 0U ||
            sram[kMvsBackupSramSlotTableOffset + 4U * 4U + 2U] != 0xFFU ||
            sram[kMvsBackupSramSlotTableOffset + 5U * 4U + 0U] != 0x56U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AO (P1 0x087302..0x087AE9): Double-Buffered Ladder Tables / Climb / Actor & Vehicle Pitch Helpers.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)] = v;
        };
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram->bytes[off]) << 8U) |
                                              ram->bytes[off + 1U]);
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 8U);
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
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 24U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ram->bytes[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 3U] = static_cast<std::uint8_t>(v);
        };

        // 1. Double buffer clear & capacity limit (8 entries = 0x50 bytes).
        w16(kLadderBuffer0Address + kLadderTableCountOffset, 30U);
        w16(kLadderBuffer1Address + kLadderTableCountOffset, 40U);
        clear_all_ladder_tables_in_work_ram(*ram);
        if (r16(kLadderBuffer0Address + kLadderTableCountOffset) != 0U ||
            r16(kLadderBuffer1Address + kLadderTableCountOffset) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kLadderFrameParityAddress, 0U); // write=buffer1
        w16(kLadderBuffer1Address + kLadderTableCountOffset, 20U);
        if (clear_ladder_write_buffer_in_work_ram(*ram) != kLadderBuffer1Address ||
            r16(kLadderBuffer1Address + kLadderTableCountOffset) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kLadderFrameParityAddress, 1U); // write=buffer0
        w16(kLadderBuffer0Address + kLadderTableCountOffset, 20U);
        if (clear_ladder_write_buffer_in_work_ram(*ram) != kLadderBuffer0Address ||
            r16(kLadderBuffer0Address + kLadderTableCountOffset) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Fill buffer0 to 8 entries and verify 9th append is rejected cleanly.
        w8(kLadderFrameParityAddress, 0U); // read=buffer0, write=buffer1
        constexpr std::uint32_t kLActor = 0x00104000U;
        w32(kLadderStageCurXAddress, 0x00100000U); // cam x = 16
        w32(kLadderStageCurYAddress, 0x00200000U); // cam y = 32
        w32(kLadderStagePrevXAddress, 0x00100000U);
        for (std::uint8_t i = 0U; i < 8U; ++i) {
            w32(kLActor + 0x28U, static_cast<std::uint32_t>(116U + i * 20U) << 16U);
            w32(kLActor + 0x2CU, 0x00480000U); // stage y = 72 - 32 = 40
            const auto app = append_ladder_table_entry_in_work_ram(
                *ram, kLadderBuffer0Address, kLActor, 64U, static_cast<std::uint8_t>(i + 1U));
            if (!app.valid || !app.appended || app.new_byte_count != (i + 1U) * 10U) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        const auto app_full = append_ladder_table_entry_in_work_ram(
            *ram, kLadderBuffer0Address, kLActor, 64U, 99U);
        if (!app_full.valid || app_full.appended || app_full.new_byte_count != kLadderTableMaxBytes ||
            find_ladder_by_id_in_work_ram(*ram, kLadderBuffer0Address, 1U) != kLadderBuffer0Address ||
            find_ladder_by_id_in_work_ram(*ram, kLadderBuffer0Address, 99U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. find_nearest_ladder (slanted x - ((y - entry.y) >> 3)) and check_actor_ladder_crossing / nearest.
        clear_all_ladder_tables_in_work_ram(*ram);
        w32(kLadderStageCurXAddress, 0U);
        w32(kLadderStageCurYAddress, 0U);
        w32(kLadderStagePrevXAddress, 0U);
        w32(kLActor + 0x28U, 100U << 16U);
        w32(kLActor + 0x2CU, 40U << 16U);
        if (!append_ladder_table_entry_in_work_ram(*ram, kLadderBuffer0Address, kLActor, 64U, 7U).appended) {
            return stage_failure(__FILE__, __LINE__);
        }
        // At stage_y = 56 (entry.y + 16), slanted x = 100 - (16 >> 3) = 98 (0x00620000).
        const auto near_miss = find_nearest_ladder_in_work_ram(*ram, kLadderBuffer0Address, 98U << 16U, 120U << 16U);
        const auto near_hit = find_nearest_ladder_in_work_ram(*ram, kLadderBuffer0Address, 99U << 16U, 56U << 16U);
        if (!near_miss.valid || near_miss.found ||
            !near_hit.valid || !near_hit.found || near_hit.nearest_x_d6 != (98U << 16U) ||
            near_hit.min_dist_d5 != (1U << 16U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Crossing & nearest checks for climber actor.
        constexpr std::uint32_t kClimber = 0x00104200U;
        w32(kClimber + 0x28U, 96U << 16U);
        w32(kClimber + 0x2CU, 56U << 16U); // rel y = 16 < 32 (half=1)
        w32(kClimber + 0x30U, 8U << 16U);  // sweeps across 98 -> match!
        const auto cr_hit = check_actor_ladder_crossing_in_work_ram(*ram, kClimber);
        const auto nr_hit = check_actor_ladder_nearest_in_work_ram(*ram, kClimber);
        if (!cr_hit.valid || !cr_hit.matched || cr_hit.id_or_neg_d0 != 7 || cr_hit.half_d1 != 1U ||
            !nr_hit.valid || !nr_hit.matched || nr_hit.id_or_neg_d0 != 7 || nr_hit.half_d1 != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Upper-half test (rel y = 48 >= 32 -> half=2) and non-crossing test.
        w32(kClimber + 0x28U, 99U << 16U);
        w32(kClimber + 0x2CU, 88U << 16U);
        w32(kClimber + 0x30U, 4U << 16U); // 99 -> 103, both > 98 -> not crossing
        const auto cr_same = check_actor_ladder_crossing_in_work_ram(*ram, kClimber);
        const auto nr_upper = check_actor_ladder_nearest_in_work_ram(*ram, kClimber);
        if (!cr_same.valid || cr_same.matched || cr_same.id_or_neg_d0 != -1 ||
            !nr_upper.valid || !nr_upper.matched || nr_upper.half_d1 != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Negative low-16-bit distance triggers non-match in check_actor_ladder_nearest (0xFFFF8000 -> -0x8000).
        w32(kClimber + 0x2CU, 100U << 16U);
        w32(kClimber + 0x28U, 98U << 16U);
        // Set subpixel distance with bit 15 = 1 (e.g. 0x00018000) -> low16 = -0x8000.
        w32(kClimber + 0x28U, (98U << 16U) + 0x00018000U);
        w32(kClimber + 0x2CU, 40U << 16U);
        const auto nr_neg16 = check_actor_ladder_nearest_in_work_ram(*ram, kClimber);
        if (!nr_neg16.valid || nr_neg16.matched || nr_neg16.id_or_neg_d0 != -0x8000) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. track_actor_ladder_climb_in_work_ram: missing vs found & snap dx + remaining height.
        w16(kClimber + 0x64U, 0x0000U); // field_64 & 6 == 0 -> followup 0x003094 returns value -> writes +0x1E
        w16(kClimber + 0x40U, 56U);
        const auto tr_miss = track_actor_ladder_climb_in_work_ram(*ram, kClimber, 99U);
        if (!tr_miss.valid || tr_miss.found || tr_miss.collision_callee != kLadderCollisionMissingCallee ||
            tr_miss.remaining_height_d0 != 0x8000U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w32(kClimber + 0x28U, 96U << 16U);
        w32(kClimber + 0x2CU, 56U << 16U);
        w32(kClimber + 0x34U, 0U);
        w32(kClimber + 0x38U, 0U);
        w32(kClimber + 0x40U, 56U << 16U);
        const auto tr_hit = track_actor_ladder_climb_in_work_ram(*ram, kClimber, 7U);
        // Expected: snap_x = 100 - ((56 - 40) >> 3) = 98; d2 = 98 - 96 = +2 px (0x00020000); rem = 64+40-56 = 48.
        if (!tr_hit.valid || !tr_hit.found || tr_hit.collision_callee != kLadderCollisionClimbCallee ||
            tr_hit.computed_snap_dx_d2 != (2U << 16U) || r32(kClimber + 0x30U) != (2U << 16U) ||
            tr_hit.remaining_height_d0 != 48U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. spawn_attached_ladder_actor + init_ladder_actor + tick_ladder_actor.
        constexpr std::uint32_t kParentL = 0x00104400U;
        constexpr std::uint32_t kChildL = 0x00104600U;
        w16(0x105AD0U, 0x20U);
        w32(0x105ACCU, kChildL);
        w32(kParentL + 0x08U, kParentL);
        w32(kChildL + 0x08U, 0x00104800U);
        w32(kParentL, 0x00080000U); // active parent
        w32(kParentL + 0x28U + 0x14U, 50U << 16U);
        w32(kParentL + 0x28U + 0x18U, 20U << 16U);
        w32(kParentL + 0x28U + 0x1CU, 50U << 16U);
        w32(kParentL + 0x28U + 0x20U, 20U << 16U);
        const auto sp_l = spawn_attached_ladder_actor_in_work_ram(*ram, kParentL, 12, 8, 48U);
        if (!sp_l.valid || !sp_l.spawned || sp_l.child_address != kChildL ||
            r16(kChildL + 0x6CU) != 48U || r16(kChildL + 0x3CU) != 62 || r16(kChildL + 0x40U) != 28) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kLadderFrameParityAddress, 0U); // write=buffer1
        w8(kLadderIdCounterAddress, 4U);
        const auto init_l = init_ladder_actor_in_work_ram(*ram, kChildL, true);
        if (!init_l.valid || init_l.despawned || !init_l.appended ||
            init_l.assigned_id_6e != 5U || r8(kChildL + 0x67U) != 0xFFU ||
            r8(kChildL + 0x6FU) != 0xFFU || init_l.write_table_address != kLadderBuffer1Address ||
            find_ladder_by_id_in_work_ram(*ram, kLadderBuffer1Address, 5U) == 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Parent bit 7 despawn on attached ladder tick; offscreen standalone despawn.
        w8(kParentL + 0x14U, 0x80U);
        const auto tick_desp_p = tick_ladder_actor_in_work_ram(*ram, kChildL);
        if (!tick_desp_p.valid || !tick_desp_p.despawned || tick_desp_p.despawn_callee != 0x000023B0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        constexpr std::uint32_t kStandL = 0x00104800U;
        w32(kStandL + 0x04U, kStandL);
        w32(kStandL + 0x08U, kStandL);
        w32(kStandL + 0x28U, 0x01800000U); // + 0x30 = 0x1B0 >= 0x1A0 -> offscreen despawn
        w32(kStandL + 0x38U, 0U);
        const auto init_s = init_ladder_actor_in_work_ram(*ram, kStandL, false);
        if (!init_s.valid || !init_s.despawned || init_s.despawn_callee != 0x000023B0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. Vehicle pitch helpers & physics wrappers (0x08761C..0x087AE9) with synthetic P1 table.
        std::vector<std::uint8_t> ao_p1(kVehiclePitchHitboxAndPtrTablesOffset + kVehiclePitchHitboxAndPtrTablesSize, 0U);
        const auto p1_w32 = [&](std::size_t off, std::uint32_t v) {
            ao_p1[off] = static_cast<std::uint8_t>(v >> 24U);
            ao_p1[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ao_p1[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ao_p1[off + 3U] = static_cast<std::uint8_t>(v);
        };
        for (std::uint32_t i = 0U; i < 17U; ++i) {
            p1_w32(kVehiclePitchPtrTableGroundLowAddress + i * 4U, 0x0008761CU + i * 12U);
            p1_w32(kVehiclePitchPtrTableGroundHighAddress + i * 4U, 0x000876E8U + i * 12U);
            p1_w32(kVehiclePitchPtrTableAirborneAddress + i * 4U, 0x000877B4U + i * 12U);
        }
        constexpr std::uint32_t kVeh = 0x00104A00U;
        w8(kVeh + 0x13U, 0x40U); // grounded
        w8(kVeh + 0x72U, 8U);
        w8(kVeh + 0x75U, 0U);
        w32(kVeh + 0x30U, 0x00010000U); // moving != 0 -> +0x76 = 0xFF
        w16(kVeh + 0x82U, 0x0000U);     // pitch 0 -> idx 8, bucket 2, cardinal FF
        const auto v0 = update_vehicle_pitch_state_and_anim_in_work_ram(*ram, ao_p1, kVeh);
        if (!v0.valid || v0.selected_table_a0 != kVehiclePitchPtrTableGroundLowAddress ||
            v0.hitbox_ptr_50 != 0x0008767CU || v0.moving_flag_76 != 0xFFU ||
            v0.pitch_index_72 != 8U || v0.tilt_bucket_73 != 2U || v0.cardinal_flag_74 != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Test airborne table + negative angle 0xE000 (-8192 -> idx 0, bucket 0, cardinal FF) + 0x08794C/0x08795E.
        w8(kVeh + 0x13U, 0x00U); // airborne
        w16(kVeh + 0x82U, 0xE000U);
        const auto v1 = update_vehicle_pitch_state_and_anim_in_work_ram(*ram, ao_p1, kVeh);
        if (!v1.valid || v1.selected_table_a0 != kVehiclePitchPtrTableAirborneAddress ||
            v1.pitch_index_72 != 0U || v1.tilt_bucket_73 != 0U || v1.cardinal_flag_74 != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto sel_idx = select_vehicle_ptr_by_pitch_index_in_work_ram(
            *ram, ao_p1, kVeh, kVehiclePitchPtrTableAirborneAddress);
        const auto sel_bkt = select_vehicle_ptr_by_tilt_bucket_in_work_ram(
            *ram, ao_p1, kVeh, kVehiclePitchPtrTableGroundHighAddress);
        if (!sel_idx || *sel_idx != 0x000877B4U || !sel_bkt || *sel_bkt != 0x000876E8U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Step pitch physics A & B (airborne eases vy toward 0xFFDC7200 and copies +0x60 -> +0x30).
        w32(kVeh + 0x88U, 0x0010C500U);
        w32(kVeh + 0x60U, 0x00028000U);
        w32(kVeh + 0x34U, 0x00000000U);
        const auto pa_air = step_vehicle_pitch_physics_a_in_work_ram(*ram, kVeh, std::uint16_t{0x0400U});
        w8(kVeh + 0x13U, 0x40U);
        const auto pb_gnd = step_vehicle_pitch_physics_b_in_work_ram(*ram, kVeh, std::uint16_t{0xFF00U});
        const std::uint32_t expected_vy = static_cast<std::uint32_t>(
            static_cast<std::int32_t>(kVehicleAirborneGravityTargetY) >> 6);
        if (!pa_air.valid || pa_air.grounded || pa_air.physics_callee != kVehiclePitchPhysicsAAirCallee ||
            pa_air.velocity_x_30 != 0x00028000U || pa_air.velocity_y_34 != expected_vy || pa_air.pitch_82 != 0x0400U ||
            !pb_gnd.valid || !pb_gnd.grounded || pb_gnd.physics_callee != kVehiclePitchPhysicsBGroundCallee ||
            pb_gnd.pitch_82 != 0xFF00U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // P1 0x087AAE -> 0x09A490 (vehicle terrain physics): a free fall over empty terrain, and the declines. The real
    // terrain, wheel contacts and hull angles are compared with MAME by tools/check_system_return.py tutorial.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto blank_p1 = std::make_unique<std::array<std::uint8_t, 0x100000>>();
        const auto blank_p2 = std::make_unique<std::array<std::uint8_t, 0x200000>>();
        constexpr std::uint32_t kTank = 0x00101734U, kPart = 0x00101E6CU;
        const auto put = [&](std::uint32_t address, std::uint32_t value) {
            for (unsigned i = 0U; i < 4U; ++i) ram->bytes[address - 0x00100000U + i] = static_cast<std::uint8_t>(value >> (24U - 8U * i));
        };
        const auto get = [&](std::uint32_t address) {
            std::uint32_t value = 0U;
            for (unsigned i = 0U; i < 4U; ++i) value = value << 8U | ram->bytes[address - 0x00100000U + i];
            return value;
        };
        put(kTank + 0x28U, 0x00A00000U);
        put(kTank + 0x2CU, 0x01000000U);
        put(kTank + 0x30U, 0x00012000U);
        put(kTank + 0x60U, 0x00012000U);
        ram->bytes[kTank + 0x14U - 0x00100000U] = 0x20U;     // no shape mask
        put(0x00105AD4U, 0U);
        const auto before = ram->bytes;
        if (step_vehicle_terrain_physics_in_work_ram(*ram, *blank_p1, *blank_p2, kTank, false) || ram->bytes != before)
            return stage_failure(__FILE__, __LINE__);        // no attached record
        put(kTank + 0x88U, kTank + 0x20U);
        const auto overlapping = ram->bytes;
        if (step_vehicle_terrain_physics_in_work_ram(*ram, *blank_p1, *blank_p2, kTank, false) || ram->bytes != overlapping ||
            step_vehicle_terrain_physics_in_work_ram(*ram, *blank_p1, *blank_p2, kTank + 1U, false))
            return stage_failure(__FILE__, __LINE__);
        put(kTank + 0x88U, kPart);
        if (!step_vehicle_terrain_physics_in_work_ram(*ram, *blank_p1, *blank_p2, kTank, false))
            return stage_failure(__FILE__, __LINE__);
        const auto fall = static_cast<std::uint32_t>(static_cast<std::int32_t>(kVehicleAirborneGravityTargetY) >> 6);
        if (get(kTank + 0x34U) != fall || get(kTank + 0x28U) != 0x00A12000U || get(kTank + 0x2CU) != 0x01000000U + fall ||
            (ram->bytes[kTank + 0x13U - 0x00100000U] & 0x40U) != 0U || get(0x0010C522U) != kPart)
            return stage_failure(__FILE__, __LINE__);
    }

    // Slice AP (P1 0x07810E..0x07844D + 0x0785CA..0x0786AB): Combat Hurtboxes, Smart Bomb, Registry & Density Grid.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)] = v;
        };
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram->bytes[off]) << 8U) |
                                              ram->bytes[off + 1U]);
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 8U);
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
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 24U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ram->bytes[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 3U] = static_cast<std::uint8_t>(v);
        };

        constexpr std::uint32_t kActor = 0x00104000U;

        // 1. Flag helpers & smart bomb / debug DIP kill check.
        request_combat_smart_bomb_in_work_ram(*ram);
        request_combat_freeze_in_work_ram(*ram);
        if (r8(kCombatSmartBombRequestFlagAddress) != 0xFFU ||
            r8(kCombatFreezeRequestFlagAddress) != 0xFFU ||
            is_combat_freeze_active_in_work_ram(*ram)) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kCombatFreezeActiveFlagAddress, 1U);
        if (!is_combat_freeze_active_in_work_ram(*ram) ||
            !mark_combat_actor_hit_flag_in_work_ram(*ram, kActor) ||
            r8(kActor + 0x5BU) != 0x80U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kCombatSmartBombActiveFlagAddress, 1U);
        w16(kActor + 0x4EU, 99U);
        // desc_type == 1 is immune to smart bomb.
        if (check_combat_smart_bomb_kill_in_work_ram(*ram, kActor, 1U) ||
            r16(kActor + 0x4EU) != 99U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // desc_type == 3 is killed.
        if (!check_combat_smart_bomb_kill_in_work_ram(*ram, kActor, 3U) ||
            r16(kActor + 0x4EU) != 0U ||
            (r8(kActor + 0x14U) & 0x80U) == 0U ||
            r8(kActor + 0x58U) != 6U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Debug DIP bit 0 + P2 button 7 trigger.
        w8(kCombatSmartBombActiveFlagAddress, 0U);
        w8(kCombatDebugDipByte1Address, 0x01U);
        w8(kCombatP2InputEdgeByteAddress, 0x80U);
        w16(kActor + 0x4EU, 50U);
        if (!check_combat_smart_bomb_kill_in_work_ram(*ram, kActor, 2U) || r16(kActor + 0x4EU) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kCombatDebugDipByte1Address, 0U);
        w8(kCombatP2InputEdgeByteAddress, 0U);
        w8(kActor + 0x58U, 0U);

        // 2. register_combat_actor_hurtboxes + or_combat_spatial_bitmask + plan_combat_debug_hitbox_corners.
        std::vector<std::uint8_t> ap_p1(0x200U, 0U);
        const auto rw16 = [&](std::size_t off, std::uint16_t v) {
            ap_p1[off] = static_cast<std::uint8_t>(v >> 8U);
            ap_p1[off + 1U] = static_cast<std::uint8_t>(v);
        };
        // Descriptor at 0x100: type=3 (list0 & list1), 1 box (x=4, y=-8, w=20, h=32), 0x8000 end.
        ap_p1[0x101U] = 3U;
        rw16(0x102U, 4U);
        rw16(0x104U, static_cast<std::uint16_t>(static_cast<std::int16_t>(-8)));
        rw16(0x106U, 20U);
        rw16(0x108U, 32U);
        rw16(0x10AU, 0x8000U);
        // Trapping descriptor type 4 at 0x120.
        ap_p1[0x121U] = 4U;
        rw16(0x122U, 0U);
        rw16(0x124U, 0U);
        rw16(0x126U, 16U);
        rw16(0x128U, 16U);
        rw16(0x12AU, 0x8000U);

        w8(kCombatPoolToggleAddress, 0x80U); // negative -> Pool 1
        w16(kCombatPool1BaseAddress + kCombatPoolCursorOffset, 0x0300U);
        w16(kCombatPool1BaseAddress + kCombatPoolList0HeadOffset, 0xFFFFU);
        w16(kCombatPool1BaseAddress + kCombatPoolList1HeadOffset, 0xFFFFU);
        w32(kActor + 0x50U, 0x00000100U);
        w16(kActor + 0x3CU, 0x0020U); // x=32 -> box [36, 56) -> cols 2..3 (span=1, byteOff=4)
        w16(kActor + 0x40U, 0x0130U); // y-0x108=0x28-8=0x20=32 -> [32, 64) -> rows 2..3 (mask 0x000C)
        w8(kCombatDebugDipByte0Address, 0x40U); // enable debug corners
        const auto hb = register_combat_actor_hurtboxes_in_work_ram(*ram, ap_p1, kActor);
        if (!hb.valid || hb.trapped || hb.pool_base_address != kCombatPool1BaseAddress ||
            hb.boxes_processed != 1U || hb.slots_allocated != 1U ||
            r16(kCombatPool1BaseAddress + kCombatPoolCursorOffset) != 0x02F8U ||
            r16(kCombatPool1BaseAddress + kCombatPoolList0HeadOffset) != 0x02F8U ||
            r16(kCombatPool1BaseAddress + kCombatPoolList1HeadOffset) != 0x02F8U ||
            r8(kActor + 0x5DU) != 0x5FU || // 0x2F8 >> 3 == 0x5F
            r16(kCombatMaskScratchRowMaskAddress) != 0x000CU ||
            r16(kCombatPool1BaseAddress + kCombatPoolMask0Offset + 4U) != 0x000CU ||
            r16(kCombatPool1BaseAddress + kCombatPoolMask0Offset + 6U) != 0x000CU ||
            r16(kCombatPool1BaseAddress + kCombatPoolMask1Offset + 4U) != 0x000CU ||
            hb.debug_corner_plans.size() != 1U ||
            hb.debug_corner_plans[0].calls[0].metasprite_a0 != kCombatDebugCornerMeta1Address ||
            hb.debug_corner_plans[0].calls[0].attr_d1 != 0x00010000U ||
            hb.debug_corner_plans[0].calls[1].attr_d1 != 0x00010003U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Test row1 == 15 bitmask upper bound (full 16-bit 0xFFFF without UB) & type >= 4 trap.
        rw16(0x108U, 0x0200U); // tall box spans to bottom y=0x1F8 (row 15)
        w16(kActor + 0x40U, 0x0108U);
        rw16(0x104U, 0U);
        const auto hb_tall = register_combat_actor_hurtboxes_in_work_ram(*ram, ap_p1, kActor);
        if (!hb_tall.valid || r16(kCombatMaskScratchRowMaskAddress) != 0xFFFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        w32(kActor + 0x50U, 0x00000120U);
        const auto hb_trap = register_combat_actor_hurtboxes_in_work_ram(*ram, ap_p1, kActor);
        if (!hb_trap.valid || !hb_trap.trapped) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. register_interaction_registry_actor: clear, alloc, update, full, and >= 16 trap.
        w8(kActor + 0x69U, 3U);
        const auto ir_clr = register_interaction_registry_actor_in_work_ram(*ram, kActor, 0U);
        if (!ir_clr.valid || !ir_clr.cleared || r8(kActor + 0x69U) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto ir_alloc = register_interaction_registry_actor_in_work_ram(*ram, kActor, 0x00081234U);
        if (!ir_alloc.valid || !ir_alloc.registered || ir_alloc.slot_index_69 != 0U ||
            r32(kCombatInteractionRegistryBaseAddress) != kActor ||
            r32(kCombatInteractionRegistryBaseAddress + 4U) != 0x00081234U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kActor + 0x69U, 16U);
        const auto ir_trap = register_interaction_registry_actor_in_work_ram(*ram, kActor, 0x00081234U);
        if (!ir_trap.valid || !ir_trap.trapped) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Spatial density grid splat + sample (interior 3x3 kernel, top-left corner, OOB 0).
        w16(kActor + 0x3CU, 0x00A0U);
        w16(kActor + 0x40U, 0x0140U);
        const auto sp_mid = splat_actor_into_spatial_density_grid_in_work_ram(*ram, kActor);
        if (!sp_mid.valid || !sp_mid.splatted || sp_mid.center_value != 0x0100U ||
            sample_spatial_density_grid_in_work_ram(*ram, 0x00A0U, 0x0140U) != 0x0100U ||
            sample_spatial_density_grid_in_work_ram(*ram, 0x00A0U, 0x0160U) != 0x00C0U ||
            sample_spatial_density_grid_in_work_ram(*ram, 0x00C0U, 0x0140U) != 0x00C0U ||
            sample_spatial_density_grid_in_work_ram(*ram, 0x00C0U, 0x0160U) != 0x0080U ||
            sample_spatial_density_grid_in_work_ram(*ram, 0x0010U, 0x0140U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        w16(kActor + 0x3CU, 0x0020U);
        w16(kActor + 0x40U, 0x0100U);
        const auto sp_tl = splat_actor_into_spatial_density_grid_in_work_ram(*ram, kActor);
        if (!sp_tl.valid || !sp_tl.splatted || sp_tl.center_cell_address != kSpatialDensityGridBaseAddress ||
            sp_tl.center_value != 0x0100U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AQ (P1 0x077AA4..0x07810D): Combat Matrix, System Init/Tick, Spatial Test & Attack Dispatch.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) {
            return ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)] = v;
        };
        const auto r16 = [&](std::uint32_t addr) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram->bytes[off]) << 8U) |
                                              ram->bytes[off + 1U]);
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t off = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 8U);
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
            ram->bytes[off] = static_cast<std::uint8_t>(v >> 24U);
            ram->bytes[off + 1U] = static_cast<std::uint8_t>(v >> 16U);
            ram->bytes[off + 2U] = static_cast<std::uint8_t>(v >> 8U);
            ram->bytes[off + 3U] = static_cast<std::uint8_t>(v);
        };

        constexpr std::uint32_t kTarget = 0x00104000U;
        constexpr std::uint32_t kAttacker = 0x00104200U;
        constexpr std::uint32_t kDeadTarget = 0x00104400U;

        // 1. reset_combat_actor_fields & init_combat_system.
        init_combat_system_in_work_ram(*ram);
        if (!reset_combat_actor_fields_in_work_ram(*ram, kTarget) ||
            !reset_combat_actor_fields_in_work_ram(*ram, kAttacker) ||
            r16(kTarget + 0x5CU) != 0xFFFFU || r8(kTarget + 0x5AU) != 0xFFU ||
            r8(kTarget + 0x69U) != 0xFFU ||
            r16(kCombatPool0BaseAddress + kCombatPoolCursorOffset) != 0x0300U ||
            r32(kSpatialDensityDecayCursorAddress) != kSpatialDensityGridBaseAddress) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Synthetic P1 compatibility matrix (6x20), target/attack descriptors, mult table & synthetic P2 atan2.
        std::vector<std::uint8_t> aq_p1(kCombatDamageCompatibilityMatrixOffset + 0x400U, 0xFFU);
        // Set class 2 vs attack_type 1 == 0x00 (armored immunity, matching P1 ROM).
        aq_p1[kCombatDamageCompatibilityMatrixOffset + 2U * 20U + 1U] = 0x00U;
        const auto rw16 = [&](std::size_t off, std::uint16_t v) {
            aq_p1[off] = static_cast<std::uint8_t>(v >> 8U);
            aq_p1[off + 1U] = static_cast<std::uint8_t>(v);
        };
        const std::size_t kTgtDesc = kCombatDamageCompatibilityMatrixOffset + 0x100U;
        const std::size_t kAtkBox = kCombatDamageCompatibilityMatrixOffset + 0x140U;
        const std::size_t kMultTbl = kCombatDamageCompatibilityMatrixOffset + 0x180U;
        const std::size_t kTrapAtkBox = kCombatDamageCompatibilityMatrixOffset + 0x1C0U;

        aq_p1[kTgtDesc] = 2U;     // armor class 2
        aq_p1[kTgtDesc + 1U] = 2U; // list 1
        rw16(kTgtDesc + 2U, 0U);
        rw16(kTgtDesc + 4U, 0U);
        rw16(kTgtDesc + 6U, 32U);
        rw16(kTgtDesc + 8U, 32U);
        rw16(kTgtDesc + 10U, 0x8000U);

        rw16(kAtkBox + 0U, 0U);
        rw16(kAtkBox + 2U, 0U);
        rw16(kAtkBox + 4U, 32U);
        rw16(kAtkBox + 6U, 32U);
        rw16(kAtkBox + 8U, 6U); // attack type 6 (compatible with class 2)
        rw16(kAtkBox + 10U, 1U); // sub: list 1
        rw16(kAtkBox + 12U, 10U); // base damage 10
        rw16(kAtkBox + 14U, 0xFFFFU);

        rw16(kMultTbl + 6U * 2U, 0x0200U); // 2.0x multiplier for attack_type 6
        rw16(kMultTbl + 1U * 2U, 0x0100U);

        rw16(kTrapAtkBox + 0U, 0U);
        rw16(kTrapAtkBox + 2U, 0U);
        rw16(kTrapAtkBox + 4U, 32U);
        rw16(kTrapAtkBox + 6U, 32U);
        rw16(kTrapAtkBox + 8U, 6U);
        rw16(kTrapAtkBox + 10U, 2U); // invalid list_id >= 2 -> trap
        rw16(kTrapAtkBox + 12U, 1U);
        rw16(kTrapAtkBox + 14U, 0xFFFFU);

        std::vector<std::uint8_t> synth_p2(kP2Atan2TablesSize, 0U);
        // Set atan_tbl[0] = 0x20 so p2_atan2_byte returns valid angle byte without reading disk ROM.
        synth_p2[256U] = 0x20U;

        // Setup active target in write pool (Pool 0 because toggle starts at 0) and tick to promote Pool 0 -> read.
        w32(kTarget, 0x00080000U);
        w16(kTarget + 0x3CU, 0x00A0U);
        w16(kTarget + 0x40U, 0x0140U);
        w16(kTarget + 0x4EU, 20U); // HP 20, base 10 * 2.0 = 20 -> lethal kill!
        w32(kTarget + 0x50U, static_cast<std::uint32_t>(kTgtDesc));
        w32(kTarget + 0x54U, static_cast<std::uint32_t>(kMultTbl));
        w8(kTarget + 0x5AU, 0U);

        w16(kAttacker + 0x3CU, 0x00A0U);
        w16(kAttacker + 0x40U, 0x0140U);
        w16(kAttacker + 0x44U, 0x00B0U); // prev x > target x -> dir bit 7 set
        w16(kAttacker + 0x48U, 0x0150U); // prev y > target y -> dir bit 6 set
        w8(kAttacker + 0x5BU, 0x02U);    // attacker owner bits 2 -> target +0x5B bits 2..3 = 0x08

        w16(kSpatialDensityGridBaseAddress, 0x0200U);
        request_combat_smart_bomb_in_work_ram(*ram);
        request_combat_freeze_in_work_ram(*ram);

        const auto reg = register_combat_actor_hurtboxes_in_work_ram(*ram, aq_p1, kTarget);
        const auto tick1 = tick_combat_system_frame_in_work_ram(*ram);
        if (!reg.valid || !tick1.valid ||
            tick1.cleared_write_pool != kCombatPool1BaseAddress ||
            tick1.pruned_read_pool != kCombatPool0BaseAddress ||
            tick1.next_density_cursor != kSpatialDensityGridBaseAddress + 32U ||
            r16(kSpatialDensityGridBaseAddress) != 0x0100U ||
            r8(kCombatSmartBombActiveFlagAddress) != 0xFFU ||
            r8(kCombatFreezeActiveFlagAddress) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Clear smart-bomb flag before attack so target stays alive until attack hits.
        w8(kCombatSmartBombActiveFlagAddress, 0U);

        // 3. Spatial bitmask test & dispatch_combat_actor_attack (list-1 kill + multiplier + density splat + score).
        if (!test_combat_box_against_spatial_bitmask_in_work_ram(
                *ram, kAttacker, 0, 0, 32, 32, kCombatPool0BaseAddress + kCombatPoolMask1Offset) ||
            test_combat_box_against_spatial_bitmask_in_work_ram(
                *ram, kAttacker, 160, 0, 32, 32, kCombatPool0BaseAddress + kCombatPoolMask1Offset)) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kCombatDebugDipByte0Address, 0x20U); // enable attack debug corner overlay (style 0)
        const auto disp = dispatch_combat_actor_attack_in_work_ram(
            *ram, aq_p1, synth_p2, kAttacker, static_cast<std::uint32_t>(kAtkBox));
        if (!disp.valid || disp.trapped || disp.clipped_out ||
            disp.max_hit_class_d0 != 2U || disp.max_hp_target_a0 != kTarget ||
            disp.hits_count != 1U || disp.kills_count != 1U || disp.density_splats != 1U ||
            !disp.debug_corner_plan ||
            disp.debug_corner_plan->calls[0].metasprite_a0 != kCombatDebugCornerMeta0Address ||
            disp.score_handoffs.size() != 1U ||
            disp.score_handoffs[0].callee != kCombatScoreAwardCallee ||
            disp.score_handoffs[0].score_entry_a0 != kCombatScoreAwardTableBaseAddress + 6U * 2U ||
            r16(kTarget + 0x4EU) != 0U || (r8(kTarget + 0x14U) & 0x80U) == 0U ||
            r8(kTarget + 0x58U) != 6U || (r8(kTarget + 0x5AU) & 0x06U) != 0x06U ||
            (r8(kTarget + 0x59U) & 0xC0U) != 0xC0U ||
            (r8(kTarget + 0x5BU) & 0x0CU) != 0x08U ||
            sample_spatial_density_grid_in_work_ram(*ram, 0x00A0U, 0x0140U) == 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Armored immunity (class 2 vs attack_type 1 == 0x00), list >= 2 trap, and tick pruning of dead slots.
        rw16(kAtkBox + 8U, 1U);
        w8(kTarget + 0x14U, 0U);
        w16(kTarget + 0x4EU, 15U);
        const auto disp_immune = dispatch_combat_actor_attack_in_work_ram(
            *ram, aq_p1, synth_p2, kAttacker, static_cast<std::uint32_t>(kAtkBox));
        if (!disp_immune.valid || disp_immune.hits_count != 0U || r16(kTarget + 0x4EU) != 15U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto disp_trap = dispatch_combat_actor_attack_in_work_ram(
            *ram, aq_p1, synth_p2, kAttacker, static_cast<std::uint32_t>(kTrapAtkBox));
        if (!disp_trap.valid || !disp_trap.trapped) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Prune dead slot and mismatched registry slot on Pool 0 during tick.
        w32(kDeadTarget, 0x00080000U);
        w16(kDeadTarget + 0x3CU, 0x00A0U);
        w16(kDeadTarget + 0x40U, 0x0140U);
        w32(kDeadTarget + 0x50U, static_cast<std::uint32_t>(kTgtDesc));
        if (!register_combat_actor_hurtboxes_in_work_ram(*ram, aq_p1, kDeadTarget).valid ||
            !register_interaction_registry_actor_in_work_ram(*ram, kDeadTarget, 0x00081234U).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        w32(kDeadTarget, kObjectDeadHandlerAddress); // now dead
        w8(kDeadTarget + 0x69U, 0xFFU);            // registry mismatch
        const auto tick_prune = tick_combat_system_frame_in_work_ram(*ram);
        if (!tick_prune.valid || tick_prune.read_pool_pruned_slots != 1U ||
            tick_prune.registry_pruned_slots != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
