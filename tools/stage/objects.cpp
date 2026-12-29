#include "support.h"

int stage_objects() {
    // Slice R: Core Actor Pool Lifecycle, Frame Loop & MVS/AES Credit HUD (P1 0x0022B4..0x00259B)
    {
        auto ram_storage = std::make_unique<CartridgeRam>();
        auto& ram = *ram_storage;
        const auto put16 = [&](std::uint32_t addr, std::uint16_t val) {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            ram.bytes[off] = static_cast<std::uint8_t>((val >> 8U) & 0xFFU);
            ram.bytes[off + 1U] = static_cast<std::uint8_t>(val & 0xFFU);
        };
        const auto put32 = [&](std::uint32_t addr, std::uint32_t val) {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            ram.bytes[off] = static_cast<std::uint8_t>((val >> 24U) & 0xFFU);
            ram.bytes[off + 1U] = static_cast<std::uint8_t>((val >> 16U) & 0xFFU);
            ram.bytes[off + 2U] = static_cast<std::uint8_t>((val >> 8U) & 0xFFU);
            ram.bytes[off + 3U] = static_cast<std::uint8_t>(val & 0xFFU);
        };
        const auto get16 = [&](std::uint32_t addr) {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[off]) << 8U) | ram.bytes[off + 1U]);
        };
        const auto get32 = [&](std::uint32_t addr) {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            return (static_cast<std::uint32_t>(ram.bytes[off]) << 24U) |
                (static_cast<std::uint32_t>(ram.bytes[off + 1U]) << 16U) |
                (static_cast<std::uint32_t>(ram.bytes[off + 2U]) << 8U) |
                static_cast<std::uint32_t>(ram.bytes[off + 3U]);
        };

        // Build actor chain spaced >= kObjectPoolSlotStride (0xA8) so 0x002150 resets never overlap neighbors.
        constexpr std::uint32_t kRoot = 0x001010A4U;
        constexpr std::uint32_t kParent = 0x00101200U;
        constexpr std::uint32_t kFree1 = 0x00101300U;
        constexpr std::uint32_t kFree2 = 0x00101400U;
        constexpr std::uint32_t kTail = 0x00101500U;
        put32(kRoot + 0x00U, 0x00010000U); put32(kRoot + 0x04U, kTail); put32(kRoot + 0x08U, kParent); put32(kRoot + 0x0CU, 0U); put16(kRoot + 0x10U, 0U);
        put32(kParent + 0x00U, 0x00020000U); put32(kParent + 0x04U, kRoot); put32(kParent + 0x08U, kTail); put32(kParent + 0x0CU, kRoot); put16(kParent + 0x10U, 1U);
        ram.bytes[kParent - 0x00100000U + 0x66U] = 0x77U;
        put32(kTail + 0x00U, 0x00030000U); put32(kTail + 0x04U, kParent); put32(kTail + 0x08U, kRoot); put32(kTail + 0x0CU, 0U); put16(kTail + 0x10U, 0U);
        put32(kObjectFreeListHeadAddress, kFree1);
        put16(kObjectFreeCountAddress, 0x0020U);
        put32(kFree1 + 0x08U, kFree2);
        put32(kFree2 + 0x08U, 0U);

        // 1. Allocate child under parent via 0x002344 -> inserts kFree1 between kParent and kTail with depth 2
        const auto alloc = allocate_object_under_parent_in_work_ram(ram, 0x000EU, 0x1234U, 0x00040000U, kParent);
        const auto has_ch_p = object_has_child_in_work_ram(ram, kParent);
        const auto has_ch_c = object_has_child_in_work_ram(ram, kFree1);
        const auto act_p = object_is_active_in_work_ram(ram, kParent);
        const auto par_r = object_is_parent_active_in_work_ram(ram, kRoot);
        const auto par_c = object_is_parent_active_in_work_ram(ram, kFree1);
        if (!alloc || alloc->a0 != kFree1 || get32(kParent + 0x08U) != kFree1 ||
            get16(kFree1 + 0x10U) != 2U || get16(kObjectFreeCountAddress) != 0x001FU ||
            !has_ch_p || !*has_ch_p || !has_ch_c || *has_ch_c ||
            !act_p || !*act_p || !par_r || !*par_r || !par_c || !*par_c ||
            object_is_active_in_work_ram(ram, 0x00080000U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Freeing parent while child alive defers (marks dead 0x214A), child sees inactive parent, then freeing child cascades both!
        const auto u_def = unlink_and_free_object_in_work_ram(ram, kParent);
        const auto act_p_dead = object_is_active_in_work_ram(ram, kParent);
        const auto par_c_dead = object_is_parent_active_in_work_ram(ram, kFree1);
        if (!u_def.valid || !u_def.deferred_due_to_child || u_def.unlinked_count != 0U ||
            !act_p_dead || *act_p_dead || !par_c_dead || *par_c_dead) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto f_loop = plan_object_frame_loop_step(ram, 0U, 0x0010F200U, true);
        if (!f_loop.valid || f_loop.current_actor_a6 != kRoot ||
            f_loop.handler_address != 0x00010000U || f_loop.next_actor_a6 != kParent ||
            f_loop.saved_stack_sp != 0x0010F200U || get32(kObjectFrameStackSaveAddress) != 0x0010F200U) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto desp = plan_object_despawn_self_and_yield(ram, kFree1);
        if (!desp.unlink.valid || desp.unlink.deferred_due_to_child || desp.unlink.unlinked_count != 2U ||
            desp.unlink.final_actor_a6 != kRoot || get32(kRoot + 0x08U) != kTail ||
            get32(kTail + 0x04U) != kRoot || get16(kObjectFreeCountAddress) != 0x0021U ||
            desp.restored_stack_sp != 0x0010F200U || desp.resume_address != 0x00002472U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // The handler can unlink actors and return a different A6. The next
        // dispatch must use the link after that mutation, not f_loop's snapshot.
        const auto resumed = continue_object_frame_loop_in_work_ram(ram, desp.unlink.final_actor_a6);
        if (!resumed.valid || resumed.current_actor_a6 != kTail ||
            resumed.handler_address != get32(kTail) || resumed.saved_stack_sp != 0x0010F200U ||
            continue_object_frame_loop_in_work_ram(ram, 0U).valid) {
            return stage_failure(__FILE__, __LINE__);
        }
        {
            // An actual callback changes the list before the dispatcher advances.
            // The second handler must therefore be kTail rather than kParent.
            auto loop_ram_storage = std::make_unique<CartridgeRam>();
            auto& loop_ram = *loop_ram_storage;
            const auto put = [&](std::uint32_t addr, std::uint32_t value) {
                for (unsigned n = 0; n < 4; ++n)
                    loop_ram.bytes[addr - 0x100000U + n] = static_cast<std::uint8_t>(value >> (24U - 8U*n));
            };
            put(kRoot, 0x10000U); put(kRoot + 8U, kParent);
            put(kParent, 0x20000U); put(kTail, 0x30000U);
            unsigned calls = 0U;
            const auto run = run_object_frame_in_work_ram(loop_ram, 0x10f200U, 4U,
                [&](CartridgeRam&, const ObjectFrameLoopStep& step) {
                    ++calls;
                    if (calls == 1U && step.current_actor_a6 == kRoot && step.handler_address == 0x10000U) {
                        put(kRoot + 8U, kTail);
                        return ObjectFrameHandlerResult{kRoot, false};
                    }
                    if (calls == 2U && step.current_actor_a6 == kTail && step.handler_address == 0x30000U)
                        return ObjectFrameHandlerResult{kTail, true};
                    return ObjectFrameHandlerResult{0U, false};
                });
            if (run.stop != ObjectFrameRunStop::handler_finished || run.handlers_called != 2U || calls != 2U)
                return stage_failure(__FILE__, __LINE__);
            const auto limited = run_object_frame_in_work_ram(loop_ram, 0x10f200U, 1U,
                [](CartridgeRam&, const ObjectFrameLoopStep& step) {
                    return ObjectFrameHandlerResult{step.current_actor_a6, false};
                });
            const auto invalid = run_object_frame_in_work_ram(loop_ram, 0x10f200U, 2U,
                [](CartridgeRam&, const ObjectFrameLoopStep&) { return ObjectFrameHandlerResult{0U, false}; });
            if (limited.stop != ObjectFrameRunStop::dispatch_limit || limited.handlers_called != 1U ||
                invalid.stop != ObjectFrameRunStop::invalid_actor || invalid.handlers_called != 1U)
                return stage_failure(__FILE__, __LINE__);
        }

        // 3. Free root subtree / root traps / replace root handler
        const auto a1 = allocate_object_under_parent_in_work_ram(ram, 0x000EU, 0U, 0x00050000U, kRoot);
        const auto a2 = a1 ? allocate_object_under_parent_in_work_ram(ram, 0x000EU, 0U, 0x00060000U, a1->a0) : std::nullopt;
        if (!a1 || !a2) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto trap_r = replace_root_object_handler_in_work_ram(ram, a1->a0, 0x00070000U);
        const auto trap_c = free_root_object_children_in_work_ram(ram, a1->a0, kRoot);
        if (trap_r.valid || !trap_r.trapped || trap_c.valid || !trap_c.trapped) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto ok_ch = free_root_object_children_in_work_ram(ram, kRoot, kRoot);
        const auto ok_rep = replace_root_object_handler_in_work_ram(ram, kRoot, 0x00080000U);
        if (!ok_ch.valid || ok_ch.trapped || ok_ch.freed_count != 2U ||
            !ok_rep.valid || ok_rep.trapped || get32(kRoot) != 0x00080000U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Re-allocate and verify free_root_object_subtree_in_work_ram & plan_object_despawn_subtree_and_yield
        const auto a3 = allocate_object_under_parent_in_work_ram(ram, 0x000EU, 0U, 0x00051000U, kRoot);
        if (!a3) return stage_failure(__FILE__, __LINE__);
        const auto sub_root = free_root_object_subtree_in_work_ram(ram, kRoot, kRoot);
        if (!sub_root.valid || sub_root.trapped || sub_root.freed_count != 1U ||
            get32(kRoot) != kObjectDeadHandlerAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto a4 = allocate_object_under_parent_in_work_ram(ram, 0x000EU, 0U, 0x00052000U, kRoot);
        const auto a5 = a4 ? allocate_object_under_parent_in_work_ram(ram, 0x000EU, 0U, 0x00053000U, a4->a0) : std::nullopt;
        if (!a4 || !a5) return stage_failure(__FILE__, __LINE__);
        const auto sy = plan_object_despawn_subtree_and_yield(ram, a4->a0);
        if (!sy.descendants.valid || sy.descendants.freed_descendants != 1U ||
            !sy.self_yield.unlink.valid || sy.self_yield.unlink.unlinked_count != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. Credit HUD draw (0x002478), BCD read (0x0024F6), start checks (0x00252E, 0x002584)
        const auto ch_aes = plan_credit_hud_draw({0x00U, 0x00U, 0x00U, 0x7050U, 0x7060U, 0x01U, 0x05U});
        const auto ch_mvs = plan_credit_hud_draw({0x01U, 0x00U, 0x01U, 0x7050U, 0x7060U, 0x01U, 0x02U});
        if (ch_aes.credit_base_address != 0x00100004U || ch_aes.draw_count != 1U ||
            ch_aes.draws[0].label_string_address != 0x000024E0U ||
            ch_aes.draws[0].digits_vram_pos_d0 != 0x7160U ||
            ch_mvs.credit_base_address != 0x00D00034U || ch_mvs.draw_count != 2U ||
            ch_mvs.draws[0].label_string_address != 0x000024E0U ||
            ch_mvs.draws[1].credit_ram_address != 0x00D00035U ||
            ch_mvs.draws[1].label_string_address != 0x000024EBU ||
            ch_mvs.draws[1].digits_vram_pos_d0 != 0x7160U) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto cb_alt = read_credit_slot_bcd(1U, 1U, 1U, 1U, 0x03U, 0x09U);
        const auto cb_shr = read_credit_slot_bcd(1U, 1U, 0U, 0U, 0x03U, 0x09U);
        if (cb_alt.credit_ram_address != 0x0010FE01U || cb_alt.effective_slot != 1U || cb_alt.credit_bcd != 0x09U ||
            cb_shr.credit_ram_address != 0x00D00034U || cb_shr.effective_slot != 0U || cb_shr.credit_bcd != 0x03U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // MVS mode_88 == 2 forces slot 0 even for slot 1 when dual_slot == 0 -> both bits mirror bios[0]
        const auto m_force0 = build_credit_startable_mask({0U, 1U, 0U, 2U, 1U, 0U, 0U, 0U});
        const auto m_mvs_p2 = build_credit_startable_mask({0U, 1U, 0U, 0U, 0U, 1U, 0U, 0U});
        const auto m_aes_sh = build_credit_startable_mask({0U, 0U, 0U, 0U, 0U, 0U, 1U, 0U});
        const auto m_aes_du = build_credit_startable_mask({0U, 0U, 1U, 0U, 0U, 0U, 0U, 1U});
        if (m_force0 != 0x03U || m_mvs_p2 != 0x02U || m_aes_sh != 0x03U || m_aes_du != 0x02U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice S: Terrain Collision Helpers, Spawn Floor Search, Projectile Placement, Parent Watcher & P2 Atan2
    {
        // 1. 0x099EE2: unbounded grounded entry
        const auto ue = plan_terrain_grounded_unbounded_entry();
        if (ue.bounds_435c != 0U || ue.bounds_435f != 0U || ue.next_address != 0x00099F06U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. 0x099FDC: grounded step or rollback
        const auto rb_air = evaluate_terrain_grounded_step_or_rollback(
            {0x00100000U, 0x00200000U, 0x00001111U, 0x00120000U, 0x00210000U, 0x00002222U, 0x00U, 0x04U, 0x2000U});
        const auto rb_flat = evaluate_terrain_grounded_step_or_rollback(
            {0x00100000U, 0x00200000U, 0x00001111U, 0x00120000U, 0x00210000U, 0x00002222U, 0x40U, 0x04U, 0x4000U});
        const auto rb_slope = evaluate_terrain_grounded_step_or_rollback(
            {0x00100000U, 0x00200000U, 0x00001111U, 0x00120000U, 0x00210000U, 0x00002222U, 0x40U, 0x04U, 0x4800U});
        if (rb_air.rolled_back || rb_air.final_x_28 != 0x00120000U || rb_air.calls_refresh_motion ||
            rb_flat.rolled_back || rb_flat.final_x_28 != 0x00120000U || rb_flat.calls_refresh_motion ||
            !rb_slope.rolled_back || rb_slope.final_x_28 != 0x00100000U ||
            rb_slope.final_y_2c != 0x00200000U || rb_slope.final_surface_38 != 0x00001111U ||
            rb_slope.final_flags_14 != 0x05U || !rb_slope.calls_refresh_motion ||
            rb_slope.refresh_target != 0x00002ED6U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3 & 4. 0x09A01C / 0x09A062: snap to floor unbounded & bounded
        const auto snap_u = apply_terrain_snap_to_floor(false, 0x21U, 0x01000000U, 0x00D00000U, 0x00104000U);
        const auto snap_b = apply_terrain_snap_to_floor(true, 0x01U, 0x01000000U, 0x00D00000U, 0x00000000U);
        if (snap_u.uses_bounded_setup || snap_u.config.bounds_435f != 0U ||
            snap_u.config.oneway_gate_435a != 0U || snap_u.snap_vx_30 != 0U || snap_u.snap_vy_34 != 0U ||
            snap_u.final_flags_13 != 0x61U || !snap_u.calls_refresh_motion ||
            !snap_b.uses_bounded_setup || snap_b.config.bounds_435f != 0xFFU ||
            snap_b.config.oneway_gate_435a != 0xFFU || snap_b.final_flags_13 != 0x41U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. 0x09A06A: spawn floor horizontal search
        struct SpawnScanCtx {
            std::uint16_t cam_x = 0U;
            std::uint16_t floor_lo = 0U;
            std::uint16_t floor_hi = 0U;
            std::uint16_t gap_x = 0xFFFFU;
            std::int16_t seen_neg_dy = 0;
        };
        const auto scan_screen_x = [](std::uint16_t x, void* raw) noexcept -> std::int16_t {
            const auto* c = static_cast<const SpawnScanCtx*>(raw);
            return static_cast<std::int16_t>(static_cast<std::uint16_t>(x - c->cam_x));
        };
        const auto scan_probe = [](std::uint16_t x, std::int16_t neg_dy, void* raw) noexcept -> bool {
            auto* c = static_cast<SpawnScanCtx*>(raw);
            c->seen_neg_dy = neg_dy;
            return x >= c->floor_lo && x <= c->floor_hi && x != c->gap_x;
        };
        // Left scan finds floor 7 consecutive columns: starts 109, hits at 94..76 (94-3*6=76), returns 76+9=85
        SpawnScanCtx ctx_left{0U, 60U, 95U, 88U, 0};
        const auto s_left = find_terrain_spawn_floor_x(100U, 40, scan_probe, scan_screen_x, &ctx_left);
        if (!s_left.found || s_left.found_on_right_scan || ctx_left.seen_neg_dy != -40 ||
            s_left.final_x_hi != 76U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Check arithmetic carefully: start=100 -> cur=109,106,103,100,97 (miss), 94(1),91(2),88(gap->0),85(1)..67(7) -> final=67+9=76!
        // Right scan fallback when left side has no floor before screen_x < 0x1C:
        SpawnScanCtx ctx_right{100U, 200U, 300U, 0xFFFFU, 0};
        const auto s_right = find_terrain_spawn_floor_x(150U, 24, scan_probe, scan_screen_x, &ctx_right);
        // Right scan starts at 150, steps +3: first hit 201 (1) .. 219 (7) -> returns 219-9 = 210
        if (!s_right.found || !s_right.found_on_right_scan || ctx_right.seen_neg_dy != -24 ||
            s_right.final_x_hi != 210U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Fail returns saved start_x_hi
        SpawnScanCtx ctx_fail{100U, 500U, 510U, 0xFFFFU, 0};
        const auto s_fail = find_terrain_spawn_floor_x(150U, 24, scan_probe, scan_screen_x, &ctx_fail);
        if (s_fail.found || s_fail.final_x_hi != 150U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. 0x09A11C: two-pass ledge floor probe
        const auto ledge_hit1 = evaluate_terrain_probe_ledge_step(
            0x00U, 0x00100000U, 0x00200000U, 0U, 6,
            {0x00160000U, 0x00200000U, 0U, 0x01U, 0U, 0U, 0U}, {});
        const auto ledge_pos = evaluate_terrain_probe_ledge_step(
            0x20U, 0x00100000U, 0x00200000U, 0U, 6,
            {0x00160000U, 0x00200000U, 0U, 0x00U, 0U, 0U, 0U},
            {0x00160000U, 0x00150000U, 0U, 0x01U, 0U, 0U, 0U});
        const auto ledge_neg = evaluate_terrain_probe_ledge_step(
            0x00U, 0x00100000U, 0x00200000U, 0U, -6,
            {0x000A0000U, 0x00200000U, 0U, 0x00U, 0U, 0U, 0U},
            {0x000A0000U, 0x00200000U, 0U, 0x00U, 0U, 0U, 0U});
        if (!ledge_hit1.hit || ledge_hit1.ran_pass2 || ledge_hit1.config.mode_435b != 0xFFU ||
            ledge_pos.config.oneway_gate_435a != 0x00U || !ledge_pos.ran_pass2 ||
            ledge_pos.pass2.dy != static_cast<std::uint32_t>(-14 * 0x10000) || !ledge_pos.hit ||
            !ledge_neg.ran_pass2 || ledge_neg.pass1.dx != static_cast<std::uint32_t>(-6 * 0x10000) ||
            ledge_neg.pass2.dy != static_cast<std::uint32_t>(-14 * 0x10000) || ledge_neg.hit) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 7 & 8. 0x09A18E (segment probe) & 0x09A1D2 (wall hit probe)
        const auto seg = plan_terrain_probe_segment_from_offset(
            0x00U, 0x01000000U, 0x00C00000U, 0x00104000U, -4, 2, 12, -6);
        const auto wh_yes = evaluate_terrain_probe_wall_hit(0x00U, 0x01000000U, 0x00C00000U, 0U, 8, 0, 0x02U);
        const auto wh_no = evaluate_terrain_probe_wall_hit(0x20U, 0x01000000U, 0x00C00000U, 0U, 8, 0, 0x01U);
        if (seg.driver_input.x_28 != 0x00FC0000U || seg.driver_input.y_2c != 0x00C20000U ||
            seg.driver_input.dx != 0x00100000U || seg.driver_input.dy != 0xFFF80000U ||
            seg.tail_target != 0x000982E2U || !wh_yes.wall_hit || wh_no.wall_hit ||
            wh_no.config.oneway_gate_435a != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 9. 0x09A21E: floor distance with static & dynamic surfaces
        const auto fd_miss = evaluate_terrain_probe_floor_distance(
            0U, 0x01000000U, 0x00C00000U, 0U, 0x00020000U, 32,
            {0x01000000U, 0x00E00000U, 0U, 0x02U, 0U, 0U, 0U});
        const auto fd_dyn = evaluate_terrain_probe_floor_distance(
            0U, 0x01000000U, 0x00C00000U, 0x00103000U, 0x00020000U, 32,
            {0x01000000U, 0x00C60000U, 0x00103100U, 0x01U, 0U, 0U, 0x00050000U});
        // start_world_y = 0xC00000 + 0x20000 = 0xC20000; end_world_y = 0xC60000 + 0x50000 = 0xCB0000; diff = +9 px
        if (fd_miss.hit || fd_miss.delta_y_pixels != 0 || fd_miss.start_world_y != 0x00C00000U ||
            !fd_dyn.hit || fd_dyn.start_world_y != 0x00C20000U || fd_dyn.delta_y_pixels != 9) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 10 & 11. 0x09A28C (point query) & 0x09A2C4 (place child at offset)
        const auto pq = plan_terrain_query_point_offset(
            0U, 0x01008000U, 0x00B04000U, 0x00103000U, -16, 8);
        const auto pc = apply_terrain_place_child_at_offset(
            0U, 0x01000000U, 0x00B00000U, 0U, 10, -4,
            {0x01080000U, 0x00AC0000U, 0x00105000U, 0xFFU, 0U, 0U, 0U});
        if (pq.query_x != 0x00F00000U || pq.query_y != 0x00B80000U || pq.tail_target != 0x000987D2U ||
            pc.config.oneway_gate_435a != 0xFFU || pc.child_x_28 != 0x01080000U ||
            pc.child_y_2c != 0x00AC0000U || pc.child_surface_38 != 0x00105000U ||
            pc.masked_status_d6 != 0x15U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 12 & 13. 0x09A310 & 0x09A322: parent watcher tick and spawn
        auto w_ram_storage = std::make_unique<CartridgeRam>();
        auto& w_ram = *w_ram_storage;
        constexpr std::uint32_t kParent = 0x00101140U;
        constexpr std::uint32_t kFree1 = 0x00101200U;
        constexpr std::uint32_t kFree2 = 0x00101300U;
        const auto put16 = [&](std::uint32_t addr, std::uint16_t val) {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            w_ram.bytes[off] = static_cast<std::uint8_t>(val >> 8U);
            w_ram.bytes[off + 1U] = static_cast<std::uint8_t>(val & 0xFFU);
        };
        const auto put32 = [&](std::uint32_t addr, std::uint32_t val) {
            put16(addr, static_cast<std::uint16_t>(val >> 16U));
            put16(addr + 2U, static_cast<std::uint16_t>(val & 0xFFFFU));
        };
        const auto get32 = [&](std::uint32_t addr) {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            return (static_cast<std::uint32_t>(w_ram.bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(w_ram.bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(w_ram.bytes[off + 2U]) << 8U) |
                   static_cast<std::uint32_t>(w_ram.bytes[off + 3U]);
        };
        put32(kParent, 0x00090000U);
        put32(kParent + 0x08U, 0x00108000U);
        put16(kParent + 0x10U, 0x0010U);
        put32(kParent + 0x3CU, 0x11223344U);
        put32(kParent + 0x40U, 0x55667788U);
        put32(0x00105ACCU, kFree1);
        put16(0x00105AD0U, 0x0020U);
        put32(kFree1 + 0x08U, kFree2);
        const auto spawned = spawn_terrain_parent_watcher_in_work_ram(w_ram, kParent);
        if (!spawned || !spawned->allocated || spawned->child_address != kFree1 ||
            get32(kFree1) != kTerrainParentWatcherTickAddress ||
            get32(kFree1 + 0x7AU) != 0x11223344U || get32(kFree1 + 0x7EU) != 0x55667788U ||
            get32(kFree1 + 0x72U) != 0x11223344U || get32(kFree1 + 0x76U) != 0x55667788U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto wt_alive = tick_terrain_parent_watcher_in_work_ram(w_ram, kFree1);
        put32(kParent, kObjectDeadHandlerAddress);
        const auto wt_dead = tick_terrain_parent_watcher_in_work_ram(w_ram, kFree1);
        if (!wt_alive.valid || !wt_alive.parent_active || wt_alive.despawns_self ||
            !wt_dead.valid || wt_dead.parent_active || !wt_dead.despawns_self ||
            wt_dead.despawn_target != 0x000023B0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 14. 0x09A34C: dual-pass terrain sweep with dynamic surface origins
        const auto dp = evaluate_terrain_probe_dual_pass_to_target(
            0x01000000U, 0x00800000U, 0x00200000U, 0xFFF00000U, 0x01100000U, 0x00780000U,
            {0x01040000U, 0x007E0000U, 0x00103000U, 0x01U, 0U, 0x00010000U, 0x00020000U},
            {0x011E0000U, 0x006E0000U, 0x00103200U, 0x01U, 0x4200U, 0x00020000U, 0x00010000U});
        // pass1_world = (0x01050000, 0x00800000); target2 = (0x01200000, 0x00700000) -> pass2 d=(0x001B0000, 0xFFF00000)
        // final_world = (0x01200000, 0x006F0000); angle = 0x4200 - 0x4000 = 0x0200
        if (dp.pass1.dx != 0x00100000U || dp.pass1.dy != 0xFFF80000U ||
            dp.pass1_world_x != 0x01050000U || dp.pass1_world_y != 0x00800000U ||
            dp.pass2.dx != 0x001B0000U || dp.pass2.dy != 0xFFF00000U ||
            dp.final_world_x != 0x01200000U || dp.final_world_y != 0x006F0000U ||
            dp.final_angle_d7 != 0x0200U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 15. P2 0x1E053E (p2_atan2_byte) & P1 0x09A3A8 (compute_terrain_vector_angle_word)
        std::array<std::uint8_t, kP2Atan2TablesSize> p2_atan_tables{};
        for (std::size_t i = 0; i < 256U; ++i) {
            p2_atan_tables[i] = static_cast<std::uint8_t>(i & 0x7FU);
        }
        p2_atan_tables[49U] = 50U; // match ~(-50) and +50 bucket so symmetric diagonals evaluate to 45 deg
        p2_atan_tables[256U + 0xFFU] = 0x20U;
        const auto a_r = p2_atan2_byte(p2_atan_tables, 100, 0);
        const auto a_dr = p2_atan2_byte(p2_atan_tables, 100, 100);
        const auto a_d = p2_atan2_byte(p2_atan_tables, 0, 100);
        const auto a_dl = p2_atan2_byte(p2_atan_tables, -100, 100);
        const auto a_l = p2_atan2_byte(p2_atan_tables, -100, 0);
        const auto a_ul = p2_atan2_byte(p2_atan_tables, -100, -100);
        const auto a_u = p2_atan2_byte(p2_atan_tables, 0, -100);
        const auto a_ur = p2_atan2_byte(p2_atan_tables, 100, -100);
        const auto a_0 = p2_atan2_byte(p2_atan_tables, 0, 0);
        const auto va_d = compute_terrain_vector_angle_word(p2_atan_tables, 0U, 0x00020000U);
        const auto va_l = compute_terrain_vector_angle_word(p2_atan_tables, 0xFFFE0000U, 0U);
        const auto a_short = p2_atan2_byte(std::span<const std::uint8_t>{p2_atan_tables}.first(511U), 100, 0);
        if (!a_r || *a_r != 0x00U || !a_dr || *a_dr != 0x20U || !a_d || *a_d != 0x40U ||
            !a_dl || *a_dl != 0x60U || !a_l || *a_l != 0x80U || !a_ul || *a_ul != 0xA0U ||
            !a_u || *a_u != 0xC0U || !a_ur || *a_ur != 0xE0U || !a_0 || *a_0 != 0x40U ||
            !va_d || *va_d != 0x4000U || !va_l || *va_l != 0x8000U || a_short.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice T: Motion Node Initializers, Vertical Terrain Shapes, Point Queries, Floor-Snap Core, Dynamic Slots & Inhibit
    {
        auto ram_storage = std::make_unique<CartridgeRam>();
        auto& ram = *ram_storage;
        const auto get16 = [&](std::uint32_t addr) -> std::uint16_t {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[off]) << 8U) |
                                              ram.bytes[off + 1U]);
        };
        const auto get32 = [&](std::uint32_t addr) -> std::uint32_t {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            return (static_cast<std::uint32_t>(ram.bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram.bytes[off + 2U]) << 8U) |
                   static_cast<std::uint32_t>(ram.bytes[off + 3U]);
        };
        const auto put32 = [&](std::uint32_t addr, std::uint32_t val) {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            ram.bytes[off] = static_cast<std::uint8_t>(val >> 24U);
            ram.bytes[off + 1U] = static_cast<std::uint8_t>(val >> 16U);
            ram.bytes[off + 2U] = static_cast<std::uint8_t>(val >> 8U);
            ram.bytes[off + 3U] = static_cast<std::uint8_t>(val);
        };

        // 1. 0x002E7C..0x002ED9: motion node initializers + resolve
        constexpr std::uint32_t kNode = 0x0010C000U;
        std::fill_n(ram.bytes.begin() + 0xC000U, kMotionNodeByteSize, std::uint8_t{0xAAU});
        if (!clear_motion_node_in_work_ram(ram, kNode) ||
            clear_motion_node_in_work_ram(ram, 0x0010FFD9U) ||
            ram.bytes[0xC000U] != 0U || ram.bytes[0xC025U] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto nf = init_motion_node_fixed_in_work_ram(
            ram, kNode, 0x01234567U, 0x0089ABCDU, 0x0010E76AU);
        if (!nf.valid || nf.tail_refresh_target != kMotionNodeRefreshEntryAddress ||
            get32(kNode + 0x00U) != 0x01234567U || get32(kNode + 0x04U) != 0x0089ABCDU ||
            get32(kNode + 0x10U) != 0x0010E76AU || get16(kNode + 0x24U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        constexpr std::uint32_t kActor = 0x00101400U;
        const auto resolved = resolve_actor_motion_node_address(kActor);
        const auto ni = init_actor_motion_node_integer_in_work_ram(ram, kActor, -12, 340, 0x00101200U);
        if (!resolved || *resolved != kActor + 0x28U || !ni.valid || ni.node_address != kActor + 0x28U ||
            get32(kActor + 0x28U) != 0xFFF40000U || get32(kActor + 0x2CU) != 0x01540000U ||
            get32(kActor + 0x38U) != 0x00101200U ||
            resolve_actor_motion_node_address(0x0010FFE0U).has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. 0x0979A0 & 0x0979A8: vertical terrain shapes
        if (evaluate_terrain_vertical_no_surface() != 0x80000000U ||
            evaluate_terrain_vertical_conditional_flat(1U, 0U, 0x00012345U) != 0x80000000U ||
            evaluate_terrain_vertical_conditional_flat(0U, 0U, 0x00012345U) != ~(0x00012345U & 0x0007FFFFU) ||
            evaluate_terrain_vertical_conditional_flat(0U, 1U, 0x00012345U) != ((~0x00012345U) & 0x0007FFFFU)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3 & 4. 0x098770 (point surface match) & 0x0987D2 (point occupied)
        const std::array<TerrainObjectPointSample, 2> pt_cands{
            TerrainObjectPointSample{0x0010E76AU, 0x00100000U, 0x00200000U, 0x00010000U},
            TerrainObjectPointSample{0x0010C3B6U, 0x00180000U, 0x00220000U, 0x00050007U},
        };
        const auto pm_hit = find_matching_terrain_surface_at_point(
            0x00500000U, 0x00600000U, 0U, 0U, 0U, 0x0005U, pt_cands);
        const auto pm_miss = find_matching_terrain_surface_at_point(
            0x00500000U, 0x00600000U, 0x0010E76AU, 0x00100000U, 0x00200000U, 0x0009U, pt_cands);
        // hit rel to cand[1]: (0x50 - 0x18 = 0x38, 0x60 - 0x22 = 0x3E); miss restores original coords
        if (!pm_hit.found || pm_hit.final_surface != 0x0010C3B6U ||
            pm_hit.final_x != 0x00380000U || pm_hit.final_y != 0x003E0000U || pm_hit.checked_count != 2U ||
            pm_miss.found || pm_miss.final_x != 0x00500000U || pm_miss.final_y != 0x00600000U ||
            pm_miss.final_surface != 0x0010E76AU) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto po_hit = query_terrain_point_occupied(0x00500000U, 0x00600000U, 0U, 0U, 0U, pt_cands);
        const std::array<TerrainObjectPointSample, 1> po_empty_cands{
            TerrainObjectPointSample{0x0010E76AU, 0x00100000U, 0x00200000U, 0xABCD0000U},
        };
        const auto po_miss = query_terrain_point_occupied(0x00500000U, 0x00600000U, 0U, 0U, 0U, po_empty_cands);
        if (!po_hit.occupied || po_hit.final_cell_d7 != 0x00050007U || po_hit.final_surface != 0x0010C3B6U ||
            po_miss.occupied || po_miss.final_cell_d7 != 0xABCD0000U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. 0x098822: snap to floor core (multi-step, 0x003C skip, highest surface wins, 0x0004 stage rebase)
        struct SnapEvalCtx {
            int calls = 0;
        };
        const auto snap_eval = [](std::uint32_t obj, std::uint32_t /*lx*/, std::uint32_t ly, void* raw) noexcept -> TerrainSnapFloorStepEval {
            auto* c = static_cast<SnapEvalCtx*>(raw);
            ++c->calls;
            if (obj == 0x0010E76AU) {
                // Step 0 (ly == 0x00C00000): no hit; Step 1 (0x00B80000): 0x003C; Step 2 (0x00B00000): 0x003C -> skipped!; Step 3 (0x00A80000): hit (-1) -> total_dist = -24 + 0 = -24
                if (ly == 0x00C00000U) return {0U, 0x80000000U};
                if (ly == 0x00B80000U || ly == 0x00B00000U) return {0x0011003CU, 0x80000000U};
                if (ly == 0x00A80000U) return {0x00220001U, 0xFFFFFFFFU};
                return {0U, 0x80000000U};
            }
            // obj 0x0010C3B6: step 0 hits immediately with > 0x80000000 (-2 px = 0xFFFE0000) -> +1 = 0xFFFE0001 (higher than -24 -> wins!)
            if (ly == 0x00BC0000U) {
                return {0U, 0xFFFE0000U};
            }
            return {0U, 0x80000000U};
        };
        const std::array<TerrainSnapFloorCandidate, 2> snap_cands{
            TerrainSnapFloorCandidate{0x0010E76AU, 0U, 0U},
            TerrainSnapFloorCandidate{0x0010C3B6U, 0x00020000U, 0x00040000U},
        };
        SnapEvalCtx snap_ctx{};
        const auto sn = run_terrain_snap_to_floor_core(
            0x01000000U, 0x00C00000U, 0U, 0U, 0U, 0U, 0U, snap_cands, snap_eval, &snap_ctx);
        if (sn.best_surface != 0x0010C3B6U || sn.best_dist_d7 != 0xFFFE0001U ||
            sn.best_x != 0x00FE0000U || sn.best_y != 0x00BA0001U || sn.rebased_to_primary_stage ||
            sn.step_eval_count != 5U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Test 0x0004 stage rebase
        const auto snap_eval_4 = [](std::uint32_t /*obj*/, std::uint32_t /*lx*/, std::uint32_t ly, void*) noexcept -> TerrainSnapFloorStepEval {
            if (ly == 0x00B80000U) return {0x00330001U, 0x000C0000U}; // step_accum = -8 + 0x0C + 1 = 0x00040001!
            return {0U, 0x80000000U};
        };
        const std::array<TerrainSnapFloorCandidate, 1> rebase_cand{
            TerrainSnapFloorCandidate{0x0010C3B6U, 0x00050000U, 0x00000000U},
        };
        const auto sn_reb = run_terrain_snap_to_floor_core(
            0x01000000U, 0x00C00000U, 0U, 0U, 0U, 0x00010000U, 0x00020000U, rebase_cand, snap_eval_4, nullptr);
        if (!sn_reb.rebased_to_primary_stage || sn_reb.best_surface != kDynamicTerrainPrimaryStageAddress ||
            sn_reb.best_tag_43b0 != 0x0033U || sn_reb.best_x != 0x00FF0000U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. 0x09894E..0x098A75: all 5 Dynamic Terrain Slot routines + cooldown + trap
        if (init_all_dynamic_terrain_slots_in_work_ram(ram) != 8U ||
            !clear_actor_dynamic_terrain_slot_index_in_work_ram(ram, kActor) ||
            ram.bytes[static_cast<std::size_t>(kActor - 0x00100000U) + 0x68U] != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        put32(kActor + 0x28U, 0x01000000U);
        put32(kActor + 0x2CU, 0x00C00000U);
        put32(kActor + 0x30U, 0x00010000U);
        put32(kActor + 0x34U, 0x00020000U);
        put32(kActor + 0x38U, 0x0010E76AU);
        const auto att0 = attach_or_update_dynamic_terrain_slot_in_work_ram(ram, kActor, 0x0009ABCDU, -4, 8);
        if (!att0.valid || att0.trapped || att0.slot_index != 0U ||
            att0.slot_address != kDynamicTerrainSlotBaseAddress || !att0.calls_init_fixed ||
            get32(att0.slot_address + 0x26U) != 0x0009ABCDU ||
            get32(att0.slot_address + 0x00U) != 0x00FC0000U ||
            get32(att0.slot_address + 0x04U) != 0x00C80000U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto upd0 = attach_or_update_dynamic_terrain_slot_in_work_ram(ram, kActor, 0x00099999U, 2, -2);
        if (!upd0.valid || upd0.trapped || upd0.calls_init_fixed || upd0.slot_index != 0U ||
            get32(upd0.slot_address + 0x00U) != 0x01020000U ||
            get32(upd0.slot_address + 0x08U) != 0x00010000U ||
            get32(upd0.slot_address + 0x26U) != 0x00099999U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto rel0 = release_dynamic_terrain_slot_in_work_ram(ram, kActor);
        if (!rel0.valid || !rel0.modified || rel0.slot_index != 0U ||
            get32(kDynamicTerrainSlotBaseAddress + 0x26U) != 0U ||
            get16(kDynamicTerrainSlotBaseAddress + 0x2AU) != 2U ||
            ram.bytes[static_cast<std::size_t>(kActor - 0x00100000U) + 0x68U] != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Slot 0 has cooldown == 2, so next attach selects slot 1!
        const auto att1 = attach_or_update_dynamic_terrain_slot_in_work_ram(ram, kActor, 0x00091111U);
        if (!att1.valid || att1.slot_index != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (tick_all_dynamic_terrain_slots_in_work_ram(ram) != 1U ||
            get16(kDynamicTerrainSlotBaseAddress + 0x2AU) != 1U ||
            tick_all_dynamic_terrain_slots_in_work_ram(ram) != 1U ||
            get16(kDynamicTerrainSlotBaseAddress + 0x2AU) != 0U ||
            tick_all_dynamic_terrain_slots_in_work_ram(ram) != 0U ||
            get32(kDynamicTerrainSlotBaseAddress + 0x2CU + 0x14U) != get32(0x0010E76AU) + 0x01000000U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Trap guard on slot >= 8
        ram.bytes[static_cast<std::size_t>(kActor - 0x00100000U) + 0x68U] = 8U;
        if (!release_dynamic_terrain_slot_in_work_ram(ram, kActor).trapped ||
            !attach_or_update_dynamic_terrain_slot_in_work_ram(ram, kActor, 1U).trapped) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 7. 0x098C14 & 0x098C24: interaction inhibit enable/disable
        ram.bytes[static_cast<std::size_t>(kPlayer1InteractionFlagAddress - 0x00100000U)] = 1U;
        ram.bytes[static_cast<std::size_t>(kPlayer2InteractionFlagAddress - 0x00100000U)] = 2U;
        if (enable_interaction_inhibit_in_work_ram(ram) != kInteractionResetCallbackAddress ||
            ram.bytes[static_cast<std::size_t>(kInteractionInhibitFlagAddress - 0x00100000U)] != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        disable_interaction_inhibit_in_work_ram(ram);
        if (ram.bytes[static_cast<std::size_t>(kInteractionInhibitFlagAddress - 0x00100000U)] != 0U ||
            ram.bytes[static_cast<std::size_t>(kPlayer1InteractionFlagAddress - 0x00100000U)] != 0U ||
            ram.bytes[static_cast<std::size_t>(kPlayer2InteractionFlagAddress - 0x00100000U)] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice U: Cartridge USER Entry, Slot Transitions, LSPC Auto-Anim, AABB Overlap, Sorted Array, IRQs & Fix Clear
    {
        const auto get16 = [](const CartridgeRam& r, std::uint32_t addr) -> std::uint16_t {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(r.bytes[off]) << 8U) |
                                              r.bytes[off + 1U]);
        };
        const auto get32 = [](const CartridgeRam& r, std::uint32_t addr) -> std::uint32_t {
            const auto off = static_cast<std::size_t>(addr - 0x00100000U);
            return (static_cast<std::uint32_t>(r.bytes[off]) << 24U) |
                   (static_cast<std::uint32_t>(r.bytes[off + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(r.bytes[off + 2U]) << 8U) |
                   static_cast<std::uint32_t>(r.bytes[off + 3U]);
        };

        // 1. 0x000800 & 0x00083C: dual credit slot flag + soft DIP byte copy
        auto r_aes_storage = std::make_unique<CartridgeRam>();
        auto& r_aes = *r_aes_storage;
        r_aes.bytes[0xFD82U] = 0U;
        r_aes.bytes[0xFD92U] = 0x5AU;
        auto r_mvs_jp_storage = std::make_unique<CartridgeRam>();
        auto& r_mvs_jp = *r_mvs_jp_storage;
        r_mvs_jp.bytes[0xFD82U] = 1U;
        r_mvs_jp.bytes[0xFD83U] = 0U;
        auto r_mvs_us_storage = std::make_unique<CartridgeRam>();
        auto& r_mvs_us = *r_mvs_us_storage;
        r_mvs_us.bytes[0xFD82U] = 1U;
        r_mvs_us.bytes[0xFD83U] = 1U;
        auto r_mvs_ext_storage = std::make_unique<CartridgeRam>();
        auto& r_mvs_ext = *r_mvs_ext_storage;
        r_mvs_ext.bytes[0xFD82U] = 1U;
        r_mvs_ext.bytes[0xFEF8U] = 1U;
        if (init_dual_credit_slot_flag_in_work_ram(r_aes) != 0xFFU || r_aes.bytes[0x0002U] != 0xFFU ||
            init_soft_dip_copy_byte_in_work_ram(r_aes) != 0x5AU || r_aes.bytes[0x0000U] != 0x5AU ||
            init_dual_credit_slot_flag_in_work_ram(r_mvs_jp) != 0x00U || r_mvs_jp.bytes[0x0002U] != 0x00U ||
            init_dual_credit_slot_flag_in_work_ram(r_mvs_us) != 0xFFU ||
            init_dual_credit_slot_flag_in_work_ram(r_mvs_ext) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. 0x000848..0x000A13: cartridge_user_entry across req=0 (cold AES), req=2 (bootleg), req=3 (MVS start), req=4
        auto u_cold_storage = std::make_unique<CartridgeRam>();
        auto& u_cold = *u_cold_storage;
        u_cold.bytes[0xFDAEU] = 0U;
        u_cold.bytes[0xFD82U] = 0U;
        u_cold.bytes[0xFD80U] = 0xFFU;
        const auto res_cold = run_cartridge_user_entry_in_work_ram(u_cold, 0x0008U, 0U);
        if (res_cold.exit_kind != CartridgeUserExitKind::SystemReturnColdBoot ||
            res_cold.exit_target != kBiosSystemReturnAddress || !res_cold.called_init_user_flag ||
            res_cold.init_call_count != 2U || (u_cold.bytes[0xFD80U] & 0x80U) != 0U ||
            get16(u_cold, 0x0010F000U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto u_bootleg_storage = std::make_unique<CartridgeRam>();
        auto& u_bootleg = *u_bootleg_storage;
        u_bootleg.bytes[0xFDAEU] = 2U;
        u_bootleg.bytes[0xFD82U] = 1U;
        const auto res_bootleg = run_cartridge_user_entry_in_work_ram(u_bootleg, 0U, 0x1234U);
        if (res_bootleg.exit_kind != CartridgeUserExitKind::BootlegWarning ||
            res_bootleg.exit_target != kCartridgeBootlegWarningAddress ||
            u_bootleg.bytes[0xFDAFU] != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto u_start_storage = std::make_unique<CartridgeRam>();
        auto& u_start = *u_start_storage;
        u_start.bytes[0xFDAEU] = 3U;
        u_start.bytes[0xFD82U] = 1U;
        u_start.bytes[0xFD83U] = 1U;
        u_start.bytes[0xFD92U] = 0x7EU;
        u_start.bytes[0xFE80U] = 0U;
        const auto res_start = run_cartridge_user_entry_in_work_ram(u_start, 0x0008U, 0U);
        if (res_start.exit_kind != CartridgeUserExitKind::EnterFrameLoop ||
            res_start.exit_target != kObjectFrameLoopEntryAddress || res_start.init_call_count != 6U ||
            !res_start.cleared_f000_word || u_start.bytes[0xFEC5U] != 1U ||
            u_start.bytes[0xFDAFU] != 1U || u_start.bytes[0x0000U] != 0x7EU ||
            u_start.bytes[0x0001U] != 0xFFU || u_start.bytes[0x0002U] != 0xFFU ||
            get16(u_start, 0x00100004U) != 0x0505U ||
            get32(u_start, 0x00100006U) != kIrqNopHandlerAddress ||
            (u_start.bytes[0xFD80U] & 0x80U) == 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto u_bad_storage = std::make_unique<CartridgeRam>();
        auto& u_bad = *u_bad_storage;
        u_bad.bytes[0xFDAEU] = 4U;
        const auto res_bad = run_cartridge_user_entry_in_work_ram(u_bad, 0U, 0U);
        if (res_bad.exit_kind != CartridgeUserExitKind::SystemReturnInvalidRequest ||
            res_bad.exit_target != kBiosSystemReturnAddress) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 3. 0x000B54 / 0x000B64: player_slot_transition_apply
        const std::array<std::uint8_t, kPlayerSlotTransitionTableSize> slot_tbl{
            0x00U, 0x01U, 0x00U, 0x00U,
            0x01U, 0x01U, 0x02U, 0x03U,
            0x00U, 0x01U, 0x02U, 0x03U,
            0x00U, 0x03U, 0x03U, 0x03U,
        };
        const auto st_ok = apply_player_slot_transition(slot_tbl, 1U, 3U);
        const auto st_trap = apply_player_slot_transition(slot_tbl, 1U, 4U);
        const auto st_short = apply_player_slot_transition(std::span<const std::uint8_t>{slot_tbl}.first(15U), 0U, 0U);
        if (!st_ok || st_ok->trapped || st_ok->next_status != 0x03U || st_ok->table_index != 0x07U ||
            !st_trap || !st_trap->trapped || st_short.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 4. 0x000D5E..0x000DE5: LSPC auto-anim, IRQ NOP reset, bit 15 test, memory copy
        auto l_ram_storage = std::make_unique<CartridgeRam>();
        auto& l_ram = *l_ram_storage;
        l_ram.bytes[0x0013U] = 0x10U;
        const std::uint16_t w_off = set_lspc_auto_anim_speed_in_work_ram(l_ram, 0U);
        const std::uint16_t rb_off = get_lspc_auto_anim_speed_from_work_ram(l_ram);
        const std::uint16_t w_8 = set_lspc_auto_anim_speed_in_work_ram(l_ram, 8U);
        const std::uint16_t rb_8 = get_lspc_auto_anim_speed_from_work_ram(l_ram);
        if (w_off != 0x0018U || rb_off != 0U || w_8 != 0x0710U || rb_8 != 8U ||
            !test_lspc_mode_bit15(0x8000U) || test_lspc_mode_bit15(0x7FFFU)) {
            return stage_failure(__FILE__, __LINE__);
        }
        reset_irq_handlers_to_nop_in_work_ram(l_ram);
        if ((l_ram.bytes[0x0013U] & 0x10U) != 0U ||
            get32(l_ram, 0x00100006U) != kIrqNopHandlerAddress ||
            get32(l_ram, 0x0010000AU) != kIrqNopHandlerAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        const std::array<std::uint8_t, 5> src_buf{0x11U, 0x22U, 0x33U, 0x44U, 0x55U};
        std::array<std::uint8_t, 5> dst_buf{};
        if (!copy_memory_bytes(src_buf, dst_buf, 5U) || dst_buf != src_buf ||
            copy_memory_bytes(src_buf, dst_buf, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 5. 0x000DE6: test_aabb_overlap
        constexpr AabbBox kBox{0, 0, 10, 10};
        if (!test_aabb_overlap(100, 100, kBox, 105, 105, kBox) ||   // interior overlap
            test_aabb_overlap(100, 100, kBox, 110, 100, kBox) ||    // dx == +width -> strict false
            !test_aabb_overlap(110, 100, kBox, 100, 100, kBox) ||   // dx == -width -> >= 0 true
            test_aabb_overlap(100, 100, kBox, 105, 110, kBox)) {    // Y separated -> false
            return stage_failure(__FILE__, __LINE__);
        }

        // 6. 0x000E64: insert_sorted_array_element
        std::array<std::uint8_t, 8> arr{100U, 0xAAU, 50U, 0xBBU, 20U, 0xCCU, 10U, 0xDDU};
        const std::array<std::uint8_t, 2> item{40U, 0xEEU};
        const auto cmp_desc = [](std::span<const std::uint8_t> existing, std::span<const std::uint8_t> nw, void*) noexcept -> std::int8_t {
            return (nw[0] >= existing[0]) ? std::int8_t{1} : std::int8_t{-1};
        };
        const auto ins_idx = insert_sorted_array_element(arr, 2U, 4U, item, cmp_desc, nullptr);
        const std::array<std::uint8_t, 8> expected_arr{100U, 0xAAU, 50U, 0xBBU, 40U, 0xEEU, 20U, 0xCCU};
        const std::array<std::uint8_t, 2> too_small{5U, 0xFFU};
        const auto ins_none = insert_sorted_array_element(arr, 2U, 4U, too_small, cmp_desc, nullptr);
        if (!ins_idx || *ins_idx != 2U || arr != expected_arr || ins_none.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 7. 0x000EB2..0x000FF5: active player mask, VBlank/HBlank/Timer IRQs & Fix clear plan
        l_ram.bytes[0xFDB6U] = 1U;
        l_ram.bytes[0xFDB7U] = 0U;
        if (read_bios_active_player_mask(l_ram) != 0x01U) {
            return stage_failure(__FILE__, __LINE__);
        }
        l_ram.bytes[0xFD80U] = 0x00U;
        const auto vb_bios = plan_irq_vblank_in_work_ram(l_ram, 0x0008U);
        const auto hb_idle = plan_irq_hblank_in_work_ram(l_ram);
        if (!vb_bios.delegates_to_bios_int1 || vb_bios.bios_int1_target != kBiosSystemInt1Address ||
            vb_bios.irq_ack_3c000c != 0x0004U || hb_idle.game_running || hb_idle.irq_ack_3c000c != 0x0002U) {
            return stage_failure(__FILE__, __LINE__);
        }
        l_ram.bytes[0xFD80U] = 0x80U;
        l_ram.bytes[0x0010U] = 0x80U; l_ram.bytes[0x0011U] = 0x22U;
        l_ram.bytes[0x0014U] = 0x00U; l_ram.bytes[0x0015U] = 0x03U;
        const auto tm_game = plan_irq_timer_ack_and_vblank_in_work_ram(l_ram, 0x0008U);
        const auto hb_game = plan_irq_hblank_in_work_ram(l_ram);
        if (tm_game.delegates_to_bios_int1 || tm_game.irq_ack_3c000c != 0x0006U ||
            tm_game.user_callback != kIrqNopHandlerAddress ||
            tm_game.game_tick_target != kIrqVblankGameTickAddress ||
            tm_game.bios_io_target != kBiosSystemIoAddress ||
            tm_game.restored_bank_100014 != 3U || tm_game.restored_vram_addr_100010 != 0x8022U ||
            tm_game.lspc_bit3_flag_100001 != 0xFFU || l_ram.bytes[0x0001U] != 0xFFU ||
            !hb_game.game_running || hb_game.user_callback != kIrqNopHandlerAddress ||
            hb_game.restored_bank_100014 != 3U) {
            return stage_failure(__FILE__, __LINE__);
        }

        std::array<FixLayerClearWrite, kFixLayerClearCellCount> fix_writes{};
        build_fix_layer_clear_plan(fix_writes);
        if (fix_writes[0].vram_address != 0x7000U || fix_writes[0].tile_word != 0x0020U ||
            fix_writes[31].vram_address != 0x701FU || fix_writes[31].tile_word != 0x0020U ||
            fix_writes[32].vram_address != 0x7020U || fix_writes[32].tile_word != 0x00FFU ||
            fix_writes[1247].vram_address != 0x74DFU || fix_writes[1247].tile_word != 0x00FFU ||
            fix_writes[1248].vram_address != 0x74E0U || fix_writes[1248].tile_word != 0x0020U ||
            fix_writes[1279].vram_address != 0x74FFU || fix_writes[1279].tile_word != 0x0020U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
