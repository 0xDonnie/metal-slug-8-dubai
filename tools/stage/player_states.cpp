#include "support.h"

int stage_player_states() {
    // Test player death state machine, drowning, blink-out, offscreen, and despawn (Slice F)
    {
        std::vector<std::uint8_t> synth_p1(0x096000U, 0U);
        const auto put_p1_16 = [&](std::size_t off, std::uint16_t value) {
            synth_p1[off] = static_cast<std::uint8_t>(value >> 8U);
            synth_p1[off + 1U] = static_cast<std::uint8_t>(value);
        };
        const auto put_p1_32 = [&](std::size_t off, std::uint32_t value) {
            synth_p1[off] = static_cast<std::uint8_t>(value >> 24U);
            synth_p1[off + 1U] = static_cast<std::uint8_t>(value >> 16U);
            synth_p1[off + 2U] = static_cast<std::uint8_t>(value >> 8U);
            synth_p1[off + 3U] = static_cast<std::uint8_t>(value);
        };
        put_p1_16(0x094290U, 0x1123U); put_p1_16(0x094292U, 0x1087U);
        put_p1_16(0x090E54U, 0x0010U); put_p1_16(0x090E5CU, 0x0020U);
        put_p1_16(0x090E64U, 0x0030U); put_p1_16(0x090E6CU, 0x0040U);
        put_p1_16(0x090E84U, 0x0050U);
        put_p1_32(0x092154U, 0x002ED000U); // fat death
        put_p1_32(0x091494U, 0x002ED010U); // collapse
        put_p1_32(0x091414U, 0x002ED020U); // burn
        put_p1_32(0x091454U, 0x002ED030U); // vaporize grounded
        put_p1_32(0x0914D4U, 0x002ED040U); // vaporize airborne
        put_p1_32(0x0913D4U, 0x002ED050U); // dissolve
        put_p1_32(0x091354U, 0x002ED060U); // water
        put_p1_32(0x091314U, 0x002ED070U); // generic grounded
        put_p1_32(0x091394U, 0x002ED080U); // generic airborne

        std::vector<std::uint8_t> synth_p2(0x100100U, 0U);
        synth_p2[0x100020U] = 0x00U; synth_p2[0x100021U] = 0x04U; // hold
        synth_p2[0x100030U] = 0x00U; synth_p2[0x100031U] = 0x01U; synth_p2[0x100032U] = 0x28U; // carry
        PlayerAnimationVmState vm_hold{}; vm_hold.track.script_address = 0x00200020U; vm_hold.track.speed = 0x0100U;
        PlayerAnimationVmState vm_done{}; vm_done.track.script_address = 0x00200030U; vm_done.track.speed = 0x0100U;

        // Dispatch (0x094298)
        const auto d_fat = dispatch_player_death_entry(synth_p1, 0xFFU, 0x12U, 0U, 2U, 8U);
        const auto d_big = dispatch_player_death_entry(synth_p1, 0x80U, 0x05U, 1U, 0U, 20U);
        const auto d_vap = dispatch_player_death_entry(synth_p1, 0x00U, 0x01U, 0U, 0U, 2U);
        const auto d_dsb = dispatch_player_death_entry(synth_p1, 0x00U, 0x01U, 0U, 0U, 7U);
        const auto d_brn = dispatch_player_death_entry(synth_p1, 0x00U, 0x01U, 0U, 0U, 8U);
        const auto d_dsa = dispatch_player_death_entry(synth_p1, 0x00U, 0x01U, 0U, 0U, 16U);
        const auto d_col = dispatch_player_death_entry(synth_p1, 0x00U, 0x01U, 0U, 0U, 18U);
        const auto d_def = dispatch_player_death_entry(synth_p1, 0x00U, 0x01U, 0U, 0U, 3U);
        if (!d_fat || d_fat->sound_id != 0x1123U || d_fat->flags_98 != 0x7FU || d_fat->field_12 != 0x12U ||
            d_fat->field_64 != 0xE0ECU || d_fat->target_address != kPlayerFatDeathEntryHandler ||
            !d_big || d_big->sound_id != 0x1087U || d_big->target_address != kPlayerGenericDeathEntryHandler ||
            !d_vap || d_vap->target_address != kPlayerVaporizeDeathEntryHandler ||
            !d_dsb || d_dsb->target_address != kPlayerDissolveDeathBEntryHandler ||
            !d_brn || d_brn->target_address != kPlayerBurnDeathEntryHandler ||
            !d_dsa || d_dsa->target_address != kPlayerDissolveDeathAEntryHandler ||
            !d_col || d_col->target_address != kPlayerCollapseDeathEntryHandler ||
            !d_def || d_def->target_address != kPlayerGenericDeathEntryHandler ||
            dispatch_player_death_entry(synth_p1, 0U, 0U, 4U, 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Fat death & collapse death
        const auto fat_e = enter_player_fat_death(synth_p1, 0U);
        const auto fat_h = step_player_fat_death_frame(synth_p2, 0x00200000U, 0xFFE00000U, vm_hold);
        const auto fat_d = step_player_fat_death_frame(synth_p2, 0U, 0U, vm_done);
        if (!fat_e || fat_e->track.script_address != 0x002ED000U || fat_e->handler != kPlayerFatDeathTickHandler ||
            !fat_h || fat_h->field_30 != 0x001F0000U || fat_h->field_34 != 0xFFE10000U ||
            fat_h->next_target != kPlayerDeathOffscreenCheckHandler ||
            !fat_d || fat_d->next_target != kPlayerDeathDespawnTransitionAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto col_air = enter_player_collapse_death(synth_p1, 0x00U, 0U, 0U, 0U);
        const auto col_gnd = enter_player_collapse_death(synth_p1, 0x41U, 0x80U, 0U, 0U);
        const auto col_th  = step_player_collapse_death_frame(synth_p2, vm_hold);
        const auto col_td  = step_player_collapse_death_frame(synth_p2, vm_done);
        if (!col_air || !col_air->calls_08bf88 || col_air->target_address != kPlayerGenericDeathEntryHandler || col_air->track ||
            !col_gnd || col_gnd->flags_13 != 0x40U || col_gnd->target_address != kPlayerCollapseDeathTickHandler ||
            col_gnd->track->script_address != 0x002ED010U ||
            !col_th || col_th->next_handler != kPlayerCollapseDeathTickHandler ||
            !col_td || col_td->next_handler != kPlayerDeathBlinkEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Burn, vaporize, dissolve
        const auto br_p = enter_player_burn_death(synth_p1, 0x09U, 0x02U, 0x00U, 0U, 0U);
        const auto br_n = enter_player_burn_death(synth_p1, 0x09U, 0x03U, 0x80U, 0U, 0U);
        const auto bt_a = step_player_burn_death_frame(synth_p2, 0x00040000U, 0x00000000U, 0xFFU, 0x00U, vm_hold);
        const auto bt_g = step_player_burn_death_frame(synth_p2, 0U, 0U, 0xFFU, 0x40U, vm_done);
        if (!br_p || br_p->palette_indices != std::array<std::uint16_t, 3>{0x0010U, 0x0020U, 0x0051U} ||
            br_p->flags_13 != 0x03U || br_p->field_30 != 0x00020000U || br_p->field_34 != 0x000A9000U ||
            !br_n || br_n->flags_13 != 0x01U || br_n->field_30 != 0xFFFE0000U ||
            !bt_a || bt_a->field_30 != 0x0003F000U || bt_a->field_34 != 0xFFFFA800U ||
            bt_a->field_76 != 0xFFU || bt_a->next_handler != kPlayerBurnDeathTickHandler ||
            !bt_g || bt_g->field_76 != 0U || bt_g->next_handler != kPlayerDeathBlinkEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto vap_g = enter_player_vaporize_death(synth_p1, 0x40U, 0U, 0x1111U, 0x2222U, 0U, 0U);
        const auto vap_a = enter_player_vaporize_death(synth_p1, 0x01U, 0xFFU, 0x1111U, 0x2222U, 0U, 0U);
        const auto dis_a = enter_player_dissolve_death(synth_p1, kPlayerDissolveDeathAEntryHandler, 0x05U, 0U, 0U);
        const auto dis_b = enter_player_dissolve_death(synth_p1, kPlayerDissolveDeathBEntryHandler, 0x05U, 0U, 0U);
        if (!vap_g || vap_g->field_30 != 0U || vap_g->selected_table != 0x091454U || vap_g->flags_13 != 0x41U ||
            !vap_a || vap_a->field_30 != 0x1111U || vap_a->selected_table != 0x0914D4U || vap_a->flags_13 != 0x00U ||
            !dis_a || dis_a->palette_indices != std::array<std::uint16_t, 2>{0x0050U, 0x0030U} || dis_a->field_7e != 0x0080U ||
            !dis_b || dis_b->palette_indices != std::array<std::uint16_t, 2>{0x0030U, 0x0030U} ||
            enter_player_dissolve_death(synth_p1, 0x094510U, 0U, 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Water, pitfall, generic death + blink, offscreen, despawn wait
        const auto wt_e = enter_player_water_death(synth_p1, 0U, 0U);
        const auto wt_f = step_player_water_death_frame(synth_p2, 0x00100000U, 0U, 0x00800000U, 5U, true, 0x00C80000U, 0x00U, vm_hold);
        const auto wt_r = step_player_water_death_frame(synth_p2, 0U, 0U, 0U, 0U, true, 0U, 0x40U, vm_hold);
        if (!wt_e || wt_e->palette_index != 0x0040U || wt_e->field_7e != 0x001EU ||
            !wt_f || wt_f->field_30 != 0x000F0000U || wt_f->field_7e != 4U || !wt_f->water_probe_called ||
            wt_f->field_34 != 0x00080000U || wt_f->next_target != kPlayerDeathOffscreenCheckHandler ||
            !wt_r || wt_r->water_probe_called || wt_r->field_34 != 0xFFFF8000U || wt_r->next_target != kObjectDestroyHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto pf_w = enter_player_pitfall_or_generic_death(synth_p1, kPlayerPitfallDeathEntryHandler, 0x81U, 0x04U, 0x40U, 0U, 0x00B0U, true, 5U, 0U, 0U, 0U);
        const auto pf_g = enter_player_pitfall_or_generic_death(synth_p1, kPlayerPitfallDeathEntryHandler, 0x81U, 0x04U, 0x40U, 0U, 0x0090U, false, 5U, 0U, 0U, 0U);
        const auto gn_l = enter_player_pitfall_or_generic_death(synth_p1, kPlayerGenericDeathLaunchAddress, 0x00U, 0x00U, 0x41U, 0x00U, 0U, false, 0U, 0U, 0U, 0U);
        if (!pf_w || !pf_w->is_pitfall_entry || pf_w->field_59 != 0xFFU || pf_w->target_address != kPlayerWaterDeathEntryHandler ||
            !pf_g || pf_g->field_59 != 0x00U || *pf_g->selected_table != 0x091314U || pf_g->flags_13 != 0x01U ||
            pf_g->field_30 != 0x00020000U || pf_g->target_address != kPlayerGenericDeathTickHandler ||
            !gn_l || gn_l->track || gn_l->flags_13 != 0x01U || gn_l->field_30 != 0x00020000U) {
            return stage_failure(__FILE__, __LINE__);
        }
        auto vm_gt = vm_done; vm_gt.track.accumulator = 0x0020U;
        const auto gt_a = step_player_generic_death_frame(synth_p2, 0x00U, 0x00200000U, 0x00000000U, 0x1234U, 0x0020U, 0xFFU, 0x40U, vm_gt);
        const auto gt_g = step_player_generic_death_frame(synth_p2, 0x40U, 0x1111U, 0x2222U, 0x9999U, 0x0100U, 0U, 0x00U, vm_hold);
        if (!gt_a || gt_a->grounded_branch || gt_a->field_34 != 0xFFFF5000U || gt_a->field_30 != 0U ||
            gt_a->field_7e != 0x0100U || gt_a->field_76 != 0U || gt_a->next_handler != kPlayerDeathBlinkEntryHandler ||
            gt_a->vm.state.track.speed != 0x00F2U ||
            !gt_g || !gt_g->grounded_branch || gt_g->field_60 != 0U || gt_g->vm.state.track.speed != 0x0100U) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto blk_e = enter_player_death_blink();
        const auto blk_odd = step_player_death_blink_frame(synth_p2, 0x02U, 0x00010000U, vm_hold);
        const auto blk_evn = step_player_death_blink_frame(synth_p2, 0x01U, 0x00010000U, vm_hold);
        const auto blk_und = step_player_death_blink_frame(synth_p2, 0x00U, 0x00010000U, vm_hold);
        if (blk_e.field_7e_byte != 0x1EU || blk_e.handler != kPlayerDeathBlinkTickHandler ||
            !blk_odd || blk_odd->underflowed || blk_odd->field_7e_byte != 1U || !blk_odd->stepped_vm ||
            blk_odd->field_34 != 0x0000B000U ||
            !blk_evn || blk_evn->field_7e_byte != 0U || blk_evn->stepped_vm ||
            !blk_und || !blk_und->underflowed || blk_und->next_target != kPlayerDeathDespawnTransitionAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto off_in  = check_player_death_offscreen(0x013FU, 0x00C0U, kPlayerGenericDeathTickHandler);
        const auto off_x   = check_player_death_offscreen(0x0140U, 0x0100U, kPlayerGenericDeathTickHandler);
        const auto off_y   = check_player_death_offscreen(0x0050U, 0x00BFU, kPlayerGenericDeathTickHandler);
        const auto wait_0  = step_player_death_despawn_wait(0U);
        const auto wait_1  = step_player_death_despawn_wait(1U);
        if (off_in.offscreen || off_in.next_handler != kPlayerGenericDeathTickHandler ||
            !off_x.offscreen || off_x.next_handler != kPlayerDeathDespawnWaitHandler || !off_x.falls_into_despawn_wait ||
            !off_y.offscreen || !wait_0.destroys_object || wait_0.target_address != kObjectDestroyHandler ||
            wait_1.destroys_object || wait_1.target_address != kPlayerDeathDespawnWaitHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test vehicle ride/exit/eject-arc/leap-exit/drop-exit & hit-sound/HMG/laser spawners (Slice G)
    {
        std::vector<std::uint8_t> synth_p1(0x096000U, 0U);
        const auto put_p1_16 = [&](std::size_t off, std::uint16_t value) {
            synth_p1[off] = static_cast<std::uint8_t>(value >> 8U);
            synth_p1[off + 1U] = static_cast<std::uint8_t>(value);
        };
        const auto put_p1_32 = [&](std::size_t off, std::uint32_t value) {
            synth_p1[off] = static_cast<std::uint8_t>(value >> 24U);
            synth_p1[off + 1U] = static_cast<std::uint8_t>(value >> 16U);
            synth_p1[off + 2U] = static_cast<std::uint8_t>(value >> 8U);
            synth_p1[off + 3U] = static_cast<std::uint8_t>(value);
        };
        put_p1_32(0x091FF4U, 0x002EE000U); // eject arc direct anim
        put_p1_32(0x091694U, 0x002EE010U); // leap exit anim
        // Laser muzzle tables at 0x095A9A..0x095B19 (8 entries x 4 bytes per table)
        for (std::size_t i = 0U; i < 8U; ++i) {
            put_p1_16(kPlayerLaserMuzzleCrouchTable + i * 4U, static_cast<std::uint16_t>(29U + i));
            put_p1_16(kPlayerLaserMuzzleCrouchTable + i * 4U + 2U, static_cast<std::uint16_t>(19U + i));
            put_p1_16(kPlayerLaserMuzzleUpTable + i * 4U, static_cast<std::uint16_t>(static_cast<std::int16_t>(-1 - static_cast<int>(i))));
            put_p1_16(kPlayerLaserMuzzleUpTable + i * 4U + 2U, static_cast<std::uint16_t>(49U + i));
            put_p1_16(kPlayerLaserMuzzleDownTable + i * 4U, static_cast<std::uint16_t>(static_cast<std::int16_t>(-6 + static_cast<int>(i))));
            put_p1_16(kPlayerLaserMuzzleDownTable + i * 4U + 2U, static_cast<std::uint16_t>(static_cast<std::int16_t>(-20)));
            put_p1_16(kPlayerLaserMuzzleStraightTable + i * 4U, static_cast<std::uint16_t>(27U - i));
            put_p1_16(kPlayerLaserMuzzleStraightTable + i * 4U + 2U, static_cast<std::uint16_t>(5U + i));
        }

        std::vector<std::uint8_t> synth_p2(0x100100U, 0U);
        synth_p2[0x100020U] = 0x00U; synth_p2[0x100021U] = 0x04U; // hold
        synth_p2[0x100030U] = 0x00U; synth_p2[0x100031U] = 0x01U; synth_p2[0x100032U] = 0x28U; // carry
        PlayerAnimationVmState vm_hold{}; vm_hold.track.script_address = 0x00200020U; vm_hold.track.speed = 0x0100U;
        PlayerAnimationVmState vm_done{}; vm_done.track.script_address = 0x00200030U; vm_done.track.speed = 0x0100U;

        // Vehicle ride entry & tick
        const auto vr_en = enter_player_vehicle_ride(0x41U);
        if (vr_en.field_9c != 0U || vr_en.field_79 != 0xFFU || vr_en.field_78 != 0xFFU ||
            vr_en.flags_13 != 0x40U || vr_en.field_50 != 0U ||
            vr_en.upper_reset.field_7a != kPlayerUpperResetHandler ||
            vr_en.handler != kPlayerVehicleRideTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto vr_nc = step_player_vehicle_ride_frame(1U, 0x40U, 0x20U, false, 0U);
        const auto vr_ej = step_player_vehicle_ride_frame(1U, 0x00U, 0xA0U, true, 4U);
        const auto vr_ng = step_player_vehicle_ride_frame(1U, 0x00U, 0xA0U, true, 0U);
        const auto vr_lp = step_player_vehicle_ride_frame(1U, 0x40U, 0xA0U, true, 0U);
        if (!vr_nc.calls_0d3e60 || vr_nc.calls_0d4320 || vr_nc.flags_98 != 0xA0U || vr_nc.target_address != kPlayerOuterPostFrameHandler ||
            !vr_ej.calls_0d4320 || vr_ej.flags_98 != 0x20U || vr_ej.target_address != kPlayerVehicleEjectArcEntryHandler ||
            vr_ng.flags_98 != 0xA0U || vr_ng.target_address != kPlayerOuterPostFrameHandler ||
            vr_lp.flags_98 != 0x20U || !vr_lp.slot_mask_word_address ||
            *vr_lp.slot_mask_word_address != player_slot_mask_address(1U) + 4U ||
            vr_lp.slot_mask_or_value != 0x000CU || vr_lp.target_address != kPlayerVehicleLeapExitEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Vehicle exit dispatch (modes 0..5 + default)
        const auto ex_0c = dispatch_player_vehicle_exit(0x40U, 0x01U, 0x80U, 0x05U, 0U, 0x12U, true);
        const auto ex_0d = dispatch_player_vehicle_exit(0x40U, 0x01U, 0x80U, 0x05U, 0U, 0x12U, false);
        const auto ex_1  = dispatch_player_vehicle_exit(0x40U, 0x00U, 0x80U, 0x00U, 1U, 0U, false);
        const auto ex_2  = dispatch_player_vehicle_exit(0x40U, 0x00U, 0x80U, 0x00U, 2U, 0U, false);
        const auto ex_3  = dispatch_player_vehicle_exit(0x40U, 0x00U, 0x80U, 0x00U, 3U, 0U, false);
        const auto ex_4  = dispatch_player_vehicle_exit(0x40U, 0x00U, 0x80U, 0x00U, 4U, 0U, false);
        const auto ex_5  = dispatch_player_vehicle_exit(0x40U, 0x00U, 0x80U, 0x00U, 5U, 0U, false);
        const auto ex_d  = dispatch_player_vehicle_exit(0x40U, 0x00U, 0x80U, 0x00U, 9U, 0U, false);
        if (!ex_0c.calls_0d3ebc || !ex_0c.calls_08f14c || ex_0c.flags_98 != 0U ||
            ex_0c.target_address != kPlayerVehicleLeapExitEntryHandler ||
            ex_0d.field_58 != 0x12U || ex_0d.flags_14 != 0x81U || ex_0d.target_address != kPlayerDeathEntryHandler ||
            ex_1.calls_08f14c || ex_1.target_address != kPlayerVehicleLeapExitEntryHandler ||
            ex_2.target_address != kPlayerVehicleDropExitEntryHandler ||
            ex_3.target_address != kPlayerIdleEntryHandler || ex_3.flags_13 != 0x40U ||
            ex_4.target_address != kPlayerVehicleEjectArcEntryHandler ||
            ex_5.flags_13 != 0x41U || ex_5.target_address != kPlayerIdleEntryHandler ||
            ex_d.target_address != kPlayerVehicleLeapExitEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Eject arc entry, tick, finish + leap exit + drop exit
        const auto ej_en = enter_player_vehicle_eject_arc(synth_p1, 0x04U, 0U);
        if (!ej_en || ej_en->field_64 != 0x87F4U || ej_en->field_1e != 0x87F4U ||
            ej_en->palette_slot_arg != 0x04U || ej_en->palette_id_arg != 0x000DU ||
            ej_en->track.script_address != 0x002EE000U || ej_en->field_30 != 0U ||
            ej_en->field_34 != 0x000C0000U || ej_en->field_7e_long != 0x00100000U ||
            ej_en->handler != kPlayerVehicleEjectArcTickHandler ||
            enter_player_vehicle_eject_arc(std::span<const std::uint8_t>(synth_p1).first(0x090000U), 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto ej_mid = step_player_vehicle_eject_arc_frame(
            synth_p2, 0x000C0000U, 0x00100000U, 0x00U, 0x0010U, kPlayerVehicleEjectArcTickHandler, vm_hold);
        const auto ej_apx = step_player_vehicle_eject_arc_frame(
            synth_p2, 0xFFFA0000U, 0xFFE80000U, 0x00U, 0x0000U, kPlayerVehicleEjectArcTickHandler, vm_hold);
        const auto ej_gnd = step_player_vehicle_eject_arc_frame(
            synth_p2, 0x00010000U, 0x00000000U, 0x40U, 0x0001U, kPlayerVehicleEjectArcTickHandler, vm_done);
        if (!ej_mid || !ej_mid->calls_0d3dd8 || !ej_mid->runs_airborne_collision ||
            ej_mid->field_7e_long != 0x000D8000U || ej_mid->field_34 != 0x000C1800U ||
            ej_mid->next_handler != kPlayerVehicleEjectArcTickHandler || ej_mid->timer_82 != 0x0016U ||
            ej_mid->post_frame_target != kPlayerOuterPostFrameHandler ||
            !ej_apx || ej_apx->next_handler != kPlayerVehicleEjectArcFinishHandler || ej_apx->timer_82 != 0x0006U ||
            !ej_gnd || ej_gnd->next_handler != kPlayerVehicleEjectArcFinishHandler || ej_gnd->timer_82 != 0x0007U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto fn_nc = finish_player_vehicle_eject_arc(0x0012U, false);
        const auto fn_cy = finish_player_vehicle_eject_arc(0x0012U, true);
        if (fn_nc.alloc_handler_arg != kPlayerVehicleEjectSpawnHandler || fn_nc.alloc_type_arg != 0x001DU ||
            fn_nc.timer_82_written || fn_nc.timer_82 != 0x0012U || fn_nc.target_address != kPlayerRunningFallHandler ||
            !fn_cy.timer_82_written || fn_cy.timer_82 != 0x005AU || fn_cy.target_address != kPlayerVehicleEjectArcFinishContinue) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto lp_en = enter_player_vehicle_leap_exit(synth_p1, 0U, 0U);
        const auto lp_tc = step_player_vehicle_leap_exit_frame(0U, 0x0001U, true);
        const auto lp_tn = step_player_vehicle_leap_exit_frame(0U, 0x0000U, false);
        const auto dr_en = enter_player_vehicle_drop_exit();
        if (!lp_en || lp_en->track.script_address != 0x002EE010U || lp_en->field_30 != 0U ||
            lp_en->field_34 != 0x000B7000U || lp_en->handler != kPlayerVehicleLeapExitTickHandler ||
            !lp_tc.slot_mask_word_address || *lp_tc.slot_mask_word_address != player_slot_mask_address(0U) + 4U ||
            lp_tc.slot_mask_or_value != 0x000CU || !lp_tc.calls_0d3dd8 || lp_tc.timer_82 != 0x001FU ||
            lp_tc.target_address != kPlayerJumpTickHandler ||
            lp_tn.slot_mask_word_address || lp_tn.timer_82 != 0x001EU ||
            dr_en.field_30 != 0U || dr_en.field_34 != 0x00020000U || dr_en.target_address != kPlayerRunningFallHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Upper hit sound dispatch (0x0958DA)
        if (!dispatch_player_upper_hit_sound(0U, 2U).preserves_field_3c_40 ||
            dispatch_player_upper_hit_sound(0U, 2U).sound_id ||
            *dispatch_player_upper_hit_sound(5U, 2U).sound_id != 0x10FBU ||
            *dispatch_player_upper_hit_sound(5U, 1U).sound_id != 0x10F9U ||
            *dispatch_player_upper_hit_sound(4U, 0U).sound_id != 0x1069U ||
            dispatch_player_upper_hit_sound(3U, 2U).sound_id) {
            return stage_failure(__FILE__, __LINE__);
        }

        // HMG jitter & shot spawn (0x095940..0x095A99)
        if (compute_player_hmg_angle_jitter(0U) != -2 ||
            compute_player_hmg_angle_jitter(1U) != 0 ||
            compute_player_hmg_angle_jitter(2U) != 2 ||
            compute_player_hmg_angle_jitter(3U) != -2 ||
            plan_player_hmg_shot_spawn(0x095956U, 0U, 0U, 0U, 0U, 0U, 0, 0, true, 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::array<std::uint32_t, 20> hmg_entries{
            0x095954U, 0x09595CU, 0x095968U, 0x095970U, 0x095978U,
            0x095980U, 0x095988U, 0x095990U, 0x095998U, 0x0959A0U,
            0x0959A8U, 0x0959B0U, 0x0959B8U, 0x0959C0U, 0x0959C8U,
            0x0959D0U, 0x0959D8U, 0x0959E0U, 0x0959E8U, 0x0959F0U};
        for (const auto addr : hmg_entries) {
            if (!plan_player_hmg_shot_spawn(addr, 0U, 0U, 0U, 0U, 1U, 0, 0, true, 0U, 0U)) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        const auto h_no = plan_player_hmg_shot_spawn(0x0959A8U, 1U, 0x01U, 0x07U, 0x00U, 0U, 10, 20, false, 0x00040000U, 0x00080000U);
        const auto h_fl = plan_player_hmg_shot_spawn(0x0959A8U, 1U, 0x01U, 0x07U, 0x00U, 0U, 10, 20, true, 0x00040000U, 0x00080000U);
        const auto h_sp = plan_player_hmg_shot_spawn(0x0959A0U, 0U, 0x00U, 0x03U, 0x02U, 1U, 10, 20, true, 0x00050000U, 0x00080000U);
        const auto h_up = plan_player_hmg_shot_spawn(0x095954U, 0U, 0x00U, 0x03U, 0x02U, 1U, 10, 20, true, 0x00050000U, 0xFFF80000U);
        const auto h_cr = plan_player_hmg_shot_spawn(0x0959A0U, 0U, 0x00U, 0x03U, 0xFFU, 1U, 10, 20, true, 0x00050000U, 0x00080000U);
        if (!h_no || h_no->spawned || h_no->initial_angle_word != 0xFFFEU || h_no->shot_counter_93 != 0U ||
            !h_fl || !h_fl->spawned || h_fl->shot_counter_93 != 1U || h_fl->bullet_angle_6c != 0x82U ||
            h_fl->polar_angle_arg != 0xFF82U || h_fl->offset_x_d2 != 14 || h_fl->offset_y_d3 != 30 ||
            !h_sp || h_sp->offset_x_d2 != 15 || h_sp->offset_y_d3 != 34 || h_sp->tail_target != kPlayerProjectilePlaceTail ||
            !h_up || h_up->bullet_angle_6c != 0xC0U || h_up->offset_x_d2 != 15 || h_up->offset_y_d3 != 14 ||
            !h_cr || h_cr->offset_x_d2 != 5 || h_cr->offset_y_d3 != 28) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Laser shot spawn (0x095B1A..0x095BAF + tables 0x095A9A..0x095B19)
        const auto ls_cr = plan_player_laser_shot_spawn(synth_p1, 0U, 1U, 0xFFU, 0x01U, 10, 20);
        const auto ls_st = plan_player_laser_shot_spawn(synth_p1, 1U, 1U, 0x02U, 0x00U, 10, 20);
        const auto ls_up = plan_player_laser_shot_spawn(synth_p1, 2U, 0U, 0x02U, 0x01U, 10, 20);
        const auto ls_dn = plan_player_laser_shot_spawn(synth_p1, 3U, 0U, 0x02U, 0xFFU, 10, 20);
        if (!ls_cr || !ls_cr->consumes_ammo || ls_cr->ammo_weapon_arg != 4U ||
            ls_cr->setup_00850a_dir != 0 || ls_cr->out_field_90 != 0U ||
            ls_cr->selected_table != kPlayerLaserMuzzleCrouchTable ||
            ls_cr->offset_x_d0 != 29 || ls_cr->offset_y_d1 != 19 ||
            !ls_st || ls_st->consumes_ammo || ls_st->selected_table != kPlayerLaserMuzzleStraightTable ||
            ls_st->offset_x_d0 != 36 || ls_st->offset_y_d1 != 26 ||
            !ls_up || !ls_up->consumes_ammo || ls_up->selected_table != kPlayerLaserMuzzleUpTable ||
            ls_up->offset_x_d0 != 7 || ls_up->offset_y_d1 != 71 ||
            !ls_dn || ls_dn->consumes_ammo || ls_dn->selected_table != kPlayerLaserMuzzleDownTable ||
            ls_dn->offset_x_d0 != 7 || ls_dn->offset_y_d1 != 0 || ls_dn->spawn_0084d2_dir != -1 ||
            plan_player_laser_shot_spawn(synth_p1, 8U, 0U, 0U, 0U, 0, 0)) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test weapon shot dispatch, shared projectile placement, weapon spawners & grenade throws (Slice H)
    {
        std::vector<std::uint8_t> synth_p1(0x096000U, 0U);
        const auto put_p1_s16 = [&](std::size_t off, std::int16_t value) {
            const auto u = static_cast<std::uint16_t>(value);
            synth_p1[off] = static_cast<std::uint8_t>(u >> 8U);
            synth_p1[off + 1U] = static_cast<std::uint8_t>(u);
        };
        const std::array<std::pair<std::int16_t, std::int16_t>, 16> tbl{{
            {2, -4}, {-2, -28}, {17, -4}, {13, -16},
            {16, 10}, {16, 10}, {16, 10}, {16, 4},
            {0, 26}, {0, 44}, {7, 26}, {5, 32},
            {8, 16}, {8, 16}, {8, 16}, {8, 16},
        }};
        for (std::size_t i = 0U; i < tbl.size(); ++i) {
            put_p1_s16(kPlayerWeaponMuzzleOffsetTable + i * 4U, tbl[i].first);
            put_p1_s16(kPlayerWeaponMuzzleOffsetTable + i * 4U + 2U, tbl[i].second);
        }

        // Dispatch (0x095BB0)
        const auto wd0 = dispatch_player_weapon_shot(0U, 0U);
        const auto wd1 = dispatch_player_weapon_shot(1U, 1U);
        const auto wd2 = dispatch_player_weapon_shot(0U, 2U);
        const auto wd3 = dispatch_player_weapon_shot(0U, 3U);
        const auto wd4 = dispatch_player_weapon_shot(0U, 4U);
        const auto wdd = dispatch_player_weapon_shot(0U, 0xFFU);
        if (wd0.weapon_byte_address != 0x0010C346U || wd0.target_address != kPlayerShotgunShotSpawnHandler ||
            wd1.weapon_byte_address != 0x0010C347U || wd1.target_address != kPlayerRocketShotSpawnHandler ||
            wd2.target_address != kPlayerFlameShotSpawnHandler ||
            wd3.target_address != kPlayerHmgCrouchShotSpawnHandler ||
            wd4.target_address != kPlayerLaserAltShotSpawnHandler ||
            wdd.target_address != kPlayerHandgunShotSpawnHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Shared projectile placement (0x095D30)
        const auto pp_st = plan_player_projectile_placement(synth_p1, 0U, 0x00U, 0x03U, 0x00U, 0x00U, 0U, 10, 20);
        const auto pp_up = plan_player_projectile_placement(synth_p1, 0U, 0x00U, 0x03U, 0x00U, 0x01U, 2U, 10, 20);
        const auto pp_dn = plan_player_projectile_placement(synth_p1, 0U, 0x00U, 0x03U, 0x00U, 0xFFU, 1U, 10, 20);
        const auto pp_fl = plan_player_projectile_placement(synth_p1, 1U, 0x01U, 0x07U, 0x00U, 0x00U, 3U, 10, 20);
        const auto pp_fu = plan_player_projectile_placement(synth_p1, 1U, 0x01U, 0x07U, 0x00U, 0x01U, 0U, 10, 20);
        const auto pp_cr = plan_player_projectile_placement(synth_p1, 1U, 0x01U, 0x07U, 0xFFU, 0x01U, 0U, 10, 20);
        if (!pp_st || !pp_st->calls_002f9c || pp_st->table_offset != 0x095CC2U ||
            pp_st->child_angle_6c != 0x00U || pp_st->offset_x_d2 != 26 || pp_st->offset_y_d3 != 30 ||
            pp_st->tail_target != kPlayerProjectilePlaceTail ||
            !pp_up || pp_up->table_offset != 0x095CDAU || pp_up->child_angle_6c != 0x40U ||
            pp_up->offset_x_d2 != 17 || pp_up->offset_y_d3 != 46 ||
            !pp_dn || pp_dn->table_offset != 0x095CB6U || pp_dn->child_angle_6c != 0xC0U ||
            pp_dn->offset_x_d2 != 8 || pp_dn->offset_y_d3 != -8 ||
            !pp_fl || pp_fl->child_angle_6c != 0x80U || pp_fl->offset_x_d2 != -26 || pp_fl->offset_y_d3 != 24 ||
            pp_fl->child_slot_6e != 1U || pp_fl->child_field_5b != 7U ||
            !pp_fu || pp_fu->child_angle_6c != 0x40U || pp_fu->offset_x_d2 != -10 ||
            !pp_cr || pp_cr->table_offset != kPlayerWeaponMuzzleCrouchRow ||
            pp_cr->child_angle_6c != 0x80U || pp_cr->offset_x_d2 != -8 || pp_cr->offset_y_d3 != 16 ||
            plan_player_projectile_placement(synth_p1, 0U, 0U, 0U, 0U, 0U, 4U, 0, 0)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // HMG crouch/single (0x095BE8), laser alt (0x095C30), handgun/shotgun/rocket/flame
        const auto hc0 = plan_player_hmg_crouch_shot_spawn(synth_p1, 0U, 0x00U, 0x01U, 0x00U, 0x00U, 0U, 2U, 10, 20);
        const auto hc1 = plan_player_hmg_crouch_shot_spawn(synth_p1, 0U, 0x00U, 0x01U, 0x00U, 0x00U, 0U, 0U, 10, 20);
        const auto hc2 = plan_player_hmg_crouch_shot_spawn(synth_p1, 0U, 0x00U, 0x01U, 0x00U, 0x00U, 0U, 1U, 10, 20);
        if (!hc0 || hc0->ammo_weapon_arg != 3U || hc0->alloc_handler != kPlayerHmgCrouchBulletHandler ||
            hc0->next_shot_counter_93 != 3U || hc0->final_angle_6c != 0xFDU ||
            !hc1 || hc1->next_shot_counter_93 != 1U || hc1->final_angle_6c != 0x00U ||
            !hc2 || hc2->next_shot_counter_93 != 2U || hc2->final_angle_6c != 0x03U) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto la_st = plan_player_laser_alt_shot_spawn(synth_p1, 0U, 0x00U, 0x01U, 0U, 10, 20);
        const auto la_cr = plan_player_laser_alt_shot_spawn(synth_p1, 1U, 0xFFU, 0xFFU, 2U, 10, 20);
        if (!la_st || la_st->ammo_weapon_arg != 4U || la_st->table_offset != 0x095CD2U ||
            la_st->offset_x_d0 != 10 || la_st->offset_y_d1 != 46 || la_st->spawn_0084d2_dir != 1 ||
            !la_cr || la_cr->table_offset != 0x095CEAU || la_cr->offset_x_d0 != 8 || la_cr->offset_y_d1 != 16 ||
            la_cr->spawn_0084d2_dir != -1 ||
            plan_player_laser_alt_shot_spawn(synth_p1, 0U, 0U, 0U, 4U, 0, 0)) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto hg_n = plan_player_handgun_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 0U, 5U, 10, 20);
        const auto hg_f = plan_player_handgun_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 2U, 5U, 10, 20);
        const auto rk_0 = plan_player_rocket_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 0U, 10, 20, false);
        const auto rk_n = plan_player_rocket_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 0U, 10, 20, true);
        const auto rk_f = plan_player_rocket_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 2U, 10, 20, true);
        const auto sg_0 = plan_player_shotgun_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 0U, 10, 20, false);
        const auto sg_1 = plan_player_shotgun_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 0U, 10, 20, true);
        const auto fl_0 = plan_player_flame_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 0U, 10, 20, false);
        const auto fl_1 = plan_player_flame_shot_spawn(synth_p1, 0U, 0U, 1U, 0U, 0U, 0U, 10, 20, true);
        if (!hg_n || hg_n->alloc_handler != kPlayerHandgunNormalBulletHandler || hg_n->next_shot_counter_93 != 6U ||
            !hg_f || hg_f->alloc_handler != kPlayerHandgunFatBulletHandler ||
            !rk_0 || rk_0->spawned || rk_0->ammo_weapon_arg != 1U ||
            !rk_n || !rk_n->spawned || rk_n->alloc_handler != kPlayerRocketNormalBulletHandler ||
            !rk_f || !rk_f->spawned || rk_f->alloc_handler != kPlayerRocketFatBulletHandler ||
            !sg_0 || sg_0->spawned || sg_0->ammo_weapon_arg != 0U ||
            !sg_1 || !sg_1->spawned || sg_1->alloc_handler != kPlayerShotgunBulletHandler ||
            !fl_0 || fl_0->spawned || fl_0->ammo_weapon_arg != 2U ||
            !fl_1 || !fl_1->spawned || fl_1->alloc_handler != kPlayerFlameBulletHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Grenade & special grenade spawners (0x095E5A + 0x095FCE)
        const auto gr_no  = plan_player_grenade_throw_spawn(0U, 0x00U, 0U, 0U, 1U, 0U, 0U, 10, 20);
        const auto gr_inf = plan_player_grenade_throw_spawn(0U, 0x04U, 0U, 0U, 1U, 0U, 0U, 10, 20);
        const auto gr_cr  = plan_player_grenade_throw_spawn(1U, 0x00U, 5U, 0U, 2U, 0xFFU, 0U, 10, 20);
        const auto fb_ns  = plan_player_grenade_throw_spawn(0U, 0x00U, 3U, 1U, 1U, 0x00U, 0U, 10, 20);
        const auto fb_nc  = plan_player_grenade_throw_spawn(0U, 0x00U, 3U, 1U, 1U, 0xFFU, 0U, 10, 20);
        const auto fb_fs  = plan_player_grenade_throw_spawn(0U, 0x00U, 3U, 1U, 1U, 0x00U, 2U, 10, 20);
        const auto fb_fc  = plan_player_grenade_throw_spawn(0U, 0x00U, 3U, 1U, 1U, 0xFFU, 2U, 10, 20);
        if (gr_no.spawned || !gr_inf.spawned || !gr_inf.infinite_grenades || gr_inf.out_grenade_count != 0U ||
            gr_inf.alloc_handler != kPlayerGrenadeStandHandler || gr_inf.offset_x_d2 != 10 || gr_inf.offset_y_d3 != 24 ||
            gr_inf.child_character_6e ||
            !gr_cr.spawned || gr_cr.out_grenade_count != 4U || gr_cr.alloc_handler != kPlayerGrenadeCrouchHandler ||
            gr_cr.offset_x_d2 != 0 || gr_cr.offset_y_d3 != 16 ||
            fb_ns.alloc_handler != kPlayerFirebombStandHandler ||
            fb_nc.alloc_handler != kPlayerFirebombCrouchHandler ||
            fb_fs.alloc_handler != kPlayerFirebombFatStandHandler ||
            fb_fc.alloc_handler != kPlayerFirebombFatCrouchHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto sg_no  = plan_player_special_grenade_throw_spawn(0U, 3U, 0x00U, 0U, 1U, 0x00U, 10, 20);
        const auto sg_inf = plan_player_special_grenade_throw_spawn(0U, 3U, 0x04U, 0U, 1U, 0x00U, 10, 20);
        const auto sg_cr  = plan_player_special_grenade_throw_spawn(1U, 2U, 0x00U, 4U, 5U, 0xFFU, 10, 20);
        if (sg_no.spawned || !sg_inf.spawned || sg_inf.alloc_handler != kPlayerSpecialGrenadeHandler ||
            !sg_inf.child_character_6e || *sg_inf.child_character_6e != 3U ||
            sg_inf.offset_x_d2 != 10 || sg_inf.offset_y_d3 != 24 ||
            !sg_cr.spawned || sg_cr.out_grenade_count != 3U || *sg_cr.child_character_6e != 2U ||
            sg_cr.offset_x_d2 != 0 || sg_cr.offset_y_d3 != 16) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test weapon ammo/reset utilities + eject canopy & Fio glasses objects (Slice I)
    {
        // Weapon ammo consume (0x0928E2) & slot release (0x09295C)
        const auto am_mm  = consume_player_weapon_ammo(0U, 1U, 2U, 0x00U, 10U, 0U, 4U);
        const auto am_z   = consume_player_weapon_ammo(0U, 1U, 1U, 0x00U, 0U, 0U, 4U);
        const auto am_inf = consume_player_weapon_ammo(0U, 1U, 1U, 0x08U, 0U, 1U, 4U);
        const auto am_ff  = consume_player_weapon_ammo(0U, 3U, 3U, 0x00U, 0xFFFFU, 9U, 2U);
        const auto am_cap = consume_player_weapon_ammo(0U, 1U, 1U, 0x00U, 5U, 4U, 4U);
        const auto am_ok  = consume_player_weapon_ammo(1U, 1U, 1U, 0x00U, 30U, 1U, 4U);
        if (am_mm.carry || am_z.carry || !am_inf.carry || am_inf.out_ammo_word != 0U || am_inf.out_active_shots != 2U ||
            !am_ff.carry || am_ff.out_ammo_word != 0xFFFFU ||
            am_cap.carry || am_cap.out_ammo_word != 4U || am_cap.out_active_shots != 4U ||
            !am_ok.carry || am_ok.slot != 1U || am_ok.out_ammo_word != 29U || am_ok.out_active_shots != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto sr_eq = release_player_weapon_shot_slot(0U, 1U, 1U, 2U);
        const auto sr_z  = release_player_weapon_shot_slot(0U, 1U, 1U, 0U);
        const auto sr_mm = release_player_weapon_shot_slot(1U, 0U, 1U, 2U);
        if (release_player_weapon_shot_slot(2U, 0U, 0U, 1U) ||
            !sr_eq || !sr_eq->decremented || sr_eq->out_active_shots != 1U ||
            !sr_z || sr_z->decremented || sr_z->out_active_shots != 0U ||
            !sr_mm || sr_mm->decremented || sr_mm->out_active_shots != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Reset all weapons (0x092980), spawn reset (0x0929F2), clear to handgun (0x092A28)
        const auto ra_p1 = plan_player_reset_all_weapons_state(true, 0U, false, 1U);
        const auto ra_2  = plan_player_reset_all_weapons_state(true, 0U, true, 1U);
        const auto ra_signed=plan_player_reset_all_weapons_state(true,0xffffU,true,0x4000U);
        const auto ra_wrap=plan_player_reset_all_weapons_state(true,0x8000U,false,0);
        const auto ra_direct=plan_player_per_actor_weapon_reset(0x10153cU,0xffffU);
        const auto sr_0  = plan_player_weapon_spawn_reset(1U, 0U);
        const auto sr_1  = plan_player_weapon_spawn_reset(1U, 2U);
        const auto ch    = plan_player_weapon_clear_to_handgun(1U);
        const auto ch_signed=plan_player_weapon_clear_to_handgun(0xffffU);
        const auto ch_wrap=plan_player_weapon_clear_to_handgun(0x4000U);
        const auto ch_twice_wrap=plan_player_weapon_clear_to_handgun(0x8000U);
        if (!ra_p1.clears_0x10c340_word || !ra_p1.clears_0x10c342_word || !ra_p1.p1_reset || ra_p1.p2_reset ||
            ra_p1.p1_reset->actor_address != 0x00101494U || ra_p1.p1_reset->grenade_count != 10U ||
            ra_p1.p1_reset->grenade_type != 1U || ra_p1.p1_reset->field_92 != 0xFFU ||
            !ra_2.p2_reset || ra_2.p2_reset->actor_address != 0x0010153CU ||
            ra_2.p2_reset->grenade_count_address != 0x0010C349U || ra_2.p2_reset->extra_word_address != 0x0010C352U ||
            !ra_signed.p1_reset || ra_signed.p1_reset->grenade_count_address!=0x0010c347U ||
            ra_signed.p1_reset->grenade_type_address!=0x0010c349U || ra_signed.p1_reset->extra_word_address!=0x0010c34eU ||
            !ra_signed.p2_reset || ra_signed.p2_reset->grenade_count_address!=0x00110348U ||
            ra_signed.p2_reset->extra_word_address!=0x00104350U || !ra_wrap.p1_reset ||
            ra_wrap.p1_reset->grenade_count_address!=0x00104348U || ra_wrap.p1_reset->extra_word_address!=0x0010c350U ||
            ra_direct.actor_address!=0x10153cU || ra_direct.grenade_count_address!=0x10c347U ||
            ra_direct.extra_word_address!=0x10c34eU || ra_direct.helper_09280e_target!=0x9280eU || ra_direct.tail_0d3e1c_target!=0xd3e1cU ||
            !sr_0.resets_to_handgun || sr_0.weapon_address != 0x0010C347U || sr_0.ammo_address != 0x0010C34EU ||
            sr_1.resets_to_handgun ||
            ch.weapon_byte != 0xFFU || ch.ammo_word != 0xFFFFU || ch.ammo_address != 0x0010C34EU ||
            ch_signed.weapon_address!=0x0010c345U || ch_signed.ammo_address!=0x0010c34aU ||
            ch_wrap.weapon_address!=0x00110346U || ch_wrap.ammo_address!=0x0010434cU ||
            ch_twice_wrap.weapon_address!=0x00104346U || ch_twice_wrap.ammo_address!=0x0010c34cU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Canopy & Fio glasses objects (0x096012..0x096277)
        std::vector<std::uint8_t> synth_p2(0x100100U, 0U);
        synth_p2[0x100020U] = 0x00U; synth_p2[0x100021U] = 0x04U; // hold
        synth_p2[0x100030U] = 0x00U; synth_p2[0x100031U] = 0x01U; synth_p2[0x100032U] = 0x28U; // carry
        PlayerAnimationVmState vm_hold{}; vm_hold.track.script_address = 0x00200020U; vm_hold.track.speed = 0x0100U;
        PlayerAnimationVmState vm_done{}; vm_done.track.script_address = 0x00200030U; vm_done.track.speed = 0x0100U;

        const auto cp_a = enter_player_canopy(kPlayerCanopyEntryAHandler);
        const auto cp_b = enter_player_canopy(kPlayerCanopyEntryBHandler);
        if (!cp_a || cp_a->track.script_address != 0x002F1F7AU || cp_a->palette_id_arg != 0x038DU ||
            cp_a->handler != kPlayerCanopyTickHandler ||
            !cp_b || cp_b->track.script_address != 0x002F2024U ||
            enter_player_canopy(0x096000U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto ct_dead = step_player_canopy_frame(synth_p2, false, 0U, 0U, 0U, 0x1234U, 0x94EF0U, vm_hold, vm_hold);
        const auto ct_dflg = step_player_canopy_frame(synth_p2, true, 0x80U, 0U, 0U, 0x1234U, 0x94EF0U, vm_hold, vm_hold);
        const auto ct_f2   = step_player_canopy_frame(synth_p2, true, 0U, 0x01U, 2U, 0x1234U, 0x94EF0U, vm_hold, vm_hold);
        const auto ct_f1   = step_player_canopy_frame(synth_p2, true, 0U, 0x00U, 1U, 0x1234U, 0x94EF0U, vm_hold, vm_hold);
        const auto ct_ok   = step_player_canopy_frame(synth_p2, true, 0U, 0x00U, 0U, 0x1234U, 0x94EF0U, vm_hold, vm_done);
        if (!ct_dead || ct_dead->target_address != kPlayerCanopyDetachEntryHandler ||
            !ct_dflg || ct_dflg->target_address != kPlayerCanopyDetachEntryHandler ||
            !ct_f2 || ct_f2->target_address != kPlayerCanopyDetachEntryHandler || *ct_f2->field_28 != 0x0004U ||
            !ct_f1 || ct_f1->target_address != kPlayerCanopyFoldEntryHandler || *ct_f1->field_28 != 0xFFFCU ||
            !ct_ok || ct_ok->target_address != kPlayerCanopyTickHandler || *ct_ok->field_1e != 0x1234U ||
            !ct_ok->calls_002f46 || !ct_ok->self_vm || !ct_ok->parent_vm || !ct_ok->parent_vm->carry ||
            *ct_ok->invoked_parent_upper_handler != 0x94EF0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto cde = enter_player_canopy_detach(0x01U);
        const auto cdt_h = step_player_canopy_detach_frame(synth_p2, vm_hold);
        const auto cdt_d = step_player_canopy_detach_frame(synth_p2, vm_done);
        const auto cfe = enter_player_canopy_fold();
        const auto cft_h = step_player_canopy_fold_frame(synth_p2, 0x1234U, vm_hold);
        const auto cft_d = step_player_canopy_fold_frame(synth_p2, 0x1234U, vm_done);
        if (cde.flags_14 != 0x09U || cde.track.script_address != 0x002F20CAU || cde.handler != kPlayerCanopyDetachTickHandler ||
            !cdt_h || cdt_h->destroys_object || cdt_h->target_address != kPlayerCanopyDetachTickHandler ||
            !cdt_d || !cdt_d->destroys_object || cdt_d->target_address != kObjectDestroyHandler ||
            cfe.track.script_address != 0x002F2112U || cfe.handler != kPlayerCanopyFoldTickHandler ||
            !cft_h || !cft_h->calls_002faa || *cft_h->field_1e != 0x1233U || cft_h->target_address != kPlayerCanopyFoldTickHandler ||
            !cft_d || !cft_d->destroys_object || cft_d->target_address != kObjectDestroyHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto fg_no = plan_player_fio_glasses_spawn(0U, 0U);
        const auto fg_r  = plan_player_fio_glasses_spawn(3U, 0x00U);
        const auto fg_l  = plan_player_fio_glasses_spawn(3U, 0x01U);
        const auto fge_p = enter_player_fio_glasses(0x00U, 0x00020000U, 0x00010000U);
        const auto fge_n = enter_player_fio_glasses(0x01U, 0xFFFE0000U, 0x00010000U);
        if (fg_no.spawned || !fg_r.spawned || fg_r.offset_x != 8 || fg_r.offset_y != 32 ||
            fg_r.alloc_type != 0x002CU || !fg_l.spawned || fg_l.offset_x != -8 ||
            fge_p.flags_13 != 0x20U || fge_p.field_1e != 0xE0EDU || fge_p.track.speed != 0U ||
            fge_p.field_30 != 0x00030000U || fge_p.handler != kPlayerFioGlassesTickHandler ||
            fge_n.field_30 != 0xFFFD0000U) {
            return stage_failure(__FILE__, __LINE__);
        }
        auto vm_fg_a = vm_done; vm_fg_a.track.speed = 0x0080U; vm_fg_a.track.accumulator = 0x0080U;
        auto vm_fg_g = vm_hold; vm_fg_g.track.speed = 0x0100U;
        const auto fgt_a = step_player_fio_glasses_frame(
            synth_p2, 0x00100000U, 0x00000000U, 0x00U, 0x00U, 0x000EU, 0x0100U, vm_fg_a);
        const auto fgt_k = step_player_fio_glasses_frame(
            synth_p2, 0x00100000U, 0x00000000U, 0x00U, 0x00U, 0x001DU, 0x0100U, vm_fg_a);
        const auto fgt_g = step_player_fio_glasses_frame(
            synth_p2, 0x00000000U, 0x00050000U, 0x40U, 0x00U, 0x0000U, 0x0100U, vm_fg_g);
        const auto fgt_y = step_player_fio_glasses_frame(
            synth_p2, 0x00000000U, 0x00000000U, 0x40U, 0x00U, 0x0000U, 0x00FFU, vm_fg_g);
        if (!fgt_a || fgt_a->field_30 != 0x000F0000U || fgt_a->field_34 != 0x00018000U ||
            fgt_a->field_7e != 0x000FU || (fgt_a->flags_14 & 0x08U) == 0U ||
            fgt_a->destroys_object || fgt_a->target_address != kPlayerFioGlassesTickHandler ||
            !fgt_k || !fgt_k->destroys_object || fgt_k->target_address != kObjectDestroyHandler ||
            !fgt_g || fgt_g->field_34 != 0U || fgt_g->vm.state.track.speed != 0x0160U ||
            !fgt_y || !fgt_y->destroys_object || fgt_y->target_address != kObjectDestroyHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test Mummy movement, jump-prep, fall, airborne, landing & crouch state machine (Slice J: P1 0x093330..0x093735)
    {
        std::vector<std::uint8_t> synth_p1(0x093000U, 0U);
        auto write_be32 = [&](std::size_t offset, std::uint32_t value) {
            synth_p1[offset] = static_cast<std::uint8_t>((value >> 24U) & 0xFFU);
            synth_p1[offset + 1U] = static_cast<std::uint8_t>((value >> 16U) & 0xFFU);
            synth_p1[offset + 2U] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            synth_p1[offset + 3U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        write_be32(0x092014U, 0x00201010U);
        write_be32(0x092024U, 0x00201020U);
        write_be32(0x092034U, 0x00201030U);
        write_be32(0x092064U, 0x00201060U);
        write_be32(0x092074U, 0x00201070U);
        write_be32(0x092084U, 0x00201080U);
        write_be32(0x092094U, 0x00201090U);
        write_be32(0x0920A4U, 0x002010A0U);
        write_be32(0x0920B4U, 0x002010B0U);
        write_be32(0x0920C4U, 0x002010C0U);

        std::vector<std::uint8_t> synth_p2(0x100100U, 0U);
        synth_p2[0x100020U] = 0x00U; synth_p2[0x100021U] = 0x04U; // hold
        synth_p2[0x100030U] = 0x00U; synth_p2[0x100031U] = 0x01U; synth_p2[0x100032U] = 0x28U; // carry
        PlayerAnimationVmState vm_hold{}; vm_hold.track.script_address = 0x00200020U; vm_hold.track.speed = 0x0100U;
        PlayerAnimationVmState vm_done{}; vm_done.track.script_address = 0x00200030U; vm_done.track.speed = 0x0100U;

        auto make_input = [](std::uint16_t bits, std::uint8_t orientation) {
            return PlayerInputFilter{
                static_cast<std::uint32_t>(bits) << 16U, 0U, 0U, 0U, 0x80U,
                orientation, 0U, 0U, 0U, 0xFFU};
        };

        // 1. Walk entry & frame (0x093330, 0x09334A)
        const auto mw_e = enter_player_mummy_walk(synth_p1, 0U);
        if (!mw_e || mw_e->track.script_address != 0x00201010U || mw_e->track.speed != 0x0080U ||
            mw_e->field_8e != 1U || mw_e->handler != kPlayerMummyWalkTickHandler ||
            enter_player_mummy_walk(synth_p1, 4U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto walk_right  = make_input(0x08U, 0U);
        const auto walk_turn   = make_input(0x04U, 0U);
        const auto walk_idle   = make_input(0x00U, 0U);
        const auto walk_jump   = make_input(0x28U, 0U);
        const auto walk_crouch = make_input(0x0AU, 0U);
        const auto mwf_air  = step_player_mummy_walk_frame(synth_p2, 0x00U, walk_right, vm_hold);
        const auto mwf_turn = step_player_mummy_walk_frame(synth_p2, 0x40U, walk_turn, vm_hold);
        const auto mwf_idle = step_player_mummy_walk_frame(synth_p2, 0x40U, walk_idle, vm_hold);
        const auto mwf_jmp  = step_player_mummy_walk_frame(synth_p2, 0x40U, walk_jump, vm_hold);
        const auto mwf_crch = step_player_mummy_walk_frame(synth_p2, 0x40U, walk_crouch, vm_hold);
        const auto mwf_r    = step_player_mummy_walk_frame(synth_p2, 0x40U, walk_right, vm_hold);
        const auto mwf_l    = step_player_mummy_walk_frame(synth_p2, 0x41U, walk_right, vm_done);
        if (!mwf_air  || mwf_air->filtered_input || mwf_air->target_address != kPlayerMummyFallEntryHandler ||
            !mwf_turn || mwf_turn->target_address != kPlayerMummyWalkTurnHandler ||
            !mwf_idle || mwf_idle->target_address != kPlayerMummyIdleEntryHandler ||
            !mwf_jmp  || mwf_jmp->target_address != kPlayerMummyJumpPrepEntryHandler ||
            !mwf_crch || mwf_crch->target_address != kPlayerMummyCrouchEntryHandler ||
            !mwf_r || !mwf_r->runs_grounded_collision || *mwf_r->field_60 != 0x00018000U ||
            mwf_r->next_handler != kPlayerMummyWalkTickHandler || mwf_r->post_frame_target != kPlayerOuterPostFrameHandler ||
            !mwf_l || *mwf_l->field_60 != 0xFFFE8000U || mwf_l->next_handler != kPlayerMummyWalkEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Jump-prep entry & frame (0x0933AA, 0x0933D2)
        const auto mjp_e = enter_player_mummy_jump_prep(synth_p1, 0x00018000U, 0U);
        const auto mjp_h = step_player_mummy_jump_prep_frame(synth_p2, 1U, kPlayerMummyJumpPrepTickHandler, vm_hold);
        const auto mjp_l = step_player_mummy_jump_prep_frame(synth_p2, 0U, kPlayerMummyJumpPrepTickHandler, vm_hold);
        if (!mjp_e || mjp_e->field_8e != 3U || mjp_e->track.script_address != 0x00201020U ||
            mjp_e->field_30 != 0x00018000U || mjp_e->field_60 != 0U || mjp_e->field_7e != 3U ||
            mjp_e->handler != kPlayerMummyJumpPrepTickHandler ||
            !mjp_h || mjp_h->out_field_7e != 0U || mjp_h->field_34 || mjp_h->next_handler != kPlayerMummyJumpPrepTickHandler ||
            !mjp_l || mjp_l->out_field_7e != 0xFFFFU || !mjp_l->field_34 || *mjp_l->field_34 != 0x00090000U ||
            mjp_l->next_handler != kPlayerMummyAirborneTickHandler || mjp_l->post_frame_target != kPlayerOuterPostFrameHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. Fall entries (0x0933F8, 0x09340E) & airborne tick (0x093428)
        const auto mfl_l = enter_player_mummy_fall(synth_p1, kPlayerMummyLedgeFallEntryHandler, 0U);
        const auto mfl_n = enter_player_mummy_fall(synth_p1, kPlayerMummyFallEntryHandler, 0U);
        if (!mfl_l || !mfl_l->runs_airborne_collision_099d74 ||
            *mfl_l->pre_collision_field_34 != 0xFFF00000U || *mfl_l->post_field_34 != 0U ||
            mfl_l->field_8e != 2U || mfl_l->field_74 != 0xFFU || mfl_l->track.script_address != 0x00201030U ||
            mfl_l->handler != kPlayerMummyAirborneTickHandler ||
            !mfl_n || mfl_n->runs_airborne_collision_099d74 || mfl_n->pre_collision_field_34 ||
            enter_player_mummy_fall(synth_p1, 0x093400U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto mab_r = step_player_mummy_airborne_frame(
            synth_p2, 0x00000000U, 0x00090000U, make_input(0x08U, 0U),
            0x00U, kPlayerMummyAirborneTickHandler, vm_hold);
        const auto mab_l = step_player_mummy_airborne_frame(
            synth_p2, 0x00000000U, 0xFFF20000U, make_input(0x04U, 0U),
            0x00U, kPlayerMummyAirborneTickHandler, vm_hold);
        const auto mab_n = step_player_mummy_airborne_frame(
            synth_p2, 0x00020000U, 0xFFF20000U, make_input(0x00U, 0U),
            0x40U, kPlayerMummyAirborneTickHandler, vm_hold);
        if (!mab_r || mab_r->field_34 != 0x00084800U || mab_r->field_30 != 0x00007C00U ||
            !mab_r->runs_airborne_wrapper_092bd6 || mab_r->next_handler != kPlayerMummyAirborneTickHandler ||
            !mab_l || mab_l->field_34 != 0xFFF20000U || mab_l->field_30 != 0xFFFF8400U ||
            !mab_n || mab_n->field_30 != 0x0001F000U || mab_n->next_handler != kPlayerMummyLandingEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Landing entry & frame (0x09348E, 0x0934A4)
        const auto mld_e  = enter_player_mummy_landing(synth_p1, 0U);
        const auto mld_j  = step_player_mummy_landing_frame(synth_p2, make_input(0x20U, 0U), vm_hold);
        const auto mld_g  = step_player_mummy_landing_frame(synth_p2, make_input(0x42U, 0U), vm_hold);
        const auto mld_gn = step_player_mummy_landing_frame(synth_p2, make_input(0x40U, 0U), vm_hold);
        const auto mld_d  = step_player_mummy_landing_frame(synth_p2, make_input(0x00U, 0U), vm_done);
        if (!mld_e || mld_e->upper_reset || mld_e->track.script_address != 0x00201070U ||
            *mld_e->field_60 != 0U || mld_e->handler != kPlayerMummyLandingTickHandler ||
            !mld_j || mld_j->target_address != kPlayerMummyJumpPrepEntryHandler ||
            !mld_g || mld_g->target_address != kPlayerMummyCrouchGrenadeEntryHandler ||
            !mld_gn || !mld_gn->runs_grounded_collision || mld_gn->next_handler != kPlayerMummyLandingTickHandler ||
            !mld_d || mld_d->next_handler != kPlayerMummyIdleEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. Crouch entry/trans & crouch-idle entry/frame (0x0934DA..0x09358D)
        const auto mcr_e = enter_player_mummy_crouch(synth_p1, 0U);
        const auto mct_a = step_player_mummy_crouch_trans_frame(synth_p2, 0x00U, make_input(0x02U, 0U), vm_hold);
        const auto mct_u = step_player_mummy_crouch_trans_frame(synth_p2, 0x40U, make_input(0x00U, 0U), vm_hold);
        const auto mct_f = step_player_mummy_crouch_trans_frame(synth_p2, 0x40U, make_input(0x12U, 0U), vm_hold);
        const auto mct_d = step_player_mummy_crouch_trans_frame(synth_p2, 0x40U, make_input(0x02U, 0U), vm_done);
        if (!mcr_e || !mcr_e->upper_reset || mcr_e->track.script_address != 0x00201080U ||
            *mcr_e->field_60 != 0U || mcr_e->handler != kPlayerMummyCrouchTransTickHandler ||
            !mct_a || mct_a->target_address != kPlayerMummyLedgeFallEntryHandler ||
            !mct_u || mct_u->target_address != kPlayerMummyStandupHandler ||
            !mct_f || mct_f->target_address != kPlayerMummyCrouchFireEntryHandler ||
            !mct_d || mct_d->next_handler != kPlayerMummyCrouchIdleEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto mci_e = enter_player_mummy_crouch_idle(synth_p1, 0U);
        const auto mci_w = step_player_mummy_crouch_idle_frame(synth_p2, 0x40U, make_input(0x06U, 0U), vm_hold);
        const auto mci_u = step_player_mummy_crouch_idle_frame(synth_p2, 0x40U, make_input(0x00U, 0U), vm_hold);
        const auto mci_j = step_player_mummy_crouch_idle_frame(synth_p2, 0x40U, make_input(0x22U, 0U), vm_hold);
        const auto mci_g = step_player_mummy_crouch_idle_frame(synth_p2, 0x40U, make_input(0x42U, 0U), vm_hold);
        const auto mci_f = step_player_mummy_crouch_idle_frame(synth_p2, 0x40U, make_input(0x12U, 0U), vm_hold);
        const auto mci_k = step_player_mummy_crouch_idle_frame(synth_p2, 0x40U, make_input(0x02U, 0U), vm_done);
        if (!mci_e || !mci_e->upper_reset || mci_e->track.script_address != 0x00201090U ||
            !mci_w || mci_w->target_address != kPlayerMummyCrouchWalkEntryHandler ||
            !mci_u || mci_u->target_address != kPlayerMummyStandupHandler ||
            !mci_j || mci_j->target_address != kPlayerMummyJumpPrepEntryHandler ||
            !mci_g || mci_g->target_address != kPlayerMummyCrouchGrenadeEntryHandler ||
            !mci_f || mci_f->target_address != kPlayerMummyCrouchFireEntryHandler ||
            !mci_k || mci_k->next_handler != kPlayerMummyCrouchIdleTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. Crouch-walk & crouch-turn (0x09358E..0x093675)
        const auto mcw_e = enter_player_mummy_crouch_walk(synth_p1, 0U);
        const auto mcw_i = step_player_mummy_crouch_walk_frame(synth_p2, 0x40U, make_input(0x02U, 0U), vm_hold);
        const auto mcw_l = step_player_mummy_crouch_walk_frame(synth_p2, 0x40U, make_input(0x06U, 1U), vm_hold);
        const auto mcw_r = step_player_mummy_crouch_walk_frame(synth_p2, 0x40U, make_input(0x0AU, 0U), vm_hold);
        const auto mcw_t = step_player_mummy_crouch_walk_frame(synth_p2, 0x40U, make_input(0x0AU, 1U), vm_hold);
        if (!mcw_e || mcw_e->field_60 || mcw_e->track.script_address != 0x002010A0U ||
            !mcw_i || mcw_i->target_address != kPlayerMummyCrouchIdleEntryHandler ||
            !mcw_l || *mcw_l->field_60 != 0xFFFF0000U || mcw_l->next_handler != kPlayerMummyCrouchWalkTickHandler ||
            !mcw_r || *mcw_r->field_60 != 0x00010000U ||
            !mcw_t || mcw_t->target_address != kPlayerMummyCrouchTurnEntryHandler || *mcw_t->field_60 != 0x00010000U) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto mct_skip = enter_player_mummy_crouch_turn(synth_p1, 0x40U, 2U, 0U);
        const auto mct_anim = enter_player_mummy_crouch_turn(synth_p1, 0x41U, 0U, 0U);
        const auto mctt_g   = step_player_mummy_crouch_turn_frame(synth_p2, 0x40U, make_input(0x42U, 0U), vm_hold);
        const auto mctt_d   = step_player_mummy_crouch_turn_frame(synth_p2, 0x40U, make_input(0x02U, 0U), vm_done);
        if (!mct_skip || mct_skip->flags_13 != 0x41U || mct_skip->target_address != kPlayerMummyCrouchWalkEntryHandler || mct_skip->track ||
            !mct_anim || mct_anim->flags_13 != 0x40U || mct_anim->target_address != kPlayerMummyCrouchTurnTickHandler ||
            !mct_anim->track || mct_anim->track->script_address != 0x00201060U || !mct_anim->upper_reset ||
            !mctt_g || mctt_g->target_address != kPlayerMummyCrouchGrenadeEntryHandler ||
            !mctt_d || mctt_d->next_handler != kPlayerMummyCrouchIdleEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 7. Crouch-attack entries & tick (0x093676..0x093735)
        const auto mca_g = enter_player_mummy_crouch_attack(synth_p1, kPlayerMummyCrouchGrenadeEntryHandler, 0xFFU, 0xFFU, 0U);
        const auto mca_f = enter_player_mummy_crouch_attack(synth_p1, kPlayerMummyCrouchFireEntryHandler, 0xFFU, 0xFFU, 0U);
        if (!mca_g || mca_g->selected_table != 0x0920C4U || mca_g->latched_99 != 0xBFU || mca_g->gate_9a != 0xBFU ||
            mca_g->field_74 != 0U || mca_g->field_60 != 0U || mca_g->handler != kPlayerMummyCrouchAttackTickHandler ||
            !mca_f || mca_f->selected_table != 0x0920B4U || mca_f->latched_99 != 0xEFU || mca_f->gate_9a != 0xEFU ||
            enter_player_mummy_crouch_attack(synth_p1, 0x093680U, 0xFFU, 0xFFU, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        auto vm_74_zero = vm_hold; vm_74_zero.actor_bytes[0x74U] = 0U;
        auto vm_74_set  = vm_hold; vm_74_set.actor_bytes[0x74U]  = 1U;
        const auto mca_air = step_player_mummy_crouch_attack_frame(synth_p2, 0x00U, make_input(0x02U, 0U), vm_hold);
        const auto mca_z_f = step_player_mummy_crouch_attack_frame(synth_p2, 0x40U, make_input(0x10U, 0U), vm_74_zero);
        const auto mca_z_j = step_player_mummy_crouch_attack_frame(synth_p2, 0x40U, make_input(0x30U, 0U), vm_74_zero);
        const auto mca_q_f = step_player_mummy_crouch_attack_frame(synth_p2, 0x40U, make_input(0x12U, 0U), vm_74_set);
        const auto mca_q_g = step_player_mummy_crouch_attack_frame(synth_p2, 0x40U, make_input(0x52U, 0U), vm_74_set);
        const auto mca_q_t = step_player_mummy_crouch_attack_frame(synth_p2, 0x40U, make_input(0x06U, 0U), vm_74_set);
        const auto mca_end = step_player_mummy_crouch_attack_frame(synth_p2, 0x40U, make_input(0x02U, 0U), vm_done);
        if (!mca_air || mca_air->target_address != kPlayerMummyLedgeFallEntryHandler ||
            !mca_z_f || mca_z_f->next_handler != kPlayerMummyCrouchAttackTickHandler || *mca_z_f->filtered_input != 0x10U ||
            !mca_z_j || mca_z_j->next_handler != kPlayerMummyJumpPrepEntryHandler ||
            !mca_q_f || mca_q_f->next_handler != kPlayerMummyCrouchFireEntryHandler || (*mca_q_f->filtered_input & 0x10U) != 0U ||
            !mca_q_g || mca_q_g->next_handler != kPlayerMummyCrouchGrenadeEntryHandler || (*mca_q_g->filtered_input & 0x50U) != 0U ||
            !mca_q_t || mca_q_t->next_handler != kPlayerMummyCrouchTurnEntryHandler ||
            !mca_end || mca_end->next_handler != kPlayerMummyCrouchIdleEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test Parachute spawn, drop spawn, mummy transform & mummy stand-up/idle/turn (Slice K: P1 0x092F0C..0x09332F)
    {
        std::vector<std::uint8_t> synth_p1(0x093000U, 0U);
        auto write_be16 = [&](std::size_t offset, std::uint16_t value) {
            synth_p1[offset] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            synth_p1[offset + 1U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        auto write_be32 = [&](std::size_t offset, std::uint32_t value) {
            synth_p1[offset] = static_cast<std::uint8_t>((value >> 24U) & 0xFFU);
            synth_p1[offset + 1U] = static_cast<std::uint8_t>((value >> 16U) & 0xFFU);
            synth_p1[offset + 2U] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            synth_p1[offset + 3U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        write_be16(0x090E54U, 0x0376U);
        write_be16(0x090E7CU, 0x0070U);
        write_be16(0x090E8CU, 0x0119U);
        write_be32(0x0912D4U, 0x00201100U);
        write_be32(0x091514U, 0x00201200U);
        write_be32(0x0917D4U, 0x00201300U);
        write_be32(0x091894U, 0x00201400U);
        write_be32(0x092004U, 0x00202000U);
        write_be32(0x092044U, 0x00202040U);
        write_be32(0x092054U, 0x00202050U);
        write_be32(0x0920D4U, 0x002020D0U);

        std::vector<std::uint8_t> synth_p2(0x100100U, 0U);
        synth_p2[0x100020U] = 0x00U; synth_p2[0x100021U] = 0x04U; // hold
        synth_p2[0x100030U] = 0x00U; synth_p2[0x100031U] = 0x01U; synth_p2[0x100032U] = 0x28U; // carry
        PlayerAnimationVmState vm_hold{}; vm_hold.track.script_address = 0x00200020U; vm_hold.track.speed = 0x0100U;
        PlayerAnimationVmState vm_done{}; vm_done.track.script_address = 0x00200030U; vm_done.track.speed = 0x0100U;

        auto make_input = [](std::uint16_t bits, std::uint8_t orientation) {
            return PlayerInputFilter{
                static_cast<std::uint32_t>(bits) << 16U, 0U, 0U, 0U, 0x80U,
                orientation, 0U, 0U, 0U, 0xFFU};
        };

        // 1. Parachute entry & tick (0x092F0C, 0x092F6A)
        const auto pe = enter_player_parachute(synth_p1, 0U, 0U, 0x02U);
        if (!pe || pe->field_78 != 0xFFU || pe->field_79 != 0U || pe->field_5f != 0U ||
            pe->field_8e != 2U || pe->flags_98 != 0x06U || pe->field_34 != 0xFFF80000U ||
            pe->field_64 != 0xE0ECU || pe->field_1e != 0xE0ECU || pe->field_82 != 0x0078U ||
            pe->spawn_handler != kPlayerCanopyEntryAHandler || pe->spawn_type != 0x001DU ||
            pe->track.script_address != 0x00201400U || pe->handler != kPlayerParachuteTickHandler ||
            enter_player_parachute(synth_p1, 0U, 4U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        P2RngState rng_a{}; rng_a.words[0] = 0x4000U;
        auto rng_b = rng_a;
        auto rng_c = rng_a;
        auto rng_d = rng_a;
        auto rng_e = rng_a;
        P2RngState rng_bad{}; rng_bad.cursor = 55U;
        // High Y (0x01E00000): target_y = 0xFFFE0000, vy_delta = 0x00010000, upper-word 0x00014000 preserved for vx_delta = 0x00000C00; fire ignored
        const auto pt_hi = step_player_parachute_frame(
            0U, 0xFFF60000U, 0x01E00000U, rng_a, make_input(0x10U, 0U), 0x00U);
        // Low Y (0x01B00000) neutral input -> field_76 = 0xFF (>= -1)
        const auto pt_lo = step_player_parachute_frame(
            0U, 0xFFFF0000U, 0x01B00000U, rng_b, make_input(0x00U, 0U), 0x00U);
        // Low Y + fire -> detach
        const auto pt_df = step_player_parachute_frame(
            0U, 0xFFF60000U, 0x01B00000U, rng_c, make_input(0x10U, 0U), 0x00U);
        // High Y + jump -> detach
        const auto pt_dj = step_player_parachute_frame(
            0U, 0xFFF60000U, 0x01E00000U, rng_d, make_input(0x20U, 0U), 0x00U);
        // Grounded -> field_5f = 1, 0x8834, 0x096658, -> 0x09390A
        const auto pt_gd = step_player_parachute_frame(
            0U, 0xFFFF0000U, 0x01E00000U, rng_e, make_input(0x00U, 0U), 0x40U);
        if (!pt_hi || !pt_hi->calls_0d3dd8 || pt_hi->field_34 != 0xFFF70000U ||
            pt_hi->field_30 != 0x00000C00U || !pt_hi->runs_airborne_collision_099d74 ||
            *pt_hi->field_76 != 0x00U || pt_hi->target_address != kPlayerOuterPostFrameSkipUpperHandler ||
            !pt_lo || !pt_lo->runs_airborne_collision_099d74 || *pt_lo->field_76 != 0xFFU ||
            !pt_df || pt_df->runs_airborne_collision_099d74 || pt_df->field_34 != 0x00020000U ||
            *pt_df->field_5f != 2U || *pt_df->spawn_handler != kPlayerInvulnEffectHandler ||
            pt_df->target_address != kPlayerParachuteDetachEntryHandler ||
            !pt_dj || pt_dj->target_address != kPlayerParachuteDetachEntryHandler ||
            !pt_gd || *pt_gd->field_5f != 1U || *pt_gd->field_64 != 0x8834U ||
            *pt_gd->field_1e != 0x8834U || pt_gd->target_address != kPlayerIdleEntryHandler ||
            step_player_parachute_frame(0U, 0U, 0U, rng_bad, make_input(0U, 0U), 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Parachute detach entry & tick (0x093034, 0x093058)
        const auto pde = enter_player_parachute_detach(synth_p1, 0U, 0U);
        const auto pdt_a = step_player_parachute_detach_frame(synth_p2, 0x00020000U, 0x00U, kPlayerParachuteDetachTickHandler, vm_hold);
        const auto pdt_g = step_player_parachute_detach_frame(synth_p2, 0xFFEA0000U, 0x40U, kPlayerParachuteDetachTickHandler, vm_hold);
        if (!pde || pde->field_50 != 0x000F7714U || pde->track.script_address != 0x00201300U ||
            pde->field_8e != 2U || pde->field_76 != 0U || pde->field_30 != 0U ||
            pde->handler != kPlayerParachuteDetachTickHandler ||
            !pdt_a || !pdt_a->calls_0d3dd8 || !pdt_a->runs_airborne_wrapper_092bd6 ||
            pdt_a->field_34 != 0x00014000U || pdt_a->next_handler != kPlayerParachuteDetachTickHandler ||
            !pdt_g || pdt_g->field_34 != 0xFFEA0000U || pdt_g->next_handler != kPlayerJumpLandingHandler ||
            pdt_g->post_frame_target != kPlayerOuterPostFrameHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. Drop spawn entry & tick (0x09308C..0x093121)
        const auto dse_a = enter_player_drop_spawn(synth_p1, kPlayerDropSpawnWithInitHandler, 0U, 0U);
        const auto dse_b = enter_player_drop_spawn(synth_p1, kPlayerDropSpawnEntryHandler, 0U, 0U);
        const auto dst_h = step_player_drop_spawn_frame(synth_p2, 0x01U, kPlayerDropSpawnTickHandler, vm_hold);
        const auto dst_c = step_player_drop_spawn_frame(synth_p2, 0x01U, kPlayerDropSpawnTickHandler, vm_done);
        if (!dse_a || !dse_a->calls_09a062 || dse_a->field_64 != 0xE0ECU ||
            dse_a->track.script_address != 0x00201200U || dse_a->handler != kPlayerDropSpawnTickHandler ||
            !dse_b || dse_b->calls_09a062 ||
            enter_player_drop_spawn(synth_p1, 0x093090U, 0U, 0U) ||
            !dst_h || dst_h->field_82 != 0x0078U || dst_h->spawn_handler ||
            dst_h->flags_98 != 0x01U || dst_h->next_handler != kPlayerDropSpawnTickHandler ||
            !dst_c || *dst_c->spawn_handler != kPlayerInvulnEffectHandler || *dst_c->spawn_type != 0x000EU ||
            dst_c->flags_98 != 0x05U || *dst_c->field_64 != 0x8834U || *dst_c->field_1e != 0x8834U ||
            dst_c->next_handler != kPlayerCrouchIdlePostFireEntry || dst_c->post_frame_target != kPlayerOuterPostFrameHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Restore normal palette & idle (0x093122..0x093169)
        const auto rpi = plan_player_restore_normal_palette_idle(synth_p1, 0U, 0x08U, 0x10U, 0x01U);
        if (!rpi || rpi->palette_id != 0x0376U || rpi->slot_17 != 0x08U || rpi->slot_18 != 0x10U ||
            rpi->upload_arg_d2 != 8U || rpi->flags_98 != 0x05U || rpi->target_address != kPlayerIdleEntryHandler ||
            plan_player_restore_normal_palette_idle(synth_p1, 4U, 0U, 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. Mummy transform entry & tick (0x09316A..0x093247)
        const auto mte_ok   = enter_player_mummy_transform(synth_p1, 0U, 0U, 0x10U, 0x81U, 0x00U, true);
        const auto mte_fail = enter_player_mummy_transform(synth_p1, 0U, 0U, 0x10U, 0x81U, 0x00U, false);
        if (!mte_ok || mte_ok->palette_id != 0x0119U || mte_ok->flags_14 != 0x01U ||
            mte_ok->flags_98 != 0x04U || mte_ok->field_5e != 0x00U ||
            mte_ok->spawn_handler != kPlayerMummyWrapEffectHandler || mte_ok->handler != kPlayerMummyTransformTickHandler ||
            !mte_fail || mte_fail->field_5e != 0xFFU ||
            enter_player_mummy_transform(synth_p1, 0U, 4U, 0x10U, 0U, 0U, true)) {
            return stage_failure(__FILE__, __LINE__);
        }
        auto vm_5e_zero = vm_hold; vm_5e_zero.actor_bytes[0x5EU] = 0U;
        auto vm_5e_done = vm_hold; vm_5e_done.actor_bytes[0x5EU] = 1U;
        const auto mtt_w = step_player_mummy_transform_frame(
            synth_p1, synth_p2, 0U, 0x08U, 0x10U, 0x0001U, 0x00U, kPlayerMummyTransformTickHandler, vm_5e_zero);
        const auto mtt_d = step_player_mummy_transform_frame(
            synth_p1, synth_p2, 0U, 0x08U, 0x10U, 0x0001U, 0x00U, kPlayerMummyTransformTickHandler, vm_5e_done);
        if (!mtt_w || mtt_w->completed || mtt_w->field_82 != 0x000FU || mtt_w->flags_98 != 0x04U ||
            mtt_w->field_30 != 0U || mtt_w->field_34 != 0U || !mtt_w->runs_airborne_collision_099d74 ||
            mtt_w->next_handler != kPlayerMummyTransformTickHandler ||
            !mtt_d || !mtt_d->completed || mtt_d->field_82 != 0x005AU ||
            *mtt_d->palette_id != 0x0070U || *mtt_d->spawn_handler != kPlayerInvulnEffectHandler ||
            *mtt_d->spawn_type != 0x000EU || mtt_d->next_handler != kPlayerMummyIdleEntryHandler ||
            mtt_d->post_frame_target != kPlayerOuterPostFrameHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. Mummy stand-up, idle & walk-turn (0x093248..0x09332F)
        const auto msu_e = enter_player_mummy_standup(synth_p1, 0U);
        const auto msu_f = step_player_mummy_standup_frame(make_input(0x10U, 0U));
        const auto msu_g = step_player_mummy_standup_frame(make_input(0x40U, 0U));
        const auto msu_n = step_player_mummy_standup_frame(make_input(0x00U, 0U));
        if (!msu_e || !msu_e->upper_reset || msu_e->track.script_address != 0x002020D0U ||
            msu_e->handler != kPlayerMummyStandupTickHandler ||
            msu_f.target_address != kPlayerMummyIdleEntryHandler ||
            msu_g.target_address != kPlayerMummyIdleEntryHandler ||
            msu_n.target_address != kPlayerMummyIdleTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto mie   = enter_player_mummy_idle(synth_p1, 0U);
        const auto mif_a = step_player_mummy_idle_frame(synth_p2, 0x00U, make_input(0x00U, 0U), vm_hold);
        const auto mif_w = step_player_mummy_idle_frame(synth_p2, 0x40U, make_input(0x04U, 0U), vm_hold);
        const auto mif_j = step_player_mummy_idle_frame(synth_p2, 0x40U, make_input(0x20U, 0U), vm_hold);
        const auto mif_c = step_player_mummy_idle_frame(synth_p2, 0x40U, make_input(0x02U, 0U), vm_hold);
        const auto mif_h = step_player_mummy_idle_frame(synth_p2, 0x40U, make_input(0x00U, 0U), vm_hold);
        const auto mif_d = step_player_mummy_idle_frame(synth_p2, 0x40U, make_input(0x00U, 0U), vm_done);
        if (!mie || mie->field_78 != 0xFFU || mie->field_79 != 0xFFU || mie->field_8e != 0U ||
            mie->track.script_address != 0x00202000U || mie->handler != kPlayerMummyIdleTickHandler ||
            !mif_a || mif_a->filtered_input || mif_a->target_address != kPlayerMummyFallEntryHandler ||
            !mif_w || mif_w->target_address != kPlayerMummyWalkEntryHandler ||
            !mif_j || mif_j->target_address != kPlayerMummyJumpPrepEntryHandler ||
            !mif_c || mif_c->target_address != kPlayerMummyCrouchEntryHandler ||
            !mif_h || !mif_h->runs_grounded_collision || mif_h->next_handler != kPlayerMummyIdleTickHandler ||
            !mif_d || mif_d->next_handler != kPlayerMummyIdleEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto mwt_skip = enter_player_mummy_walk_turn(synth_p1, 0x40U, 2U, 0U, 0U);
        const auto mwt_t0   = enter_player_mummy_walk_turn(synth_p1, 0x41U, 0U, 0U, 0U);
        const auto mwt_t1   = enter_player_mummy_walk_turn(synth_p1, 0x40U, 0U, 1U, 0U);
        const auto mwt_f    = step_player_mummy_walk_turn_frame(make_input(0x40U, 0U));
        const auto mwt_n    = step_player_mummy_walk_turn_frame(make_input(0x00U, 0U));
        if (!mwt_skip || mwt_skip->flags_13 != 0x41U || mwt_skip->target_address != kPlayerMummyWalkEntryHandler || mwt_skip->track ||
            !mwt_t0 || mwt_t0->flags_13 != 0x40U || *mwt_t0->selected_table != 0x092044U ||
            mwt_t0->track->script_address != 0x00202040U || mwt_t0->target_address != kPlayerMummyWalkTurnTickHandler ||
            !mwt_t1 || *mwt_t1->selected_table != 0x092054U || mwt_t1->track->script_address != 0x00202050U ||
            mwt_f.target_address != kPlayerMummyWalkEntryHandler ||
            mwt_n.target_address != kPlayerMummyWalkTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test Stage-transition/slot utilities & player spawn/vehicle-spawn state machine (Slice L: P1 0x09280E..0x0928E1, 0x092C12..0x092F0B)
    {
        std::vector<std::uint8_t> synth_p1(0x093000U, 0U);
        auto write_be16 = [&](std::size_t offset, std::uint16_t value) {
            synth_p1[offset] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            synth_p1[offset + 1U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        auto write_be32 = [&](std::size_t offset, std::uint32_t value) {
            synth_p1[offset] = static_cast<std::uint8_t>((value >> 24U) & 0xFFU);
            synth_p1[offset + 1U] = static_cast<std::uint8_t>((value >> 16U) & 0xFFU);
            synth_p1[offset + 2U] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            synth_p1[offset + 3U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        write_be16(0x090E54U, 0x0376U);
        write_be16(0x090E7CU, 0x0070U);
        write_be32(0x092EF4U + 0U, 0x00000000U);
        write_be32(0x092EF4U + 4U, 0x00087BE8U);
        write_be32(0x092EF4U + 8U, 0x0006ACFCU);
        write_be32(0x092EF4U + 12U, 0x0009DBF0U);
        write_be32(0x092EF4U + 16U, 0x000D1FC4U);
        write_be32(0x092EF4U + 20U, 0x00000000U);

        // 1. Slot handgun clear & stage-transition reset utilities (0x09280E..0x0928E1)
        const auto cs_in  = plan_player_clear_slot_to_handgun(0x0002U, false);
        const auto cs_p1  = plan_player_clear_slot_to_handgun(0x0000U, true);
        const auto cs_p2  = plan_player_clear_slot_to_handgun(0x0003U, true);
        if (cs_in.slot != 0U || cs_in.actor_address != 0x00101494U || cs_in.active || cs_in.clear_plan ||
            !cs_p1.active || !cs_p1.clear_plan || cs_p1.clear_plan->ammo_address != 0x0010C34CU ||
            cs_p2.slot != 1U || cs_p2.actor_address != 0x0010153CU || !cs_p2.clear_plan ||
            cs_p2.clear_plan->ammo_address != 0x0010C34EU) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto tr = plan_player_stage_transition_reset(
            true, kPlayerSpawnFreshInitHandler, 0x01U,
            true, kPlayerIdleTickHandler, 0x02U);
        const auto tr_none = plan_player_stage_transition_reset(
            false, kPlayerIdleTickHandler, 0x00U,
            false, kPlayerIdleTickHandler, 0x00U);
        if (tr.floor_y_address != 0x0010C354U || tr.floor_y_value != 0x0100U ||
            tr.p1.updated || tr.p1.handler != kPlayerSpawnFreshInitHandler || tr.p1.flags_14 != 0x01U ||
            !tr.p2.updated || tr.p2.handler != kPlayerSpawnStageRespawnHandler ||
            tr.p2.flags_14 != 0x82U || tr.p2.field_78 != 0U || tr.p2.field_79 != 0U ||
            tr_none.p1.updated || tr_none.p2.updated ||
            !is_player_stage_respawn_pending(kPlayerSpawnStageRespawnHandler) ||
            is_player_stage_respawn_pending(kPlayerSpawnFreshInitHandler)) {
            return stage_failure(__FILE__, __LINE__);
        }

        if (normalize_player_spawn_floor_y(0xFFFFU) != 0x0100U ||
            normalize_player_spawn_floor_y(0x0180U) != 0x0180U ||
            read_player_spawn_floor_y(0x0180U) != 0x0180U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto ci0 = increment_player_slot_counter(0U, 2U);
        const auto ci1 = increment_player_slot_counter(1U, 0xFEU);
        const auto cd0 = decrement_player_slot_counter(0U, 0U);
        const auto cd1 = decrement_player_slot_counter(1U, 3U);
        if (!ci0 || ci0->counter_address != 0x0010C340U || ci0->out_value != 3U ||
            !ci1 || ci1->counter_address != 0x0010C341U || ci1->out_value != 0xFFU ||
            increment_player_slot_counter(2U, 0U) ||
            !cd0 || cd0->out_value != 0U ||
            !cd1 || cd1->counter_address != 0x0010C341U || cd1->out_value != 2U ||
            decrement_player_slot_counter(2U, 1U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Spawn init & wait/dispatch (0x092C12..0x092DD7)
        const auto si_f = enter_player_spawn_init(kPlayerSpawnFreshInitHandler, 1U, 0x41U, 0x01U, 0x00U);
        const auto si_r = enter_player_spawn_init(kPlayerSpawnStageRespawnHandler, 1U, 0x41U, 0x01U, 0x04U);
        if (!si_f || !si_f->is_fresh_spawn || si_f->flags_13 != 0x40U || si_f->flags_14 != 0x81U ||
            si_f->field_5b != 0x02U || *si_f->field_64 != 0x8834U || *si_f->field_1e != 0x8834U ||
            *si_f->field_50 != 0x000F7714U || !si_f->calls_0929b2 || !si_f->calls_0929f2 ||
            !si_f->calls_0023ba || si_f->handler != kPlayerSpawnWaitDispatchHandler ||
            !si_r || si_r->is_fresh_spawn || si_r->field_5b != 0x04U || si_r->field_64 ||
            si_r->calls_0929b2 || si_r->handler != kPlayerSpawnWaitDispatchHandler ||
            enter_player_spawn_init(0x092C20U, 0U, 0U, 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto sw_wait1 = step_player_spawn_wait_dispatch(synth_p1, 1U, true, 0U, 0U, 0x08U, 0x80U, 0U, 2U, 0U);
        const auto sw_wait2 = step_player_spawn_wait_dispatch(synth_p1, 0U, false, 0U, 0U, 0x08U, 0x80U, 0U, 2U, 0U);
        const auto sw_veh   = step_player_spawn_wait_dispatch(synth_p1, 0U, true, 0U, 0U, 0x08U, 0x81U, 1U, 1U, 0U);
        const auto sw_m1    = step_player_spawn_wait_dispatch(synth_p1, 0U, true, 3U, 0U, 0x09U, 0x81U, 0U, 1U, 0U);
        const auto sw_m2    = step_player_spawn_wait_dispatch(synth_p1, 0U, true, 0U, 0U, 0x08U, 0x80U, 0U, 2U, 0U);
        const auto sw_m3    = step_player_spawn_wait_dispatch(synth_p1, 0U, true, 0U, 0U, 0x08U, 0x80U, 0U, 3U, 0U);
        const auto sw_m4    = step_player_spawn_wait_dispatch(synth_p1, 0U, true, 0U, 0U, 0x08U, 0x80U, 0U, 4U, 0x0044U);
        const auto sw_m5    = step_player_spawn_wait_dispatch(synth_p1, 0U, true, 0U, 0U, 0x08U, 0x80U, 0U, 5U, 0U);
        const auto sw_def   = step_player_spawn_wait_dispatch(synth_p1, 0U, true, 0U, 0U, 0x08U, 0x80U, 0U, 0U, 0U);
        if (!sw_wait1 || !sw_wait1->waited || sw_wait1->next_handler != kPlayerSpawnWaitDispatchHandler ||
            !sw_wait2 || !sw_wait2->waited || sw_wait2->next_handler != kPlayerSpawnWaitDispatchHandler ||
            !sw_veh || sw_veh->waited || *sw_veh->palette_id != 0x0376U || sw_veh->flags_14 != 0x01U ||
            sw_veh->next_handler != kPlayerVehicleSpawnEntryHandler ||
            !sw_m1 || *sw_m1->palette_id != 0x0070U || *sw_m1->field_78 != 0xFFU ||
            sw_m1->next_handler != kPlayerIdleEntryHandler ||
            !sw_m2 || sw_m2->next_handler != kPlayerParachuteEntryHandler ||
            !sw_m3 || sw_m3->next_handler != kPlayerVehicleSpawnEntryHandler ||
            !sw_m4 || *sw_m4->field_7e != 0x0044U || sw_m4->next_handler != kPlayerSpawnFloorProbeHandler ||
            !sw_m5 || sw_m5->next_handler != kPlayerDropSpawnEntryHandler ||
            !sw_def || sw_def->next_handler != kPlayerDropSpawnWithInitHandler ||
            step_player_spawn_wait_dispatch(synth_p1, 0U, true, 0U, 4U, 0U, 0U, 0U, 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. Floor probe & vehicle spawn entry/tick (0x092DD8..0x092F0B)
        const auto fp_a = step_player_spawn_floor_probe(0x0130U, 0x0100U, 0x0050U, true);
        const auto fp_b = step_player_spawn_floor_probe(0x0180U, 0x0100U, 0x0050U, false);
        if (!fp_a.calls_002ed6 || fp_a.probe_y_d0 != 0x0030U || fp_a.target_address != kPlayerDropSpawnWithInitHandler ||
            fp_b.probe_y_d0 != 0x0050U || fp_b.target_address != kPlayerDropSpawnEntryHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto vs_p1 = enter_player_vehicle_spawn(0U, 0x0120U, 0x0100U, 0x0140U);
        const auto vs_p2 = enter_player_vehicle_spawn(1U, 0x0120U, 0x0100U, 0x0140U);
        const auto vt_w  = step_player_vehicle_spawn_frame(synth_p1, 1U, 0U, 1U, kPlayerVehicleSpawnTickHandler);
        const auto vt_v1 = step_player_vehicle_spawn_frame(synth_p1, 0U, 0U, 1U, kPlayerVehicleSpawnTickHandler);
        const auto vt_v5 = step_player_vehicle_spawn_frame(synth_p1, 0U, 3U, 5U, kPlayerVehicleSpawnTickHandler);
        const auto vt_v6 = step_player_vehicle_spawn_frame(synth_p1, 0U, 0U, 6U, kPlayerVehicleSpawnTickHandler);
        if (!vs_p1.calls_002ed6 || !vs_p1.calls_09a062 || vs_p1.rel_x_d1 != 0x0020U ||
            vs_p1.actor_y_d1 != 0x0140U || vs_p1.field_7e != 0U ||
            vs_p2.field_7e != 15U || vs_p2.handler != kPlayerVehicleSpawnTickHandler ||
            !vt_w || vt_w->completed || vt_w->out_field_7e != 0U || vt_w->next_handler != kPlayerVehicleSpawnTickHandler ||
            !vt_v1 || !vt_v1->completed || *vt_v1->effect_spawn_handler != kPlayerInvulnEffectHandler ||
            *vt_v1->field_82 != 0x0078U || *vt_v1->field_64 != 0x8834U ||
            *vt_v1->vehicle_spawn_handler != 0x00087BE8U || *vt_v1->vehicle_spawn_parent_a1 != 0x001013ECU ||
            vt_v1->out_field_9c != 1U || vt_v1->next_handler != kPlayerIdleEntryHandler ||
            !vt_v5 || vt_v5->out_field_9c != 0U || vt_v5->vehicle_spawn_handler ||
            vt_v5->next_handler != kPlayerMummyIdleEntryHandler ||
            !vt_v6 || vt_v6->out_field_9c != 6U || vt_v6->vehicle_spawn_handler) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
