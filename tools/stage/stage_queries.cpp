#include "support.h"

int stage_stage_queries() {
    // Test Player pickup, ammo/grenade, food/fat, diet, mummy-cure, invuln & victory API (Slice M: P1 0x092462..0x09280D)
    {
        std::vector<std::uint8_t> synth_p1(0x092500U, 0U);
        auto write_be16 = [&](std::size_t offset, std::uint16_t value) {
            synth_p1[offset] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            synth_p1[offset + 1U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        const std::uint8_t caps[5]{1U, 2U, 1U, 255U, 255U};
        const std::uint16_t init_ammo[5]{30U, 30U, 30U, 200U, 200U};
        const std::uint16_t add_ammo[5]{10U, 20U, 15U, 150U, 150U};
        const std::uint16_t voices[5]{0x112FU, 0x112EU, 0x112CU, 0x112DU, 0x1130U};
        for (std::size_t i = 0; i < 5U; ++i) {
            synth_p1[0x092462U + i] = caps[i];
            write_be16(0x092468U + i * 2U, init_ammo[i]);
            write_be16(0x092472U + i * 2U, add_ammo[i]);
            write_be16(0x09247CU + i * 2U, voices[i]);
        }

        // 1. Weapon pickup (0x092486)
        const auto wp_in  = plan_player_weapon_pickup(synth_p1, 0U, 1U, false, 0U, 0xFFU, 0U);
        const auto wp_mum = plan_player_weapon_pickup(synth_p1, 1U, 1U, true, 3U, 0xFFU, 0U);
        const auto wp_new = plan_player_weapon_pickup(synth_p1, 0U, 3U, true, 0U, 0xFFU, 0U);
        const auto wp_add = plan_player_weapon_pickup(synth_p1, 1U, 3U, true, 2U, 3U, 900U);
        if (plan_player_weapon_pickup(synth_p1, 2U, 0U, true, 0U, 0U, 0U) ||
            plan_player_weapon_pickup(synth_p1, 0U, 5U, true, 0U, 0U, 0U) ||
            !wp_in || wp_in->carry || wp_in->clears_field_93 ||
            !wp_mum || wp_mum->carry || !wp_mum->clears_field_93 || wp_mum->actor_address != 0x0010153CU ||
            !wp_new || !wp_new->carry || *wp_new->shot_cap != 255U || !wp_new->clears_active_shots ||
            *wp_new->out_ammo_word != 200U || *wp_new->voice_sound_id != 0x112DU || *wp_new->field_92 != 1U ||
            !wp_add || !wp_add->carry || wp_add->clears_active_shots || *wp_add->out_ammo_word != 999U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Invuln timer (0x09253E) & victory state (0x092592)
        const auto inv_max = plan_player_set_all_invuln_timer(
            true, 0U, true, 0x0010U, 0x01U, 0x04U, false, 0U, 0U, 0U);
        const auto inv_cmp = plan_player_set_all_invuln_timer(
            false, 0x0040U, true, 0x0050U, 0x01U, 0x04U, true, 0x0040U, 0x02U, 0x04U);
        const auto vic = plan_player_set_all_victory_state(true, false);
        if (inv_max.requested_timer != 0xFFFFU || !inv_max.p1.updated || inv_max.p1.field_82 != 0xFFFFU ||
            inv_max.p1.flags_14 != 0x41U || inv_max.p1.flags_98 != 0x00U || inv_max.p2.updated ||
            inv_cmp.p1.updated || inv_cmp.p1.field_82 != 0x0050U ||
            !inv_cmp.p2.updated || inv_cmp.p2.field_82 != 0x0040U ||
            !vic.p1.updated || vic.p1.field_9d != 0xFFU || vic.p1.field_58 != 6U || vic.p2.updated) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. Grenade type (0x0925CC), ammo box (0x09262A), grenade ammo (0x092676), vehicle jump (0x0926EC)
        const auto gt_veh = plan_player_grenade_type_pickup(0U, 2U, true, 1U);
        const auto gt_bad = plan_player_grenade_type_pickup(0U, 3U, false, 1U);
        const auto gt_eq  = plan_player_grenade_type_pickup(0U, 2U, false, 2U);
        const auto gt_chg = plan_player_grenade_type_pickup(3U, 2U, false, 1U);
        const auto ab_no  = plan_player_ammo_box_pickup(0U, 5U, 10U, 20U);
        const auto ab_max = plan_player_ammo_box_pickup(0U, 1U, 999U, 20U);
        const auto ab_ok  = plan_player_ammo_box_pickup(3U, 1U, 990U, 20U);
        const auto ga_in  = plan_player_grenade_ammo_pickup(0U, false, 0U, 10U, 0U, 5U, 1U);
        const auto ga_v1  = plan_player_grenade_ammo_pickup(1U, true, 1U, 10U, 2U, 5U, 1U);
        const auto ga_max = plan_player_grenade_ammo_pickup(0U, true, 0U, 10U, 0U, 99U, 1U);
        const auto ga_ok  = plan_player_grenade_ammo_pickup(0U, true, 0U, 10U, 0U, 95U, 2U);
        if (!gt_veh.carry || !gt_veh.vehicle_consumed || gt_veh.calls_092676_with_10 ||
            gt_bad.carry || gt_bad.calls_092676_with_10 ||
            gt_eq.carry || !gt_eq.calls_092676_with_10 || gt_eq.writes_type ||
            !gt_chg.carry || gt_chg.slot != 1U || gt_chg.type_address != 0x0010C34BU ||
            !gt_chg.writes_type || gt_chg.out_type != 2U ||
            ab_no.carry || ab_max.carry || !ab_ok.carry || ab_ok.slot != 1U ||
            ab_ok.ammo_address != 0x0010C34EU || ab_ok.out_ammo_word != 999U || *ab_ok.sound_id != 0x1124U ||
            ga_in.carry || !ga_v1.carry || ga_v1.writes_grenades || ga_v1.returned_d1 != 2U ||
            ga_max.carry || ga_max.writes_grenades ||
            !ga_ok.carry || !ga_ok.writes_grenades || ga_ok.out_grenades != 99U ||
            ga_ok.returned_d1 != 2U || *ga_ok.sound_id != 0x1124U ||
            player_pickup_vehicle_jump_target() != 0x000D4378U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Food (0x0926F2), force fat (0x09273C), diet (0x09277E), mummy cure (0x0927CA)
        const auto fd_no  = plan_player_food_pickup(0U, 0x01U, 1U, 0x0700U);
        const auto fd_sub = plan_player_food_pickup(1U, 0x01U, 3U, 0x0600U);
        const auto fd_fat = plan_player_food_pickup(1U, 0x00U, 3U, 0x0680U);
        const auto ff_in  = plan_player_force_fat_state(0U, false, 0U);
        const auto ff_fat = plan_player_force_fat_state(0U, true, 2U);
        const auto ff_mum = plan_player_force_fat_state(0U, true, 3U);
        const auto ff_ok  = plan_player_force_fat_state(1U, true, 0U);
        const auto dt_no  = plan_player_diet_medicine_pickup(0U, true, 3U);
        const auto dt_ok  = plan_player_diet_medicine_pickup(3U, true, 2U);
        const auto mc_no  = plan_player_mummy_cure_pickup(0U, true, 2U);
        const auto mc_ok  = plan_player_mummy_cure_pickup(1U, true, 3U);
        if (fd_no.updates_fatness || fd_no.flags_98 != 0x11U || fd_no.field_92 ||
            !fd_sub.updates_fatness || fd_sub.out_fatness != 0x0700U || fd_sub.field_92 ||
            !fd_fat.updates_fatness || fd_fat.out_fatness != 0x0780U || *fd_fat.field_92 != 2U ||
            fd_fat.fatness_address != 0x0010C352U ||
            ff_in.carry || ff_fat.carry || ff_mum.carry ||
            !ff_ok.carry || !ff_ok.writes_group_91 || ff_ok.out_group_91 != 2U || ff_ok.actor_address != 0x0010153CU ||
            dt_no.carry || !dt_ok.carry || !dt_ok.clears_92_93_and_fatness || dt_ok.fatness_address != 0x0010C352U ||
            mc_no.carry || !mc_ok.carry || !mc_ok.clears_field_92 || mc_ok.actor_address != 0x0010153CU) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice N: Player Object Query, HUD, Aim, Melee Eligibility & Grenade Child Helpers (P1 0x092174..0x092461)
    {
        // 1. query_player_vehicle_or_airborne_falling (0x092174)
        const auto f_pre = query_player_vehicle_or_airborne_falling({true, 0U, true, 0U, 0U, -0x10000, 0U, 1U});
        const auto f_in = query_player_vehicle_or_airborne_falling({false, 0U, false, 0U, 0U, -0x10000, 0U, 1U});
        const auto f_dis = query_player_vehicle_or_airborne_falling({false, 1U, true, 0U, 0x80U, -0x10000, 0U, 1U});
        const auto f_veh = query_player_vehicle_or_airborne_falling({false, 1U, true, 0x40U, 0U, 0, 3U, 0x02U});
        const auto f_mum = query_player_vehicle_or_airborne_falling({false, 0U, true, 0U, 0U, -0x10000, 3U, 0U});
        const auto f_vy0 = query_player_vehicle_or_airborne_falling({false, 0U, true, 0U, 0U, 0, 0U, 0U});
        const auto f_gnd = query_player_vehicle_or_airborne_falling({false, 0U, true, 0x40U, 0U, -0x10000, 0U, 0U});
        const auto f_air = query_player_vehicle_or_airborne_falling({false, 0U, true, 0x01U, 0U, -1, 2U, 0U});
        if (f_pre.actor_address != 0U || f_pre.carry || f_pre.d0_result != -1 ||
            f_in.actor_address != 0x00101494U || f_in.carry || f_in.d0_result != -1 ||
            f_dis.actor_address != 0x0010153CU || f_dis.carry || f_dis.d0_result != -1 ||
            f_veh.actor_address != 0x0010153CU || !f_veh.carry || f_veh.d0_result != 2 ||
            f_mum.carry || f_mum.d0_result != -1 ||
            f_vy0.carry || f_vy0.d0_result != -1 ||
            f_gnd.carry || f_gnd.d0_result != -1 ||
            f_air.actor_address != 0x00101494U || !f_air.carry || f_air.d0_result != 0) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. read_player_state_group (0x0921DE)
        const auto sg0 = read_player_state_group(0U, 0x02U, 0x03U);
        const auto sg1 = read_player_state_group(0xFFU, 0x02U, 0x03U);
        if (sg0.actor_address != 0x00101494U || sg0.state_group_91 != 0x02U ||
            sg1.actor_address != 0x0010153CU || sg1.state_group_91 != 0x03U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. query_player_invuln_blink_flags (0x0921F2)
        const auto iv_in = query_player_invuln_blink_flags({0U, false, 0U, 0x11U, 0x04U});
        const auto iv_dis = query_player_invuln_blink_flags({1U, true, 0x80U, 0x11U, 0x04U});
        const auto iv_zero = query_player_invuln_blink_flags({0U, true, 0U, 0U, 0U});
        const auto iv_low = query_player_invuln_blink_flags({0U, true, 0U, 0x0FU, 0U});
        const auto iv_even = query_player_invuln_blink_flags({0U, true, 0U, 0x10U, 0x04U});
        const auto iv_odd = query_player_invuln_blink_flags({3U, true, 0U, 0x11U, 0x04U});
        if (iv_in.actor_address != 0x00101494U || iv_in.invuln_active_d1 != 0U || iv_in.flag_98_bit2_d2 != 0U || iv_in.blink_odd_d3 != 0U ||
            iv_dis.actor_address != 0x0010153CU || iv_dis.invuln_active_d1 != 0U || iv_dis.flag_98_bit2_d2 != 0U || iv_dis.blink_odd_d3 != 0U ||
            iv_zero.invuln_active_d1 != 0U || iv_zero.flag_98_bit2_d2 != 0U || iv_zero.blink_odd_d3 != 0U ||
            iv_low.invuln_active_d1 != 0xFFU || iv_low.flag_98_bit2_d2 != 0U || iv_low.blink_odd_d3 != 0U ||
            iv_even.invuln_active_d1 != 0xFFU || iv_even.flag_98_bit2_d2 != 0xFFU || iv_even.blink_odd_d3 != 0U ||
            iv_odd.actor_address != 0x0010153CU || iv_odd.invuln_active_d1 != 0xFFU || iv_odd.flag_98_bit2_d2 != 0xFFU || iv_odd.blink_odd_d3 != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. read_player_weapon_id_indexed (0x09224A)
        const auto wi0 = read_player_weapon_id_indexed(0x0002U, 0x05U, 0x09U);
        const auto wi1 = read_player_weapon_id_indexed(0x0003U, 0x05U, 0x09U);
        if (wi0.slot != 0U || wi0.ram_address != 0x0010C346U || wi0.weapon_id_d7 != 0x05U ||
            wi1.slot != 1U || wi1.ram_address != 0x0010C348U || wi1.weapon_id_d7 != 0x09U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. compute_player_aim_angle (0x09225A)
        const auto aa_r_ff = compute_player_aim_angle({0U, 0x00U, 0xFFU, 10});
        const auto aa_l_0  = compute_player_aim_angle({1U, 0x01U, 0x00U, 0});
        const auto aa_r_up = compute_player_aim_angle({0U, 0x00U, 0x00U, 1});
        const auto aa_l_up = compute_player_aim_angle({0U, 0x01U, 0x00U, 1});
        const auto aa_r_dn = compute_player_aim_angle({0U, 0x00U, 0x00U, -1});
        const auto aa_l_dn = compute_player_aim_angle({0U, 0x01U, 0x00U, -1});
        if (aa_r_ff.actor_address != 0x00101494U || aa_r_ff.angle_d1 != 0x00U ||
            aa_l_0.actor_address != 0x0010153CU || aa_l_0.angle_d1 != 0x80U ||
            aa_r_up.angle_d1 != 0x3CU || aa_l_up.angle_d1 != 0x44U ||
            aa_r_dn.angle_d1 != 0xC4U || aa_l_dn.angle_d1 != 0xBCU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. query_player_melee_target_eligible (0x0922A6)
        const auto mt_in = query_player_melee_target_eligible({0U, 0U, false, 0x40U, 0U, 0U, 0x0010U});
        const auto mt_f1 = query_player_melee_target_eligible({0U, 1U, true, 0x40U, 0U, 0U, 0x0010U});
        const auto mt_f2 = query_player_melee_target_eligible({0U, 0U, true, 0x41U, 0U, 0U, 0x0010U});
        const auto mt_ds = query_player_melee_target_eligible({0U, 0U, true, 0x40U, 0x80U, 0U, 0x0010U});
        const auto mt_ug = query_player_melee_target_eligible({0U, 0U, true, 0x00U, 0U, 0U, 0x0010U});
        const auto mt_g3 = query_player_melee_target_eligible({0U, 0U, true, 0x40U, 0U, 3U, 0x0010U});
        const auto mt_g2 = query_player_melee_target_eligible({0U, 0U, true, 0x40U, 0U, 2U, 0x0010U});
        const auto mt_m0 = query_player_melee_target_eligible({0U, 0U, true, 0x40U, 0U, 0U, 0x0000U});
        const auto mt_mx = query_player_melee_target_eligible({0U, 0U, true, 0x40U, 0U, 0U, 0x0011U});
        const auto mt_ok_r = query_player_melee_target_eligible({0U, 0U, true, 0x40U, 0U, 0U, 0x0010U});
        const auto mt_ok_l = query_player_melee_target_eligible({1U, 0x80U, true, 0x41U, 0U, 0U, 0x0010U});
        if (mt_in.eligible || mt_in.mask_address != 0U || mt_in.d0_result != -1 ||
            mt_f1.eligible || mt_f2.eligible || mt_ds.eligible || mt_ug.eligible ||
            mt_g3.eligible || mt_g2.eligible ||
            mt_m0.eligible || mt_m0.mask_address != player_slot_mask_address(0U) ||
            mt_mx.eligible || mt_mx.mask_address != player_slot_mask_address(0U) ||
            !mt_ok_r.eligible || mt_ok_r.d0_result != 0 || mt_ok_r.actor_address != 0x00101494U ||
            !mt_ok_l.eligible || mt_ok_l.d0_result != 0 || mt_ok_l.actor_address != 0x0010153CU ||
            mt_ok_l.mask_address != player_slot_mask_address(1U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 7. query_player_hud_ammo (0x092324)
        const auto ha_0 = query_player_hud_ammo({0U, 0U, 0x0123U});
        const auto ha_5 = query_player_hud_ammo({1U, 5U, 0x0099U});
        const auto ha_1 = query_player_hud_ammo({0U, 1U, 0x0123U});
        const auto ha_2 = query_player_hud_ammo({1U, 2U, 0x0123U});
        if (!ha_0.use_player_ammo || ha_0.ammo_ram_address != 0x0010C34CU || ha_0.ammo_d7 != 0x0123U ||
            !ha_5.use_player_ammo || ha_5.ammo_ram_address != 0x0010C34EU || ha_5.ammo_d7 != 0x0099U ||
            ha_1.use_player_ammo || ha_1.ammo_ram_address != 0U || ha_1.ammo_d7 != 0xFFFFU ||
            ha_2.use_player_ammo || ha_2.ammo_ram_address != 0U || ha_2.ammo_d7 != 0xFFFFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 8. read_player_direct_grenade_info (0x0923B0) & query_player_hud_grenade_info (0x09234C)
        const auto dg = read_player_direct_grenade_info(3U, 10U, 2U);
        const auto hg_0 = query_player_hud_grenade_info({0U, 0U, 4U, 1U, 0U, 0U, 10U, 0U});
        const auto hg_2 = query_player_hud_grenade_info({1U, 2U, 4U, 1U, 0U, 0U, 7U, 1U});
        const auto hg_5 = query_player_hud_grenade_info({0U, 5U, 4U, 1U, 0U, 0U, 9U, 2U});
        const auto hg_1m0 = query_player_hud_grenade_info({0U, 1U, 6U, 3U, 0x0000U, 0x40U, 10U, 0U});
        const auto hg_1ug = query_player_hud_grenade_info({0U, 1U, 6U, 3U, 0x0002U, 0x00U, 10U, 0U});
        const auto hg_1ok = query_player_hud_grenade_info({1U, 1U, 6U, 3U, 0x0002U, 0x40U, 12U, 1U});
        const auto hg_3 = query_player_hud_grenade_info({0U, 3U, 8U, 2U, 0x0002U, 0x40U, 10U, 0U});
        if (dg.slot_d7 != 1U || dg.count_ram_address != 0x0010C349U || dg.type_ram_address != 0x0010C34BU ||
            dg.grenade_count_d0 != 10U || dg.grenade_type_d1 != 2U ||
            !hg_0.use_player_grenades || hg_0.checked_slot_mask || hg_0.count_d0 != 10U || hg_0.type_d1 != 0U ||
            !hg_2.use_player_grenades || hg_2.count_d0 != 7U || hg_2.type_d1 != 1U ||
            !hg_5.use_player_grenades || hg_5.count_d0 != 9U || hg_5.type_d1 != 2U ||
            hg_1m0.use_player_grenades || !hg_1m0.checked_slot_mask || hg_1m0.actor_address != 0U ||
            hg_1m0.count_d0 != 6U || hg_1m0.type_d1 != 3U ||
            hg_1ug.use_player_grenades || !hg_1ug.checked_slot_mask || hg_1ug.actor_address != 0x00101494U ||
            hg_1ug.count_d0 != 6U || hg_1ug.type_d1 != 3U ||
            !hg_1ok.use_player_grenades || !hg_1ok.checked_slot_mask || hg_1ok.actor_address != 0x0010153CU ||
            hg_1ok.count_d0 != 12U || hg_1ok.type_d1 != 1U || !hg_1ok.direct_result ||
            hg_3.use_player_grenades || hg_3.checked_slot_mask || hg_3.count_d0 != 8U || hg_3.type_d1 != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 9. check_player_shot_cap_two (0x0923C8)
        const auto sc0 = check_player_shot_cap_two(3U, 0U, 0U);
        const auto sc1 = check_player_shot_cap_two(0U, 1U, 1U);
        const auto sc2 = check_player_shot_cap_two(0U, 1U, 2U);
        const auto sc3 = check_player_shot_cap_two(0U, 1U, 3U);
        if (sc0.masked_slot_d0 != 1U || sc0.counter_address != 0x0010C340U || !sc0.below_cap_carry || sc0.equal_cap_zero ||
            sc1.counter_address != 0x0010C341U || !sc1.below_cap_carry || sc1.equal_cap_zero ||
            sc2.below_cap_carry || !sc2.equal_cap_zero ||
            sc3.below_cap_carry || sc3.equal_cap_zero) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 10. plan_player_consume_and_spawn_grenade_child (0x0923D8)
        const auto gs_empty = plan_player_consume_and_spawn_grenade_child({0U, 0x00U, 0U, 0U, 0x12U});
        const auto gs_norm = plan_player_consume_and_spawn_grenade_child({0U, 0x00U, 5U, 0U, 0x34U});
        const auto gs_fat = plan_player_consume_and_spawn_grenade_child({1U, 0x00U, 1U, 2U, 0x56U});
        const auto gs_inf = plan_player_consume_and_spawn_grenade_child({3U, 0x04U, 0U, 3U, 0x78U});
        if (gs_empty.spawned || gs_empty.decremented_grenade || gs_empty.grenade_ram_address != 0x0010C348U ||
            !gs_norm.spawned || !gs_norm.decremented_grenade || gs_norm.next_grenade_count != 4U ||
            gs_norm.player_actor_address != 0x00101494U || gs_norm.child_routine_address != 0x00004D94U ||
            gs_norm.child_spawn_arg_d0 != 0x000EU || gs_norm.child_spawn_anchor_a1 != 0x001013ECU ||
            gs_norm.child_field_5b != 0x34U || gs_norm.child_field_6c_word != 0U ||
            gs_norm.tail_d0_byte != 0U || gs_norm.tail_jump_address != 0x0009A2C4U ||
            !gs_fat.spawned || !gs_fat.decremented_grenade || gs_fat.next_grenade_count != 0U ||
            gs_fat.player_actor_address != 0x0010153CU || gs_fat.child_routine_address != 0x00004D28U ||
            gs_fat.grenade_ram_address != 0x0010C349U || gs_fat.child_field_6c_word != 1U ||
            !gs_inf.spawned || gs_inf.decremented_grenade || gs_inf.next_grenade_count != 0U ||
            gs_inf.child_routine_address != 0x00004D94U || gs_inf.child_field_5b != 0x78U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice O: Player Object Module FX Actors & Animation Scripts (P1 0x096278..0x0966F3)
    {
        // 1. Mummy wrap FX (0x0963C0..0x096425)
        const auto mw_entry = plan_player_mummy_wrap_fx_entry();
        const auto mw_keep = step_player_mummy_wrap_fx_frame({0x0123U, 0x45U, false});
        const auto mw_end = step_player_mummy_wrap_fx_frame({0x0234U, 0x56U, true});
        if (mw_entry.palette_id != 0x00B0U || mw_entry.palette_arg_d1 != 0U ||
            mw_entry.anim_script_a1 != 0x00096278U || mw_entry.anim_speed_d0 != 0x0100U ||
            mw_entry.field_5e != 0U || mw_entry.align_routine != 0x00003076U ||
            mw_entry.sound_id != 0x1085U || mw_entry.next_handler != 0x000963FEU ||
            mw_keep.out_self_field_1e != 0x0123U || mw_keep.out_parent_field_5e != 0x45U ||
            !mw_keep.calls_motion_refresh_2ed6 || mw_keep.despawns || mw_keep.despawn_address != 0U ||
            mw_end.out_self_field_1e != 0x0234U || mw_end.out_parent_field_5e != 0x56U ||
            !mw_end.despawns || mw_end.despawn_address != 0x000023B0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Landing dust FX (0x096464..0x0964AD)
        const auto ld_entry = plan_player_landing_dust_fx_entry();
        const auto ld_keep = step_player_landing_dust_fx_frame(0x0000U, false);
        const auto ld_end = step_player_landing_dust_fx_frame(0x0020U, true);
        if (ld_entry.anim_script_a1 != 0x00096426U || ld_entry.anim_speed_d0 != 0x0100U ||
            ld_entry.palette_id != 0x002DU || ld_entry.palette_arg_d1 != 0U ||
            ld_entry.next_handler != 0x00096488U ||
            ld_keep.out_self_field_1e != 0xFFFFU || !ld_keep.calls_motion_refresh_2ed6 ||
            ld_keep.despawns || ld_keep.despawn_address != 0U ||
            ld_end.out_self_field_1e != 0x001FU || !ld_end.despawns ||
            ld_end.despawn_address != 0x000023B0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. Bouncing debris/hat/helmet FX (0x0964AE..0x09656F + 0x090E54 table)
        std::vector<std::uint8_t> fx_p1(0x096700U, 0U);
        auto write_be16 = [&](std::size_t offset, std::uint16_t value) {
            fx_p1[offset] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            fx_p1[offset + 1U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        auto write_be32 = [&](std::size_t offset, std::uint32_t value) {
            fx_p1[offset] = static_cast<std::uint8_t>((value >> 24U) & 0xFFU);
            fx_p1[offset + 1U] = static_cast<std::uint8_t>((value >> 16U) & 0xFFU);
            fx_p1[offset + 2U] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
            fx_p1[offset + 3U] = static_cast<std::uint8_t>(value & 0xFFU);
        };
        write_be16(0x090E54U + 0U, 0x0376U);
        write_be16(0x090E54U + 2U, 0x0377U);
        write_be16(0x090E54U + 4U, 0x0004U);
        write_be16(0x090E54U + 6U, 0x0005U);
        write_be32(0x0964AEU + 0U, 0x002F8B16U);
        write_be32(0x0964AEU + 4U, 0x002F8B16U);
        write_be32(0x0964AEU + 8U, 0x002F8B94U);
        write_be32(0x0964AEU + 12U, 0x002F8B94U);

        const auto db_r0 = plan_player_debris_fx_entry(fx_p1, 0U, 0x00U, 0x11112222, 0x33334444);
        const auto db_l2 = plan_player_debris_fx_entry(fx_p1, 2U, 0x01U, 0x00001234, 0x00005678);
        const auto db_3 = plan_player_debris_fx_entry(fx_p1, 3U, 0x00U);
        const auto db_oob = plan_player_debris_fx_entry(std::span<const std::uint8_t>(fx_p1).first(0x0964AEU), 0U, 0U);
        if (!db_r0 || db_r0->anim_script_a1 != 0x002F8B16U || db_r0->palette_id != 0x0376U ||
            db_r0->out_velocity_x_30 != 0x00042222 || db_r0->out_velocity_y_34 != 0x00044444 ||
            db_r0->out_bounce_count_7e != 1U || db_r0->next_handler != 0x00096514U ||
            !db_l2 || db_l2->anim_script_a1 != 0x002F8B94U || db_l2->palette_id != 0x0004U ||
            db_l2->out_velocity_x_30 != static_cast<std::int32_t>(0xFFFC1234U) ||
            db_l2->out_velocity_y_34 != 0x00045678 ||
            !db_3 || db_3->palette_id != 0x0005U || db_oob) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto dt_air = step_player_debris_fx_frame({0x00040000, 0x00040000, 0x00U, 1U, 0x0100U});
        const auto dt_b1 = step_player_debris_fx_frame({0x00040000, 0x00040000, 0x40U, 1U, 0x0120U});
        const auto dt_b2 = step_player_debris_fx_frame({0x00020000, -0x00020000, 0x40U, 0U, 0x0200U});
        const auto dt_y_low = step_player_debris_fx_frame({0x00000000, 0x00000000, 0x00U, 1U, 0x00FFU});
        const auto dt_y_wrap_ok = step_player_debris_fx_frame({0x00000000, 0x00000000, 0x00U, 1U, 0x80FFU});
        const auto dt_y_wrap_end = step_player_debris_fx_frame({0x00000000, 0x00000000, 0x00U, 1U, 0x8100U});
        // vx=0x40000: 0x40000 - 0x4000 = 0x3C000
        // vy=0x40000: diff = 0xFFF00000 - 0x40000 = -0x140000; diff>>4 = -0x14000; eased_vy = 0x2C000
        if (dt_air.eased_velocity_x_30 != 0x0003C000 || dt_air.pre_collision_vy_34 != 0x0002C000 ||
            dt_air.out_velocity_y_34 != 0x0002C000 || dt_air.out_bounce_count_7e != 1U ||
            dt_air.bounced || !dt_air.ran_anim_vm_2a4e || dt_air.despawns || dt_air.despawn_address != 0U ||
            dt_b1.out_velocity_y_34 != -0x0002C000 || dt_b1.out_bounce_count_7e != 0U ||
            !dt_b1.bounced || !dt_b1.ran_anim_vm_2a4e || dt_b1.despawns ||
            dt_b2.bounced || dt_b2.ran_anim_vm_2a4e || dt_b2.out_bounce_count_7e != 0xFFU ||
            !dt_b2.despawns || dt_b2.despawn_address != 0x000023B0U ||
            !dt_y_low.despawns || dt_y_low.despawn_address != 0x000023B0U ||
            dt_y_wrap_ok.despawns || !dt_y_wrap_end.despawns) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. 1P/2P indicator arrow FX (0x096658..0x0966F3)
        const auto ar_p1 = plan_player_indicator_arrow_fx_entry(0U);
        const auto ar_p2 = plan_player_indicator_arrow_fx_entry(1U);
        const auto ar_wait0 = step_player_indicator_arrow_fx_wait_grounded(0x01U);
        const auto ar_wait1 = step_player_indicator_arrow_fx_wait_grounded(0x41U);
        const auto ar_t0 = step_player_indicator_arrow_fx_frame(0x0120U, 0x00C8U, false);
        const auto ar_t1 = step_player_indicator_arrow_fx_frame(0x0124U, 0x00CCU, true);
        if (ar_p1.out_field_64 != 0xFFFEU || ar_p1.out_field_1e != 0xFFFEU ||
            ar_p1.palette_id != 0x02A3U || ar_p1.anim_script_a1 != 0x00096570U ||
            ar_p1.next_handler != 0x000966B6U ||
            ar_p2.palette_id != 0x02A2U || ar_p2.anim_script_a1 != 0x000965E4U ||
            ar_p2.next_handler != 0x000966B6U ||
            ar_wait0.parent_grounded || ar_wait0.advances_to_tick || ar_wait0.next_handler != 0x000966B6U ||
            !ar_wait1.parent_grounded || !ar_wait1.advances_to_tick || ar_wait1.next_handler != 0x000966CCU ||
            ar_t0.helper_routine != 0x0008091CU || ar_t0.out_x_3c != 0x0120U || ar_t0.out_y_40 != 0x00C8U ||
            ar_t0.despawns || ar_t0.despawn_address != 0U ||
            ar_t1.out_x_3c != 0x0124U || ar_t1.out_y_40 != 0x00CCU ||
            !ar_t1.despawns || ar_t1.despawn_address != 0x000023B0U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice P: Stage Layer Management, Scrolling, Sprite-Hide & Window Clipping (P1 0x0966F4..0x096C61)
    {
        // 1. update_stage_layer_column_heights (0x0966F4)
        const std::array<StageLayerHeightRecord, 4> records{{
            {0U, 2, 12U},
            {4U, -1, 0x20U},
            {8U, 0, 8U},
            {100U, 0, 1U},
        }};
        StageLayerColumnHeightState h_noop{0xFFFFFFFFU, 16U, 4, 0x08U, {}};
        h_noop.column_heights_40[0] = 0x1234U;
        if (update_stage_layer_column_heights(h_noop, records, 0U, 1U, 0U) != 0xFFFFFFFFU ||
            h_noop.column_heights_40[0] != 0x1234U) {
            return stage_failure(__FILE__, __LINE__);
        }

        StageLayerColumnHeightState h_state{0U, 10U, 4, 0x08U, {}};
        h_state.column_heights_40.fill(0xABCDU);
        // Null table sets 0x0021 inside bounds, clears lo byte out of bounds (bits & 0x08)
        if (update_stage_layer_column_heights(h_state, {}, 8U, 4U, 30U) != 0U ||
            h_state.column_heights_40[30] != 0x0021U ||
            h_state.column_heights_40[31] != 0x0021U ||
            h_state.column_heights_40[0] != 0xAB00U ||
            h_state.column_heights_40[1] != 0xAB00U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Record walk forward and backward (1-based cursor 3=records[2] -> 1=records[0] -> 3=records[2]), 12-bit signed col
        StageLayerColumnHeightState h_rec{3U, 12U, 3, 0x00U, {}};
        // raw_col = 0x0FFF (-1 in 12-bit), count = 10 -> col -1 (oob >= 12), 0..8
        // For idx 0 (cols 0..3): y = (1 - 2) + 3 = 2, hi = (2<<3)=0x10 -> 0x100C
        // For idx 1 (cols 4..7): height=0x20 >= 0x20 -> 0x0021
        // For idx 2 (col 8): y = (1 - 0) + 3 = 4, hi = (4<<3)=0x20 -> 0x2008
        h_rec.column_heights_40[5] = 0x55AAU;
        const auto next_cur = update_stage_layer_column_heights(h_rec, records, 0x0FFFU, 10U, 5U);
        if (next_cur != 3U ||
            h_rec.column_heights_40[5] != 0x55AAU ||
            h_rec.column_heights_40[6] != 0x100CU ||
            h_rec.column_heights_40[10] != 0x0021U ||
            h_rec.column_heights_40[14] != 0x2008U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. reset_stage_layer_state, clear_vram_strips, hide_sprites, noop_stub, enable_flag, clear_height_bytes
        stage_layer_noop_stub();
        const auto rs_pos = reset_stage_layer_state(0x0010);
        const auto rs_neg = reset_stage_layer_state(-1);
        if (rs_pos.scale_x_26 != 0x0100 || rs_pos.scale_y_28 != 0x0100 ||
            rs_pos.flags_80_before_hide != 0x06U || rs_pos.flags_80_after_hide != 0x06U ||
            !rs_pos.clear_vram_plan.emitted_writes ||
            rs_pos.clear_vram_plan.start_vram_address != 0x0440U ||
            rs_pos.clear_vram_plan.word_count != 2048U ||
            !rs_pos.clear_vram_plan.kicks_watchdog ||
            !rs_pos.hide_sprites_plan.emitted_writes ||
            rs_pos.hide_sprites_plan.writes[0].vram_address != 0x8211U ||
            rs_pos.hide_sprites_plan.writes[0].data != 0x0000U ||
            rs_pos.hide_sprites_plan.writes[1].vram_address != 0x8011U ||
            rs_pos.hide_sprites_plan.writes[1].data != 0x0FFFU ||
            rs_pos.hide_sprites_plan.writes[62].vram_address != 0x8230U ||
            rs_pos.hide_sprites_plan.writes[63].vram_address != 0x8030U ||
            rs_neg.clear_vram_plan.emitted_writes || rs_neg.clear_vram_plan.kicks_watchdog ||
            rs_neg.hide_sprites_plan.emitted_writes ||
            enable_stage_layer_flag(0x06U) != 0x07U) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::array<std::uint16_t, 32> clr_cols{};
        clr_cols[0] = 0x1234U;
        clr_cols[31] = 0xABFFU;
        clear_stage_layer_column_height_bytes(clr_cols);
        if (clr_cols[0] != 0x1200U || clr_cols[31] != 0xAB00U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. shift_stage_layer_origin (0x096AAA) & compute_stage_layer_tile_coords (0x096AD2)
        const auto sh = shift_stage_layer_origin(0x07FF, -2048, 12, -5, 1, -1);
        const auto tc = compute_stage_layer_tile_coords(10, 20, 5, 8);
        if (sh.origin_x_30 != -2048 || sh.origin_y_32 != 2047 ||
            sh.window_x_34 != 12 || sh.window_y_36 != -5 ||
            sh.tail_branch_address != 0x00096F36U ||
            tc.col_d4 != 15 || tc.row_d5 != 12) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. advance_stage_layer_scroll_velocity (0x096AEA) & set_stage_layer_position (0x096B12)
        MotionNode layer_node{};
        set_stage_layer_position(layer_node, 0x00100000U, 0x00200000U, std::nullopt, 1U);
        if (layer_node.world_x != 0x00100000U || layer_node.world_y != 0x00200000U ||
            layer_node.previous_x != 0x00100000U || layer_node.previous_y != 0x00200000U ||
            layer_node.fractional_carry != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // dx = 0x00020000 (>>8 = 0x200), scale_x = 0x0080 -> vx = 0x00010000; dy = -0x00010000, scale_y = 0x0100 -> vy = -0x00010000
        advance_stage_layer_scroll_velocity(layer_node, 0x0080, 0x0100, 0x00020000, -0x00010000, std::nullopt, 2U);
        if (layer_node.velocity_x != 0x00010000U ||
            layer_node.velocity_y != 0xFFFF0000U ||
            layer_node.world_x != 0x00110000U ||
            layer_node.world_y != 0x001F0000U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. check_stage_layer_rect_visible (0x096BD0) & clip_stage_layer_window_rect (0x096C10)
        // window_x = 10, window_y = 20: in bounds requires dst <= window and (window - dst) + size < 32
        const auto rv_ok = check_stage_layer_rect_visible(10, 20, 8, 6, 8, 18);
        const auto rv_x = check_stage_layer_rect_visible(10, 20, 8, 6, 12, 18);
        const auto rv_y = check_stage_layer_rect_visible(10, 20, 8, 6, 8, -10);
        const auto rv_xy = check_stage_layer_rect_visible(10, 20, 8, 6, -20, 25);
        if (rv_ok.flags_d7 != 0x0000U || rv_ok.x_out_of_bounds || rv_ok.y_out_of_bounds ||
            rv_x.flags_d7 != 0xFF00U || !rv_x.x_out_of_bounds || rv_x.y_out_of_bounds ||
            rv_y.flags_d7 != 0x00FFU || rv_y.x_out_of_bounds || !rv_y.y_out_of_bounds ||
            rv_xy.flags_d7 != 0xFFFFU || !rv_xy.x_out_of_bounds || !rv_xy.y_out_of_bounds) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto cl_ok = clip_stage_layer_window_rect(10, 20, 3, 7, 10, 8, 8, 18);
        const auto cl_rb = clip_stage_layer_window_rect(10, 20, 3, 7, 35, 35, 8, 18);
        const auto cl_gone = clip_stage_layer_window_rect(10, 20, 0, 0, 2, 4, 8, 18);
        if (!cl_ok.visible || cl_ok.map_x_d0 != 5 || cl_ok.map_y_d1 != 5 ||
            cl_ok.width_d2 != 8 || cl_ok.height_d3 != 6 ||
            cl_ok.dst_x_d4 != 10 || cl_ok.dst_y_d5 != 20 ||
            cl_ok.next_address != 0x00096C62U ||
            !cl_rb.visible || cl_rb.map_x_d0 != 5 || cl_rb.map_y_d1 != 5 ||
            cl_rb.width_d2 != 32 || cl_rb.height_d3 != 32 ||
            cl_rb.dst_x_d4 != 10 || cl_rb.dst_y_d5 != 20 ||
            cl_gone.visible || cl_gone.next_address != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice Q: Stage Layer Scroll Streamer, Blank-Rect Clear, Pixel Latch & LSPC Emitter (P1 0x096D68..0x09745D)
    {
        // 1. plan_stage_map_clear_rect_vram (0x096D68), exit target (0x096E38), return carry (0x096E70)
        std::array<std::uint16_t, 32> clear_heights{};
        clear_heights[31] = 0x0800U; // hi_byte = 0x08 -> >> 2 = 2
        clear_heights[0] = 0x0400U;  // hi_byte = 0x04 -> >> 2 = 1
        const auto clr_empty = plan_stage_map_clear_rect_vram(0x0010, clear_heights, 0U, 2U, 0U, 0U);
        const auto clr_rect = plan_stage_map_clear_rect_vram(0x0010, clear_heights, 2U, 2U, 31U, 31U);
        // base2 = (0x10+1)<<1 = 0x22.
        // col 0: ring_x=31 (col2=0x3E), slot=31 -> row_off = ((2 + 62) & 0x3E) = 0, strip_base = (0x22+0x3E)<<5 = 0x0C00 -> 0x0C00, 0x0C01, 0x0C02, 0x0C03
        // col 1: ring_x wraps (col2=0), slot=0 -> row_off = ((1 + 62) & 0x3E) = 0x3E, strip_base = (0x22+0)<<5 = 0x0440 -> 0x047E, 0x047F, 0x0440, 0x0441
        if (clr_empty.watchdog_kick_count != 0U || !clr_empty.writes.empty() ||
            clr_rect.watchdog_kick_count != 2U || clr_rect.writes.size() != 8U ||
            clr_rect.writes[0].vram_address != 0x0C00U || clr_rect.writes[0].data != 0U ||
            clr_rect.writes[3].vram_address != 0x0C03U ||
            clr_rect.writes[4].vram_address != 0x047EU ||
            clr_rect.writes[7].vram_address != 0x0441U ||
            stage_terrain_upload_exit_target() != 0x00096E70U ||
            !stage_map_upload_return_carry(true) ||
            stage_map_upload_return_carry(false)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. plan_stage_layer_draw_rect_and_sync (0x096E7C) & plan_stage_layer_full_redraw (0x096ED0)
        const auto dr_null = plan_stage_layer_draw_rect_and_sync(0U, 10, 20, 0U, 0U, 3, 4, 5, 6);
        const auto dr_ok = plan_stage_layer_draw_rect_and_sync(0x0004E1D0U, 10, 20, 0U, 0U, 3, 4, 5, 6);
        // stage_window_origin(0, 0) = (-4, +8); dst = (3+10=13, -4+20=16)
        const auto fr_null = plan_stage_layer_full_redraw(0U, 10, 20, 0U, 0U);
        const auto fr_ok = plan_stage_layer_full_redraw(0x0004E1D0U, 10, 20, 0U, 0U);
        // origin=(-4, 8): dst=(-4, 39), map=(-14, -(39-20)=-19)
        if (dr_null.executed || !dr_ok.executed ||
            dr_ok.rect.dst_x_d4 != 13 || dr_ok.rect.dst_y_d5 != 16 ||
            dr_ok.window_x_34 != -4 || dr_ok.window_y_36 != 8 ||
            !dr_ok.rect.updates_column_heights || !dr_ok.rect.calls_clip_and_upload ||
            fr_null.executed || fr_null.kicks_watchdog ||
            !fr_ok.executed || !fr_ok.kicks_watchdog ||
            fr_ok.window_x_34 != -4 || fr_ok.window_y_36 != 8 ||
            fr_ok.rect.width_d2 != 32U || fr_ok.rect.height_d3 != 32U ||
            fr_ok.rect.dst_x_d4 != -4 || fr_ok.rect.dst_y_d5 != 39 ||
            fr_ok.rect.map_x_d0 != -14 || fr_ok.rect.map_y_d1 != -19) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. plan_stage_layer_scroll_update (0x096F36)
        const auto su_null = plan_stage_layer_scroll_update({0U, 0U, 0U, 0, 0, -4, 8, -4, 8, 0x07U});
        const auto su_same = plan_stage_layer_scroll_update({0x4E1D0U, 0U, 0U, 0, 0, -4, 8, -4, 8, 0x07U});
        // Scroll right/up: world = (0x00200000, 0x00100000) -> origin = (-6, +7)
        // dx = -4 - (-6) = +2 (>0 -> left edge strip at strip_x=-6, w=2), dy = 8 - 7 = +1 (>0 -> strip_y=7+1=8, h=1)
        const auto su_lu = plan_stage_layer_scroll_update({0x4E1D0U, 0x00200000U, 0x00100000U, 0, 0, -4, 8, -4, 8, 0x07U});
        // Scroll left/down: world = (-0x00200000, -0x00100000) -> origin = (-2, +9)
        // dx = -4 - (-2) = -2 (<0 -> right edge strip_w=2, strip_x=-2-2+32=28), flags_80 bit 1=0 & bit 2=1
        // dy = 8 - 9 = -1 (<0 -> bottom edge strip_h=1, strip_y=9+31=40)
        const auto su_rd = plan_stage_layer_scroll_update({0x4E1D0U, static_cast<std::uint32_t>(-0x00200000), static_cast<std::uint32_t>(-0x00100000), 0, 0, -4, 8, -4, 8, 0x05U});
        if (su_null.executed || !su_same.executed || su_same.horizontal_strip || su_same.vertical_strip ||
            !su_lu.executed || !su_lu.horizontal_strip || !su_lu.vertical_strip ||
            su_lu.out_window_x_34 != -6 || su_lu.out_prev_window_x_38 != -4 ||
            su_lu.out_window_y_36 != 7 || su_lu.out_prev_window_y_3a != 8 ||
            su_lu.horizontal_strip->dst_x_d4 != -6 || su_lu.horizontal_strip->width_d2 != 2U ||
            !su_lu.horizontal_strip->calls_clip_and_upload ||
            su_lu.vertical_strip->dst_y_d5 != 8 || su_lu.vertical_strip->height_d3 != 1U ||
            su_lu.vertical_strip->updates_column_heights ||
            !su_rd.executed || !su_rd.horizontal_strip || !su_rd.vertical_strip ||
            su_rd.horizontal_strip->dst_x_d4 != 28 || su_rd.horizontal_strip->width_d2 != 2U ||
            su_rd.horizontal_strip->calls_clip_and_upload ||
            su_rd.vertical_strip->dst_y_d5 != 40 || su_rd.vertical_strip->height_d3 != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. copy_stage_layer_state_preserving_sprite_base (0x09701C) & latch_stage_layer_scroll_pixels (0x097038)
        std::vector<std::uint8_t> layer_src(kStageLayerStateCopyBytes, 0xA5U);
        std::vector<std::uint8_t> layer_dst(kStageLayerStateCopyBytes, 0x11U);
        layer_src[0] = 0x5AU;
        layer_src[0x2AU] = 0x99U;
        layer_src[0x2BU] = 0x88U;
        layer_src[kStageLayerStateCopyBytes - 1U] = 0x3CU;
        layer_dst[0x2AU] = 0x01U;
        layer_dst[0x2BU] = 0x20U;
        if (copy_stage_layer_state_preserving_sprite_base(std::span<const std::uint8_t>(layer_src).first(100U), layer_dst) ||
            !copy_stage_layer_state_preserving_sprite_base(layer_src, layer_dst) ||
            layer_dst[0] != 0x5AU ||
            layer_dst[0x2AU] != 0x01U || layer_dst[0x2BU] != 0x20U ||
            layer_dst[kStageLayerStateCopyBytes - 1U] != 0x3CU) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto lt0 = latch_stage_layer_scroll_pixels(0x00100000U, 0x00200000U, 0x00U);
        const auto lt3 = latch_stage_layer_scroll_pixels(0x00100000U, 0x00200000U, 0x03U);
        if (lt0.render_x_82 != 0x0010 || lt0.render_y_84 != 0x0020 ||
            lt3.render_x_82 != 0x000F || lt3.render_y_84 != 0x001F) {
            return stage_failure(__FILE__, __LINE__);
        }
        {
            CartridgeRam layers{};
            constexpr std::array<std::uint32_t,4> base{0x10c538U,0x10d5beU,0x10e644U,0x10e6caU};
            for(std::size_t i=0;i<base.size();++i) {
                const auto off=base[i]-0x100000U;
                layers.bytes[off+0x15U]=static_cast<std::uint8_t>(0x10U+i);
                layers.bytes[off+0x19U]=static_cast<std::uint8_t>(0x20U+i);
                layers.bytes[off+0x25U]=static_cast<std::uint8_t>(i);
            }
            const auto latched=latch_stage_scroll_layers_in_work_ram(layers);
            for(std::size_t i=0;i<base.size();++i) {
                const auto off=base[i]-0x100000U;
                const auto x=static_cast<std::uint8_t>(0x10U+i-(i&1U));
                const auto y=static_cast<std::uint8_t>(0x20U+i-((i>>1U)&1U));
                if(latched[i].render_x_82!=x || latched[i].render_y_84!=y ||
                    layers.bytes[off+0x82U]!=0U || layers.bytes[off+0x83U]!=x ||
                    layers.bytes[off+0x84U]!=0U || layers.bytes[off+0x85U]!=y) return stage_failure(__FILE__, __LINE__);
            }
        }

        // 5. plan_stage_layer_emit_lspc_sprites (0x097058)
        std::array<std::uint16_t, 32> emit_heights{};
        emit_heights.fill(0x0021U);
        const auto em_off = plan_stage_layer_emit_lspc_sprites(0x00U, 0x0010, 0, 1, emit_heights);
        const auto em_neg = plan_stage_layer_emit_lspc_sprites(0x01U, -1, 0, 1, emit_heights);
        const auto em_on = plan_stage_layer_emit_lspc_sprites(0x01U, 0x0010, 0, 1, emit_heights);
        // col 0: x_word=0, biased=0x0400 < 0xA000 -> scb3 = (1<<7) + 0x21 = 0x00A1
        // col 20: x_word = 20 * 0x0800 = 0xA000, biased = 0xA400 >= 0xA000 -> height omitted -> scb3 = 0x0080
        if (em_off.emitted_writes || em_neg.emitted_writes || !em_on.emitted_writes ||
            em_on.writes[0].vram_address != 0x8411U || em_on.writes[0].data != 0x0000U ||
            em_on.writes[1].vram_address != 0x8211U || em_on.writes[1].data != 0x00A1U ||
            em_on.writes[40].vram_address != 0x8425U || em_on.writes[40].data != 0xA000U ||
            em_on.writes[41].vram_address != 0x8225U || em_on.writes[41].data != 0x0080U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
