#include "support.h"

int stage_foundation() {
    const MotionReference source_ref{100,200,90,180}, dest_ref{20,30,10,15};
    const auto rebase_stage=rebase_actor_to_stage_reference({1000,2000,3,4},0x101000,source_ref,0x108000,dest_ref);
    if (!rebase_stage || rebase_stage->motion.x!=1080 || rebase_stage->motion.y!=2165 ||
        rebase_stage->motion.delta_x!=3 || rebase_stage->motion.delta_y!=9 ||
        rebase_stage->parent_address!=0x10e76a || rebase_stage->tail_target!=0x2ed6) return stage_failure(__FILE__, __LINE__);
    const auto same_stage=rebase_actor_to_stage_reference({1,2,3,4},0x10e76a,dest_ref,0x108000,dest_ref);
    if (!same_stage || same_stage->motion.x!=1 || same_stage->motion.y!=2 ||
        same_stage->motion.delta_x!=3 || same_stage->motion.delta_y!=4 ||
        rebase_actor_to_stage_reference({1,2,3,4},0x101000,std::nullopt,0x108000,dest_ref) ||
        rebase_actor_to_stage_reference({1,2,3,4},0,std::nullopt,0x108000,std::nullopt)) return stage_failure(__FILE__, __LINE__);
    const auto global_motion=plan_actor_motion_init_global_reference(0x12345678,0x87654321,0xfffffff0U,0xfffffff0U);
    if (global_motion.d0!=0x12345678 || global_motion.d1!=0x87654321 || global_motion.a0!=0x18 ||
        global_motion.a1!=0x675a || global_motion.call!=0x2eaa || global_motion.post_call_a0_subtract!=0x28)
        return stage_failure(__FILE__, __LINE__);
    const auto parent_tail=plan_parent_motion_tail(0xfffffff0U);
    if (parent_tail.a1!=0x18 || parent_tail.target!=0x2ea6) return stage_failure(__FILE__, __LINE__);
    const auto stage_coords=add_stage_coordinate_reference(0xabcdffff,0x12340001,2,0xffff);
    if (stage_coords.d0!=0xabcd0001 || stage_coords.d1!=0x12340000 || stage_coords.a0!=0x10e76a)
        return stage_failure(__FILE__, __LINE__);
    const auto motion_parent=plan_actor_motion_init_with_parent(0xabcdffffU,0x12340001U,2,0xffff,0xfffffff0U);
    if (motion_parent.d0!=0xabcd0001U || motion_parent.d1!=0x12340000U || motion_parent.a0!=0x18U ||
        motion_parent.a1!=0 || motion_parent.call!=0x2eaa || motion_parent.post_call_a0_subtract!=0x28) return stage_failure(__FILE__, __LINE__);
    const auto motion_direct=plan_actor_motion_init_direct(0x12345678,0x87654321,0x102000);
    if (motion_direct.d0!=0x12345678 || motion_direct.d1!=0x87654321 || motion_direct.a0!=0x102028 ||
        motion_direct.a1!=0 || motion_direct.call!=0x2eaa || motion_direct.post_call_a0_subtract!=0x28) return stage_failure(__FILE__, __LINE__);
    const auto sprite_clear_first=plan_sprite_attribute_clear_step(0);
    const auto sprite_clear_last=plan_sprite_attribute_clear_step(0x17b);
    if (!sprite_clear_first || !sprite_clear_last ||
        (*sprite_clear_first)[0].value!=0x82010000U || (*sprite_clear_first)[2].value!=0x8401f000U ||
        (*sprite_clear_first)[4].value!=0x8001ffffU || (*sprite_clear_first)[1].value!=0x7bU ||
        (*sprite_clear_last)[0].value!=0x837c0000U || (*sprite_clear_last)[2].value!=0x857cf000U ||
        (*sprite_clear_last)[4].value!=0x817cffffU || (*sprite_clear_last)[1].value!=0U) return stage_failure(__FILE__, __LINE__);
    for (std::uint16_t index=0;index<0x17cU;++index) {
        const auto step=plan_sprite_attribute_clear_step(index);
        if (!step) return stage_failure(__FILE__, __LINE__);
        const auto offset=static_cast<std::uint32_t>(index)<<16;
        const std::array<std::uint32_t,3> values{0x82010000U+offset,0x8401f000U+offset,0x8001ffffU+offset};
        for (unsigned i=0;i<3;++i) {
            if ((*step)[2*i].address!=0x3c0000 || (*step)[2*i].value!=values[i] || (*step)[2*i].width!=4 ||
                (*step)[2*i+1].address!=0x300001 || (*step)[2*i+1].value!=((0x17bU-index)&0xffU) ||
                (*step)[2*i+1].width!=1) return stage_failure(__FILE__, __LINE__);
        }
    }
    if (plan_sprite_attribute_clear_step(0x17cU) || plan_sprite_attribute_clear_step(0xffffU)) return stage_failure(__FILE__, __LINE__);
    const auto delay_setup=plan_player_initial_delay_setup_handoffs(0x101494,0x8001,0x0010,0x0020,0xabcd);
    if (delay_setup.calls!=std::array<std::uint32_t,4>{0x2ed6,0x9f1e8,0x2eaa,0x9a062} ||
        delay_setup.first_d0_word!=0x8001 || delay_setup.first_d1_word!=0xfff0 ||
        delay_setup.second_d0_word!=0 || delay_setup.second_d1_word!=0xabcd ||
        delay_setup.second_a0!=0x1014bc || delay_setup.second_a1!=0 || delay_setup.continuation!=0x92e36)
        return stage_failure(__FILE__, __LINE__);
    const auto delay_setup_wrap=plan_player_initial_delay_setup_handoffs(0xfffffff0U,0,0xffff,0,1);
    if (delay_setup_wrap.first_d1_word!=0xffff || delay_setup_wrap.second_a0!=0x18U) return stage_failure(__FILE__, __LINE__);
    std::vector<std::uint8_t> initial_spawn_rom(0x92f0c);
    initial_spawn_rom[0x92ef8]=0x12; initial_spawn_rom[0x92ef9]=0x34;
    initial_spawn_rom[0x92efa]=0x56; initial_spawn_rom[0x92efb]=0x78;
    const auto expired_empty=plan_player_initial_delay_expired(initial_spawn_rom,0,0);
    const auto expired_spawn=plan_player_initial_delay_expired(initial_spawn_rom,3,1);
    const auto expired_outside=plan_player_initial_delay_expired({},0,6);
    if (!expired_empty || expired_empty->handler!=0x9390a || expired_empty->field_82!=0x78 ||
        !expired_empty->field_9c_written || expired_empty->extra_spawn || expired_empty->continuation!=0x92eec ||
        !expired_spawn || expired_spawn->handler!=0x9327a || !expired_spawn->extra_spawn ||
        expired_spawn->extra_spawn->handler!=0x12345678 || expired_spawn->extra_spawn->pool!=0x1013ec ||
        expired_spawn->extra_spawn->allocation_d0_word!=0x1d || expired_spawn->extra_spawn->allocation_call!=0x2344 ||
        expired_spawn->extra_spawn->motion_call!=0x2ffa || expired_spawn->extra_spawn->motion_d0!=0 ||
        expired_spawn->extra_spawn->motion_d1!=0 || expired_spawn->field_9c_written ||
        !expired_outside || expired_outside->field_9c!=6 || expired_outside->field_9c_written ||
        plan_player_initial_delay_expired({},0,0)) return stage_failure(__FILE__, __LINE__);
    const auto delay_zero=tick_player_initial_delay(0);
    const auto delay_one=tick_player_initial_delay(1);
    const auto delay_wrap=tick_player_initial_delay(0xffff);
    if (delay_zero.timer_7e!=0xffff || !delay_zero.allocation_called || delay_zero.allocation_handler!=0x96658 ||
        delay_zero.allocation_call!=0x22e4 || delay_zero.allocation_d0_word!=0xe || delay_zero.continuation!=0x92e70 ||
        delay_one.timer_7e!=0 || delay_one.allocation_called || delay_one.allocation_handler || delay_one.continuation!=0x92eec ||
        delay_wrap.timer_7e!=0xfffe || delay_wrap.allocation_called || delay_wrap.continuation!=0x92eec) return stage_failure(__FILE__, __LINE__);
    const auto initial_setup=plan_player_initial_setup_handoffs(0xff,0x1234,0xabcd,0x5a);
    if (initial_setup.calls!=std::array<std::uint32_t,4>{0x849c,0x92a48,0x8fe56,0x8ff8a} ||
        initial_setup.slot_words!=std::array<std::uint16_t,2>{0x1234,0xabcd} || initial_setup.flags_14_before_calls!=0x7f ||
        initial_setup.field_9c_after_call!=0x5a || initial_setup.continuation!=0x92d60) return stage_failure(__FILE__, __LINE__);
    const auto initial_palette_copy=plan_player_initial_palette_copy(0xa5,0x39);
    if (initial_palette_copy.upload_call!=0x85ffc || initial_palette_copy.next_call!=0x76d8a ||
        initial_palette_copy.d0!=0xa5 || initial_palette_copy.d1_low_word!=0 ||
        initial_palette_copy.d2_low_word!=8 || initial_palette_copy.field_12!=0x39) return stage_failure(__FILE__, __LINE__);
    std::vector<std::uint8_t> initial_palettes_rom(0x90e84);
    for (unsigned i=0;i<4;++i) {
        initial_palettes_rom[0x90e54+2*i]=0x12; initial_palettes_rom[0x90e55+2*i]=static_cast<std::uint8_t>(i);
        initial_palettes_rom[0x90e7c+2*i]=0x34; initial_palettes_rom[0x90e7d+2*i]=static_cast<std::uint8_t>(i);
    }
    const auto palettes_normal=plan_player_initial_palette_handoffs(initial_palettes_rom,0,{0,2,3});
    const auto palettes_mummy=plan_player_initial_palette_handoffs(initial_palettes_rom,3,{3,1,0});
    if (!palettes_normal || palettes_normal->table_address!=0x90e54 || palettes_normal->call_address!=0x86098 ||
        palettes_normal->d1_low_byte!=1 || palettes_normal->palette_words!=std::array<std::uint16_t,3>{0x1200,0x1202,0x1203} ||
        !palettes_mummy || palettes_mummy->table_address!=0x90e7c ||
        palettes_mummy->palette_words!=std::array<std::uint16_t,3>{0x3403,0x3401,0x3400} ||
        plan_player_initial_palette_handoffs(initial_palettes_rom,0,{0,4,0}) ||
        plan_player_initial_palette_handoffs(std::span<const std::uint8_t>(initial_palettes_rom).first(0x90e7c),3,{0,0,0}))
        return stage_failure(__FILE__, __LINE__);
    const auto initial_wait_busy=plan_player_initial_wait_gate(0x80,std::nullopt);
    const auto initial_wait_carry=plan_player_initial_wait_gate(0,true);
    const auto initial_wait_ready=plan_player_initial_wait_gate(0,false);
    if (!initial_wait_busy || initial_wait_busy->calls_098c3a || initial_wait_busy->calls_08617c || initial_wait_busy->continuation ||
        !initial_wait_carry || !initial_wait_carry->calls_098c3a || initial_wait_carry->calls_08617c || initial_wait_carry->continuation ||
        !initial_wait_ready || !initial_wait_ready->calls_098c3a || !initial_wait_ready->calls_08617c ||
        initial_wait_ready->continuation!=0x92c7a || plan_player_initial_wait_gate(0,std::nullopt)) return stage_failure(__FILE__, __LINE__);
    for (const std::uint16_t slot : {std::uint16_t{0},std::uint16_t{1},std::uint16_t{7},std::uint16_t{8},std::uint16_t{0xffff}}) {
        const auto prelude=initialize_player_entry_prelude(0xabcd1234U,slot,0x11,0x20);
        if (prelude.d0!=(0xabcd0000U|slot) || prelude.field_50!=0xf7714 || prelude.field_64!=0x8834 ||
            prelude.field_1e!=0x8834 || prelude.flags_14!=0x91 || prelude.field_5b!=(0x20U|(1U<<(slot&7U))))
            return stage_failure(__FILE__, __LINE__);
    }
    const std::array<std::uint32_t,7> initial_handlers{0x9308c,0x9390a,0x92f0c,0x92e00,0x92dd8,0x93092,0x9308c};
    for (std::uint32_t mode=0;mode<initial_handlers.size();++mode) {
        const auto out=dispatch_player_initial_mode(0,0xabcd0000U|mode,0x7654fedc,0x27,0x1234);
        if (out.handler!=initial_handlers[mode] || out.field_78!=(mode==1 ? 0xff : 0x27) ||
            out.field_78_write_count!=(mode==1 ? 2 : 0) || out.field_7e!=(mode==4 ? 0xfedc : 0x1234) ||
            out.field_7e_written!=(mode==4)) return stage_failure(__FILE__, __LINE__);
        const auto override=dispatch_player_initial_mode(0x80,mode,0xffffffff,0x27,0x1234);
        if (override.handler!=0x92e00 || override.field_78_write_count || override.field_7e_written ||
            override.field_78!=0x27 || override.field_7e!=0x1234) return stage_failure(__FILE__, __LINE__);
    }
    const auto initial_height=plan_player_initial_height_handoff(0x110,0x100,0x20,false);
    const auto height_clamped=plan_player_initial_height_handoff(0,1,0x1234,true);
    const auto height_equal=plan_player_initial_height_handoff(0x120,0x100,0x20,false);
    if (initial_height.helper_d0_word!=0x10 || initial_height.refresh_call!=0x2ed6 ||
        initial_height.helper_call!=0x9a06a || initial_height.target!=0x93092 ||
        height_clamped.helper_d0_word!=0x1234 || height_clamped.target!=0x9308c || height_equal.helper_d0_word!=0x20)
        return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t,16> transitions{0xff,1,2,3,0,1,2,3,0,0xff,0xff,3,0,0xff,0xff,0xff};
    for (unsigned state=0;state<4;++state) for (unsigned event=0;event<4;++event) {
        const auto selected=select_player_post_transition(0,static_cast<std::uint8_t>(state),static_cast<std::uint8_t>(event),transitions);
        const auto expected=transitions[state*4+event];
        if (!selected || !selected->field_92_written || selected->field_92!=0xff || !selected->table_read ||
            selected->old_field_91!=state || selected->table_value!=expected || selected->field_91_written!=(expected<0x80) ||
            selected->field_91!=(expected<0x80 ? expected : state)) return stage_failure(__FILE__, __LINE__);
    }
    const auto transition_locked=select_player_post_transition(0x80,0xff,0,transitions);
    const auto transition_no_event=select_player_post_transition(0,0xff,4,transitions);
    if (!transition_locked || transition_locked->table_read || transition_locked->field_92_written ||
        !transition_no_event || transition_no_event->table_read || transition_no_event->field_92_written ||
        select_player_post_transition(0,4,0,transitions)) return stage_failure(__FILE__, __LINE__);
    for (unsigned selected=0;selected<4;++selected) for (unsigned locked=0;locked<2;++locked)
        for (unsigned active=0;active<2;++active) {
            const auto out=handle_player_post_transition_two(static_cast<std::uint8_t>(selected),
                static_cast<std::uint8_t>(locked ? 0x80 : 0),static_cast<std::uint8_t>(active ? 0x40 : 0),0x12345678);
            const bool write=selected==2 && !locked && active;
            if (out.handled!=(selected==2) || out.handler_written!=write || out.handler!=(write ? 0x93736 : 0x12345678))
                return stage_failure(__FILE__, __LINE__);
        }
    const auto state_one_upper=handle_player_post_transition_one(1,0x40,0xff,0x12345678,0,std::nullopt);
    const auto state_one_idle=handle_player_post_transition_one(1,0,0xff,0x12345678,0x94ef0,std::nullopt);
    const auto state_one_helper=handle_player_post_transition_one(1,0x40,0xff,0x12345678,0x94ef0,2);
    const auto state_one_fallthrough=handle_player_post_transition_one(2,0x40,0xff,0x12345678,0x94ef0,std::nullopt);
    if (!state_one_upper || !state_one_upper->handled || state_one_upper->timer_97!=6 ||
        state_one_upper->upper_handler!=0x9502a || !state_one_upper->upper_handler_written || state_one_upper->helper_called ||
        !state_one_idle || state_one_idle->helper_called || state_one_idle->handler_written ||
        !state_one_helper || !state_one_helper->helper_called || state_one_helper->handler!=0x93c44 ||
        !state_one_fallthrough || state_one_fallthrough->handled ||
        handle_player_post_transition_one(1,0x40,0,0,0x94ef0,std::nullopt)) return stage_failure(__FILE__, __LINE__);
    const auto select_two=select_and_handle_player_transition_two(0,0x40,0,2,0x941e0,transitions);
    const auto select_other=select_and_handle_player_transition_two(0,0x40,0,1,0x941e0,transitions);
    const auto select_negative=select_and_handle_player_transition_two(0,0x40,0,0,0x941e0,transitions);
    const auto select_disabled=select_and_handle_player_transition_two(0x80,0x40,0,2,0x941e0,transitions);
    if (!select_two || !select_two->state_two || select_two->state_two->handler!=0x93736 ||
        !select_other || select_other->state_two || !select_negative || select_negative->state_two ||
        !select_disabled || select_disabled->state_two ||
        select_and_handle_player_transition_two(0,0,4,0,0,transitions)) return stage_failure(__FILE__, __LINE__);
    const auto state_three_0=plan_player_post_transition_three(3,0,0x81,0x58,0xabcd,0x12345678);
    const auto state_three_1=plan_player_post_transition_three(3,1,0,0x58,0xabcd,0x12345678);
    const auto state_not_three=plan_player_post_transition_three(2,0xffff,0x81,0x58,0xabcd,0x12345678);
    if (!state_three_0 || !state_three_0->handled || state_three_0->slot_byte_address!=0x10c346 ||
        state_three_0->slot_word_address!=0x10c34c || state_three_0->slot_byte!=0xff || state_three_0->slot_word!=0xffff ||
        state_three_0->flags_14!=0x41 || state_three_0->field_58!=0 || state_three_0->timer_82!=0x14 ||
        state_three_0->handler!=0x9316a || !state_three_1 || state_three_1->slot_byte_address!=0x10c347 ||
        state_three_1->slot_word_address!=0x10c34e || !state_not_three || state_not_three->handled ||
        state_not_three->handler!=0x12345678 || plan_player_post_transition_three(3,2,0,0,0,0)) return stage_failure(__FILE__, __LINE__);
    const auto other_from_two=handle_player_post_transition_other(0,2,0,0x12345678,0,std::nullopt);
    const auto other_from_three=handle_player_post_transition_other(0,3,0,0x12345678,0,std::nullopt);
    const auto other_upper=handle_player_post_transition_other(0,1,0,0x12345678,0,std::nullopt);
    const auto other_helper=handle_player_post_transition_other(0,0,0x40,0x12345678,0x94ef0,2);
    const auto other_skipped=handle_player_post_transition_other(3,0,0x40,0x12345678,0x94ef0,std::nullopt);
    if (!other_from_two || other_from_two->handler!=0x9373e || !other_from_three || other_from_three->handler!=0x93122 ||
        !other_upper || other_upper->upper_handler!=0x94fe8 || !other_helper || other_helper->handler!=0x93c20 ||
        !other_helper->helper_called || !other_skipped || other_skipped->handled ||
        handle_player_post_transition_other(0,0,0x40,0,0x94ef0,std::nullopt)) return stage_failure(__FILE__, __LINE__);
    const auto dispatch_one=plan_player_post_transition_dispatch(0,0x40,0,1,0,0,0,0,0,0x941e0,0,std::nullopt,transitions);
    const auto dispatch_two=plan_player_post_transition_dispatch(0,0x40,0,2,0,0,0,0,0,0x941e0,0,std::nullopt,transitions);
    const auto dispatch_three=plan_player_post_transition_dispatch(0,0,0,3,1,0x81,0x58,0,0,0x941e0,0,std::nullopt,transitions);
    const auto dispatch_other=plan_player_post_transition_dispatch(0,0,1,0,0,0,0,0,0,0x941e0,0,std::nullopt,transitions);
    const auto dispatch_ignored=plan_player_post_transition_dispatch(0,0,0,0,0,0,0,0,0,0x941e0,0,std::nullopt,transitions);
    if (!dispatch_one || !dispatch_one->one || dispatch_one->one->upper_handler!=0x9502a ||
        !dispatch_two || !dispatch_two->two || dispatch_two->two->handler!=0x93736 ||
        !dispatch_three || !dispatch_three->three || dispatch_three->three->slot_word_address!=0x10c34e ||
        !dispatch_other || !dispatch_other->other || dispatch_other->other->upper_handler!=0x94fe8 ||
        !dispatch_ignored || dispatch_ignored->one || dispatch_ignored->two || dispatch_ignored->three || dispatch_ignored->other ||
        plan_player_post_transition_dispatch(0,0,0,3,2,0,0,0,0,0,0,std::nullopt,transitions) ||
        plan_player_post_transition_dispatch(0,0x40,0,1,0,0,0,0,0,0,0x94ef0,std::nullopt,transitions)) return stage_failure(__FILE__, __LINE__);
    const auto timer_zero=update_player_post_timer(0,0xff,0xff,0x12,0x17,0x18);
    const auto timer_done=update_player_post_timer(1,0,0xff,0x12,0x17,0x18);
    const auto timer_odd=update_player_post_timer(0x12,0,4,0x12,0x17,0x18);
    const auto timer_even=update_player_post_timer(0x11,0,4,0x12,0x17,0x18);
    const auto timer_short=update_player_post_timer(0x10,0,4,0x12,0x17,0x18);
    const auto timer_disabled=update_player_post_timer(0x12,0,0,0x12,0x17,0x18);
    if (timer_zero.flags_14!=0xbf || timer_zero.timer_written || timer_zero.field_12_written || timer_zero.flags_98_written ||
        timer_done.timer_82!=0 || timer_done.flags_14!=0x40 || timer_done.flags_98!=0xfb || timer_done.field_12!=0x17 ||
        !timer_done.timer_written || !timer_done.field_12_written || !timer_done.flags_98_written ||
        timer_odd.timer_82!=0x11 || timer_odd.field_12!=0x18 || timer_even.field_12!=0x17 ||
        timer_short.field_12!=0x17 || timer_disabled.field_12!=0x17) return stage_failure(__FILE__, __LINE__);
    for (unsigned prior=0;prior<2;++prior) for (unsigned global=0;global<2;++global)
        for (unsigned carry=0;carry<2;++carry) {
            const auto out=update_player_post_status(static_cast<std::uint8_t>(global ? 0x80 : 0),carry!=0,
                static_cast<std::uint8_t>(0x81|(prior ? 0x40 : 0)),0x58);
            const bool active=prior || global || carry;
            if (out.field_58_written!=active || out.field_58!=(active ? 0 : 0x58) || out.flags_14!=(active ? 0x41 : 0x81))
                return stage_failure(__FILE__, __LINE__);
        }
    const auto slot_zero=check_player_slot_status(0,0,0xffffffff);
    const auto slot_one=check_player_slot_status(1,0,0x80000000);
    const auto slot_other=check_player_slot_status(0xffff,0xffffffff,0);
    if (player_slot_mask_address(0)!=0x10e7d6 || player_slot_mask_address(0x100)!=0x10e7d6 ||
        player_slot_mask_address(1)!=0x10e7dc || player_slot_mask_address(0xffff)!=0x10e7dc ||
        slot_zero.selected_address!=0x10e7e2 || slot_zero.carry || slot_one.selected_address!=0x10e7e6 || !slot_one.carry ||
        slot_other.selected_address!=0x10e7e6 || slot_other.carry) return stage_failure(__FILE__, __LINE__);
    const auto transition_mask= evaluate_player_transition_mask(0,0,0,0,0xff,0x00030002,0,0,0xff,0x80,1);
    const auto transition_mirror= evaluate_player_transition_mask(1,0,0,0,0xff,0x00080000,1,0,0,0,0xff);
    const auto transition_filter= evaluate_player_transition_mask(0,2,5,4,0,0xffffffff,0,0,0,0,0xff);
    if (!transition_mask || transition_mask->d0!=0x00020001 || transition_mask->flags_14!=0x30 ||
        transition_mask->flags_98!=0xf7 || transition_mask->field_99!=0x81 || transition_mask->mask_address!=0x10e7d6 ||
        !transition_mirror || transition_mirror->d0!=8 || transition_mirror->flags_98!=8 ||
        transition_mirror->mask_address!=0x10e7dc || !transition_filter || transition_filter->d0!=0xffafffaf ||
        evaluate_player_transition_mask(2,0,0,0,0,0,0,0,0,0,0)) return stage_failure(__FILE__, __LINE__);
    const auto status_slot=resolve_player_post_status(0,1,0,1,0x81,0x58);
    const auto status_empty=resolve_player_post_status(0,0,0,1,0x81,0x58);
    if (!status_slot.slot.carry || status_slot.actor.flags_14!=0x41 || status_slot.actor.field_58!=0 ||
        status_empty.slot.carry || status_empty.actor.flags_14!=0x81 || status_empty.actor.field_58!=0x58) return stage_failure(__FILE__, __LINE__);
    const auto external_active=apply_player_post_external_result(0x10,1,0x81,0x58,0x92,0x12345678);
    const auto external_final=apply_player_post_external_result(0x10,3,0x81,0x58,0x92,0x12345678);
    const auto external_flagged=apply_player_post_external_result(0,3,0x80,0x58,0x92,0x12345678);
    const auto external_idle=apply_player_post_external_result(0xff,3,0,0x58,0x92,0x12345678);
    if (external_active.handler_written || external_active.flags_14!=0x41 || external_active.field_58!=0 || external_active.field_92!=3 ||
        !external_active.flags_14_written || !external_active.field_58_written || !external_active.field_92_written ||
        !external_final.handler_written || external_final.handler!=0x94298 || external_final.flags_14_written ||
        !external_flagged.handler_written || external_flagged.handler!=0x94298 || external_idle.handler_written ||
        external_idle.flags_14_written || external_idle.field_58_written || external_idle.field_92_written) return stage_failure(__FILE__, __LINE__);
    const auto bounds_below=apply_player_post_bounds(0xffff,0,0,1,0x58,0x12345678);
    const auto bounds_equal=apply_player_post_bounds(0x8000,0x8000,0,1,0x58,0x12345678);
    const auto bounds_override=apply_player_post_bounds(0x8000,0x7fff,1,1,0x58,0x12345678);
    const auto bounds_override_only=apply_player_post_bounds(0x7fff,0x8000,1,1,0x58,0x12345678);
    if (bounds_below.handler!=0x9462e || bounds_below.flags_14!=0x81 || !bounds_below.handler_written ||
        bounds_below.field_58_written || bounds_equal.handler_written || bounds_equal.flags_14_written ||
        bounds_override.handler!=0x94298 || bounds_override.field_58!=6 || !bounds_override.field_58_written ||
        bounds_override_only.handler!=0x94298 || bounds_override_only.flags_14!=0x81) return stage_failure(__FILE__, __LINE__);
    for (unsigned value=0;value<256;++value) {
        const auto tail=finish_player_post_frame_tail(0xab,static_cast<std::uint8_t>(value));
        if (tail.flags_98!=((0xab&0xfe)|((value==4 || value==5) ? 1 : 0)) || tail.field_9a!=0xff)
            return stage_failure(__FILE__, __LINE__);
    }
    MotionNode initial_child{}; initial_child.world_x=0x11112222; initial_child.world_y=0x33334444;
    initial_child.previous_x=0x55556666; initial_child.previous_y=0x77778888; initial_child.stamp=1;
    const auto child_motion=initialize_child_motion(initial_child,0xffff0002,0xaaaaffff,
        {0x00030000,0x00040000,0x00028000,0x00050000},
        {0x00010000,0x00020000,0x00008000,0x00010000},0,2);
    if (child_motion.parent_address!=0x10e76a || child_motion.node.local_x!=0x00040000 || child_motion.node.local_y!=0x00010000 ||
        child_motion.node.velocity_x!=0 || child_motion.node.velocity_y!=0xfffe0000 ||
        child_motion.node.world_x!=0x00050000 || child_motion.node.world_y!=0x00030000 ||
        child_motion.node.previous_x!=0x11112222 || child_motion.node.previous_y!=0x33334444 || child_motion.node.stamp!=2)
        return stage_failure(__FILE__, __LINE__);
    initial_child.stamp=0;
    const auto first_motion=initialize_child_motion(initial_child,0,0,{0,0,0,0},{0,0,0,0},3,9);
    if (first_motion.node.stamp!=9 || first_motion.node.previous_x!=0 || first_motion.node.previous_y!=0 || first_motion.node.fractional_carry!=3)
        return stage_failure(__FILE__, __LINE__);
    for (unsigned parent=0; parent<256; ++parent) {
        const auto flags=initialize_spawn_child_flags(0xabcdef55U,static_cast<std::uint8_t>(parent));
        if (flags.d0!=(0xabcdef00U | (parent & 3U)) || flags.child_flags_13!=(parent & 3U) ||
            flags.zero!=((parent & 3U)==0)) return stage_failure(__FILE__, __LINE__);
    }
    const auto post_spawn_plan=plan_player_post_spawn(0xabcd);
    if (post_spawn_plan.handler!=0x964be || post_spawn_plan.pool!=0x1013ec || post_spawn_plan.allocation_word!=0x2c ||
        post_spawn_plan.child_field_offset!=0x6c || post_spawn_plan.child_field_value!=0xabcd ||
        post_spawn_plan.first_callback!=0x2f9c || post_spawn_plan.second_callback!=0x2ffa ||
        post_spawn_plan.second_d0!=0 || post_spawn_plan.second_d1!=0x10) return stage_failure(__FILE__, __LINE__);
    const auto spawn=decide_player_post_spawn(1,0xff,1);
    const auto no_spawn=decide_player_post_spawn(1,0xff,0);
    const auto wrong_state=decide_player_post_spawn(0,0xff,1);
    const auto inactive=decide_player_post_spawn(1,0,1);
    if (!spawn.spawn_requested || !spawn.field_92_written || spawn.field_92!=0 ||
        no_spawn.spawn_requested || no_spawn.field_92_written || wrong_state.spawn_requested ||
        inactive.spawn_requested || inactive.field_92!=1) return stage_failure(__FILE__, __LINE__);
    const auto activation_idle=update_player_post_frame_activation(0,0x12,0x3456);
    const auto activation_empty=update_player_post_frame_activation(0,0x12,0);
    const auto activation_forced=update_player_post_frame_activation(0x80,0xff,0xffff);
    if (activation_idle.activation!=0x12 || activation_idle.marker!=0x3456 || activation_idle.activation_written ||
        activation_idle.marker_written || activation_empty.activation!=0xff || activation_empty.marker!=0xffff ||
        !activation_empty.activation_written || !activation_empty.marker_written || !activation_forced.activation_written ||
        !activation_forced.marker_written) return stage_failure(__FILE__, __LINE__);
    const auto counter_idle=tick_player_post_frame_counter(0,2,0xaa);
    const auto counter_expire=tick_player_post_frame_counter(1,2,0xaa);
    const auto counter_other=tick_player_post_frame_counter(1,0,0xaa);
    const auto counter_busy=tick_player_post_frame_counter(0xffff,2,0xaa);
    if (counter_idle.counter!=0 || counter_idle.field_92!=0xaa || counter_idle.counter_written || counter_idle.field_92_written ||
        counter_expire.counter!=0 || counter_expire.field_92!=0 || !counter_expire.counter_written || !counter_expire.field_92_written ||
        counter_other.counter!=0 || counter_other.field_92!=0xaa || !counter_other.counter_written || counter_other.field_92_written ||
        counter_busy.counter!=0xfffe || counter_busy.field_92!=0xaa || !counter_busy.counter_written || counter_busy.field_92_written) return stage_failure(__FILE__, __LINE__);
    const auto post_checks=step_player_post_frame_checks(0,0x12,0,1,2,0xaa);
    if (post_checks.activation.activation!=0xff || post_checks.activation.marker!=0xffff ||
        !post_checks.activation.activation_written || post_checks.counter.counter!=0 || post_checks.counter.field_92!=0 ||
        !post_checks.counter.field_92_written) return stage_failure(__FILE__, __LINE__);
    InteractionCandidateInput candidate{};
    candidate.actor_y=0x10000; candidate.object_y_other=0x20000; candidate.actor_x=0x20000;
    candidate.d7=0x12345678; candidate.midpoint=4; candidate.width=8; candidate.actor_flags=0x40;
    const auto candidate_hit=resolve_interaction_candidate(candidate);
    candidate.width=0;
    const auto candidate_rejected=resolve_interaction_candidate(candidate);
    candidate.actor_y=0; candidate.object_y=0x30000; candidate.object_y_other=0x40000;
    const auto candidate_vertical=resolve_interaction_candidate(candidate);
    if (candidate_hit.path!=3 || candidate_hit.actor_flags!=0x58 || candidate_hit.object_flags!=0x18 ||
        candidate_hit.d7!=0x12345678 || candidate_rejected.path!=2 || candidate_rejected.actor_flags!=0x40 ||
        candidate_vertical.path!=0 || candidate_vertical.d7!=0x12345678) return stage_failure(__FILE__, __LINE__);
    InteractionCandidateInput registry_candidate{};
    registry_candidate.actor_y=0x10000; registry_candidate.actor_y_other=0x40000;
    registry_candidate.object_y_other=0x20000; registry_candidate.actor_x=0x20000;
    registry_candidate.midpoint=4; registry_candidate.width=8; registry_candidate.type=1;
    std::array<InteractionRegistrySlot,16> registry_slots{};
    registry_slots[0]={0x102000,0,0,registry_candidate};
    registry_candidate.type=0;
    registry_slots[1]={0x102100,1,0,registry_candidate};
    InteractionRegistryRegisters registry_regs{}; registry_regs.d7=0x12345678; registry_regs.actor_flags=0x40;
    const auto registry_result=scan_interaction_registry(0,0x101494,registry_slots,registry_regs);
    const auto registry_inhibited=scan_interaction_registry(1,0,registry_slots,registry_regs);
    std::array<InteractionRegistrySlot,16> registry_ineligible{};
    registry_ineligible[15]={0x102200,0,0x42,std::nullopt};
    registry_regs.d0=0xabcdef12;
    const auto registry_skipped=scan_interaction_registry(0,0x101494,registry_ineligible,registry_regs);
    auto registry_missing=registry_slots; registry_missing[1].candidate.reset();
    auto registry_alias=registry_slots; registry_alias[1].object=registry_alias[0].object;
    auto registry_inconsistent=registry_slots; registry_inconsistent[1].candidate->actor_x++;
    if (!registry_result || registry_result->registers.d6!=16 || registry_result->registers.d7!=0xffffffff ||
        registry_result->registers.actor_flags!=0x58 || registry_result->object_flags[0]!=0x18 ||
        registry_result->object_flags[1]!=0x18 || !registry_inhibited || registry_inhibited->registers.d7!=0x12340000 ||
        !registry_skipped || registry_skipped->registers.d0!=0xabcdef12 || registry_skipped->registers.d7!=0 ||
        registry_skipped->registers.a0!=0x102200 || registry_skipped->object_flags[15]!=0x42 ||
        scan_interaction_registry(0,0x101494,registry_missing,registry_regs) ||
        scan_interaction_registry(0,0x101494,registry_alias,registry_regs) ||
        scan_interaction_registry(0,0x101494,registry_inconsistent,registry_regs)) return stage_failure(__FILE__, __LINE__);
    std::vector<std::uint8_t> interaction_ram(0x10000);
    const auto interaction_put32=[&](std::uint32_t address,std::uint32_t value) {
        for (int i=0;i<4;++i) interaction_ram[address-0x100000+i]=static_cast<std::uint8_t>(value>>(24-i*8));
    };
    const auto interaction_put16=[&](std::uint32_t address,std::uint16_t value) {
        interaction_ram[address-0x100000]=static_cast<std::uint8_t>(value>>8);
        interaction_ram[address-0x100000+1]=static_cast<std::uint8_t>(value);
    };
    interaction_ram[0x14a7]=0x40;
    interaction_put32(0x1014d0,0x20000); interaction_put32(0x1014d4,0x10000); interaction_put32(0x1014dc,0x40000);
    interaction_put32(0x106386,0x10ed00); interaction_put32(0x10638a,0x10ee00);
    interaction_put32(0x10638e,0x10eb00); interaction_put32(0x106392,0x10ea00);
    interaction_ram[0xeb69]=1; interaction_put32(0x10ed48,0x20000); interaction_put32(0x10eb48,0x20000);
    interaction_put32(0x10eb44,0xffff0000); interaction_put16(0x10ee00,1); interaction_put16(0x10ee02,4);
    interaction_put16(0x10ee08,8); interaction_put16(0x10ea02,4); interaction_put16(0x10ea08,8);
    const std::array<TerrainDataRange,1> interaction_ranges{{{0x100000,interaction_ram}}};
    const auto memory_snapshot=read_interaction_registry_snapshot(interaction_ranges,0x101494);
    const auto overridden_snapshot=read_interaction_registry_snapshot(interaction_ranges,0x101494,0x30000);
    const std::array<TerrainDataRange,2> ambiguous_interaction_ranges{{interaction_ranges[0],interaction_ranges[0]}};
    if (!memory_snapshot || !overridden_snapshot || !overridden_snapshot->slots[0].candidate ||
        overridden_snapshot->slots[0].candidate->velocity_x!=0x30000 ||
        read_interaction_registry_snapshot(ambiguous_interaction_ranges,0x101494)) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t,12> interaction_rom_descriptor{{0,1,0,4,0,0,0,0,0,8,0,0}};
    interaction_put32(0x10638a,0x80000);
    const std::array<TerrainDataRange,2> interaction_mixed_ranges{{interaction_ranges[0],{0x80000,interaction_rom_descriptor}}};
    const auto mixed_snapshot=read_interaction_registry_snapshot(interaction_mixed_ranges,0x101494);
    if (!mixed_snapshot || !mixed_snapshot->slots[0].candidate || mixed_snapshot->descriptors[0]!=0x80000 ||
        mixed_snapshot->slots[0].candidate->type!=1 || mixed_snapshot->slots[0].candidate->width!=8) return stage_failure(__FILE__, __LINE__);
    interaction_put32(0x10638a,0x10ee00);
    InteractionRegistryRegisters memory_regs{}; memory_regs.actor_flags=memory_snapshot->actor_flags;
    const auto memory_result=scan_interaction_registry(memory_snapshot->inhibit,memory_snapshot->actor,memory_snapshot->slots,memory_regs);
    if (!memory_result || memory_result->registers.actor_flags!=0x58 || memory_result->object_flags[0]!=0x18 ||
        memory_result->object_flags[1]!=0 || memory_result->registers.d7!=0xffffffff) return stage_failure(__FILE__, __LINE__);
    interaction_ram[0xeb13]=1;
    if (apply_interaction_registry_flags(*memory_snapshot,*memory_result,0x100000,interaction_ram) ||
        interaction_ram[0x14a7]!=0x40 || interaction_ram[0xed13]!=0) return stage_failure(__FILE__, __LINE__);
    interaction_ram[0xeb13]=0;
    interaction_put32(0x106386,0x10ec00);
    if (apply_interaction_registry_flags(*memory_snapshot,*memory_result,0x100000,interaction_ram) ||
        interaction_ram[0x14a7]!=0x40 || interaction_ram[0xed13]!=0) return stage_failure(__FILE__, __LINE__);
    interaction_put32(0x106386,0x10ed00);
    interaction_put32(0x10638a,0x10ea00);
    if (apply_interaction_registry_flags(*memory_snapshot,*memory_result,0x100000,interaction_ram) ||
        interaction_ram[0x14a7]!=0x40 || interaction_ram[0xed13]!=0) return stage_failure(__FILE__, __LINE__);
    interaction_put32(0x10638a,0x10ee00);
    interaction_ram[0xeb69]=0;
    if (apply_interaction_registry_flags(*memory_snapshot,*memory_result,0x100000,interaction_ram) ||
        interaction_ram[0x14a7]!=0x40 || interaction_ram[0xed13]!=0) return stage_failure(__FILE__, __LINE__);
    interaction_ram[0xeb69]=1;
    if (!apply_interaction_registry_flags(*memory_snapshot,*memory_result,0x100000,interaction_ram) ||
        interaction_ram[0x14a7]!=0x58 || interaction_ram[0xed13]!=0x18 || interaction_ram[0xeb13]!=0) return stage_failure(__FILE__, __LINE__);
    const auto type_other=interaction_descriptor_check(2,0,0,0,0,0x12345678,0x87654321);
    const auto type_inside=interaction_descriptor_check(1,0x30000,0x20000,1,1,0,0x87654321);
    const auto type_edge=interaction_descriptor_check(1,0x40000,0x20000,1,1,0,0x87654321);
    const auto type_fraction=interaction_descriptor_check(1,0x21234,0x20000,1,0xffff,0,0);
    if (type_other.d0!=0x12345678 || type_other.d7!=0x87654321 || type_inside.d0!=0 ||
        type_inside.d7!=0x87654321 || type_edge.d0!=1 || type_edge.d7!=0xffffffff ||
        type_fraction.d0!=0x1234ffff || type_fraction.d7!=0xffffffff) return stage_failure(__FILE__, __LINE__);
    const auto hit=interaction_horizontal_flags({2,0,0,2,false},4,0,8,0x40,0);
    const auto away=interaction_horizontal_flags({2,0x10000,0x10000,2,false},4,0,8,0x40,0);
    const auto object_only=interaction_horizontal_flags({2,0x10000,0xffff0000,2,false},4,0,8,0x40,0);
    const auto opposite=interaction_horizontal_flags({6,0,0,6,false},4,0,8,0x40,0);
    const auto flags_wrap=interaction_horizontal_flags({0,1,1,0xabcd0001,false},0,2,0xffff,0,0);
    if (!hit || hit->actor_flags!=0x58 || hit->object_flags!=0x18 ||
        !away || away->actor_flags!=0x40 || away->object_flags!=0 ||
        !object_only || object_only->actor_flags!=0x40 || object_only->object_flags!=0x18 ||
        !opposite || opposite->actor_flags!=0x58 || opposite->object_flags!=0x18 ||
        !flags_wrap || flags_wrap->d5!=0xabcdffff ||
        interaction_horizontal_flags({0,0,0,0,true},4,0,8,0,0)) return stage_failure(__FILE__, __LINE__);
    const auto horizontal_open=interaction_horizontal_entry(0x30000,0x10000,0,0,0,1,8);
    const auto horizontal_mirrored=interaction_horizontal_entry(0x30000,0x10000,0,0,1,1,8);
    const auto horizontal_wrap=interaction_horizontal_entry(0,0,0,0,0,1,0xffff);
    if (horizontal_open.d0!=3 || horizontal_open.d3!=0xfffd0000 || horizontal_open.d4!=0 ||
        horizontal_open.d5!=1 || horizontal_open.rejected || horizontal_mirrored.d0!=0xfffb ||
        !horizontal_mirrored.rejected || horizontal_wrap.d0!=0xffff || !horizontal_wrap.rejected) return stage_failure(__FILE__, __LINE__);
    const auto vertical_before=interaction_vertical_check(0,0,0,0x10000,0x20000,0,0);
    const auto vertical_after=interaction_vertical_check(0,0,0x20000,0,0x10000,0,0);
    const auto vertical_overlap=interaction_vertical_check(0,0,0x10000,0,0x20000,0,0);
    const auto vertical_offset=interaction_vertical_check(0,0,0x10000,0,0x20000,1,2);
    const auto vertical_parent=interaction_vertical_check(0xffff0000,0x10000,0x20000,0,0x10000,0,0);
    const auto vertical_at_lower=interaction_vertical_check(0,0,0,0,0x10000,0,0);
    const auto vertical_at_upper=interaction_vertical_check(0,0,0x10000,0,0x10000,0,0);
    if (vertical_before.path!=0 || vertical_after.path!=1 || vertical_overlap.path!=2 ||
        vertical_offset.d2!=0x20001 || vertical_offset.d4!=0x50001 ||
        vertical_parent.path!=1 || vertical_parent.d1!=0x20000 ||
        vertical_at_lower.path!=2 || vertical_at_upper.path!=1) return stage_failure(__FILE__, __LINE__);
    std::array<InteractionSlot,16> interaction_slots{};
    const InteractionRegisters interaction_initial{0x12345678,0x89abcdef,0x11223344,0x55667788};
    const auto inhibited=scan_inactive_interactions(1,interaction_slots,interaction_initial);
    const auto empty_scan=scan_inactive_interactions(0,interaction_slots,interaction_initial);
    interaction_slots[15]={0x102000,14};
    const auto ineligible=scan_inactive_interactions(0,interaction_slots,interaction_initial);
    interaction_slots[15].object_slot=15;
    if (!inhibited || inhibited->d6!=interaction_initial.d6 || inhibited->d7!=0x89ab0000 ||
        inhibited->a0!=interaction_initial.a0 || inhibited->a4!=interaction_initial.a4 ||
        !empty_scan || empty_scan->d6!=16 || empty_scan->d7!=0 || empty_scan->a0!=0 || empty_scan->a4!=0x106406 ||
        !ineligible || ineligible->a0!=0x102000 || scan_inactive_interactions(0,interaction_slots,interaction_initial)) return stage_failure(__FILE__, __LINE__);
    for (const auto shape : {0x2cU,0x30U,0x34U}) {
        const auto horizontal=terrain_horizontal_shape(static_cast<std::uint16_t>(shape),0x2d2d0,0);
        const auto x_step=advance_shaped_terrain_x_same_cell(0,0,0x2d2d0,static_cast<std::uint16_t>(shape));
        if (!horizontal || *horizontal!=0x80000000U || !x_step || x_step->position!=0x2d2d0) return stage_failure(__FILE__, __LINE__);
    }
    const auto flat_y=advance_shaped_terrain_y_same_cell(0x2d2d0,0,0xb4b4,0x2c);
    // 0x28 is the falling diagonal 0x0977A4: (~y & 0x7ffff) - (x & 0x7ffff); 0x00 and 0x38 are the sentinel.
    const auto diagonal=terrain_horizontal_shape(0x28,0x10000,0x20000);
    if (!flat_y || flat_y->position!=0xb4b4 || flat_y->remaining!=0 || !diagonal || *diagonal!=0x4ffffU ||
        terrain_horizontal_shape(0x00,0,0)!=std::optional<std::uint32_t>{0x80000000U} ||
        terrain_horizontal_shape(0x38,0,0)!=std::optional<std::uint32_t>{0x80000000U} ||
        terrain_horizontal_shape(0x3c,0,0)) return stage_failure(__FILE__, __LINE__);
    const auto marker_enter=transition_terrain_marker(0x12340038,0,0xffffffffU,1);
    const auto marker_hit=transition_terrain_marker(0x12340010,1,0x10,0x100);
    const auto marker_miss=transition_terrain_marker(0x12340013,1,1,0x100);
    const auto marker_zero=transition_terrain_marker(0x12340013,1,0,0x100);
    const auto marker_wrap=transition_terrain_marker(0x1234ffff,1,0x80000000U,0);
    const auto marker_idle=transition_terrain_marker(0x12340010,2,0xffffffffU,0);
    const auto vertical_marker=transition_terrain_vertical_marker(0x12340038,0x100);
    const auto vertical_open=transition_terrain_vertical_marker(0x12340010,0x100);
    if (marker_enter.cell!=0x12340000 || marker_enter.marker!=1 || marker_enter.flags!=1 ||
        marker_hit.cell!=0x12340000 || marker_hit.marker!=2 || marker_hit.flags!=0x120 ||
        marker_miss.cell!=0x12340010 || marker_miss.marker!=2 || marker_miss.flags!=0x100 ||
        marker_zero.cell!=0x12340013 || marker_zero.marker!=2 || marker_zero.flags!=0x100 ||
        marker_wrap.cell!=0x12340000 || marker_wrap.flags!=0x20 ||
        marker_idle.cell!=0x12340010 || marker_idle.marker!=2 || marker_idle.flags!=0 ||
        vertical_marker.cell!=0x12340000 || vertical_marker.marker!=1 || vertical_marker.flags!=0x100 ||
        vertical_open.cell!=0x12340010 || vertical_open.marker!=0 || vertical_open.flags!=0x100) return stage_failure(__FILE__, __LINE__);
    if (adjust_grounded_collision_phase(0x00054000,7,12)!=12 ||
        adjust_grounded_collision_phase(0x00064000,7,12)!=9 ||
        adjust_grounded_collision_phase(0x00063fff,7,12)!=15 ||
        adjust_grounded_collision_phase(0x0006c000,6,1)!=4 ||
        adjust_grounded_collision_phase(0x00064000,7,1)!=0xfffe ||
        adjust_grounded_collision_phase(0x00063fff,6,0xffff)!=2) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 0x280> projection_table{};
    projection_table[0x14]=0x01; projection_table[0x15]=0x00;
    projection_table[0x94]=0xff; projection_table[0x95]=0x80;
    const auto projected=project_grounded_speed(0x00030000,0x0aff,projection_table);
    const auto negative=project_grounded_speed(0xffff0000,0x0a00,projection_table);
    if (!projected || projected->horizontal!=0x30000 || projected->vertical!=0xfffe8000 ||
        !negative || negative->horizontal!=0xffff0000 || negative->vertical!=0x8000 ||
        project_grounded_speed(0,0xff00,std::span<const std::uint8_t>{projection_table}.first(0x27f))) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t,4> composed_mask{0x12,0x34,0x56,0x78};
    const auto composed = prepare_grounded_collision_from_surface(0xffffffffU,0,0x0a00,0x30000,0,0,composed_mask,projection_table);
    const auto no_contact = prepare_grounded_collision_from_surface(0,0,0xffff,0x30000,0,0,{},{});
    const auto blocked = prepare_grounded_collision_from_surface(0xffffffffU,0,0x0a00,0x30000,8,0,composed_mask,projection_table);
    if (!composed || composed->delta_x!=0x30000 || composed->delta_y!=0x18000 || composed->field_4356!=0x12345678 ||
        !no_contact || no_contact->delta_x!=0x30000 || no_contact->delta_y!=0 ||
        !blocked || blocked->delta_x!=0 || blocked->delta_y!=0 ||
        prepare_grounded_collision_from_surface(0xffffffffU,0,0x0a00,0x30000,0,0,composed_mask,{})) return stage_failure(__FILE__, __LINE__);
    const auto sweep = terrain_sweep_bounds(10, 20, 5, 0xfffffff8U, std::nullopt);
    const auto parent_sweep = terrain_sweep_bounds(10, 20, 0xfffffff6U, 3, MotionReference{3, 4, 8, 7});
    const auto wrapped_sweep = terrain_sweep_bounds(0x7fffffffU, 0, 1, 0, std::nullopt);
    if (sweep.min_x != 10 || sweep.max_x != 15 || sweep.min_y != 12 || sweep.max_y != 20 ||
        parent_sweep.min_x != 3 || parent_sweep.max_x != 18 || parent_sweep.min_y != 27 || parent_sweep.max_y != 27 ||
        wrapped_sweep.min_x != 0x80000000U || wrapped_sweep.max_x != 0x7fffffffU) return stage_failure(__FILE__, __LINE__);
    const MotionReference stationary{0, 0, 0, 0};
    if (!terrain_candidate_overlaps({0, 0, 0, 0}, stationary, {0, 0, 1, 0}) ||
        terrain_candidate_overlaps({0x80000U, 0, 0x80000U, 0}, stationary, {0, 0, 1, 0}) ||
        terrain_candidate_overlaps({0, 0x80000U, 0, 0x80000U}, stationary, {0, 0, 1, 0}) ||
        !terrain_candidate_overlaps({0xfff80000U, 0, 0xfff80000U, 0}, stationary, {0xff, 0, 1, 0}) ||
        terrain_candidate_overlaps({0, 0, 0, 0}, stationary, {0, 0, 1, 0xff})) return stage_failure(__FILE__, __LINE__);
    std::array<TerrainCandidate, 8> candidates{};
    candidates[0].descriptor = std::array<std::uint8_t, 4>{0, 0, 1, 0};
    candidates[1].descriptor = std::array<std::uint8_t, 4>{0, 0, 1, 0};
    candidates[1].ancestors = {7, 0x1234, 0, 0};
    candidates[2].motion = {0x100000U, 0, 0x100000U, 0};
    candidates[2].descriptor = std::array<std::uint8_t, 4>{0, 0, 1, 0};
    candidates[3].descriptor = std::array<std::uint8_t, 4>{0, 0, 1, 0};
    const auto selected = select_terrain_candidate(0, 0, 0x1234, {0, 0, 0, 0}, candidates);
    const auto exhausted = select_terrain_candidate(4, 0, 0x1234, {0, 0, 0, 0}, candidates);
    const auto past_end = select_terrain_candidate(9, 0, 0x1234, {0, 0, 0, 0}, candidates);
    candidates[1].ancestors = {0, 0x1234, 0, 0};
    const auto terminated_chain = select_terrain_candidate(1, 0, 0x1234, {0, 0, 0, 0}, candidates);
    if (selected.slot != 3 || selected.next_index != 4 || exhausted.slot || exhausted.next_index != 8 ||
        past_end.slot || past_end.next_index != 9 || terminated_chain.slot != 1 || terminated_chain.next_index != 2) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 0x2a> candidate_bytes{};
    candidate_bytes[0x10] = 0x12; candidate_bytes[0x13] = 0x34;
    candidate_bytes[0x14] = 0x81; candidate_bytes[0x17] = 0x23;
    candidate_bytes[0x18] = 0x45; candidate_bytes[0x1b] = 0x67;
    candidate_bytes[0x1c] = 0x89; candidate_bytes[0x1f] = 0xab;
    candidate_bytes[0x20] = 0xcd; candidate_bytes[0x23] = 0xef;
    candidate_bytes[0x26] = 0xfe; candidate_bytes[0x29] = 0xdc;
    const auto header = read_terrain_candidate_header(candidate_bytes);
    if (!header || header->parent != 0x12000034U || header->metadata != 0xfe0000dcU ||
        header->motion.current_x != 0x81000023U || header->motion.current_y != 0x45000067U ||
        header->motion.previous_x != 0x890000abU || header->motion.previous_y != 0xcd0000efU ||
        read_terrain_candidate_header(std::span(candidate_bytes).first(0x29))) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 0x2a> resolve_record{};
    const auto put32 = [](auto& bytes, std::size_t offset, std::uint32_t value) {
        bytes[offset] = static_cast<std::uint8_t>(value >> 24);
        bytes[offset+1] = static_cast<std::uint8_t>(value >> 16);
        bytes[offset+2] = static_cast<std::uint8_t>(value >> 8);
        bytes[offset+3] = static_cast<std::uint8_t>(value);
    };
    put32(resolve_record, 0x10, 0x3000); put32(resolve_record, 0x14, 0x12345678U);
    put32(resolve_record, 0x26, 0x2000);
    const std::array<std::uint8_t, 4> resolve_descriptor{0xff, 2, 3, 4};
    const std::array<std::uint8_t, 4> first_link{0, 0, 0x40, 0};
    const std::array<std::uint8_t, 4> last_link{};
    const std::array<TerrainDataRange, 5> resolve_ranges{{
        {0x1000, std::span(resolve_record).first(10)}, {0x100a, std::span(resolve_record).subspan(10)},
        {0x2000, resolve_descriptor}, {0x3010, first_link}, {0x4010, last_link}}};
    const auto resolved = resolve_terrain_candidate(resolve_ranges, 0x1000);
    if (!resolved || !resolved->descriptor || *resolved->descriptor != resolve_descriptor ||
        resolved->motion.current_x != 0x12345678U || resolved->ancestors != std::array<std::uint32_t, 4>{0x3000,0x4000,0,0} ||
        resolve_terrain_candidate(std::span(resolve_ranges).first(2), 0x1000)) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainDataRange, 2> ambiguous{{{0x1000, resolve_record}, {0x1001, resolve_descriptor}}};
    const std::array<TerrainDataRange, 2> wrapping{{{0x1000, resolve_record}, {0xffffffffU, resolve_descriptor}}};
    if (resolve_terrain_candidate(ambiguous, 0x1000) || resolve_terrain_candidate(wrapping, 0x1000)) return stage_failure(__FILE__, __LINE__);
    put32(resolve_record, 0x26, 0);
    const auto no_descriptor = resolve_terrain_candidate(std::span(resolve_ranges).first(2), 0x1000);
    if (!no_descriptor || no_descriptor->descriptor || no_descriptor->ancestors[0] != 0) return stage_failure(__FILE__, __LINE__);
    put32(resolve_record, 0x26, 0x2000); put32(resolve_record, 0x10, 0xffffffffU);
    if (resolve_terrain_candidate(resolve_ranges, 0x1000)) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 4> object_link{0,0,0x20,0};
    std::array<std::uint8_t, 4> object_target{0x12,0x34,0x56,0x78};
    const std::array<TerrainDataRange, 2> builtin_ranges{{{0x102c, object_link}, {0x2004, object_target}}};
    const auto builtin = resolve_builtin_terrain_link(builtin_ranges, 0x1000);
    if (!builtin || builtin->metadata != 0x2000 || builtin->target != 0x12345678U ||
        resolve_builtin_terrain_link(std::span(builtin_ranges).first(1), 0x1000) ||
        resolve_builtin_terrain_link(builtin_ranges, 0xfffffff0U)) return stage_failure(__FILE__, __LINE__);
    object_link.fill(0);
    const auto builtin_null = resolve_builtin_terrain_link(std::span(builtin_ranges).first(1), 0x1000);
    if (!builtin_null || builtin_null->metadata != 0 || builtin_null->target != 0) return stage_failure(__FILE__, __LINE__);
    object_link = {0,0,0x20,0}; object_target.fill(0);
    const auto builtin_inactive = resolve_builtin_terrain_link(builtin_ranges, 0x1000);
    if (!builtin_inactive || builtin_inactive->metadata != 0x2000 || builtin_inactive->target != 0) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 12> builtin_table{0,0,0x10,0, 0,0,0x30,0, 0,0,0,0};
    const auto iterator_initial = initialize_terrain_iterator();
    if (iterator_initial.cursor != kBuiltinTerrainListAddress || iterator_initial.dynamic_index != 0) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 4> second_link{0,0,0x40,0};
    const std::array<std::uint8_t, 4> second_target{0,0,0x50,0};
    const std::array<TerrainDataRange, 4> builtin_list_ranges{{{0x102c, object_link}, {0x2004, object_target},
                                                              {0x302c, second_link}, {0x4004, second_target}}};
    const auto next_builtin = next_builtin_terrain_object(builtin_table, builtin_list_ranges, kBuiltinTerrainListAddress);
    const auto builtin_end = next_builtin_terrain_object(builtin_table, {}, kBuiltinTerrainListAddress + 8);
    if (!next_builtin || next_builtin->object != 0x3000 || next_builtin->metadata != 0x4000 ||
        next_builtin->target != 0x5000 || next_builtin->next_cursor != kBuiltinTerrainListAddress + 8 || next_builtin->dynamic_fallback ||
        !builtin_end || !builtin_end->dynamic_fallback || builtin_end->next_cursor != kBuiltinTerrainListAddress + 8 ||
        next_builtin_terrain_object(builtin_table, builtin_list_ranges, kBuiltinTerrainListAddress + 1) ||
        next_builtin_terrain_object(std::span(builtin_table).first(11), builtin_list_ranges, kBuiltinTerrainListAddress)) return stage_failure(__FILE__, __LINE__);
    object_target = {0,0,0x60,0};
    const auto builtin_first = next_builtin_terrain_object(builtin_table, builtin_list_ranges, kBuiltinTerrainListAddress);
    object_link.fill(0);
    const auto builtin_after_null = next_builtin_terrain_object(builtin_table, builtin_list_ranges, kBuiltinTerrainListAddress);
    auto invalid_table = builtin_table; invalid_table[11] = 1;
    if (!builtin_first || builtin_first->object != 0x1000 || builtin_first->target != 0x6000 ||
        builtin_first->next_cursor != kBuiltinTerrainListAddress + 4 || !builtin_after_null ||
        builtin_after_null->object != 0x3000 || next_builtin_terrain_object(invalid_table, builtin_list_ranges, kBuiltinTerrainListAddress)) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 0x58> two_candidate_records{};
    put32(two_candidate_records, 0x14, 0x100000U); put32(two_candidate_records, 0x1c, 0x100000U);
    put32(two_candidate_records, 0x26, 0x2000); put32(two_candidate_records, 0x2c + 0x26, 0x2004);
    const std::array<std::uint8_t, 8> two_descriptors{0,0,1,0, 0,0,1,0};
    const std::array<TerrainDataRange, 2> selection_ranges{{{0x1000, two_candidate_records},{0x2000, two_descriptors}}};
    const auto selected_ranges = select_terrain_candidate_from_ranges(selection_ranges, 0x1000, 0, 0xff, 0x55, {0,0,0,0});
    if (!selected_ranges || selected_ranges->slot != 1 || selected_ranges->next_index != 2 ||
        select_terrain_candidate_from_ranges(std::span(selection_ranges).first(1), 0x1000, 0, 0xff, 0x55, {0,0,0,0})) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainDataRange, 2> skipped_ranges{{{0x102c, std::span(two_candidate_records).subspan(0x2c)}, {0x2000, two_descriptors}}};
    const auto selected_after_self = select_terrain_candidate_from_ranges(skipped_ranges, 0x1000, 0, 0, 0x55, {0,0,0,0});
    const auto beyond_ranges = select_terrain_candidate_from_ranges({}, 0, 9, 0xff, 0, {0,0,0,0});
    if (!selected_after_self || selected_after_self->slot != 1 || !beyond_ranges || beyond_ranges->slot || beyond_ranges->next_index != 9 ||
        select_terrain_candidate_from_ranges({}, 0xfffffff0U, 1, 0xff, 0, {0,0,0,0})) return stage_failure(__FILE__, __LINE__);
    const auto composed_builtin = next_terrain_object_from_ranges(builtin_table, builtin_list_ranges,
        kBuiltinTerrainListAddress, 0x1000, 3, 0xff, 0x55, {0,0,0,0});
    const auto composed_dynamic = next_terrain_object_from_ranges(builtin_table, selection_ranges,
        kBuiltinTerrainListAddress + 8, 0x1000, 0, 0xff, 0x55, {0,0,0,0});
    const auto composed_empty = next_terrain_object_from_ranges(builtin_table, {},
        kBuiltinTerrainListAddress + 8, 0x1000, 8, 0xff, 0x55, {0,0,0,0});
    if (!composed_builtin || composed_builtin->object != 0x3000 || composed_builtin->next_dynamic_index != 3 ||
        composed_builtin->dynamic_fallback || !composed_dynamic || composed_dynamic->object != 0x102c ||
        composed_dynamic->next_cursor != kBuiltinTerrainListAddress + 8 || composed_dynamic->next_dynamic_index != 2 ||
        !composed_dynamic->dynamic_fallback || !composed_empty || composed_empty->object != 0 ||
        !composed_empty->dynamic_fallback || composed_empty->next_dynamic_index != 8 ||
        next_terrain_object_from_ranges(builtin_table, {}, kBuiltinTerrainListAddress + 8, 0x1000, 0, 0xff, 0x55, {0,0,0,0})) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 4096> empty_driver_grid{};
    std::array<std::uint8_t,4096> marker_grid{}; marker_grid.fill(0x0e);
    TerrainCollisionLoopInput marker_input{}; marker_input.x=0x100000; marker_input.y=0x100000;
    marker_input.dx=0x10000; marker_input.field_435a=0xff; marker_input.reject_mask_marker=true;
    // Starting inside a marker cell (raw 0x0E: shape 0x38) a 1-px move stays in the cell: no lookup, marker 1.
    const auto marker_inside=solve_terrain_collision(marker_input,marker_grid);
    if (!marker_inside || marker_inside->x!=0x110000U || marker_inside->dx!=0 || marker_inside->marker_4368!=1 ||
        marker_inside->shape!=0x38) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t,4096> marker_cross_grid{};
    marker_cross_grid[terrain_grid_offset(15,16)-0x86]=0x0e;
    marker_cross_grid[terrain_grid_offset(17,16)-0x86]=0x04;
    TerrainCollisionLoopInput marker_cross{}; marker_cross.x=7U<<16; marker_cross.y=16U<<16;
    marker_cross.dx=10U<<16; marker_cross.field_435a=0xff;
    marker_cross.reject_mask_marker=true; marker_cross.enable_open_marker_transition=true; marker_cross.marker_mask=0x10;
    const auto crossed_marker=solve_terrain_collision(marker_cross,marker_cross_grid);
    if (!crossed_marker || crossed_marker->x!=(17U<<16) || crossed_marker->dx!=0 ||
        crossed_marker->shape!=0 || crossed_marker->marker_4368!=2 || (crossed_marker->flags&0x20)==0) return stage_failure(__FILE__, __LINE__);
    marker_cross.marker_mask=1;
    const auto unmasked_marker=solve_terrain_collision(marker_cross,marker_cross_grid);
    if (!unmasked_marker || unmasked_marker->marker_4368!=2 || (unmasked_marker->flags&0x20)!=0) return stage_failure(__FILE__, __LINE__);
    auto marker_start_grid=marker_cross_grid;
    marker_start_grid[terrain_grid_offset(7,16)-0x86]=0x0e;
    marker_start_grid[terrain_grid_offset(9,16)-0x86]=0x04;
    marker_cross.dx=2U<<16; marker_cross.marker_mask=0x10;
    const auto marker_start_hit=solve_terrain_collision(marker_cross,marker_start_grid);
    if (!marker_start_hit || marker_start_hit->x!=(9U<<16) || marker_start_hit->shape!=0 ||
        marker_start_hit->marker_4368!=2 || (marker_start_hit->flags&0x20)==0) return stage_failure(__FILE__, __LINE__);
    marker_cross.marker_mask=1;
    const auto marker_start_miss=solve_terrain_collision(marker_cross,marker_start_grid);
    if (!marker_start_miss || marker_start_miss->x!=(9U<<16) || marker_start_miss->shape!=0x10 ||
        marker_start_miss->marker_4368!=2 || (marker_start_miss->flags&0x20)!=0) return stage_failure(__FILE__, __LINE__);
    marker_cross.dx=0xffff0000U; marker_cross.marker_mask=0x10;
    const auto marker_stay=solve_terrain_collision(marker_cross,marker_start_grid);
    if (!marker_stay || marker_stay->x!=(6U<<16) || marker_stay->shape!=0x38 || marker_stay->marker_4368!=1) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t,4096> mixed_marker_grid{};
    mixed_marker_grid[terrain_grid_offset(7,7)-0x86]=0x0e;
    TerrainCollisionLoopInput mixed_marker{};
    mixed_marker.x=7U<<16; mixed_marker.y=7U<<16; mixed_marker.dx=2U<<16; mixed_marker.dy=2U<<16;
    mixed_marker.field_435a=0xff; mixed_marker.reject_mask_marker=true;
    mixed_marker.enable_open_marker_transition=true; mixed_marker.marker_mask=0x10;
    const auto mixed_exit=solve_terrain_collision(mixed_marker,mixed_marker_grid);
    if (!mixed_exit || mixed_exit->x!=(9U<<16) || mixed_exit->y!=(9U<<16) ||
        mixed_exit->shape!=0 || mixed_exit->marker_4368!=0) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t,4096> marker_backup_grid{};
    marker_backup_grid[terrain_grid_offset(0x14d,0x40)-0x86]=0x0e;
    marker_backup_grid[terrain_grid_offset(0x150,0x40)-0x86]=0x01;
    TerrainCollisionLoopInput marker_backup{}; marker_backup.x=0x014d0d9bU; marker_backup.y=0x00400000U;
    marker_backup.dx=0x00030000U; marker_backup.field_435a=0xff; marker_backup.reject_mask_marker=true;
    marker_backup.enable_open_marker_transition=true; marker_backup.marker_mask=1;
    const auto backed_marker=solve_terrain_collision(marker_backup,marker_backup_grid);
    if (!backed_marker || backed_marker->x!=0x01500ccfU || backed_marker->y!=0x00400334U ||
        backed_marker->marker_4368!=2 || backed_marker->shape!=4 || (backed_marker->flags&0x40)==0) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t,4096> vertical_marker_grid{};
    vertical_marker_grid[terrain_grid_offset(16,7)-0x86]=0x0e;
    TerrainCollisionLoopInput vertical_marker_input{};
    vertical_marker_input.x=16U<<16; vertical_marker_input.y=7U<<16; vertical_marker_input.dy=2U<<16;
    vertical_marker_input.field_435a=0xff; vertical_marker_input.reject_mask_marker=true;
    vertical_marker_input.enable_open_marker_transition=true; vertical_marker_input.marker_mask=0x10;
    const auto vertical_exit=solve_terrain_collision(vertical_marker_input,vertical_marker_grid);
    if (!vertical_exit || vertical_exit->y!=(9U<<16) || vertical_exit->shape!=0 || vertical_exit->marker_4368!=0) return stage_failure(__FILE__, __LINE__);
    vertical_marker_input.dy=0xffff0000U;
    const auto vertical_stay=solve_terrain_collision(vertical_marker_input,vertical_marker_grid);
    if (!vertical_stay || vertical_stay->y!=(6U<<16) || vertical_stay->shape!=0x38 || vertical_stay->marker_4368!=1) return stage_failure(__FILE__, __LINE__);
    vertical_marker_grid[terrain_grid_offset(16,9)-0x86]=0x0e;
    vertical_marker_input.dy=2U<<16;
    const auto vertical_next_marker=solve_terrain_collision(vertical_marker_input,vertical_marker_grid);
    if (!vertical_next_marker || vertical_next_marker->y!=(9U<<16) || vertical_next_marker->shape!=0 || vertical_next_marker->marker_4368!=1) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 14> dynamic_descriptor{{0xfe,0xff,2,2,0x20,2,0,0,0,0,1,2,3,4}};
    const auto dynamic_first = read_dynamic_terrain_cell(dynamic_descriptor,0xfff0,0);
    const auto dynamic_lower = read_dynamic_terrain_cell(dynamic_descriptor,0xfff0,0xfff8);
    const auto dynamic_outside = read_dynamic_terrain_cell(dynamic_descriptor,0,0);
    if (!dynamic_first || !dynamic_first->in_bounds || dynamic_first->packed_cell != 0x00020001U || dynamic_first->special != 0x20 ||
        !dynamic_lower || dynamic_lower->packed_cell != 0x00020003U || !dynamic_outside || dynamic_outside->in_bounds ||
        dynamic_outside->packed_cell != 0 || dynamic_outside->special != 2 ||
        read_dynamic_terrain_cell(std::span(dynamic_descriptor).first(10),0xfff0,0)) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 4> dynamic_pointer{{0,0,0x20,0}};
    const std::array<TerrainDataRange, 3> dynamic_ranges{{{0x1026,dynamic_pointer},
        {0x2000,std::span(dynamic_descriptor).first(10)},{0x200a,std::span(dynamic_descriptor).subspan(10)}}};
    const auto dynamic_resolved = read_dynamic_terrain_cell_from_ranges(dynamic_ranges,0x1000,0xfff0,0);
    const auto dynamic_resolved_outside = read_dynamic_terrain_cell_from_ranges(std::span(dynamic_ranges).first(2),0x1000,0,0);
    if (!dynamic_resolved || dynamic_resolved->packed_cell != dynamic_first->packed_cell ||
        !dynamic_resolved_outside || dynamic_resolved_outside->in_bounds ||
        read_dynamic_terrain_cell_from_ranges(std::span(dynamic_ranges).first(2),0x1000,0xfff0,0) ||
        read_dynamic_terrain_cell_from_ranges(dynamic_ranges,0xfffffff0U,0,0)) return stage_failure(__FILE__, __LINE__);
    const auto dynamic_surface = probe_dynamic_terrain_surface(initialize_terrain_surface_scan().best,0x1000,
        0xfff00000U,0,0,0,0xff,dynamic_ranges);
    if (!dynamic_surface || dynamic_surface->best.object != 0x1000 || dynamic_surface->flags != 8 ||
        probe_dynamic_terrain_surface(initialize_terrain_surface_scan().best,kPrimaryTerrainGridObjectAddress,
            0,0,0,0,0xff,dynamic_ranges)) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 26> dynamic_open_descriptor{{0,0xff,4,4,0x20,2}};
    const std::array<TerrainDataRange,2> dynamic_open_ranges{{{0x1026,dynamic_pointer},{0x2000,dynamic_open_descriptor}}};
    TerrainCollisionLoopInput dynamic_loop_input{};
    dynamic_loop_input.object_ptr=0x1000; dynamic_loop_input.dx=0x00010000; dynamic_loop_input.field_435a=0xff;
    const auto dynamic_loop=solve_dynamic_terrain_collision(dynamic_loop_input,dynamic_open_ranges);
    if (!dynamic_loop || dynamic_loop->x != 0x00010000 || dynamic_loop->dx != 0 || dynamic_loop->flags != 8 ||
        dynamic_loop->group != 2 || solve_dynamic_terrain_collision(dynamic_loop_input,std::span(dynamic_open_ranges).first(1))) return stage_failure(__FILE__, __LINE__);
    dynamic_loop_input.x=0x00070000; dynamic_loop_input.dx=0x0002e800; dynamic_loop_input.dy=0x0000ba00;
    const auto dynamic_cross=solve_dynamic_terrain_collision(dynamic_loop_input,dynamic_open_ranges);
    const std::array<TerrainDataRange,2> dynamic_truncated_ranges{{{0x1026,dynamic_pointer},
        {0x2000,std::span(dynamic_open_descriptor).first(19)}}};
    if (!dynamic_cross || dynamic_cross->x!=0x0009e800 || dynamic_cross->y!=0x0000ba00 ||
        dynamic_cross->dx!=0 || dynamic_cross->dy!=0 || dynamic_cross->group!=2 || dynamic_cross->flags!=8 ||
        solve_dynamic_terrain_collision(dynamic_loop_input,dynamic_truncated_ranges)) return stage_failure(__FILE__, __LINE__);
    auto dynamic_slope_descriptor=dynamic_open_descriptor;
    std::fill(dynamic_slope_descriptor.begin()+10,dynamic_slope_descriptor.end(),3);
    const std::array<TerrainDataRange,2> dynamic_slope_ranges{{{0x1026,dynamic_pointer},{0x2000,dynamic_slope_descriptor}}};
    dynamic_loop_input.x=0; dynamic_loop_input.y=0x48000;
    const auto dynamic_slope=solve_dynamic_terrain_collision(dynamic_loop_input,dynamic_slope_ranges);
    if (!dynamic_slope || (dynamic_slope->flags & 8)==0 || dynamic_slope->dx!=0 || dynamic_slope->dy!=0) return stage_failure(__FILE__, __LINE__);
    dynamic_loop_input.x=0; dynamic_loop_input.y=0; dynamic_loop_input.dx=0; dynamic_loop_input.dy=0;
    dynamic_loop_input.initial_negative_direction=0xff;
    const auto stationary_dynamic=solve_dynamic_terrain_collision(dynamic_loop_input,dynamic_open_ranges);
    if (!stationary_dynamic || stationary_dynamic->steps!=0 || stationary_dynamic->negative_direction!=0xff) return stage_failure(__FILE__, __LINE__);
    dynamic_loop_input.object_ptr=kPrimaryTerrainGridObjectAddress;
    if (solve_dynamic_terrain_collision(dynamic_loop_input,dynamic_open_ranges)) return stage_failure(__FILE__, __LINE__);
    const auto dynamic_decoded = decode_dynamic_terrain_cell(*dynamic_first,0,0xff,1);
    const auto dynamic_suppressed = decode_dynamic_terrain_cell({0x00010003U,0x20,true},0xff,0xff,0);
    const auto dynamic_outside_decoded = decode_dynamic_terrain_cell(*dynamic_outside,0,0xff,0);
    if (!dynamic_decoded || dynamic_decoded->value != 0x00020004U || dynamic_decoded->flags != 9 ||
        !dynamic_suppressed || dynamic_suppressed->value != 0x00010000U || dynamic_suppressed->flags != 0 ||
        !dynamic_outside_decoded || dynamic_outside_decoded->flags != 8 ||
        decode_dynamic_terrain_cell({0x12,0,true},0,0xff,0)) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 40000> large_dynamic_descriptor{};
    large_dynamic_descriptor[2] = 0xff; large_dynamic_descriptor[3] = 0xff;
    if (read_dynamic_terrain_cell(large_dynamic_descriptor,0,1000)) return stage_failure(__FILE__, __LINE__);
    const auto empty_surface_probe = probe_single_terrain_surface(kPrimaryTerrainGridObjectAddress, 0x00100000U, 0x00100000U,
        0, 0, 0xff, empty_driver_grid);
    if (!empty_surface_probe || empty_surface_probe->best.distance != 0x80000000U ||
        empty_surface_probe->best.object != 0 || empty_surface_probe->best.cell != 0x4000U ||
        probe_single_terrain_surface(0x1234, 0, 0, 0, 0, 0, empty_driver_grid)) return stage_failure(__FILE__, __LINE__);
    const auto integrated_empty = prepare_grounded_single_surface(kPrimaryTerrainGridObjectAddress,
        0x00100000U,0x00100000U,0,0,0x30000,0x20,0,empty_driver_grid,std::nullopt,{},{});
    if (!integrated_empty || integrated_empty->surface.best.distance!=0x80000000U ||
        integrated_empty->preparation.delta_x!=0x30000 || integrated_empty->preparation.delta_y!=0 ||
        integrated_empty->preparation.field_435a!=0 ||
        prepare_grounded_single_surface(0x1234,0,0,0,0,0,0,0,empty_driver_grid,std::nullopt,{},{})) return stage_failure(__FILE__, __LINE__);
    auto solid_surface_grid = empty_driver_grid;
    solid_surface_grid.fill(0x0f);
    const auto solid_surface_probe = probe_single_terrain_surface(kPrimaryTerrainGridObjectAddress,
        0x00100000U, 0x00100000U, 0, 0, 0xff, solid_surface_grid);
    if (!solid_surface_probe || solid_surface_probe->best.distance != 0x80000000U || solid_surface_probe->best.object != 0) return stage_failure(__FILE__, __LINE__);
    auto sloped_surface_grid = empty_driver_grid;
    sloped_surface_grid.fill(1);
    const std::array<TerrainSurfaceObjectInput, 2> surface_objects{{
        {kPrimaryTerrainGridObjectAddress, 0, 0x00010000U, sloped_surface_grid},
        {kSecondaryTerrainGridObjectAddress, 0, 0x00010000U, sloped_surface_grid}}};
    const auto both_surface = probe_builtin_terrain_surfaces(surface_objects, 0, 0, 0xff);
    const auto no_surface = probe_builtin_terrain_surfaces({}, 0x12, 0, 0xff);
    const std::array<TerrainSurfaceObjectInput, 2> reversed_surfaces{{surface_objects[1],surface_objects[0]}};
    const std::array<TerrainSurfaceObjectInput, 2> duplicate_surfaces{{surface_objects[0],surface_objects[0]}};
    const std::array<TerrainSurfaceObjectInput, 3> too_many_surfaces{{surface_objects[0],surface_objects[1],surface_objects[1]}};
    if (!both_surface || both_surface->best.object != kSecondaryTerrainGridObjectAddress ||
        !no_surface || no_surface->best.distance != 0x80000000U || no_surface->flags != 0x12 ||
        probe_builtin_terrain_surfaces(reversed_surfaces, 0, 0, 0xff) ||
        probe_builtin_terrain_surfaces(duplicate_surfaces, 0, 0, 0xff) ||
        probe_builtin_terrain_surfaces(too_many_surfaces, 0, 0, 0xff)) return stage_failure(__FILE__, __LINE__);
    const auto rebased_surface = rebase_terrain_surface_position({0x10,0xfffffff0U},
        MotionReference{0xfffffff0U,0x20,0,0}, MotionReference{0x20,0x30,0,0});
    if (rebased_surface.x != 0xffffffe0U || rebased_surface.y != 0xffffffe0U) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainSurfaceWorldObject, 2> surface_world_objects{{
        {kPrimaryTerrainGridObjectAddress,{0,0,0,0},sloped_surface_grid},
        {kSecondaryTerrainGridObjectAddress,{0x00010000U,0,0,0},sloped_surface_grid}}};
    const std::array<TerrainSurfaceObjectInput, 2> surface_shifted_objects{{
        {kPrimaryTerrainGridObjectAddress,0,0x00010000U,sloped_surface_grid},
        {kSecondaryTerrainGridObjectAddress,0xffff0000U,0x00010000U,sloped_surface_grid}}};
    const auto world_surface = probe_builtin_terrain_surfaces_world({0,0x00010000U},std::nullopt,surface_world_objects,0,0,0xff);
    const auto shifted_surface = probe_builtin_terrain_surfaces(surface_shifted_objects,0,0,0xff);
    if (!world_surface || !shifted_surface || world_surface->best.object != shifted_surface->best.object ||
        world_surface->best.distance != shifted_surface->best.distance || world_surface->best.cell != shifted_surface->best.cell ||
        world_surface->flags != shifted_surface->flags) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainSurfaceWorldObject, 2> ground_tie_objects{{
        {kPrimaryTerrainGridObjectAddress,{0,0,0,0},sloped_surface_grid},
        {kSecondaryTerrainGridObjectAddress,{0,0,0,0},sloped_surface_grid}}};
    const auto ground_tie = probe_builtin_ground_surfaces_world({0,0x10000},std::nullopt,ground_tie_objects,true,0,0,0xff);
    const auto ground_one = probe_terrain_ground_snap(kPrimaryTerrainGridObjectAddress,0,0x10000,0,0,0xff,sloped_surface_grid);
    if (!ground_tie || !ground_one || ground_one->best_distance == 0x80000000U ||
        ground_tie->best.object != kPrimaryTerrainGridObjectAddress || ground_tie->best.distance != ground_one->best_distance ||
        ground_tie->best.cell != ground_one->best_cell ||
        probe_builtin_ground_surfaces_world({0,0},std::nullopt,ground_tie_objects,false,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    // Flag 0x20 blanks the first cell (0x098596), so the cell 8 pixels below decides: the same surface, 8.0 further away.
    const auto ground_blanked = probe_builtin_ground_surfaces_world({0,0x90000},std::nullopt,ground_tie_objects,true,0x20,0,0xff);
    if (!ground_blanked || ground_blanked->best.object != kPrimaryTerrainGridObjectAddress || (ground_blanked->flags & 0x20U) == 0U ||
        ground_blanked->best.distance != ground_one->best_distance - 0x80000U || ground_blanked->best.shape != ground_one->best_shape)
        return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 12> actual_builtin_table{};
    put32(actual_builtin_table,0,kPrimaryTerrainGridObjectAddress); put32(actual_builtin_table,4,kSecondaryTerrainGridObjectAddress);
    const std::array<std::uint8_t, 4> active_meta{{0,0,0x20,0}}, active_target{{0,0,0x30,0}}, inactive_meta{};
    const std::array<TerrainDataRange, 3> active_links{{{kPrimaryTerrainGridObjectAddress+0x2c,active_meta},
        {kSecondaryTerrainGridObjectAddress+0x2c,active_meta},{0x2004,active_target}}};
    const auto discovered_surface = probe_discovered_builtin_surfaces(actual_builtin_table,active_links,{0,0x10000},std::nullopt,
        surface_world_objects,true,0,0,0xff);
    if (!discovered_surface || discovered_surface->object_count != 2 ||
        discovered_surface->objects != std::array<std::uint32_t, 2>{kPrimaryTerrainGridObjectAddress,kSecondaryTerrainGridObjectAddress} ||
        discovered_surface->fallback_cursor != kBuiltinTerrainListAddress+8 ||
        discovered_surface->probe.best.object != world_surface->best.object || discovered_surface->probe.best.distance != world_surface->best.distance ||
        probe_discovered_builtin_surfaces(actual_builtin_table,active_links,{0,0},std::nullopt,surface_world_objects,false,0,0,0xff) ||
        probe_discovered_builtin_surfaces(actual_builtin_table,active_links,{0,0},std::nullopt,std::span(surface_world_objects).first(1),true,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainDataRange, 2> inactive_links{{{kPrimaryTerrainGridObjectAddress+0x2c,inactive_meta},
        {kSecondaryTerrainGridObjectAddress+0x2c,inactive_meta}}};
    const auto discovered_none = probe_discovered_builtin_surfaces(actual_builtin_table,inactive_links,{0,0},std::nullopt,{},true,0x12,0,0xff);
    if (!discovered_none || discovered_none->object_count != 0 || discovered_none->probe.flags != 0x12 ||
        discovered_none->probe.best.distance != 0x80000000U) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainDataRange, 3> second_only_links{{{kPrimaryTerrainGridObjectAddress+0x2c,inactive_meta},
        {kSecondaryTerrainGridObjectAddress+0x2c,active_meta},{0x2004,active_target}}};
    const auto discovered_second = probe_discovered_builtin_surfaces(actual_builtin_table,second_only_links,{0,0x10000},std::nullopt,
        surface_world_objects,true,0,0,0xff);
    const auto expected_second = probe_builtin_terrain_surfaces_world({0,0x10000},std::nullopt,
        std::span(surface_world_objects).subspan(1),0,0,0xff);
    if (!discovered_second || !expected_second || discovered_second->object_count != 1 ||
        discovered_second->objects[0] != kSecondaryTerrainGridObjectAddress ||
        discovered_second->probe.best.object != expected_second->best.object ||
        discovered_second->probe.best.distance != expected_second->best.distance ||
        probe_discovered_builtin_surfaces(actual_builtin_table,std::span(second_only_links).first(2),{0,0},
            std::nullopt,surface_world_objects,true,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 8 * 0x2c> empty_dynamic_records{};
    const std::array<TerrainDataRange, 4> checked_ranges{{active_links[0],active_links[1],active_links[2],{0x4000,empty_dynamic_records}}};
    const auto checked_surface = probe_checked_terrain_surfaces(actual_builtin_table,checked_ranges,{0,0x10000},std::nullopt,
        surface_world_objects,0x4000,0xff,0x1234,0,0,0xff);
    if (!checked_surface || checked_surface->next_dynamic_index != 8 || checked_surface->discovered.object_count != 2 ||
        checked_surface->discovered.probe.best.object != world_surface->best.object ||
        probe_checked_terrain_surfaces(actual_builtin_table,active_links,{0,0x10000},std::nullopt,
            surface_world_objects,0x4000,0xff,0x1234,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    put32(empty_dynamic_records,0x26,0x5000);
    const std::array<std::uint8_t, 4> overlapping_descriptor{{0,0,1,0}};
    const std::array<TerrainDataRange, 5> selected_dynamic_ranges{{active_links[0],active_links[1],active_links[2],
        {0x4000,empty_dynamic_records},{0x5000,overlapping_descriptor}}};
    const auto selected_dynamic = select_terrain_candidate_from_ranges(selected_dynamic_ranges,0x4000,0,0xff,0x1234,checked_surface->sweep);
    if (!selected_dynamic || selected_dynamic->slot != 0 ||
        probe_checked_terrain_surfaces(actual_builtin_table,selected_dynamic_ranges,{0,0x10000},std::nullopt,
        surface_world_objects,0x4000,0xff,0x1234,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 12> complete_descriptor{{0,0xff,1,1,0,2,0,0,0,0,11,11}};
    const std::array<TerrainDataRange, 5> complete_dynamic_ranges{{active_links[0],active_links[1],active_links[2],
        {0x4000,empty_dynamic_records},{0x5000,complete_descriptor}}};
    const auto ground_dynamic = probe_dynamic_ground_surface(initialize_terrain_surface_scan().best,0x4000,
        0,0x10000,0,0,0xff,complete_dynamic_ranges);
    if (!ground_dynamic || ground_dynamic->best.object != 0x4000 ||
        probe_dynamic_ground_surface(initialize_terrain_surface_scan().best,0x4000,0,0x10000,0,0,0xff,selected_dynamic_ranges)) return stage_failure(__FILE__, __LINE__);
    // Its first cell holds no surface (shape 11 filled to the top), so blanking it with flag 0x20 changes nothing else.
    const auto dynamic_blanked = probe_dynamic_ground_surface(initialize_terrain_surface_scan().best,0x4000,
        0,0x10000,0x20,0,0xff,complete_dynamic_ranges);
    if (!dynamic_blanked || dynamic_blanked->best.object != 0x4000 || (dynamic_blanked->flags & 0x20U) == 0U ||
        dynamic_blanked->best.distance != ground_dynamic->best.distance ||
        dynamic_blanked->best.shape != ground_dynamic->best.shape) return stage_failure(__FILE__, __LINE__);
    const TerrainSurfaceBest equal_prior{ground_dynamic->best.distance,0x1234,0x5678,0x9abc};
    const auto ground_dynamic_tie = probe_dynamic_ground_surface(equal_prior,0x4000,0,0x10000,0,0,0xff,complete_dynamic_ranges);
    if (!ground_dynamic_tie || ground_dynamic_tie->best.object != equal_prior.object ||
        ground_dynamic_tie->best.cell != equal_prior.cell || ground_dynamic_tie->best.shape != equal_prior.shape) return stage_failure(__FILE__, __LINE__);
    const auto integrated_dynamic = probe_selected_dynamic_surfaces(actual_builtin_table,complete_dynamic_ranges,
        {0,0x10000},std::nullopt,surface_world_objects,0x4000,0xff,0x1234,0,0,0xff);
    const auto one_multi = probe_multi_dynamic_surfaces(actual_builtin_table,complete_dynamic_ranges,
        {0,0x10000},std::nullopt,surface_world_objects,0x4000,0xff,0x1234,0,0,0xff);
    const auto one_ground = probe_discovered_ground_surfaces(actual_builtin_table,complete_dynamic_ranges,
        {0,0x10000},std::nullopt,surface_world_objects,0x4000,0xff,0x1234,0,0,0xff);
    if (!integrated_dynamic || integrated_dynamic->dynamic_object != 0x4000 ||
        integrated_dynamic->next_dynamic_index != 8 || integrated_dynamic->discovered.object_count != 2 ||
        !one_multi || one_multi->dynamic_count != 1 || one_multi->dynamic_objects[0] != 0x4000 ||
        !one_ground || one_ground->dynamic_count != 1 || one_ground->dynamic_objects[0] != 0x4000 ||
        one_ground->discovered.object_count != 2 || one_ground->next_dynamic_index != 8 ||
        probe_discovered_ground_surfaces(actual_builtin_table,selected_dynamic_ranges,{0,0x10000},std::nullopt,
            surface_world_objects,0x4000,0xff,0x1234,0,0,0xff) ||
        one_multi->discovered.probe.best.object != integrated_dynamic->discovered.probe.best.object ||
        probe_selected_dynamic_surfaces(actual_builtin_table,selected_dynamic_ranges,{0,0x10000},std::nullopt,
            surface_world_objects,0x4000,0xff,0x1234,0,0,0xff) ||
        probe_multi_dynamic_surfaces(actual_builtin_table,selected_dynamic_ranges,{0,0x10000},std::nullopt,
            surface_world_objects,0x4000,0xff,0x1234,0,0,0xff) ||
        probe_multi_dynamic_surfaces(actual_builtin_table,complete_dynamic_ranges,{0,0x10000},std::nullopt,
            surface_world_objects,0,0xff,0x1234,0,0,0xff) ||
        probe_selected_dynamic_surfaces(actual_builtin_table,checked_ranges,{0,0x10000},std::nullopt,
            surface_world_objects,0x4000,0,0x1234,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    put32(empty_dynamic_records,0x2c+0x26,0x5000);
    const auto two_multi = probe_multi_dynamic_surfaces(actual_builtin_table,complete_dynamic_ranges,
        {0,0x10000},std::nullopt,surface_world_objects,0x4000,0xff,0x1234,0,0,0xff);
    const auto two_ground = probe_discovered_ground_surfaces(actual_builtin_table,complete_dynamic_ranges,
        {0,0x10000},std::nullopt,surface_world_objects,0x4000,0xff,0x1234,0,0,0xff);
    if (!two_multi || two_multi->dynamic_count != 2 || two_multi->dynamic_objects[0] != 0x4000 ||
        two_multi->dynamic_objects[1] != 0x402c || two_multi->next_dynamic_index != 8 ||
        !two_ground || two_ground->dynamic_count != 2 || two_ground->dynamic_objects[1] != 0x402c) return stage_failure(__FILE__, __LINE__);
    if (probe_selected_dynamic_surfaces(actual_builtin_table,complete_dynamic_ranges,{0,0x10000},std::nullopt,
        surface_world_objects,0x4000,0xff,0x1234,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    for (std::size_t i = 2; i < 8; ++i) put32(empty_dynamic_records,i*0x2c+0x26,0x5000);
    const auto eight_multi = probe_multi_dynamic_surfaces(actual_builtin_table,complete_dynamic_ranges,
        {0,0x10000},std::nullopt,surface_world_objects,0x4000,0xff,0x1234,0,0,0xff);
    if (!eight_multi || eight_multi->dynamic_count != 8 || eight_multi->dynamic_objects[7] != 0x4134 ||
        eight_multi->next_dynamic_index != 8) return stage_failure(__FILE__, __LINE__);
    for (std::size_t i = 2; i < 8; ++i) put32(empty_dynamic_records,i*0x2c+0x26,0);
    put32(empty_dynamic_records,0x2c+0x26,0);
    const auto no_multi = probe_multi_dynamic_surfaces(actual_builtin_table,checked_ranges,{0,0x10000},std::nullopt,
        surface_world_objects,0x4000,0,0x1234,0,0,0xff);
    const auto no_ground = probe_discovered_ground_surfaces(actual_builtin_table,checked_ranges,{0,0x10000},std::nullopt,
        surface_world_objects,0x4000,0,0x1234,0,0,0xff);
    const std::array<TerrainSurfaceWorldObject, 2> duplicate_ground{{surface_world_objects[0],surface_world_objects[0]}};
    if (!no_multi || no_multi->dynamic_count != 0 || no_multi->next_dynamic_index != 8 ||
        !no_ground || no_ground->dynamic_count != 0 || no_ground->next_dynamic_index != 8 ||
        probe_discovered_ground_surfaces(actual_builtin_table,checked_ranges,{0,0x10000},std::nullopt,
            duplicate_ground,0x4000,0,0x1234,0,0,0xff)) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainCollisionObject, 1> driver_objects{{
        {kPrimaryTerrainGridObjectAddress, {0,0,0,0}, empty_driver_grid, std::nullopt}}};
    TerrainCollisionDriverInput driver_input{};
    driver_input.x = 0x00100000U; driver_input.y = 0x00100000U;
    driver_input.dx = 0x00010000U; driver_input.field_435a = 0xff;
    const auto driver = drive_terrain_collision(driver_input, driver_objects);
    if (!driver || driver->x != 0x00110000U || driver->y != 0x00100000U || driver->dx != 0x00010000U ||
        driver->dy != 0 || driver->parent_ptr != kDefaultTerrainParentAddress || driver->pass_count != 1) return stage_failure(__FILE__, __LINE__);
    const auto grounded_driver = drive_grounded_single_object(driver_input,driver_objects[0],
        0x00100000U,0x00100000U,0,0x00010000U,0,0,{},{});
    auto expected_input=driver_input; expected_input.field_435b=0xff;
    const auto expected_driver=drive_terrain_collision(expected_input,driver_objects);
    if (!grounded_driver || !expected_driver || grounded_driver->grounded.preparation.field_4356!=0 ||
        grounded_driver->collision.x!=expected_driver->x || grounded_driver->collision.y!=expected_driver->y ||
        grounded_driver->collision.flags!=expected_driver->flags) return stage_failure(__FILE__, __LINE__);
    const auto grounded_status=drive_grounded_single_object_and_status(driver_input,driver_objects[0],
        0x00100000U,0x00100000U,0,0x00010000U,0x20,0x18,0x42,{},{});
    if (!grounded_status || grounded_status->movement.collision.x!=expected_driver->x ||
        grounded_status->status.flags_13!=0x20 || grounded_status->status.flags_14!=0x18 ||
        grounded_status->status.field_58!=0x42) return stage_failure(__FILE__, __LINE__);
    MotionNode grounded_fixture_node{}; grounded_fixture_node.world_x=0x70000; grounded_fixture_node.world_y=0x80000; grounded_fixture_node.stamp=1;
    const auto grounded_handoff=drive_grounded_single_object_and_handoff(driver_input,driver_objects[0],
        0x00100000U,0x00100000U,0,0x00010000U,0x20,0x18,0x42,{}, {},
        grounded_fixture_node,kDefaultTerrainParentAddress,ParentMotion{0,0,0},2);
    if (!grounded_handoff || grounded_handoff->node.local_x!=expected_driver->x ||
        grounded_handoff->node.world_x!=expected_driver->x || grounded_handoff->node.previous_x!=0x70000 ||
        drive_grounded_single_object_and_handoff(driver_input,driver_objects[0],0x00100000U,0x00100000U,
            0,0x00010000U,0x20,0x18,0x42,{}, {},grounded_fixture_node,0,std::nullopt,2)) return stage_failure(__FILE__, __LINE__);
    const auto grounded_post=drive_grounded_single_object_post_collision(driver_input,driver_objects[0],
        0x00100000U,0x00100000U,0,0x00010000U,0x20,0x18,0x42,{}, {},grounded_fixture_node,
        kDefaultTerrainParentAddress,ParentMotion{0,0,0},2,0x8123,0x123,0x7777);
    if (!grounded_post || grounded_post->followup_wrote || grounded_post->field_1e!=0x7777 ||
        grounded_post->field_40!=0x123) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainCollisionObject, 1> secondary_driver_objects{{
        {kSecondaryTerrainGridObjectAddress, {0,0,0,0}, empty_driver_grid, std::nullopt}}};
    const auto secondary_driver = drive_terrain_collision(driver_input, secondary_driver_objects);
    if (!secondary_driver || secondary_driver->x != driver->x || secondary_driver->y != driver->y ||
        secondary_driver->dx != driver->dx || secondary_driver->dy != driver->dy ||
        secondary_driver->pass_count != 1 || secondary_driver->passes[0].object_ptr != kSecondaryTerrainGridObjectAddress)
        return stage_failure(__FILE__, __LINE__);
    const auto no_terrain_driver = drive_terrain_collision(driver_input, {});
    if (!no_terrain_driver || no_terrain_driver->x != 0x00110000U || no_terrain_driver->dx != 0x00010000U ||
        no_terrain_driver->surface != 0x4000U || no_terrain_driver->pass_count != 0 || no_terrain_driver->flags != 0) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainCollisionObject,2> two_driver_objects{{driver_objects[0],secondary_driver_objects[0]}};
    const std::array<TerrainCollisionObject,2> reversed_driver_objects{{secondary_driver_objects[0],driver_objects[0]}};
    const auto two_driver = drive_two_builtin_terrain_collision(driver_input,two_driver_objects);
    put32(empty_dynamic_records,0x26,0);
    const auto grounded_multi=drive_multi_grounded_status(driver_input,two_driver_objects,actual_builtin_table,checked_ranges,
        0x4000,0xff,0x1234,0,0x10000,0,0,0x42,{},{});
    const auto invalid_grounded_multi=drive_multi_grounded_status(driver_input,reversed_driver_objects,actual_builtin_table,checked_ranges,
        0x4000,0xff,0x1234,0,0x10000,0,0,0x42,{},{});
    const auto grounded_multi_post=drive_multi_grounded_post_collision(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0,0x10000,0,0,0x42,{}, {},grounded_fixture_node,
        kDefaultTerrainParentAddress,ParentMotion{0,0,0},2,0x8123,0x123,0x7777);
    const std::array<TerrainBoundsSource,3> bounded_entry_sources{{
        {0x2000,{0,0,0x200,0x200}},{0x3000,{0,0,0x200,0x200}},{0x4000,{0,0,0x200,0x200}}}};
    const auto bounded_entry=drive_grounded_bounded_entry_post(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x10000,0,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777);
    const std::array<InteractionRegistrySlot,16> no_interactions{};
    const auto integrated_entry=drive_grounded_interaction_entry_post(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x10000,0,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777,0,no_interactions,{});
    std::vector<std::uint8_t> planned_ram(0x10000);
    planned_ram[0x14c4]=0x12; planned_ram[0x14c5]=0x34; planned_ram[0x14c6]=0x56; planned_ram[0x14c7]=0x78;
    planned_ram[0x14f5]=0x01;
    const auto planned_before=planned_ram;
    const std::array<TerrainDataRange,1> planned_ranges{{{0x100000,planned_ram}}};
    const auto memory_entry=plan_grounded_interaction_entry_from_memory(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x10000,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777,planned_ranges,{});
    const auto missing_memory_entry=plan_grounded_interaction_entry_from_memory(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x10000,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777,{},{});
    const auto stale_speed_entry=plan_grounded_interaction_entry_from_memory(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x20000,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777,planned_ranges,{});
    const auto stale_saved_entry=plan_grounded_interaction_entry_from_memory(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0,
        0,0x10000,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777,planned_ranges,{});
    const auto mismatched_speed=drive_grounded_interaction_entry_post(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x10000,0,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777,0,registry_slots,{});
    auto active_slots=registry_slots; active_slots[1]={};
    auto& active_candidate=*active_slots[0].candidate;
    active_candidate.velocity_x=0x10000; active_candidate.actor_x=0x70000; active_candidate.actor_y=0x80000;
    active_candidate.actor_y_other=0; active_candidate.object_y=0; active_candidate.object_y_other=0x100000;
    active_candidate.midpoint=0x10; active_candidate.width=0x20; active_candidate.type=0;
    const auto active_entry=drive_grounded_interaction_entry_post(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x10000,0,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777,0,active_slots,{});
    const auto post_flag_entry=drive_grounded_bounded_entry_post(driver_input,two_driver_objects,actual_builtin_table,
        checked_ranges,0x4000,0xff,0x1234,0x101494,std::nullopt,bounded_entry_sources,0x12345678,
        0,0x10000,0x18,0,0x42,{}, {},grounded_fixture_node,kDefaultTerrainParentAddress,
        ParentMotion{0,0,0},2,0x8123,0x123,0x7777);
    {
        const auto fail = [](const char* msg) -> int {
            std::cerr << "stage_tests commit/airborne check failed: " << msg << '\n';
            return stage_failure(__FILE__, __LINE__);
        };
        std::vector<std::uint8_t> commit_ram(0x10000U, 0x5aU);
        const auto put_ram32 = [&](std::size_t off, std::uint32_t val) {
            commit_ram[off] = static_cast<std::uint8_t>(val >> 24);
            commit_ram[off + 1] = static_cast<std::uint8_t>(val >> 16);
            commit_ram[off + 2] = static_cast<std::uint8_t>(val >> 8);
            commit_ram[off + 3] = static_cast<std::uint8_t>(val);
        };
        const auto get_ram16 = [&](std::size_t off) -> std::uint16_t {
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(commit_ram[off]) << 8) | commit_ram[off + 1]);
        };
        const auto get_ram32 = [&](std::size_t off) -> std::uint32_t {
            return (static_cast<std::uint32_t>(commit_ram[off]) << 24) |
                   (static_cast<std::uint32_t>(commit_ram[off + 1]) << 16) |
                   (static_cast<std::uint32_t>(commit_ram[off + 2]) << 8) |
                   static_cast<std::uint32_t>(commit_ram[off + 3]);
        };
        std::fill(commit_ram.begin() + 0x1494, commit_ram.begin() + 0x1500, 0U);
        std::fill(commit_ram.begin() + 0x6386, commit_ram.begin() + 0x6406, 0U);
        commit_ram[0xc521] = 0U;
        commit_ram[0x1494 + 0x13] = 0U;
        commit_ram[0x1494 + 0x58] = 0x42U;
        put_ram32(0x1494 + 0x30, 0x12345678U);
        put_ram32(0x1494 + 0x3c, 0x00070000U);
        put_ram32(0x1494 + 0x40, 0x00080000U);
        put_ram32(0x1494 + 0x60, 0x00010000U);
        put_ram32(0x6386, 0x0010ed00U);
        put_ram32(0x6386 + 4, 0x0010ee00U);
        std::fill(commit_ram.begin() + 0xed00, commit_ram.begin() + 0xed6a, 0U);
        std::fill(commit_ram.begin() + 0xee00, commit_ram.begin() + 0xee0c, 0U);
        commit_ram[0xed00 + 0x13] = 0x02U;
        commit_ram[0xed00 + 0x69] = 0x00U;
        put_ram32(0xed00 + 0x3c, 0x00070000U);
        put_ram32(0xed00 + 0x44, 0x00070000U);
        put_ram32(0xed00 + 0x40, 0x00000000U);
        put_ram32(0xed00 + 0x48, 0x00020000U);
        commit_ram[0xee00 + 3] = 0x10U;
        commit_ram[0xee00 + 9] = 0x20U;
        commit_ram[0xee00 + 11] = 0x10U;
        const auto active_node_prep = [&]() {
            auto n = grounded_fixture_node;
            n.world_x = 0x00070000U; n.world_y = 0x00080000U;
            return n;
        }();
        auto active_driver_input = driver_input;
        active_driver_input.x = 0x00070000U; active_driver_input.y = 0x00080000U;
        const std::array<TerrainDataRange, 5> active_mem_ranges{{
            {0x101494, {commit_ram.data() + 0x1494, 0x6a}},
            {0x106386, {commit_ram.data() + 0x6386, 0x80}},
            {0x10ed00, {commit_ram.data() + 0xed00, 0x6a}},
            {0x10ee00, {commit_ram.data() + 0xee00, 0x0c}},
            {0x10c521, {commit_ram.data() + 0xc521, 1}}}};
        const auto active_planned = plan_grounded_interaction_entry_from_memory(
            active_driver_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x12345678, 0, 0x10000, 0, 0x42, {}, {},
            active_node_prep, kDefaultTerrainParentAddress, ParentMotion{0,0,0}, 2, 0x8123, 0x123, 0x7777,
            active_mem_ranges, {});
        if (!active_planned || active_planned->result.interaction.registers.actor_flags != 0x18U ||
            active_planned->result.interaction.object_flags[0] != 0x1aU ||
            active_planned->result.entry.grounded.followup_wrote) return fail("active_planned");

        // Atomic rejection checks leave RAM completely untouched.
        for (const auto bad_offset : std::array<std::size_t, 5>{
                 0x1494 + 0x13, 0x1494 + 0x30, 0x1494 + 0x60, 0xc521, 0xed00 + 0x13}) {
            auto bad_ram = commit_ram;
            bad_ram[bad_offset] ^= 1U;
            const auto expected_bad = bad_ram;
            if (apply_grounded_interaction_entry_to_memory(*active_planned, 0x100000U, bad_ram) ||
                bad_ram != expected_bad) return fail("bad_ram");
        }
        // Short RAM covering < 0x6c bytes at actor fails cleanly without writes.
        {
            std::vector<std::uint8_t> short_ram(commit_ram.begin() + 0x1494, commit_ram.begin() + 0x1494 + 0x6a);
            const auto expected_short = short_ram;
            if (apply_grounded_interaction_entry_to_memory(*active_planned, 0x101494U, short_ram) ||
                short_ram != expected_short) return fail("short_ram");
        }
        // Interaction object aliasing actor record is rejected without writes.
        {
            auto alias_planned = *active_planned;
            alias_planned.snapshot.slots[0].object = 0x1014c0U;
            auto alias_ram = commit_ram;
            alias_ram[0x6386] = 0x00U;
            alias_ram[0x6387] = 0x10U;
            alias_ram[0x6388] = 0x14U;
            alias_ram[0x6389] = 0xc0U;
            const auto expected_alias = alias_ram;
            if (apply_grounded_interaction_entry_to_memory(alias_planned, 0x100000U, alias_ram) ||
                alias_ram != expected_alias) return fail("alias_ram");
        }
        // Commit happy path: verify all actor fields, object flags, and preserved +0x1e/+0x58/sentinels.
        commit_ram[0x1494 + 0x1e] = 0x77U;
        commit_ram[0x1494 + 0x1f] = 0x77U;
        if (!apply_grounded_interaction_entry_to_memory(*active_planned, 0x100000U, commit_ram)) return fail("commit_apply");
        const auto& exp_g = active_planned->result.entry.grounded;
        if (commit_ram[0x1494 + 0x13] != exp_g.grounded.status.flags_13 ||
            commit_ram[0x1494 + 0x14] != exp_g.grounded.status.flags_14 ||
            get_ram16(0x1494 + 0x1e) != 0x7777U ||
            get_ram32(0x1494 + 0x28) != exp_g.node.local_x ||
            get_ram32(0x1494 + 0x2c) != exp_g.node.local_y ||
            get_ram32(0x1494 + 0x30) != exp_g.node.velocity_x ||
            get_ram32(0x1494 + 0x34) != exp_g.node.velocity_y ||
            get_ram32(0x1494 + 0x38) != exp_g.grounded.collision.parent_ptr ||
            get_ram32(0x1494 + 0x3c) != exp_g.node.world_x ||
            get_ram32(0x1494 + 0x40) != ((static_cast<std::uint32_t>(exp_g.field_40) << 16) | (exp_g.node.world_y & 0xffffU)) ||
            get_ram32(0x1494 + 0x44) != exp_g.node.previous_x ||
            get_ram32(0x1494 + 0x48) != exp_g.node.previous_y ||
            commit_ram[0x1494 + 0x4c] != exp_g.node.stamp ||
            commit_ram[0x1494 + 0x4d] != exp_g.node.fractional_carry ||
            commit_ram[0x1494 + 0x58] != 0x42U ||
            get_ram16(0x1494 + 0x6a) != exp_g.handoff.surface_word ||
            commit_ram[0xed00 + 0x13] != 0x1aU ||
            commit_ram[0x1494 + 0x15] != 0U || commit_ram[0x1494 + 0x59] != 0U ||
            commit_ram[0x1400] != 0x5aU) return fail("commit_verify");

        // Status bit 0x80 writes +0x58 = 0x0f and followup writes +0x1e.
        auto hit_planned = *active_planned;
        hit_planned.result.entry.grounded.grounded.collision.status |= 0x80U;
        hit_planned.result.entry.grounded.grounded.status.flags_14 |= 0x80U;
        hit_planned.result.entry.grounded.grounded.status.field_58 = 0x0fU;
        hit_planned.result.entry.grounded.followup_wrote = true;
        hit_planned.result.entry.grounded.field_1e = 0x8001U;
        commit_ram[0x1494 + 0x13] = 0U;
        put_ram32(0x1494 + 0x30, 0x12345678U);
        put_ram32(0x1494 + 0x60, 0x00010000U);
        commit_ram[0xed00 + 0x13] = 0x02U;
        if (!apply_grounded_interaction_entry_to_memory(hit_planned, 0x100000U, commit_ram) ||
            commit_ram[0x1494 + 0x58] != 0x0fU || get_ram16(0x1494 + 0x1e) != 0x8001U) return fail("hit_planned");

        // Airborne interaction entry tests (open air, active candidate bounce/reversal, rejections).
        auto air_input = driver_input;
        air_input.x = 0x00100000U; air_input.y = 0x00100000U;
        air_input.dx = 0x00010000U; air_input.dy = 0xfff80000U;
        air_input.parent_ptr = kDefaultTerrainParentAddress;
        InteractionRegistryRegisters air_regs{};
        air_regs.actor_flags = 0x40U;
        const auto air_open = drive_airborne_interaction_entry_post(
            air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, no_interactions, air_regs);
        if (!air_open || air_open->bounds.selected.address != 0x2000U ||
            air_open->entry.prepared.flags_13 != 0x40U ||
            air_open->entry.adjusted.field_34 != 0xfff80000U ||
            air_open->collision.x != 0x00110000U || air_open->collision.y != 0x00080000U ||
            air_open->status.flags_13 != 0x00U || air_open->handoff.needs_followup ||
            air_open->followup_wrote || air_open->field_1e != 0x7777U) return fail("air_open");

        auto air_slots = registry_slots;
        air_slots[1] = {};
        auto& air_cand = *air_slots[0].candidate;
        air_cand.velocity_x = air_input.dx; air_cand.velocity_y = air_input.dy;
        air_cand.actor_x = 0x70000U; air_cand.actor_y = 0x80000U; air_cand.actor_y_other = 0U;
        air_cand.object_y = 0U; air_cand.object_y_other = 0x20000U;
        air_cand.midpoint = 0x10U; air_cand.width = 0x20U; air_cand.type = 1U;
        air_cand.y_origin = 0U; air_cand.y_extent = 0x10U;
        const auto air_active = drive_airborne_interaction_entry_post(
            air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, air_slots, {});
        if (!air_active || (air_active->interaction.registers.actor_flags & 0x18U) != 0x18U ||
            air_active->interaction.registers.d7 != 0xffffffffU ||
            air_active->entry.adjusted.field_34 != 0x00060000U ||
            air_active->entry.adjusted.field_30 != 0xfffb8000U ||
            (air_active->entry.prepared.flags_13 & 0x18U) != 0U) return fail("air_active");

        if (drive_airborne_interaction_entry_post(
                air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
                0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
                grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
                2, 0x8123U, 0x7777U, 0U, no_interactions, {}) ||
            drive_airborne_interaction_entry_post(
                air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
                0x101494, std::nullopt, bounded_entry_sources, 0U, 0U, 0x42U,
                grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
                2, 0x8123U, 0x7777U, 0U, registry_slots, {}) ||
            drive_airborne_interaction_entry_post(
                air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
                0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
                grounded_fixture_node, 0U, std::nullopt,
                2, 0x8123U, 0x7777U, 0U, no_interactions, air_regs) ||
            drive_airborne_interaction_entry_post(
                air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
                0x102000U, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
                grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
                2, 0x8123U, 0x7777U, 0U, no_interactions, air_regs)) {
            return fail("air_rejects");
        }

        // Airborne collision wrapper (P1 0x092BD6..0x092C11) & full jump frame tests:
        // 1) mid-air facing toggle when (filtered_input_word & 0x0050) && (flags_98 & 0x08)
        auto air_toggle_regs = air_regs;
        air_toggle_regs.actor_flags = 0x40U;
        const auto wrap_toggle = drive_airborne_collision_wrapper(
            air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, no_interactions, air_toggle_regs, 0x0010U, 0x08U);
        const auto wrap_no_toggle_mask = drive_airborne_collision_wrapper(
            air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, no_interactions, air_toggle_regs, 0x0008U, 0x08U);
        const auto wrap_no_toggle_dir = drive_airborne_collision_wrapper(
            air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, no_interactions, air_toggle_regs, 0x0040U, 0x00U);
        auto bad_wrap_regs = air_regs;
        bad_wrap_regs.actor_flags = 0U;
        const auto wrap_mismatch = drive_airborne_collision_wrapper(
            air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, no_interactions, bad_wrap_regs, 0x0010U, 0x08U);
        if (!wrap_toggle || wrap_toggle->flags_13_before_collision != 0x41U ||
            wrap_toggle->post.interaction.registers.actor_flags != 0x41U ||
            wrap_toggle->saved_field_34 != air_input.dy || wrap_toggle->final_field_34 != air_input.dy ||
            !wrap_no_toggle_mask || wrap_no_toggle_mask->flags_13_before_collision != 0x40U ||
            !wrap_no_toggle_dir || wrap_no_toggle_dir->flags_13_before_collision != 0x40U ||
            wrap_mismatch) {
            return fail("air_wrapper");
        }
        // 2) Full jump frame step (rising >= -1 -> field_76 == 0xff vs falling < -1 -> field_76 == 0)
        auto jf_rise = air_input;
        jf_rise.dy = 0x00050000U;
        const auto jf_rising_res = drive_player_jump_frame(
            jf_rise, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, no_interactions, air_toggle_regs, 0x00280028U, 0x00U, kPlayerJumpTickHandler);
        const auto jf_falling_res = drive_player_jump_frame(
            air_input, two_driver_objects, actual_builtin_table, checked_ranges, 0x4000, 0xff, 0x1234,
            0x101494, std::nullopt, bounded_entry_sources, 0x40U, 0U, 0x42U,
            grounded_fixture_node, kDefaultTerrainParentAddress, ParentMotion{0,0,0},
            2, 0x8123U, 0x7777U, 0U, no_interactions, air_toggle_regs, 0x00280028U, 0x00U, kPlayerJumpTickHandler);
        if (!jf_rising_res || jf_rising_res->eased_dy != player_jump_vertical_tick(jf_rise.dy) ||
            jf_rising_res->eased_dx != player_jump_horizontal_tick(jf_rise.dx, 0x00280028U) ||
            jf_rising_res->collision_wrapper.final_field_34 != jf_rising_res->eased_dy ||
            jf_rising_res->field_76 != 0xffU || jf_rising_res->next_handler != kPlayerJumpTickHandler ||
            !jf_falling_res || jf_falling_res->eased_dy != player_jump_vertical_tick(air_input.dy) ||
            jf_falling_res->field_76 != 0U ||
            jf_falling_res->next_handler != kPlayerJumpTickHandler) {
            return fail("jump_frame");
        }
    }
    put32(empty_dynamic_records,0x26,0x5000);
    if (!grounded_multi || !two_driver || grounded_multi->surface.discovered.object_count!=2 ||
        grounded_multi->collision.x!=two_driver->x || grounded_multi->status.field_58!=0x42 ||
        invalid_grounded_multi || !grounded_multi_post || grounded_multi_post->field_1e!=0x7777 ||
        grounded_multi_post->followup_wrote || !bounded_entry || !integrated_entry || !memory_entry || missing_memory_entry || stale_speed_entry || stale_saved_entry ||
        planned_ram!=planned_before ||
        memory_entry->result.entry.grounded.grounded.collision.x!=integrated_entry->entry.grounded.grounded.collision.x ||
        mismatched_speed || !active_entry || !post_flag_entry ||
        active_entry->interaction.registers.actor_flags!=0x18 || active_entry->interaction.object_flags[0]!=0x18 ||
        active_entry->entry.grounded.grounded.preparation.delta_x!=post_flag_entry->grounded.grounded.preparation.delta_x ||
        integrated_entry->interaction.registers.d6!=16 || integrated_entry->entry.restored_field_30!=0x12345678 ||
        integrated_entry->entry.grounded.grounded.collision.x!=bounded_entry->grounded.grounded.collision.x ||
        bounded_entry->callback_field_30!=0x10000 ||
        bounded_entry->restored_field_30!=0x12345678 || bounded_entry->bounds.selected.address!=0x2000 ||
        bounded_entry->bounds.field_435f!=0xff) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainDataRange,5> discovered_driver_ranges{{active_links[0],active_links[1],active_links[2],
        {0x4000,empty_dynamic_records},{0x5000,dynamic_open_descriptor}}};
    auto discovered_driver_input=driver_input;
    discovered_driver_input.x=0; discovered_driver_input.y=0;
    const auto discovered_driver=drive_discovered_terrain_collision(discovered_driver_input,two_driver_objects,
        actual_builtin_table,discovered_driver_ranges,0x4000,0xff,0x1234);
    auto dynamic_ground_driver_input=discovered_driver_input;
    dynamic_ground_driver_input.dx=0;
    const auto dynamic_ground_driver=drive_discovered_terrain_collision(dynamic_ground_driver_input,two_driver_objects,
        actual_builtin_table,complete_dynamic_ranges,0x4000,0xff,0x1234);
    // A moving platform with a ledge 8 pixels high and a wall from x 16 on. The wall stops the actor and sets flag 4, so an actor
    // that moves down is put on the ledge below it. The loop goes round until nothing changes and ends at the object that began
    // the unchanged run (0x098386), so "down" is meant in the frame of the first grid, not in the platform's.
    const std::array<std::uint8_t, 26> ledge{{0,0,4,4,0,2,0,0,0,0, 0,0,15,15, 0,0,15,15, 0,0,15,15, 15,15,15,15}};
    const std::array<TerrainCollisionObject,2> open_objects{{{kPrimaryTerrainGridObjectAddress,{0,0,0,0},empty_driver_grid,std::nullopt},
        {kSecondaryTerrainGridObjectAddress,{0,0,0,0},empty_driver_grid,std::nullopt}}};
    const auto beside_wall = [&](std::uint32_t y, std::uint32_t dy, std::uint32_t platform_from, std::uint32_t platform_to) {
        std::array<std::uint8_t, 8 * 0x2c> platform{};
        put32(platform,0x26,0x5000); put32(platform,0x18,platform_to); put32(platform,0x20,platform_from);
        const std::array<TerrainDataRange,5> ranges{{active_links[0],active_links[1],active_links[2],{0x4000,platform},{0x5000,ledge}}};
        TerrainCollisionDriverInput input{};
        input.x=0x000f8000; input.y=y; input.dx=0x00010000; input.dy=dy; input.field_435a=0xff;
        return drive_discovered_terrain_collision(input,open_objects,actual_builtin_table,ranges,0x4000,0xff,0x1234);
    };
    // The actor rises by 1 while the platform rises by 4: it nears the ledge, but it does not fall.
    const auto outrun = beside_wall(0x00100000U,0x00010000U,0U,0x00040000U);
    // It falls by 1 while the platform drops by 4: the ledge draws away, but the actor falls and lands.
    const auto followed = beside_wall(0x000d0000U,0xffff0000U,0x00040000U,0U);
    if (!outrun || outrun->snapped || outrun->parent_ptr != kDefaultTerrainParentAddress || outrun->y != 0x00110000U ||
        (outrun->flags & 4U) == 0U || !followed || !followed->snapped || followed->parent_ptr != 0x4000 ||
        followed->y != 0x00080000U || (followed->flags & 4U) == 0U) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainCollisionObject,2> shifted_driver_objects{{driver_objects[0],
        {kSecondaryTerrainGridObjectAddress,{0x10000,0,0x10000,0},empty_driver_grid,std::nullopt}}};
    const auto shifted_driver = drive_two_builtin_terrain_collision(driver_input,shifted_driver_objects);
    const std::array<TerrainCollisionObject,2> moving_driver_objects{{driver_objects[0],
        {kSecondaryTerrainGridObjectAddress,{0x10000,0,0,0},empty_driver_grid,std::nullopt}}};
    const auto moving_two_driver = drive_two_builtin_terrain_collision(driver_input,moving_driver_objects);
    if (!two_driver || two_driver->x != driver->x || two_driver->y != driver->y || two_driver->dx != driver->dx ||
        two_driver->dy != driver->dy || two_driver->surface != driver->surface || two_driver->pass_count != 2 ||
        two_driver->passes[0].object_ptr != kPrimaryTerrainGridObjectAddress ||
        two_driver->passes[1].object_ptr != kSecondaryTerrainGridObjectAddress ||
        !discovered_driver || discovered_driver->pass_count != 3 || discovered_driver->passes[2].object_ptr != 0x4000 ||
        discovered_driver->x != 0x10000 || (discovered_driver->flags & 8)==0 ||
        !dynamic_ground_driver || dynamic_ground_driver->parent_ptr != 0x4000 ||
        (dynamic_ground_driver->surface>>16) != 2 || (dynamic_ground_driver->flags&1)==0 ||
        drive_discovered_terrain_collision(discovered_driver_input,two_driver_objects,actual_builtin_table,
            selected_dynamic_ranges,0x4000,0xff,0x1234) ||
        !shifted_driver || shifted_driver->pass_count != 2 || shifted_driver->x != two_driver->x ||
        shifted_driver->passes[1].out_x != two_driver->passes[1].out_x - 0x10000U ||
        !moving_two_driver || moving_two_driver->pass_count != 2 || moving_two_driver->x != two_driver->x ||
        moving_two_driver->passes[1].dx != two_driver->passes[1].dx - 0x10000U ||
        drive_two_builtin_terrain_collision(driver_input,reversed_driver_objects)) return stage_failure(__FILE__, __LINE__);
    put32(empty_dynamic_records,0x26,0);
    const std::array<TerrainDataRange, 4> driver_secondary_ranges{{second_only_links[0],second_only_links[1],
        second_only_links[2],{0x4000,empty_dynamic_records}}};
    const std::array<TerrainDataRange, 3> driver_empty_ranges{{inactive_links[0],inactive_links[1],{0x4000,empty_dynamic_records}}};
    const auto checked_secondary = drive_checked_terrain_collision(driver_input,actual_builtin_table,driver_secondary_ranges,
        0x4000,secondary_driver_objects);
    const auto checked_empty = drive_checked_terrain_collision(driver_input,actual_builtin_table,driver_empty_ranges,0x4000,{});
    if (!checked_secondary || checked_secondary->x != secondary_driver->x || checked_secondary->surface != secondary_driver->surface ||
        !checked_empty || checked_empty->x != no_terrain_driver->x || checked_empty->surface != no_terrain_driver->surface ||
        drive_checked_terrain_collision(driver_input,actual_builtin_table,driver_secondary_ranges,0x4000,{}) ||
        drive_checked_terrain_collision(driver_input,actual_builtin_table,checked_ranges,0x4000,driver_objects) ||
        drive_checked_terrain_collision(driver_input,actual_builtin_table,active_links,0x4000,driver_objects)) return stage_failure(__FILE__, __LINE__);
    const auto grounded_discovered=drive_discovered_grounded_status(driver_input,secondary_driver_objects[0],
        actual_builtin_table,driver_secondary_ranges,0x4000,0xff,0x1234,0,0x10000,0,0,0x42,{},{});
    if (!grounded_discovered || grounded_discovered->surface.discovered.object_count!=1 ||
        grounded_discovered->collision.x!=checked_secondary->x || grounded_discovered->status.field_58!=0x42 ||
        drive_discovered_grounded_status(driver_input,driver_objects[0],actual_builtin_table,checked_ranges,
            0x4000,0xff,0x1234,0,0x10000,0,0,0x42,{},{})) return stage_failure(__FILE__, __LINE__);
    const auto discovered_post=drive_discovered_grounded_post_collision(driver_input,secondary_driver_objects[0],
        actual_builtin_table,driver_secondary_ranges,0x4000,0xff,0x1234,0,0x10000,0,0,0x42,{}, {},
        grounded_fixture_node,kDefaultTerrainParentAddress,ParentMotion{0,0,0},2,0x8123,0x123,0x7777);
    if (!discovered_post || discovered_post->grounded.collision.x!=checked_secondary->x ||
        discovered_post->field_1e!=0x7777 || discovered_post->followup_wrote ||
        drive_discovered_grounded_post_collision(driver_input,secondary_driver_objects[0],actual_builtin_table,
            driver_secondary_ranges,0x4000,0xff,0x1234,0,0x10000,0,0,0x42,{}, {},
            grounded_fixture_node,0,std::nullopt,2,0x8123,0x123,0x7777)) return stage_failure(__FILE__, __LINE__);
    put32(empty_dynamic_records,0x26,0x5000);
    if (drive_checked_terrain_collision(driver_input,actual_builtin_table,driver_secondary_ranges,0x4000,secondary_driver_objects)) return stage_failure(__FILE__, __LINE__);
    put32(empty_dynamic_records,0x26,0);
    MotionNode handoff_node{};
    handoff_node.local_x = 0x12340000U;
    const auto handoff = finish_player_collision(handoff_node, std::nullopt, 7, 0xaabbccddU, 0x40);
    if (handoff.surface_word != 0xbbccU || !handoff.needs_followup || handoff_node.world_x != 0x12340000U ||
        handoff_node.stamp != 7) return stage_failure(__FILE__, __LINE__);
    const auto handoff_clear = finish_player_collision(handoff_node, std::nullopt, 7, 0x12345678U, 0xbf);
    if (handoff_clear.surface_word != 0x3456U || handoff_clear.needs_followup) return stage_failure(__FILE__, __LINE__);
    if (player_collision_followup(0x7fff, 1) || player_collision_followup(0x9000, 1) ||
        player_collision_followup(0x8000, 0x8001) != std::optional<std::uint16_t>{0xffff} ||
        player_collision_followup(0x8abc, 0x1234) != std::optional<std::uint16_t>{0x7888}) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainBoundsSource, 3> bounds_sources{{
        {0x1000, {1,2,3,4}}, {0x2000, {5,6,7,8}}, {0x8ed2c, {9,10,11,12}}}};
    if (disable_terrain_bounds() != std::array<std::uint8_t, 2>{0,0}) return stage_failure(__FILE__, __LINE__);
    const auto player_bounds = setup_terrain_bounds(0x101494, std::nullopt, bounds_sources);
    const auto other_bounds = setup_terrain_bounds(0x10153c, std::nullopt, bounds_sources);
    const auto alternate_bounds = setup_terrain_bounds(0x1234, 0x80, bounds_sources);
    if (!player_bounds || player_bounds->selected.address != 0x1000 || player_bounds->selected.words != bounds_sources[0].words ||
        player_bounds->field_435c != 0 || player_bounds->field_435f != 0xff || !other_bounds || other_bounds->selected.address != 0x2000 ||
        !alternate_bounds || alternate_bounds->selected.address != 0x8ed2c || setup_terrain_bounds(0x1234, std::nullopt, bounds_sources) ||
        setup_terrain_bounds(0x1234, 0, bounds_sources)->selected.address != 0x1000 ||
        setup_terrain_bounds(0x1234, 0x7f, bounds_sources)->selected.address != 0x2000) return stage_failure(__FILE__, __LINE__);
    if (classify_terrain_actor(0x12345678, 0x5678, 0x5678) != 0 ||
        classify_terrain_actor(0xffff1234, 0x1000, 0x1234) != 1 ||
        classify_terrain_actor(0x9000, 0x1000, 0x2000) != 0xff ||
        setup_terrain_bounds_for_actor(0x11111234, 0x1000, 0x1234, bounds_sources).selected.address != 0x2000 ||
        setup_terrain_bounds_for_actor(0x11119000, 0x1000, 0x1234, bounds_sources).selected.address != 0x8ed2c ||
        setup_terrain_bounds_for_actor(0x101494, 0, 0x1494, bounds_sources).selected.address != 0x1000) return stage_failure(__FILE__, __LINE__);
    const TerrainSurfaceBest surface_best{0x80000000U, 0, 0x4000, 0};
    const auto surface_selected = select_terrain_surface(surface_best, 0xffffffffU, 0x1234, 0x00020004U);
    if (!surface_selected || surface_selected->distance != 0xffffffffU || surface_selected->object != 0x1234 ||
        surface_selected->cell != 0x00024a00U || surface_selected->shape != 4) return stage_failure(__FILE__, __LINE__);
    const auto surface_tie = select_terrain_surface(*surface_selected, 0xffffffffU, 0x5678, 0x00030008U);
    const auto surface_ignored = select_terrain_surface(*surface_selected, 0x80000000U, 0xaaaa, 0xffff);
    if (!surface_tie || surface_tie->object != 0x5678 || surface_tie->cell != 0x00034a00U ||
        !surface_ignored || surface_ignored->object != 0x1234 ||
        select_terrain_surface(surface_best, 0xffffffffU, 0x1234, 0x00000001U)) return stage_failure(__FILE__, __LINE__);
    const auto first_surface = choose_terrain_surface_sample({0x8000c, 0xffffffffU}, std::nullopt);
    const auto second_surface = choose_terrain_surface_sample({0x8000c, 0x80000000U}, TerrainSurfaceSample{0x80010, 0x10000U});
    const auto same_solid_surface = choose_terrain_surface_sample({0x3c, 0}, TerrainSurfaceSample{0x1003c, 0});
    const auto sentinel_surface = choose_terrain_surface_sample({0, 0}, TerrainSurfaceSample{4, 0x80000000U});
    if (!first_surface || !first_surface->reaches_comparison || first_surface->used_second || first_surface->sample.distance != 0xffffffffU ||
        !second_surface || !second_surface->used_second || second_surface->sample.distance != 0xfff90000U ||
        !same_solid_surface || same_solid_surface->reaches_comparison || !sentinel_surface ||
        sentinel_surface->sample.distance != 0x80000000U || choose_terrain_surface_sample({0,0}, std::nullopt)) return stage_failure(__FILE__, __LINE__);
    const auto surface_initial = initialize_terrain_surface_scan();
    if (surface_initial.best.distance != 0x80000000U || surface_initial.best.object != 0 || surface_initial.best.cell != 0x4000 ||
        surface_initial.best.shape != 0 || surface_initial.dx != 0 || surface_initial.dy != 0xfff80000U || surface_initial.negative_direction != 0xff) return stage_failure(__FILE__, __LINE__);
    const auto surface_applied = apply_terrain_surface_sample(surface_initial.best, 0x1234, {0x8000c,0xffffffffU}, std::nullopt);
    const auto surface_skipped = apply_terrain_surface_sample(surface_initial.best, 0x1234, {0x3c,0}, TerrainSurfaceSample{0x1003c,0});
    if (!surface_applied || surface_applied->object != 0x1234 || surface_applied->cell != 0x84a00U || surface_applied->shape != 0xc ||
        !surface_skipped || surface_skipped->distance != surface_initial.best.distance ||
        apply_terrain_surface_sample(surface_initial.best, 0x1234, {0,0}, std::nullopt)) return stage_failure(__FILE__, __LINE__);
    const std::array<TerrainCollisionObject, 2> multiple_driver_objects{{driver_objects[0],driver_objects[0]}};
    if (drive_terrain_collision(driver_input, multiple_driver_objects)) return stage_failure(__FILE__, __LINE__);
    driver_input.parent_ptr = kPrimaryTerrainGridObjectAddress;
    driver_input.parent_reference = {0x00010000U,0,0,0};
    driver_input.default_parent_reference = {0x00008000U,0,0x00004000U,0};
    const auto empty_moving_driver = drive_terrain_collision(driver_input, {});
    if (!empty_moving_driver || empty_moving_driver->x != 0x00118000U ||
        empty_moving_driver->dx != 0x0001c000U || empty_moving_driver->parent_ptr != kDefaultTerrainParentAddress ||
        empty_moving_driver->pass_count != 0) return stage_failure(__FILE__, __LINE__);
    driver_input.default_parent_reference = {};
    const std::array<TerrainCollisionObject, 1> moving_driver_object{{
        {kPrimaryTerrainGridObjectAddress, {0x00010000U,0,0,0}, empty_driver_grid, std::nullopt}}};
    const auto moving_driver = drive_terrain_collision(driver_input, moving_driver_object);
    if (!moving_driver || moving_driver->x != 0x00120000U || moving_driver->dx != 0x00020000U ||
        moving_driver->parent_ptr != kDefaultTerrainParentAddress) return stage_failure(__FILE__, __LINE__);
    driver_input.field_435f = 0xff;
    if (drive_terrain_collision(driver_input, driver_objects)) return stage_failure(__FILE__, __LINE__);
    const auto retry = initialize_terrain_retry();
    if (retry.previous_object != 0 || retry.previous_dx != 0x80000000U ||
        retry.previous_dy != 0x80000000U || retry.first_pass != 0xff) return stage_failure(__FILE__, __LINE__);
    const auto post_loop = terrain_post_loop(0xffffffffU, 10, 2, 5, 0x3c, 0x8040);
    const auto post_loop_plain = terrain_post_loop(1, 2, 1, 2, 0x38, 0x10);
    if (post_loop.x != 0xffffffffU || post_loop.y != 10 || post_loop.delta_x != 3 ||
        post_loop.delta_y != 0xfffffffbU || post_loop.flags != 0x8240 ||
        post_loop_plain.delta_x != 0 || post_loop_plain.delta_y != 0 || post_loop_plain.flags != 0x10) return stage_failure(__FILE__, __LINE__);
    const auto retry_same = decide_terrain_retry(1, 2, 1, 2, 42, 0, 0xffff0000U, 0x10, 0xff);
    const auto retry_existing = decide_terrain_retry(1, 2, 1, 2, 42, 7, 0, 0x10, 0);
    const auto retry_changed = decide_terrain_retry(1, 3, 1, 2, 42, 7, 0, 0x10, 0xff);
    const auto retry_blocked_x = decide_terrain_retry(0, 2, 1, 2, 42, 7, 0xffff0000U, 0x10, 0xff);
    const auto retry_blocked_y = decide_terrain_retry(0, 2, 1, 2, 42, 7, 0x0000ffffU, 0x10, 0xff);
    if (retry_same.previous_object != 42 || retry_same.flags != 0x10 || retry_same.first_pass != 0xff || retry_same.stop_at_bounds ||
        retry_existing.previous_object != 7 || retry_changed.previous_object != 0 || retry_changed.flags != 0x12 ||
        retry_changed.first_pass != 0 || retry_changed.stop_at_bounds || !retry_blocked_x.stop_at_bounds || !retry_blocked_y.stop_at_bounds) return stage_failure(__FILE__, __LINE__);
    const auto adjusted_positive = adjust_player_collision_start(0xffff, 0, {0x00030000U, 7, 0x18});
    const auto adjusted_negative = adjust_player_collision_start(0xffff, 0, {0xfffd0000U, 7, 0x08});
    const auto blocked_adjustment = adjust_player_collision_start(0xffff, 0x80, {0x00030000U, 7, 0x18});
    const auto no_reverse = adjust_player_collision_start(0x8000, 0, {0x1234, 7, 0x10});
    const auto extreme_adjustment = adjust_player_collision_start(0x8000, 0, {0x80000000U, 7, 0x08});
    if (adjusted_positive.field_30 != 0xfffa8000U || adjusted_positive.field_34 != 0x60000U || adjusted_positive.flags_13 != 0 ||
        adjusted_negative.field_30 != 0x58000U || blocked_adjustment.field_30 != 0x30000U || blocked_adjustment.flags_13 != 0x18 ||
        no_reverse.field_30 != 0x1234 || no_reverse.field_34 != 0x60000U || no_reverse.flags_13 != 0 ||
        extreme_adjustment.field_30 != 0xbffc0000U || adjust_player_collision_start(0x7fff, 0, {1, 2, 0x18}).field_34 != 2) return stage_failure(__FILE__, __LINE__);
    const auto entry = prepare_player_collision_entry(0x7fff, 0, {0x30000U, 7, 0x18});
    if (entry.adjusted.field_30 != 0x30000U || entry.adjusted.field_34 != 7 || entry.adjusted.flags_13 != 0x18 ||
        entry.prepared.delta_x != 0 || entry.prepared.flags_13 != 0 || entry.prepared.field_435a != 0xff ||
        entry.prepared.field_435b != 0 || entry.prepared.field_4356 != 0) return stage_failure(__FILE__, __LINE__);
    const auto prep_right = prepare_player_collision(0x00030000U, 0x28);
    const auto prep_left = prepare_player_collision(0xfffd0000U, 0x10);
    const auto prep_allowed = prepare_player_collision(0xfffd0000U, 0x08);
    if (prep_right.delta_x != 0 || prep_right.flags_13 != 0x20 || prep_right.field_435a != 0 ||
        prep_right.field_435b != 0 || prep_right.field_4356 != 0 || prep_left.delta_x != 0 ||
        prep_left.flags_13 != 0 || prep_left.field_435a != 0xff ||
        prep_allowed.delta_x != 0xfffd0000U || prep_allowed.flags_13 != 0) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t,0x48> ground_masks{};
    put32(ground_masks,0x2c,0x7fe);
    const auto ground_free=prepare_grounded_collision(0x80000000U,0,0x30000,0,0,ground_masks,std::nullopt);
    const auto ground_slope=prepare_grounded_collision(0xffffffffU,0x2c,0x30000,0,0,ground_masks,GroundedProjection{0x1234,0x5678});
    const auto ground_block=prepare_grounded_collision(0xffffffffU,0x2c,0x30000,0x28,0x10,ground_masks,GroundedProjection{0x1234,0x5678});
    const auto ground_skip=prepare_grounded_collision(0xffffffffU,0xffff,0x30000,0,0x20,{},GroundedProjection{0,0xffff0000U});
    if (!ground_free || ground_free->delta_x!=0x30000 || ground_free->delta_y!=0 || ground_free->field_435b!=0xff ||
        !ground_slope || ground_slope->delta_x!=0x5678 || ground_slope->delta_y!=0xffffedccU || ground_slope->field_4356!=0x7fe ||
        !ground_block || ground_block->delta_x!=0 || ground_block->delta_y!=0 || ground_block->flags_13!=0x20 ||
        ground_block->field_435a!=0 || ground_block->field_4356!=0xfffffffeU || !ground_skip || ground_skip->field_4356!=0 ||
        prepare_grounded_collision(0xffffffffU,0x2c,0,0,0,ground_masks,std::nullopt) ||
        prepare_grounded_collision(0xffffffffU,0x47,0,0,0,ground_masks,GroundedProjection{})) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 9> crc_input{'1','2','3','4','5','6','7','8','9'};
    if (crc32(crc_input) != 0xCBF43926U || crc32({}) != 0) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 12> descriptor = {0,0x21,0xcd,0xf0, 0,0x27,0xd6,0x98, 0,0xf0, 0,0x12};
    const auto map = parse_stage_map(descriptor, 0, 0x200000);
    if (!map || map->p2_offset != 0x11cdf0 || map->columns != 240 || map->rows != 18 || map->auxiliary_address != 0x27d698) return stage_failure(__FILE__, __LINE__);
    if (parse_stage_map(descriptor, 1, 0x200000) || parse_stage_map(descriptor, 0, 0x11cdf0)) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 14> palette = {0,0x10,0x04,0x02,0,0, 0,0xff,0x04,0x02,0,0, 0xff,0xff};
    const auto entries = parse_stage_palettes(palette, 0);
    if (!entries || entries->size() != 2 || (*entries)[1].slot != 0xff || parse_stage_palettes(std::span(palette).first(12), 0)) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 18> pose_bytes{4,0x40,0,0,0,0x10,0,0x40, 4,0x40,0,0,0,0x10,0x4d,0xb8, 0,5};
    const auto pose = read_player_pose_record(pose_bytes, 0);
    PlayerAnimationTrack track{0xffffffffU, 2, 3, 4, 5};
    initialize_player_animation(track, 0x2ef200, 0x0100);
    const auto movement = make_player_movement_setup();
    const auto jump_setup = make_player_jump_setup();
    if (jump_setup.field_34 != 0x000a9000U || jump_setup.continuation != 0x00093feaU) return stage_failure(__FILE__, __LINE__);
    if (movement.animation_speed != 0x0280 || movement.field_8e != 1 || movement.field_7e != 0x3f) return stage_failure(__FILE__, __LINE__);
    const auto tick = tick_player_movement({0xff, 0x8001});
    if (tick.field_84 != 0xff || tick.field_7e != 0xc000) return stage_failure(__FILE__, __LINE__);
    if (player_jump_vertical_tick(0x000a9000U) != 0x00098b80U ||
        player_jump_vertical_tick(0xffea0000U) != 0xffea0000U ||
        player_jump_horizontal_tick(0, 4) != 0xffff0000U ||
        player_jump_horizontal_tick(0, 8) != 0x00010000U ||
        player_jump_horizontal_tick(0, 12) != 0x00010000U ||
        player_jump_horizontal_tick(0xffffffffU, 0) != 0xffffffffU) return stage_failure(__FILE__, __LINE__);
    if (player_jump_phase_flag(0xffff0000U) != 0xff || player_jump_phase_flag(0xfffeffffU) != 0 ||
        player_jump_phase_flag(0x7fffffffU) != 0xff || player_jump_phase_flag(0x80000000U) != 0) return stage_failure(__FILE__, __LINE__);
    if (player_jump_collision_field(0xffffffffU, 123, 2) != 123 ||
        player_jump_collision_field(0x10000U, 123, 2) != 0 ||
        player_jump_collision_field(0x10000U, 123, 0) != 0x10000U) return stage_failure(__FILE__, __LINE__);
    const auto jump_begin = begin_player_jump_motion(0x2e800U, 0xa9000U, 8);
    const auto jump_end = finish_player_jump_motion(jump_begin.field_34, jump_begin.field_34, 0);
    if (jump_begin.field_30 != 0x32e00U || jump_begin.field_34 != 0x98b80U ||
        jump_end.field_34 != 0x98b80U || jump_end.field_76 != 0xff) return stage_failure(__FILE__, __LINE__);
    const auto filtered_input = filter_player_input({0x004f0000U, 2, 0, 0, 0, 0, 0, 0, 0, 0xff});
    if (filtered_input.value != 0x0fU || filtered_input.flags_14 != 0x30 ||
        filtered_input.flags_98 != 8 || filtered_input.latched_99 != 0x0f) return stage_failure(__FILE__, __LINE__);
    const auto gated_input = filter_player_input({0x00080000U, 0, 0, 0, 0x80, 1, 0xff, 1, 0x40, 0});
    if (gated_input.value != 0 || gated_input.flags_14 != 0xcf || gated_input.flags_98 != 9 ||
        gated_input.latched_99 != 0x40) return stage_failure(__FILE__, __LINE__);
    const auto unlocked_input = filter_player_input({0x00100000U, 0, 0, 0, 0x80, 0, 0, 0, 0, 0xff});
    if (unlocked_input.value != 0x10 || unlocked_input.latched_99 != 0x10) return stage_failure(__FILE__, __LINE__);
    if (player_running_velocity(0, 0) != 0x00030000U || player_running_velocity(2, 0) != 0x00020000U ||
        player_running_velocity(0, 1) != 0xfffd0000U || player_running_velocity(2, 1) != 0xfffe0000U) return stage_failure(__FILE__, __LINE__);
    if (clamp_player_collision_delta(0x00030000U) != 0x00030000U ||
        clamp_player_collision_delta(0x01000000U) != 0x00ffffffU ||
        clamp_player_collision_delta(0xfeffffffU) != 0xff000000U ||
        clamp_player_collision_delta(0xff000001U) != 0xff000001U) return stage_failure(__FILE__, __LINE__);
    const auto secondary = offset_player_secondary({0,0xffff,0x1234,0x5678}, 1, 2, 3);
    if (secondary.field_3c != 0xffff || secondary.field_40 != 0xfffd ||
        secondary.field_44 != 0x1233 || secondary.field_48 != 0x5676) return stage_failure(__FILE__, __LINE__);
    const auto frame_position = player_frame_position(0, 0, 0x43, -1, -10, 3, 0);
    if (frame_position.x != 1 || frame_position.y != 19) return stage_failure(__FILE__, __LINE__);
    const auto carry_position = player_frame_position(0, 0, 0, 0, 0, 0, 3);
    if (carry_position.x != 0xffff || carry_position.y != 0xffff) return stage_failure(__FILE__, __LINE__);
    const auto rebased = rebase_motion({10,20,3,4}, MotionReference{100,200,90,180}, std::nullopt, false);
    if (rebased.x != 100 || rebased.y != 200 || rebased.delta_x != 13 || rebased.delta_y != 24) return stage_failure(__FILE__, __LINE__);
    const auto same = rebase_motion({0xffffffffU,2,3,4}, std::nullopt, std::nullopt, true);
    if (same.x != 0xffffffffU || same.y != 2 || same.delta_x != 3 || same.delta_y != 4) return stage_failure(__FILE__, __LINE__);
    const auto relative = rebase_motion({5,6,1,2}, std::nullopt, MotionReference{20,30,10,15}, false);
    if (relative.x != 0xfffffffbU || relative.y != 0xfffffff7U ||
        relative.delta_x != 0xfffffff7U || relative.delta_y != 0xfffffff3U) return stage_failure(__FILE__, __LINE__);
    const MotionBounds bounds{10, 2, 10, 10, 1, 0, 0};
    const auto right = bound_motion(0x00138000U, 0x00040000U, {0x00020000U,0,0}, bounds);
    if (right.delta_x != 0x00007fffU || right.flags != 0xff000000U) return stage_failure(__FILE__, __LINE__);
    const auto left = bound_motion(0x000a8000U, 0x00040000U, {0xffff0000U,0,0}, bounds);
    if (left.delta_x != 0xffff8000U || left.flags != 0x00ff0000U) return stage_failure(__FILE__, __LINE__);
    const auto bottom = bound_motion(0x000b0000U, 0x000b8000U, {0,0x00020000U,0}, bounds);
    if (bottom.delta_y != 0x00007fffU || bottom.flags != 0x0000ff00U) return stage_failure(__FILE__, __LINE__);
    const auto top = bound_motion(0x000b0000U, 0x00028000U, {0,0xffff0000U,0}, bounds);
    if (top.delta_y != 0xffff8000U || top.flags != 0x000000ffU) return stage_failure(__FILE__, __LINE__);
    const auto collision_status = apply_player_collision_status({0,0,0}, 0x9f);
    if (collision_status.flags_13 != 0xc0 || collision_status.flags_14 != 0x87 || collision_status.field_58 != 0x0f) return stage_failure(__FILE__, __LINE__);
    const auto clear_shape = filter_terrain_shape(0x18, 0x30000, 0xffff4000U, 2);
    const auto keep_shape = filter_terrain_shape(0x18, 0x10000, 0xffff4000U, 2);
    const auto wrap_shape = filter_terrain_shape(4, 0x7fffffffU, 0x20000000U, 0);
    if (!clear_shape || clear_shape->shape != 0 || clear_shape->flags != 0x102 ||
        !keep_shape || keep_shape->shape != 0x18 || keep_shape->flags != 2 ||
        !wrap_shape || wrap_shape->shape != 4 || filter_terrain_shape(0x45, 0, 0, 0)) return stage_failure(__FILE__, __LINE__);
    const auto surface = contact_terrain_x_at_surface(0x00768d9bU, 0x005da367U, 0x0002e800U, 0x0000ba00U, 0x0c, 0);
    const auto moving_contact = contact_terrain_x_same_cell(0x00758d9bU,0x005da367U,0x0002e800U,0x0000ba00U,0x0c,0x0100);
    const auto slope_short = advance_shaped_terrain_x_short_same_cell(0x0001ffffU,0x00053a00U,0x0000e801U,0x0c);
    const auto slope_away = advance_shaped_terrain_y_away_same_cell(0x0001ffffU,0x00048000U,0x0000ba00U,0x0c);
    const auto retained_projection = project_terrain_velocity(0x0c,0x0000e801U,0,8,2,0,false);
    const auto retained_contact = solve_terrain_x_step(0,0x48000,0x2e800,0,0x0c,8,2,0);
    if (!moving_contact || moving_contact->position != 0x00768d9bU || moving_contact->remaining != 0x0001e800U ||
        moving_contact->shape != 0x0c || moving_contact->flags != 0x0100 ||
        !slope_short || slope_short->position != 0x0002e800 || slope_short->remaining != 0 ||
        !slope_away || slope_away->position != 0x00053a00 || slope_away->remaining != 0 ||
        !retained_projection || !retained_contact || retained_contact->x!=0x1ffff || retained_contact->shape!=0x0c ||
        retained_contact->dx!=retained_projection->dx || retained_contact->dy!=retained_projection->dy ||
        retained_contact->flags!=retained_projection->flags ||
        contact_terrain_x_same_cell(0x00758d9bU,0x005da367U,0xfffd1800U,0x0000ba00U,0x0c,0x0100)) return stage_failure(__FILE__, __LINE__);
    const auto y_surface = contact_terrain_y_at_surface(0x01500ccfU, 0x00400333U, 0, 1, 4, 0x0142);
    if (!surface || surface->shape != 0 || surface->flags != 0x100 ||
        !y_surface || y_surface->shape != 0 || y_surface->flags != 0x0142 ||
        contact_terrain_y_at_surface(0x01500ccfU, 0x00400333U, 0, 0xffffffffU, 4, 0x0142) ||
        contact_terrain_y_at_surface(0, 0, 0, 0, 4, 0) ||
        contact_terrain_x_at_surface(0x00768d9bU, 0x005da367U, 0xfffd1800U, 0x0000ba00U, 0x0c, 0) ||
        contact_terrain_x_at_surface(0, 0, 0, 0, 4, 0)) return stage_failure(__FILE__, __LINE__);
    const auto positive_step = split_terrain_step(0x00090000U);
    const auto negative_step = split_terrain_step(0xfff70000U);
    const auto minimum_step = split_terrain_step(0x80000000U);
    if (positive_step.step != 0x80000 || positive_step.remainder != 0x10000 ||
        negative_step.step != 0xfff80000U || negative_step.remainder != 0xffff0000U ||
        minimum_step.step != 0xfff80000U || minimum_step.remainder != 0x80080000U ||
        split_terrain_step(0x80000).remainder != 0 || split_terrain_step(0xfff80000U).remainder != 0) return stage_failure(__FILE__, __LINE__);
    const auto open_forward = advance_open_terrain_x(0x12340000U, 0x00010000U, 0);
    const auto open_back = advance_open_terrain_x(0x12340000U, 0xffff0000U, 0);
    if (!open_forward || open_forward->position != 0x12350000U || open_forward->remaining != 0 || open_forward->negative_direction != 0 ||
        !open_back || open_back->position != 0x12330000U || open_back->negative_direction != 0xff ||
        advance_open_terrain_x(0x00070000U, 0x00010000U, 0) ||
        advance_open_terrain_x(0x00000000U, 0xffffffffU, 0) || advance_open_terrain_x(0x12340000U, 1, 4)) return stage_failure(__FILE__, __LINE__);
    const auto shaped_no_hit = advance_shaped_terrain_x_same_cell(0x00740000U, 0x005e0000U, 0x00030000U, 4);
    const auto shaped_away = advance_shaped_terrain_x_same_cell(0x00768d9bU, 0x005da367U, 0xfffd1800U, 0x0c);
    if (!shaped_no_hit || shaped_no_hit->position != 0x00770000U || shaped_no_hit->remaining != 0 ||
        shaped_no_hit->negative_direction != 0 || !shaped_away || shaped_away->position != 0x0073a59bU ||
        shaped_away->remaining != 0 || shaped_away->negative_direction != 0xff ||
        advance_shaped_terrain_x_same_cell(0x00768d9bU, 0x005da367U, 0x0002e800U, 0x0c) ||
        advance_shaped_terrain_x_same_cell(0x00770000U, 0x005e0000U, 0x00010000U, 4) ||
        advance_shaped_terrain_x_same_cell(0x00740000U, 0x005e0000U, 0, 4)) return stage_failure(__FILE__, __LINE__);
    const auto slope_contact = contact_terrain_y_same_cell(0x00a3159bU, 0x005ff49aU, 0, 0xffff4600U, 0x18, 0);
    const auto upward_slope_contact = contact_terrain_y_same_cell(0x0073a59bU, 0x005da367U, 0, 0xffff4600U, 0x0c, 0);
    if (!slope_contact || slope_contact->position != 0x005f3a9aU || slope_contact->remaining != 0 ||
        slope_contact->shape != 0 || slope_contact->flags != 0x100 || slope_contact->negative_direction != 0xff ||
        !upward_slope_contact || upward_slope_contact->position != 0x005ce967U ||
        upward_slope_contact->remaining != 0 || upward_slope_contact->shape != 0 ||
        upward_slope_contact->flags != 0x100 || upward_slope_contact->negative_direction != 0xff ||
        contact_terrain_y_same_cell(0x00a3159bU, 0x005ff49aU, 0, 0x0000ba00U, 0x18, 0) ||
        contact_terrain_y_same_cell(0x00a3159bU, 0x005ff49aU, 0, 0xffff4600U, 0x28, 0)) return stage_failure(__FILE__, __LINE__);
    const auto solved_x = solve_terrain_x_bounded(0x00768d9bU, 0x005da367U, 0x2e800U, 0xba00U, 0x0c, 0);
    const auto solved_y = solve_terrain_y_bounded(0x00a3159bU, 0x005ff49aU, 0, 0xffff4600U, 0x18, 0);
    if (!solved_x || solved_x->position != 0x00768d9bU || solved_x->remaining != 0x2e800U ||
        solved_x->result != 0xffffffffU || solved_x->flags != 0x100 || !solved_y ||
        solved_y->position != 0x005f3a9aU || solved_y->remaining != 0 || solved_y->result != 0xffffffffU || solved_y->shape != 0x18 ||
        solve_terrain_x_bounded(0x70000, 0, 0x10000, 0, 0, 0)) return stage_failure(__FILE__, __LINE__);
    const auto across = advance_terrain_x_across_empty(0x00852d9bU, 0x30000U, 0, 0, 0, 0);
    const auto across_no_hit = advance_terrain_x_across_cell(0x00a5fd9bU, 0x005e809aU, 0x0002e800U, 0xffff4600U, 0x18, 0x0008001cU, 0, 0);
    const auto across_behind = advance_terrain_x_across_cell(0x00768d9bU, 0x005e5d67U, 0x0002e800U, 0, 0, 0x00080010U, 0x0100, 0);
    const auto across_filtered = advance_terrain_x_across_cell(0x014d0d9bU, 0x00400000U, 0x0002ff34U, 0x00000334U, 0, 0x00080004U, 0x0042, 0);
    const auto short_y = advance_shaped_terrain_y_same_cell(0x011e55c6U, 0x0046af2aU, 0xffff62bcU, 0x24);
    if (!across || across->position != 0x00882d9bU || across->remaining != 0 || across->result != 0 ||
        !across_no_hit || across_no_hit->position != 0x00a8e59bU || across_no_hit->result != 0x80000000U ||
        across_no_hit->shape != 0x1c || !across_behind || across_behind->position != 0x0079759bU ||
        across_behind->result != 1 || across_behind->shape != 0x10 || across_behind->flags != 0x0100 ||
        !across_filtered || across_filtered->position != 0x01500ccfU || across_filtered->result != 0xffffffffU ||
        across_filtered->shape != 0 || across_filtered->flags != 0x0142 ||
        !short_y || short_y->position != 0x004611e6U || short_y->remaining != 0 || short_y->negative_direction != 0xff ||
        advance_shaped_terrain_y_same_cell(0x00a3159bU, 0x005ff49aU, 0xffff4600U, 0x18) ||
        advance_terrain_x_across_cell(0x014d0d9bU, 0x00400000U, 0x00030000U, 0, 0, 0x00080004U, 0, 0) ||
        advance_terrain_x_across_empty(0x00852d9bU, 0x30000U, 0, 0, 0, 1) ||
        advance_terrain_x_across_empty(0x00852d9bU, 0x30000U, 0, 4, 0, 0) ||
        advance_terrain_x_across_empty(0x00812d9bU, 0x10000U, 0, 0, 0, 0)) return stage_failure(__FILE__, __LINE__);
    if (terrain_grid_offset(0, 0) != 0x00c5 || terrain_grid_offset(0, 0x01f8) != 0x0086 ||
        terrain_grid_offset(0x01f8, 0) != 0x1085 || terrain_grid_offset(0xffff, 0xffff) != 0x1046) return stage_failure(__FILE__, __LINE__);
    const auto ordinary_cell = decode_terrain_cell(0xc3, 6, 0, 0, 0x0200);
    const std::array<std::uint8_t, 8> group_table{0,1,2,3,4,5,8,7};
    if (resolve_terrain_group(0xc3, std::nullopt) != 6 ||
        resolve_terrain_group(0xc3, std::span<const std::uint8_t>(group_table)) != 8 ||
        resolve_terrain_group(0xc3, std::span<const std::uint8_t>(group_table).first(7))) return stage_failure(__FILE__, __LINE__);
    const auto special_cell = decode_terrain_cell(0xd3, 6, 0, 0, 0x0200);
    const auto allowed_cell = decode_terrain_cell(0xd3, 6, 0, 1, 0);
    const auto suppressed_cell = decode_terrain_cell(0x33, 1, 1, 0, 0x0200);
    if (ordinary_cell.value != 0x0006000c || ordinary_cell.flags != 0x0200 || ordinary_cell.special != 0 ||
        special_cell.value != 0x00060000 || special_cell.flags != 0x0208 || special_cell.special != 0xff ||
        allowed_cell.value != 0x0006000c || allowed_cell.flags != 8 || allowed_cell.special != 0xff ||
        suppressed_cell.value != 0x00010000 || suppressed_cell.flags != 0x0200 || suppressed_cell.special != 0) return stage_failure(__FILE__, __LINE__);
    if (terrain_horizontal_shape(4, 0, 0) != 0xffffffffU ||
        terrain_horizontal_shape(4, 0, 0x20000) != 0x80000000U ||
        terrain_horizontal_shape(8, 0, 0x1ffff) != 0x80000000U ||
        terrain_horizontal_shape(8, 0, 0x20000) != 0xffffffffU ||
        terrain_horizontal_shape(0x14, 0x12345, 0x12345) != 0xffffffffU ||
        terrain_horizontal_shape(0x18, 0, 0x60000) != 0x7ffffU ||
        terrain_horizontal_shape(0x24, 0, 0x20000) != 0x80000000U ||
        terrain_horizontal_shape(0x25, 0, 0) || terrain_horizontal_shape(0x28, 0, 0) != 0x7ffffU || terrain_horizontal_shape(0x3c, 0, 0)) return stage_failure(__FILE__, __LINE__);
    if (terrain_vertical_shape(4, 0x40000, 0x20000) != 0xffff0000U ||
        terrain_vertical_shape(8, 0, 0) != 0x20000U ||
        terrain_vertical_shape(0x14, 0x10000, 0x20000) != 0xffff0000U ||
        terrain_vertical_shape(0x18, 0, 0) != 0x7ffffU ||
        terrain_vertical_shape(0x24, 0, 0) != 0x1ffffU ||
        terrain_vertical_shape(0x28, 0x7ffff, 0) != 0 ||
        terrain_vertical_shape(0x2c, 0, 0x003ffc9aU) != 0x00000365U ||
        terrain_vertical_shape(0x30, 0, 0x00010000U) != 0xfffeffffU ||
        terrain_vertical_shape(0x34, 0, 0) != 0xffffffffU ||
        terrain_vertical_shape(0x29, 0, 0) || terrain_vertical_shape(0x38, 0, 0)) return stage_failure(__FILE__, __LINE__);
    const auto proj_slope_up = project_terrain_velocity(0x04, 0x00000d9cU, 0, 0, 8, 0, false);
    const auto proj_slope_down = project_terrain_velocity(0x24, 0, 0xfffcbf2aU, 0, 8, 0, true);
    const auto proj_clamped_left = project_terrain_velocity(0x10, 0, 0xffff4600U, 0, 8, 0x00ff0000U, true);
    const auto proj_diag_up = project_terrain_velocity(0x14, 0x00020000U, 0, 0, 8, 0, false);
    const auto proj_diag_down = project_terrain_velocity(0x28, 0, 0xfffe0000U, 0, 8, 0, true);
    const auto proj_floor = project_terrain_velocity(0x2c, 0x100U, 0xffff4600U, 0, 8, 0, true);
    const auto proj_ceiling = project_terrain_velocity(0x34, 0x100U, 0x00010000U, 0, 8, 0, true);
    const auto proj_wall_pos = project_terrain_velocity(0x3c, 0x00010000U, 0x200U, 0, 8, 0, false);
    const auto proj_wall_neg = project_terrain_velocity(0x40, 0xffff0000U, 0x200U, 0, 8, 0, false);
    const auto proj_3c_vert_pos = project_terrain_velocity(0x3c, 0x100U, 0x00010000U, 0, 8, 0, true);
    const auto proj_3c_vert_neg = project_terrain_velocity(0x3c, 0x100U, 0xffff0000U, 0, 8, 0, true);
    const auto proj_both_clamped = project_terrain_velocity(0x04, 0x100U, 0x100U, 0, 8, 0xffff0000U, false);
    if (!proj_slope_up || proj_slope_up->dx != 0x00000cd0U || proj_slope_up->dy != 0x00000334U || proj_slope_up->flags != 0x0040 ||
        !proj_slope_down || proj_slope_down->dx != 0x0000c3fcU || proj_slope_down->dy != 0xffffcf01U || proj_slope_down->flags != 0x0040 ||
        !proj_clamped_left || proj_clamped_left->dx != 0 || proj_clamped_left->dy != 0 || proj_clamped_left->flags != 0x0040 ||
        !proj_diag_up || proj_diag_up->dx != 0x00010000U || proj_diag_up->dy != 0x00010000U || proj_diag_up->flags != 0x0040 ||
        !proj_diag_down || proj_diag_down->dx != 0x00010000U || proj_diag_down->dy != 0xffff0000U || proj_diag_down->flags != 0x0040 ||
        !proj_floor || proj_floor->dx != 0x100U || proj_floor->dy != 0 || proj_floor->flags != 0x0040 || proj_floor->bound_flags != 0xffU ||
        !proj_ceiling || proj_ceiling->dx != 0x100U || proj_ceiling->dy != 0 || proj_ceiling->flags != 0x0010 || proj_ceiling->bound_flags != 0xff00U ||
        !proj_wall_pos || proj_wall_pos->dx != 0 || proj_wall_pos->dy != 0x200U || proj_wall_pos->flags != 0x0004 || proj_wall_pos->bound_flags != 0xff000000U ||
        !proj_wall_neg || proj_wall_neg->dx != 0 || proj_wall_neg->dy != 0x200U || proj_wall_neg->flags != 0x0004 || proj_wall_neg->bound_flags != 0x00ff0000U ||
        !proj_3c_vert_pos || proj_3c_vert_pos->dy != 0 || proj_3c_vert_pos->flags != 0x0010 || proj_3c_vert_pos->bound_flags != 0xff00U ||
        !proj_3c_vert_neg || proj_3c_vert_neg->dy != 0 || proj_3c_vert_neg->flags != 0x0040 || proj_3c_vert_neg->bound_flags != 0xffU ||
        !proj_both_clamped || proj_both_clamped->dx != 0 || proj_both_clamped->dy != 0 ||
        project_terrain_velocity(0x05, 1, 1, 0, 0, 0) || project_terrain_velocity(0x48, 1, 1, 0, 0, 0)) return stage_failure(__FILE__, __LINE__);
    const auto across_x_backup = advance_terrain_x_across_cell(0x014d0d9bU, 0x00400000U, 0x00030000U, 0, 0, 0x00080004U, 0, 0, 0, 0, 0x0040, true);
    const auto across_y_floor = advance_terrain_y_across_cell(0x01200d9bU, 0x0040b69aU, 0, 0xffff4600U, 0, 0x0008002cU, 0, 0, 0, 0x0040, true);
    const auto across_y_slope = advance_terrain_y_across_cell(0x017b11d3U, 0x00517fb2U, 0, 0xfff932c4U, 0, 0x00080008U, 0, 0, 0, 0, false);
    const auto across_y_clamped = advance_terrain_y_across_cell(0x001c0000U, 0x004a60b0U, 0, 0xfff7d147U, 0, 0x00080010U, 0, 0x00ff0000U, 0, 0, false);
    const auto step_y_retained_surface = solve_terrain_y_step(0x001c0000U, 0x00470001U, 0, 0xffff4600U, 0x10, 0, 8, 0x00ff0000U);
    const auto step_y_retained_contact = solve_terrain_y_step(0x00fab513U, 0x004eaf2aU, 0, 0xfff762bcU, 0x24, 0, 8, 0);
    if (!across_x_backup || across_x_backup->x != 0x014fffffU || across_x_backup->dx != 0x00000cd0U ||
        across_x_backup->dy != 0x00000334U || across_x_backup->result != 0xffffffffU || across_x_backup->flags != 0x0040 ||
        !across_y_floor || across_y_floor->y != 0x00400000U || across_y_floor->dx != 0 || across_y_floor->dy != 0 ||
        across_y_floor->result != 0xffffffffU || across_y_floor->flags != 0x0040 ||
        !across_y_slope || across_y_slope->y != 0x004ac475U || across_y_slope->dx != 0xfffffbc0U ||
        across_y_slope->dy != 0xfffffef0U || across_y_slope->result != 0xffffffffU || across_y_slope->flags != 0x0040 ||
        !across_y_clamped || across_y_clamped->y != 0x00470001U || across_y_clamped->dx != 0 || across_y_clamped->dy != 0 ||
        across_y_clamped->result != 0xffffffffU || across_y_clamped->flags != 0x0040 ||
        !step_y_retained_surface || step_y_retained_surface->y != 0x00470001U || step_y_retained_surface->dy != 0 ||
        step_y_retained_surface->result != 0xffffffffU || step_y_retained_surface->flags != 0x0040 ||
        !step_y_retained_contact || step_y_retained_contact->y != 0x004952bcU || step_y_retained_contact->dx != 0x0000c3fcU ||
        step_y_retained_contact->dy != 0xffffcf01U || step_y_retained_contact->result != 0xffffffffU || step_y_retained_contact->flags != 0x0040 ||
        advance_terrain_x_across_cell(0x014d0d9bU, 0x00400000U, 0x00030000U, 0, 0, 0x00080004U, 0, 0, 0, 0, 0, false) ||
        advance_terrain_y_across_cell(0x01200d9bU, 0x0040b69aU, 0, 0xffff4600U, 0, 0x0008002cU, 0, 0, 0, 0, false)) return stage_failure(__FILE__, __LINE__);
    if (terrain_collision_accumulator(10, 1, 3, 0) != 7 ||
        terrain_collision_accumulator(10, 1, 0xfffffffdU, 1) != 0xfffffffdU ||
        terrain_collision_accumulator(10, 0, 3, 0) != 0xfffffffdU ||
        terrain_collision_accumulator(0xfffffff6U, 3, 1, 0) != 0xfffffff9U ||
        terrain_collision_accumulator(0xfffffff6U, 0xfffffffdU, 0, 0) != 3 ||
        terrain_collision_accumulator(0xfffffff6U, 0x80000000U, 1, 1) != 0x80000000U) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 18> movement_bytes{0x38,0x72,0,0x11, 0x34,0x75,0x02,0,
                                                       0x04,0x40,0,0,0,0x10,0x06,0xa8, 0,2};
    const auto movement_record = read_player_movement_record(movement_bytes, 0);
    if (!movement_record || movement_record->field_72 != 0x11 || movement_record->field_75 != 2 ||
        movement_record->attributes != 0x40 || movement_record->x_offset != 0 || movement_record->y_offset != 0 ||
        movement_record->sprite_p2_offset != 0x6a8 || movement_record->timing_word != 2 ||
        read_player_movement_record(std::span(movement_bytes).first(17), 0)) return stage_failure(__FILE__, __LINE__);
    auto movement_padding = movement_bytes;
    movement_padding[7] = 0xff; // The original byte-write command ignores this byte.
    if (!read_player_movement_record(movement_padding, 0)) return stage_failure(__FILE__, __LINE__);
    movement_padding[9] = 0x41; movement_padding[10] = 0xff; movement_padding[11] = 1;
    const auto variant = read_player_movement_record(movement_padding, 0);
    if (!variant || variant->attributes != 0x41 || variant->x_offset != -1 || variant->y_offset != 1) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 72> movement_sequence{};
    for (std::size_t i = 0; i < 4; ++i)
        std::copy(movement_bytes.begin(), movement_bytes.end(), movement_sequence.begin() + i * 18);
    PlayerMovementCursor movement_cursor{};
    const auto first_movement = advance_player_movement(movement_sequence, movement_cursor, 0x0280);
    if (!first_movement || first_movement->record_offset != 0 || movement_cursor.record_offset != 18 ||
        movement_cursor.accumulator != 0x80) return stage_failure(__FILE__, __LINE__);
    const auto second_movement = advance_player_movement(movement_sequence, movement_cursor, 0x0280);
    if (!second_movement || second_movement->record_offset != 18 || movement_cursor.record_offset != 36 ||
        movement_cursor.accumulator != 0x100) return stage_failure(__FILE__, __LINE__);
    auto unsupported_movement = movement_sequence;
    unsupported_movement[18] = 0x28;
    PlayerMovementCursor stopped_cursor{};
    if (advance_player_movement(unsupported_movement, stopped_cursor, 0x0200) ||
        stopped_cursor.record_offset != 0 || stopped_cursor.accumulator != 0) return stage_failure(__FILE__, __LINE__);
    std::vector<std::uint8_t> loop_rom(0x10002a);
    std::copy(movement_bytes.begin(), movement_bytes.end(), loop_rom.begin() + 0x100000);
    std::copy(movement_bytes.begin(), movement_bytes.end(), loop_rom.begin() + 0x100012);
    loop_rom[0x100024] = 0x08;
    loop_rom[0x100027] = 0x20;
    PlayerMovementCursor loop_cursor{0x100000, 0};
    if (!advance_player_movement(loop_rom, loop_cursor, 0x0200) || loop_cursor.record_offset != 0x100012 ||
        !advance_player_movement(loop_rom, loop_cursor, 0x0200) || loop_cursor.record_offset != 0x100024) return stage_failure(__FILE__, __LINE__);
    const auto looped = advance_player_movement(loop_rom, loop_cursor, 0x0200);
    if (!looped || looped->record_offset != 0x100000 || loop_cursor.record_offset != 0x100012) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 20> indexed_bytes{0x10,0x75,0,0x10,
        4,0x43,0,0xf6,0,0x10,0x0b,0xa2, 4,0x43,1,0,0,0x10,0x0b,0xb2};
    const auto indexed = select_player_secondary_frame(indexed_bytes, 0, 1);
    const auto clamped = select_player_secondary_frame(indexed_bytes, 0, 0xff);
    if (!indexed || !clamped || indexed->entry_offset != 12 || indexed->next_offset != 20 ||
        indexed->sprite_p2_offset != 0xbb2 || indexed->attributes != 0x43 || indexed->x_offset != 1 ||
        clamped->entry_offset != 12 || select_player_secondary_frame(std::span(indexed_bytes).first(19), 0, 0)) return stage_failure(__FILE__, __LINE__);
    if (track.script_address != 0x2ef200 || track.accumulator != 0 || track.speed != 0x100 ||
        track.object_flag != 0 || track.shared_flag != 0) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 32> selection_table{};
    selection_table[7] = 0x42;
    selection_table[27] = 0x77;
    if (select_player_animation(selection_table, 0, 1, 2) != 0x77 ||
        select_player_animation(selection_table, 0, 1, 1) != 0x42 ||
        select_player_animation(selection_table, 0, 1, 4) ||
        select_player_animation(selection_table, 0, 2, 0)) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 0x800> large_selection_table{};
    large_selection_table[0x743] = 0x56;
    if (select_player_animation(large_selection_table, 0, 0x74, 0) != 0x56) return stage_failure(__FILE__, __LINE__);
    if (!pose || pose->legs_p2_offset != 0x40 || pose->torso_p2_offset != 0x4db8 || pose->timing_word != 5 ||
        read_player_pose_record(pose_bytes, 1) || read_player_pose_record(std::span(pose_bytes).first(17), 0)) return stage_failure(__FILE__, __LINE__);
    PlayerPoseCursor cursor{};
    for (int i = 0; i < 5; ++i) {
        const auto next = advance_player_pose(pose_bytes, cursor);
        if (!next || next->torso_p2_offset != 0x4db8 || cursor.updates_remaining != 4 - i ||
            cursor.offset != (i == 4 ? 18U : 0U)) return stage_failure(__FILE__, __LINE__);
    }
    if (advance_player_pose(pose_bytes, cursor) || cursor.offset != 18) return stage_failure(__FILE__, __LINE__);
    auto unsupported_pose = pose_bytes;
    unsupported_pose[16] = 0x08;
    cursor = {};
    if (advance_player_pose(unsupported_pose, cursor) || cursor.offset != 0 || cursor.updates_remaining != 0) return stage_failure(__FILE__, __LINE__);
    if (add_player_animation_time(0x1234, 0x0100) != 0x1334 ||
        add_player_animation_time(0xff80, 0x0200) != 0x0180 ||
        add_player_animation_time(0x1000, 0xffff) != 0x1800) return stage_failure(__FILE__, __LINE__);
    if (consume_player_animation_delay(0x0534, 3) != 0x0234 ||
        consume_player_animation_delay(0x0234, 3) || consume_player_animation_delay(0x0534, 0)) return stage_failure(__FILE__, __LINE__);
    std::vector<std::uint8_t> palette_rom(0x11c000);
    palette_rom[0x100000] = 0x3f; palette_rom[0x100001] = 0xff;
    palette_rom[0x100002] = 0x40; palette_rom[0x100003] = 0x00;
    palette_rom[0x11bffe] = 0x12; palette_rom[0x11bfff] = 0x34;
    palette_rom[0x10c000] = 0xab; palette_rom[0x10c001] = 0xcd;
    const auto decoded_palette = decode_stage_palette(palette_rom, 0);
    if (!decoded_palette || (*decoded_palette)[0] != 0x1234 || (*decoded_palette)[1] != 0xabcd ||
        decode_stage_palette(palette_rom, 0x600) || decode_stage_palette(std::span(palette_rom).first(0x11bfff), 0)) return stage_failure(__FILE__, __LINE__);
    const StageMapDescriptor small_map{0x200000, 0, 2, 2, 0};
    const std::array<std::uint8_t, 16> cells = {0,1,0x10,0, 0,2,0x11,0, 0x12,0x34,0x22,0x33, 0,4,0x13,0};
    const auto cell = read_stage_cell(cells, small_map, 1, 0);
    if (!cell || cell->tile_index != 0x31234 || cell->palette_slot != 0x22 || read_stage_cell(cells, small_map, 2, 0)) return stage_failure(__FILE__, __LINE__);
    const StageMapDescriptor terrain_map{0x200000, 0x200000, 2, 2, 0};
    std::vector<std::uint8_t> terrain_rom(0x100010);
    for (unsigned i = 0; i < 16; ++i) terrain_rom[0x100000 + i] = static_cast<std::uint8_t>(i);
    const auto terrain = plan_stage_terrain(terrain_rom, terrain_map, {0,0,2,2,31,31});
    if (!terrain || terrain->size() != 16 || (*terrain)[0].grid_offset != 0x1044 ||
        (*terrain)[0].p2_offset != 0x100000 || (*terrain)[1].grid_offset != 0x1084 ||
        (*terrain)[4].grid_offset != 0x1006 || (*terrain)[8].grid_offset != 0x00c4 ||
        (*terrain)[15].value != 15 || plan_stage_terrain(std::span(terrain_rom).first(0x10000f), terrain_map, {0,0,2,2,31,31}) ||
        plan_stage_terrain(terrain_rom, small_map, {0,0,1,1,0,0})) return stage_failure(__FILE__, __LINE__);
    const StageMapDescriptor clear_map{0x200000, 0xffffffffU, 2, 2, 0};
    const auto terrain_clear = plan_stage_terrain_clear(clear_map, {0,0,2,2,31,31});
    if (!terrain_clear || terrain_clear->size() != 16 || (*terrain_clear)[0] != 0x1044 ||
        (*terrain_clear)[1] != 0x1045 || (*terrain_clear)[2] != 0x1084 || (*terrain_clear)[3] != 0x1085 ||
        (*terrain_clear)[4] != 0x1006 || (*terrain_clear)[8] != 0x00c4 ||
        plan_stage_terrain_clear(terrain_map, {0,0,1,1,0,0}) ||
        plan_stage_terrain_clear(clear_map, {0,0,1,1,32,0})) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 0x1000> terrain_grid{};
    terrain_grid.fill(0xaa);
    const std::array<StageTerrainByte, 2> bad_plan{{{0, 0x86, 7}, {0, 0x1086, 9}}};
    if (apply_stage_terrain_plan(terrain_grid, bad_plan) || terrain_grid[0] != 0xaa ||
        !apply_stage_terrain_plan(terrain_grid, *terrain) || terrain_grid[0x1044 - 0x86] != 0 ||
        terrain_grid[0x1084 - 0x86] != 1 || terrain_grid[0xc4 - 0x86] != 8) return stage_failure(__FILE__, __LINE__);
    if (clear_stage_terrain_grid(std::span(terrain_grid).first(4095)) || !clear_stage_terrain_grid(terrain_grid) ||
        std::any_of(terrain_grid.begin(), terrain_grid.end(), [](auto value) { return value != 0; })) return stage_failure(__FILE__, __LINE__);
    if (overlay_terrain_cell(0xc0, 0x0b, 1, 0) != 0xdb ||
        overlay_terrain_cell(0xc3, 0x0b, 0, 1U << 3) != 0xcb ||
        overlay_terrain_cell(0xc3, 0x0b, 0, 0) || overlay_terrain_cell(0, 0x10, 0, 0)) return stage_failure(__FILE__, __LINE__);
    if (terrain_overlay_offset(0, 0) != 0x86 || terrain_overlay_offset(0xffff, 0xffff) != 0x1085 ||
        terrain_overlay_offset(64, 64) != 0x86) return stage_failure(__FILE__, __LINE__);
    const std::array<std::uint8_t, 4> overlay_metadata{0xfd, 3, 6, 1};
    const auto overlay_window = prepare_terrain_overlay(0x260, 0x40, 0xff3d, 0x100, overlay_metadata);
    if (!overlay_window || overlay_window->x != 0x49 || overlay_window->y != 0xfff4 ||
        overlay_window->left != 0x10 || overlay_window->top != 0xffd1 ||
        overlay_window->width != 6 || overlay_window->height != 1 ||
        prepare_terrain_overlay(0, 0, 0, 0, std::span(overlay_metadata).first(3))) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 0x1000> overlay_grid{};
    overlay_grid.fill(0xc0);
    const std::array<std::uint8_t, 14> rectangle_metadata{0,0,2,2,1,0,0,0,0,0, 1,2,3,4};
    const TerrainOverlayWindow rectangle{0,0,0,0,2,2};
    overlay_grid[terrain_overlay_offset(1, 0) - 0x86] = 0xc3;
    const auto rectangle_plan = plan_terrain_overlay(overlay_grid, rectangle, rectangle_metadata);
    if (!rectangle_plan || rectangle_plan->size() != 3 || (*rectangle_plan)[0].after != 0xd1 ||
        (*rectangle_plan)[1].after != 0xd3 || (*rectangle_plan)[2].after != 0xd4 ||
        overlay_grid[0] != 0xc0 || plan_terrain_overlay(overlay_grid, rectangle, std::span(rectangle_metadata).first(13))) return stage_failure(__FILE__, __LINE__);
    auto stale_plan = *rectangle_plan;
    stale_plan[1].before = 0xff;
    if (apply_terrain_overlay_plan(overlay_grid, stale_plan) || overlay_grid[0] != 0xc0 ||
        !apply_terrain_overlay_plan(overlay_grid, *rectangle_plan) || overlay_grid[0] != 0xd1 ||
        overlay_grid[terrain_overlay_offset(0, 1) - 0x86] != 0xd3) return stage_failure(__FILE__, __LINE__);
    const auto clipped = clip_stage_rect(0xfffc, 0xfff3, 32, 32, 0xfffc, 0x16, 64, 6);
    if (!clipped || clipped->x != 0 || clipped->y != 0 || clipped->width != 28 || clipped->height != 6 || clipped->ring_x != 0 || clipped->ring_y != 22) return stage_failure(__FILE__, __LINE__);
    if (clip_stage_rect(10, 0, 1, 1, 0, 0, 10, 10) || clip_stage_rect(0x0fff, 0, 1, 1, 0, 0, 10, 10)) return stage_failure(__FILE__, __LINE__);
    std::array<std::uint8_t, 64> offsets{};
    offsets[62] = 0xf9;
    const StageClip clip{0, 0, 2, 2, 31, 1};
    const auto plan = plan_stage_cells(cells, small_map, clip, 10, offsets, 0);
    if (!plan || plan->size() != 4 || (*plan)[0].sprite_column != 42 || (*plan)[0].row_slot != 0 ||
        (*plan)[1].row_slot != 1 || (*plan)[2].sprite_column != 11 || (*plan)[2].row_slot != 1 ||
        (*plan)[2].cell.tile_index != 0x31234) return stage_failure(__FILE__, __LINE__);
    if (plan_stage_cells(cells, small_map, clip, 0x1e0, offsets, 0) ||
        plan_stage_cells(std::span(cells).first(8), small_map, clip, 10, offsets, 0)) return stage_failure(__FILE__, __LINE__);
    const auto origin = stage_window_origin(0, 0);
    const auto shifted = stage_window_origin(0x10000, 0x10000);
    if (origin.x != -4 || origin.y != 8 || shifted.x != -5 || shifted.y != 7) return stage_failure(__FILE__, __LINE__);
    StageLayerSetup setup{};
    setup.y_offset = 12;
    setup_stage_layer(setup, 0x531f6, 0xffffffffU, 0xfffe, 0x0fff);
    if (setup.descriptor_address != 0x531f6 || setup.auxiliary_address != 0xffffffffU ||
        setup.x_offset != -2 || setup.y_offset != -1 || setup.row_bias != 13) return stage_failure(__FILE__, __LINE__);
    setup_stage_layer(setup, 0x531c6, 0, 0x0800, 5);
    if (setup.x_offset != -2048 || setup.y_offset != 5 || setup.row_bias != 0) return stage_failure(__FILE__, __LINE__);
    MotionNode node{};
    node.local_x = 0xfffffff0U;
    node.local_y = 0x0001fff0U;
    node.velocity_x = 0x30;
    node.velocity_y = 0x20;
    const ParentMotion parent{0x0001fff0U, 0x00020010U, 0x80};
    advance_motion(node, parent, 7);
    if (node.local_x != 0x20 || node.local_y != 0x00020010 || node.world_x != 0x00020010 ||
        node.world_y != 0x00040020 || node.fractional_carry != 0x81 || node.stamp != 7 ||
        node.previous_x != node.world_x || node.previous_y != node.world_y) return stage_failure(__FILE__, __LINE__);
    const auto previous_x = node.previous_x, previous_y = node.previous_y;
    node.local_x += 1;
    refresh_motion(node, parent, 7);
    if (node.previous_x != previous_x || node.previous_y != previous_y) return stage_failure(__FILE__, __LINE__);
    const auto old_x = node.world_x, old_y = node.world_y;
    refresh_motion(node, std::nullopt, 8);
    if (node.previous_x != old_x || node.previous_y != old_y || node.fractional_carry != 0 || node.stamp != 8) return stage_failure(__FILE__, __LINE__);

    // Test terrain_surface_orientation (P1 0x0979D8..0x097A25)
    if (terrain_surface_orientation(0x00) != 0x4000U ||
        terrain_surface_orientation(0x04) != 0x4a00U ||
        terrain_surface_orientation(0x14) != 0x6000U ||
        terrain_surface_orientation(0x18) != 0x3600U ||
        terrain_surface_orientation(0x28) != 0x2000U ||
        terrain_surface_orientation(0x2c) != 0x4000U ||
        terrain_surface_orientation(0x34) != 0xc000U ||
        terrain_surface_orientation(0x40) != 0x0000U ||
        terrain_surface_orientation(0x44) != 0x8000U ||
        terrain_surface_orientation(0x02) ||
        terrain_surface_orientation(0x48)) return stage_failure(__FILE__, __LINE__);

    // Test lookup_terrain_grid_cell (P1 0x0974BC..0x097569)
    std::array<std::uint8_t, 4096> lookup_grid{};
    const std::array<std::uint8_t, 8> stage1_group_remap{0, 1, 2, 3, 4, 5, 8, 7};
    const auto cell_idx = terrain_grid_offset(0x0080, 0x0040) - 0x86U;
    lookup_grid[cell_idx] = 0xc1; // raw group 6 -> remapped to 8, shape 1 -> 0x0004
    const auto null_lookup = lookup_terrain_grid_cell(0, 0x0080, 0x0040, 0, 1, 0x0010, lookup_grid, stage1_group_remap);
    if (!null_lookup || null_lookup->value != 0U || null_lookup->flags != 0x0010U) return stage_failure(__FILE__, __LINE__);
    if (lookup_terrain_grid_cell(0x00108000U, 0x0080, 0x0040, 0, 1, 0, lookup_grid, stage1_group_remap)) return stage_failure(__FILE__, __LINE__);
    const auto grid_lookup = lookup_terrain_grid_cell(
        kPrimaryTerrainGridObjectAddress, 0x0080, 0x0040, 0, 1, 0, lookup_grid, stage1_group_remap);
    if (!grid_lookup || grid_lookup->value != 0x00080004U || grid_lookup->flags != 0U) return stage_failure(__FILE__, __LINE__);

    // Test solve_terrain_x_step retained-shape horizontal surface contact (P1 0x097CDA..0x097CE3)
    const auto x_retained = solve_terrain_x_step(
        0x0043fffcU, 0x0028ffffU, 0xffff0000U, 0xffff0000U, 0x0004U, 0U, 8U, 0U);
    if (!x_retained || x_retained->x != 0x0043fffcU || x_retained->y != 0x0028ffffU ||
        x_retained->result != 0xffffffffU || x_retained->shape != 0x0004U ||
        (x_retained->flags & 0x0040U) == 0U) return stage_failure(__FILE__, __LINE__);

    // Test solve_terrain_collision (P1 0x098156..0x0981F1)
    const auto loop_res = solve_terrain_collision(
        {kPrimaryTerrainGridObjectAddress, 0x00810000U, 0x00400004U, 0x00020000U, 0xffff0000U, 0U, 0U, 0U, 1U},
        lookup_grid, stage1_group_remap);
    if (!loop_res || loop_res->dx != 0U || loop_res->dy != 0U || loop_res->steps == 0U) return stage_failure(__FILE__, __LINE__);

    // Test probe_terrain_ground_snap & commit_terrain_ground_snap (P1 0x09845C..0x098663)
    const auto snap_probe = probe_terrain_ground_snap(
        kPrimaryTerrainGridObjectAddress, 0x00800000U, 0x00400001U, 0U, 0U, 1U, lookup_grid, stage1_group_remap);
    if (!snap_probe || snap_probe->best_distance != 0xffffffffU ||
        snap_probe->best_cell != 0x00084a00U || snap_probe->best_shape != 0x0004U) return stage_failure(__FILE__, __LINE__);
    const auto snap_commit_standing = commit_terrain_ground_snap(
        0x00800000U, 0x00400001U, 0U, 0U, 0U, 0xffU, *snap_probe);
    if (snap_commit_standing.y != 0x00400001U || (snap_commit_standing.status & 0x01U) == 0U ||
        snap_commit_standing.snapped) return stage_failure(__FILE__, __LINE__);

    // Dropping through a thin platform (0x10C35C set by 0x099D50): the shape 0x3C stops being ground (0x0979A8).
    {
        std::array<std::uint8_t, 4096> thin{};
        int ground = 0, dropping = 0;
        for (std::size_t cell = 0; cell < thin.size(); ++cell) {
            thin[cell] = 0x0fU;
            const auto standing = probe_terrain_ground_snap(kPrimaryTerrainGridObjectAddress, 0x00800000U, 0x00420000U,
                0U, 0U, 0xffU, thin);
            const auto falling = probe_terrain_ground_snap(kPrimaryTerrainGridObjectAddress, 0x00800000U, 0x00420000U,
                0U, 0U, 0xffU, thin, std::nullopt, 0xffU);
            if (!standing || !falling) return stage_failure(__FILE__, __LINE__);
            ground += standing->best_shape == 0x003cU ? 1 : 0;
            dropping += falling->best_shape == 0x003cU ? 1 : 0;
            thin[cell] = 0U;
        }
        if (ground != 1 || dropping != 0) return stage_failure(__FILE__, __LINE__);   // only the cell just below
    }

    const auto snap_probe_above = probe_terrain_ground_snap(
        kPrimaryTerrainGridObjectAddress, 0x00800000U, 0x00410001U, 0U, 0U, 1U, lookup_grid, stage1_group_remap);
    if (!snap_probe_above || snap_probe_above->best_distance != 0xfffeffffU ||
        snap_probe_above->best_cell != 0x00084a00U) return stage_failure(__FILE__, __LINE__);
    const auto snap_commit_grounded = commit_terrain_ground_snap(
        0x00800000U, 0x00400001U, 0U, 0x00010000U, 0U, 0xffU, *snap_probe_above);
    if (snap_commit_grounded.y != 0x00400001U || snap_commit_grounded.actual_dy != 0U ||
        (snap_commit_grounded.status & 0x01U) == 0U || !snap_commit_grounded.snapped) return stage_failure(__FILE__, __LINE__);
    const auto snap_commit_airborne = commit_terrain_ground_snap(
        0x00800000U, 0x00400001U, 0U, 0x00010000U, 0U, 0x00U, *snap_probe_above);
    if (snap_commit_airborne.y != 0x00410001U || (snap_commit_airborne.status & 0x01U) != 0U ||
        snap_commit_airborne.snapped) return stage_failure(__FILE__, __LINE__);

    // Test player_jump_landing_transition (P1 0x09404A..0x094059)
    if (player_jump_landing_transition(kPlayerJumpTickHandler, 0x40U) != kPlayerJumpLandingHandler ||
        player_jump_landing_transition(kPlayerJumpTickHandler, 0x00U) != kPlayerJumpTickHandler ||
        player_jump_landing_transition(0x0009387EU, 0x01U) != 0x0009387EU) {
        return stage_failure(__FILE__, __LINE__);
    }

    // Test dispatch_player_running_branch (P1 0x0941E0..0x09427F) across all 8 paths + rejection:
    {
        PlayerRunningBranchInput run_base{};
        run_base.movement = {0x00U, 0x003FU};
        run_base.flags_13 = 0x40U;
        run_base.input = {0x00080008U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU};

        auto bad_orient = run_base;
        bad_orient.input.orientation = 0x41U;
        if (dispatch_player_running_branch(bad_orient)) return stage_failure(__FILE__, __LINE__);

        auto fall = run_base;
        fall.flags_13 = 0x00U;
        fall.input.orientation = 0x00U;
        const auto fall_res = dispatch_player_running_branch(fall);
        if (!fall_res || fall_res->target_address != kPlayerRunningFallHandler ||
            fall_res->filtered_input.has_value() || fall_res->field_60.has_value() ||
            fall_res->movement.field_84 != 0x01U || fall_res->movement.field_7e != 0x001FU) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto turn = run_base;
        turn.input.raw_input = 0x00040004U; // left while facing right (flags_13 bit 0 == 0)
        const auto turn_res = dispatch_player_running_branch(turn);
        if (!turn_res || turn_res->target_address != kPlayerRunningTurnHandler ||
            turn_res->flags_13 != 0x40U || (turn_res->flags_98 & 0x08U) == 0U ||
            turn_res->field_60.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto inplace_flip = turn;
        inplace_flip.field_96 = 2U;
        const auto flip_res = dispatch_player_running_branch(inplace_flip);
        if (!flip_res || flip_res->target_address != kPlayerRunningContinueAddress ||
            flip_res->flags_13 != 0x41U || !flip_res->field_60 || *flip_res->field_60 != 0xFFFD0000U) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto stop_decel = run_base;
        stop_decel.input.raw_input = 0U;
        const auto stop_decel_res = dispatch_player_running_branch(stop_decel);
        if (!stop_decel_res || stop_decel_res->target_address != kPlayerRunningStopDecelHandler ||
            stop_decel_res->field_60.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto stop_idle = stop_decel;
        stop_idle.movement.field_7e = 0U;
        const auto stop_idle_res = dispatch_player_running_branch(stop_idle);
        if (!stop_idle_res || stop_idle_res->target_address != kPlayerRunningStopIdleHandler ||
            stop_idle_res->field_60.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto jump_entry = run_base;
        jump_entry.input.raw_input = 0x00280028U;
        const auto jump_res = dispatch_player_running_branch(jump_entry);
        if (!jump_res || jump_res->target_address != kPlayerRunningJumpEntryHandler ||
            jump_res->field_60.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto crouch = run_base;
        crouch.input.raw_input = 0x000A000AU;
        const auto crouch_res = dispatch_player_running_branch(crouch);
        if (!crouch_res || crouch_res->target_address != kPlayerRunningCrouchHandler ||
            crouch_res->field_60.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto special = run_base;
        special.field_9b = 1U;
        special.input.flags_98 = 0x01U;
        special.input.raw_input = 0x00180018U;
        const auto special_res = dispatch_player_running_branch(special);
        if (!special_res || special_res->target_address != kPlayerRunningSpecialHandler ||
            special_res->field_60.has_value()) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Flip + special second filter (verifies flipped flags_13 propagates to 2nd filter!)
        auto flip_special = run_base;
        flip_special.field_96 = 2U;
        flip_special.field_9b = 1U;
        flip_special.input.flags_98 = 0x01U;
        flip_special.input.raw_input = 0x00140014U; // dir=left triggers BCHG->0x41; bit 4 triggers special
        const auto flip_spec_res = dispatch_player_running_branch(flip_special);
        if (!flip_spec_res || flip_spec_res->target_address != kPlayerRunningSpecialHandler ||
            flip_spec_res->flags_13 != 0x41U || (flip_spec_res->flags_98 & 0x08U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        auto special_continue = special;
        special_continue.input.raw_input = 0x00080008U;
        special_continue.character_state = 2U;
        const auto spec_cont_res = dispatch_player_running_branch(special_continue);
        if (!spec_cont_res || spec_cont_res->target_address != kPlayerRunningContinueAddress ||
            !spec_cont_res->field_60 || *spec_cont_res->field_60 != 0x00020000U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test reset_player_upper_state (P1 0x092A48..0x092A63)
    {
        const auto upper = reset_player_upper_state();
        if (upper.field_96 != 0U || upper.field_8e != 0xFFU ||
            upper.field_8f != 0xFFU || upper.field_7a != kPlayerUpperResetHandler) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test select_and_init_player_animation, enter_player_running_jump, enter_player_running,
    // and enter_player_running_turn against a synthetic big-endian P1 image.
    {
        std::vector<std::uint8_t> synth_p1(0x095000U, 0U);
        const auto put_p1_32 = [&](std::size_t off, std::uint32_t value) {
            synth_p1[off] = static_cast<std::uint8_t>(value >> 24);
            synth_p1[off + 1] = static_cast<std::uint8_t>(value >> 16);
            synth_p1[off + 2] = static_cast<std::uint8_t>(value >> 8);
            synth_p1[off + 3] = static_cast<std::uint8_t>(value);
        };
        // kPlayerRunningJumpAnimTable (0x091814): char=1 group=0 fallback, char=1 group=2 direct
        put_p1_32(kPlayerRunningJumpAnimTable + 4U, 0x002AA001U);
        put_p1_32(kPlayerRunningJumpAnimTable + (2U * 4U + 1U) * 4U, 0x002AA002U);
        // kPlayerRunningAnimTable (0x091794): char=0 group=1 -> 0 fallback to group 0
        put_p1_32(kPlayerRunningAnimTable + 0U, 0x002BB000U);
        // kPlayerTurnAnimTableDefault (0x090ED4) & kPlayerTurnAnimTablePositive (0x090F14)
        put_p1_32(kPlayerTurnAnimTableDefault + 0U, 0x002CC000U);
        put_p1_32(kPlayerTurnAnimTablePositive + 0U, 0x002DD000U);

        const auto sel_direct = select_and_init_player_animation(synth_p1, kPlayerRunningJumpAnimTable, 2U, 1U);
        const auto sel_fallback = select_and_init_player_animation(synth_p1, kPlayerRunningJumpAnimTable, 1U, 1U);
        const auto sel_bad_char = select_and_init_player_animation(synth_p1, kPlayerRunningJumpAnimTable, 0U, 4U);
        const auto sel_oob = select_and_init_player_animation(synth_p1, 0x100000U, 0U, 0U);
        if (!sel_direct || sel_direct->script_address != 0x002AA002U || sel_direct->speed != 0x0100U ||
            sel_direct->accumulator != 0U || sel_direct->object_flag != 0U || sel_direct->shared_flag != 0U ||
            !sel_fallback || sel_fallback->script_address != 0x002AA001U ||
            sel_bad_char || sel_oob) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto rjump = enter_player_running_jump(synth_p1, 2U, 1U);
        if (!rjump || rjump->track.script_address != 0x002AA002U || rjump->track.speed != 0x0100U ||
            rjump->field_8e != 0x03U || rjump->jump.field_34 != 0x000A9000U ||
            rjump->jump.continuation != kPlayerJumpTickHandler ||
            enter_player_running_jump(synth_p1, 0U, 9U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto rrun = enter_player_running(synth_p1, 1U, 0U);
        if (!rrun || rrun->field_50 != kPlayerDefaultField50 || rrun->field_75 != 0U ||
            rrun->track.script_address != 0x002BB000U || rrun->track.speed != 0x0280U ||
            rrun->movement.field_8e != 0x01U || rrun->movement.field_7e != 0x003FU ||
            rrun->continuation != kPlayerRunningTickHandler ||
            enter_player_running(synth_p1, 0U, 5U)) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto turn_f96_1 = enter_player_running_turn(synth_p1, 0x40U, 1U, 0U, 0U, 0U);
        const auto turn_f96_2 = enter_player_running_turn(synth_p1, 0x40U, 2U, 0U, 0U, 0U);
        const auto turn_zero_90 = enter_player_running_turn(synth_p1, 0x40U, 0U, 0x00U, 0U, 0U);
        const auto turn_neg_90 = enter_player_running_turn(synth_p1, 0x41U, 0U, 0x80U, 0U, 0U);
        const auto turn_pos_90 = enter_player_running_turn(synth_p1, 0x40U, 0U, 0x01U, 0U, 0U);
        const auto turn_bad = enter_player_running_turn(synth_p1, 0x40U, 0U, 0x00U, 0U, 4U);
        if (!turn_f96_1 || turn_f96_1->flags_13 != 0x40U || turn_f96_1->target_address != kPlayerTurnField96Eq1Handler ||
            turn_f96_1->track || turn_f96_1->field_60 ||
            !turn_f96_2 || turn_f96_2->flags_13 != 0x41U || turn_f96_2->target_address != kPlayerRunningEntryHandler ||
            turn_f96_2->track ||
            !turn_zero_90 || turn_zero_90->flags_13 != 0x41U || turn_zero_90->target_address != kPlayerTurnTickHandler ||
            !turn_zero_90->track || turn_zero_90->track->script_address != 0x002CC000U ||
            !turn_zero_90->upper_reset || turn_zero_90->upper_reset->field_7a != kPlayerUpperResetHandler ||
            !turn_zero_90->field_60 || *turn_zero_90->field_60 != 0xFFFD0000U ||
            !turn_neg_90 || turn_neg_90->flags_13 != 0x40U ||
            !turn_neg_90->track || turn_neg_90->track->script_address != 0x002CC000U ||
            !turn_neg_90->field_60 || *turn_neg_90->field_60 != 0x00030000U ||
            !turn_pos_90 || !turn_pos_90->track || turn_pos_90->track->script_address != 0x002DD000U ||
            turn_bad) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test dispatch_player_turn_branch, dispatch_player_landing_idle_handoff, and dispatch_player_idle_branch
    {
        const PlayerInputFilter base_in{0x00000000U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU};
        auto mismatch_in = base_in;
        mismatch_in.orientation = 0x41U;
        if (dispatch_player_turn_branch(0x40U, 0U, mismatch_in) ||
            dispatch_player_idle_branch(0x40U, 0U, mismatch_in)) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto turn_fall = dispatch_player_turn_branch(0x00U, 0U, {0U, 0U, 0U, 0U, 0xFFU, 0x00U, 0U, 0U, 0U, 0xFFU});
        const auto turn_escape = dispatch_player_turn_branch(0x40U, 1U, base_in);
        const auto turn_jump = dispatch_player_turn_branch(0x40U, 0U, {0x00200020U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
        const auto turn_crouch = dispatch_player_turn_branch(0x40U, 0U, {0x00020002U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
        const auto turn_cont = dispatch_player_turn_branch(0x40U, 0U, {0x00040004U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
        if (!turn_fall || turn_fall->target_address != kPlayerRunningFallHandler || turn_fall->filtered_input ||
            !turn_escape || turn_escape->target_address != kPlayerRunningEntryHandler || turn_escape->filtered_input ||
            !turn_jump || turn_jump->target_address != kPlayerRunningJumpEntryHandler ||
            !turn_crouch || turn_crouch->target_address != kPlayerRunningCrouchHandler ||
            !turn_cont || turn_cont->target_address != kPlayerTurnContinueAddress) {
            return stage_failure(__FILE__, __LINE__);
        }

        for (const std::uint32_t setup_word : {0x00010001U, 0x00100010U, 0x00400040U}) {
            const auto h = dispatch_player_landing_idle_handoff({setup_word, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
            if (h.target_address != kPlayerIdleSetupHandler) return stage_failure(__FILE__, __LINE__);
        }
        for (const std::uint32_t tick_word : {0x00000000U, 0x00080008U, 0x00200020U}) {
            const auto h = dispatch_player_landing_idle_handoff({tick_word, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
            if (h.target_address != kPlayerIdleTickHandler) return stage_failure(__FILE__, __LINE__);
        }

        const auto idle_fall = dispatch_player_idle_branch(0x00U, 0U, {0U, 0U, 0U, 0U, 0xFFU, 0x00U, 0U, 0U, 0U, 0xFFU});
        const auto idle_left = dispatch_player_idle_branch(0x40U, 0U, {0x00040004U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
        const auto idle_right = dispatch_player_idle_branch(0x40U, 0U, {0x00080008U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
        const auto idle_jump = dispatch_player_idle_branch(0x40U, 0U, {0x00200020U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
        const auto idle_crouch = dispatch_player_idle_branch(0x40U, 0U, {0x00020002U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0U, 0U, 0xFFU});
        const auto idle_spec = dispatch_player_idle_branch(0x40U, 1U, {0x00100010U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0x01U, 0U, 0xFFU});
        const auto idle_spec_cont = dispatch_player_idle_branch(0x40U, 1U, {0x00000000U, 0U, 0U, 0U, 0xFFU, 0x40U, 0U, 0x01U, 0U, 0xFFU});
        const auto idle_cont = dispatch_player_idle_branch(0x40U, 0U, base_in);
        if (!idle_fall || idle_fall->target_address != kPlayerRunningFallHandler || idle_fall->filtered_input ||
            !idle_left || idle_left->target_address != kPlayerRunningEntryHandler ||
            !idle_right || idle_right->target_address != kPlayerRunningEntryHandler ||
            !idle_jump || idle_jump->target_address != kPlayerStandingJumpEntryHandler ||
            !idle_crouch || idle_crouch->target_address != kPlayerRunningCrouchHandler ||
            !idle_spec || idle_spec->target_address != kPlayerRunningSpecialHandler ||
            !idle_spec_cont || idle_spec_cont->target_address != kPlayerIdleContinueAddress ||
            !idle_cont || idle_cont->target_address != kPlayerIdleContinueAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test step_player_animation_timing (P1 0x002AF0..0x002B75)
    {
        const auto hold = step_player_animation_timing({0x0080U, 0x0280U, 0x04U, 0x00U, 0U, 0U, 0U});
        const auto single_adv = step_player_animation_timing({0x0180U, 0x0280U, 0x04U, 0x00U, 0U, 0U, 0U});
        const auto multi_p1 = step_player_animation_timing({0x0180U, 0x0280U, 0x02U, 0x00U, 0U, 0U, 0U});
        const auto multi_p2 = step_player_animation_timing({multi_p1.accumulator, 0x0280U, 0x02U, 0x00U, multi_p1.pass_count, multi_p1.skip_flag, multi_p1.saved_pass});
        const auto clamped = step_player_animation_timing({0x0000U, 0x1234U, 0x08U, 0x00U, 0U, 0U, 0U});
        const auto zero_delay = step_player_animation_timing({0x0500U, 0x0100U, 0x00U, 0x00U, 0U, 0U, 0U});
        const auto end_mark = step_player_animation_timing({0x0180U, 0x0280U, 0x02U, 0x28U, 0U, 0U, 0U});
        const auto skip_hold = step_player_animation_timing({0x0500U, 0x0280U, 0x02U, 0x00U, 0U, 1U, 2U});
        const auto skip_adv = step_player_animation_timing({0x0500U, 0x0280U, 0x02U, 0x00U, 1U, 1U, 2U});
        const auto skip_end = step_player_animation_timing({0x0500U, 0x0280U, 0x02U, 0x28U, 1U, 1U, 2U});
        if (hold.accumulator != 0x0300U || hold.pass_count != 1U || hold.advance_script || hold.continue_loop || hold.carry ||
            single_adv.accumulator != 0x0000U || !single_adv.advance_script || single_adv.continue_loop || single_adv.carry ||
            multi_p1.accumulator != 0x0200U || !multi_p1.advance_script || !multi_p1.continue_loop || multi_p1.carry ||
            multi_p2.accumulator != 0x0000U || multi_p2.pass_count != 2U || !multi_p2.advance_script || multi_p2.continue_loop ||
            clamped.accumulator != 0x0000U || !clamped.advance_script ||
            zero_delay.accumulator != 0x0600U || zero_delay.advance_script ||
            end_mark.advance_script || end_mark.continue_loop || !end_mark.carry || end_mark.skip_flag != 0U ||
            skip_hold.advance_script || skip_hold.carry || skip_hold.skip_flag != 0U ||
            !skip_adv.advance_script || skip_adv.continue_loop || skip_adv.carry ||
            skip_end.advance_script || !skip_end.carry) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test decode_player_animation_action (P1 0x002D70..0x002D91 & 0x002D92..0x002DB3)
    {
        const std::array<std::uint8_t, 12> p2_script{
            0x34U, 0x75U, 0x01U, 0x00U,
            0x38U, 0x72U, 0x00U, 0x11U,
            0x10U, 0x00U, 0x00U, 0x00U,
        };
        const auto b0 = decode_player_animation_action(p2_script, 0U, 0U);
        const auto b1 = decode_player_animation_action(p2_script, 0U, 1U);
        const auto w0 = decode_player_animation_action(p2_script, 4U, 0U);
        const auto bad_op = decode_player_animation_action(p2_script, 8U, 0U);
        const auto trunc = decode_player_animation_action(p2_script, 10U, 0U);
        if (!b0 || b0->opcode != 0x34U || b0->field_offset != 0x75U || b0->width_bytes != 1U ||
            b0->value != 0x01U || !b0->writes_actor || !b0->stores_track_ptr || b0->next_p2_offset != 4U ||
            !b1 || b1->writes_actor || b1->stores_track_ptr || b1->next_p2_offset != 4U ||
            !w0 || w0->opcode != 0x38U || w0->field_offset != 0x72U || w0->width_bytes != 2U ||
            w0->value != 0x0011U || !w0->writes_actor || !w0->stores_track_ptr || w0->next_p2_offset != 8U ||
            bad_op || trunc) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test enter_player_landing_recovery, player_turn_completion_transition, enter_player_standing_jump, enter_player_fall
    {
        std::vector<std::uint8_t> synth_p1(0x093000U, 0U);
        const auto put_p1_32 = [&](std::size_t off, std::uint32_t value) {
            synth_p1[off] = static_cast<std::uint8_t>(value >> 24);
            synth_p1[off + 1] = static_cast<std::uint8_t>(value >> 16);
            synth_p1[off + 2] = static_cast<std::uint8_t>(value >> 8);
            synth_p1[off + 3] = static_cast<std::uint8_t>(value);
        };
        put_p1_32(kPlayerLandingRecoveryAnimTable, 0x002EE000U);
        put_p1_32(kPlayerStandingJumpAnimTable, 0x002EE100U);

        const auto rec_pos90 = enter_player_landing_recovery(synth_p1, 0x01U, 0x00U, 0x25U, 0U, 0U);
        const auto rec_f96 = enter_player_landing_recovery(synth_p1, 0x80U, 0x01U, 0x25U, 0U, 0U);
        const auto rec_ok = enter_player_landing_recovery(synth_p1, 0x00U, 0x00U, 0x25U, 0U, 0U);
        const auto rec_neg_ok = enter_player_landing_recovery(synth_p1, 0xFFU, 0x00U, 0x20U, 0U, 0U);
        const auto rec_bad = enter_player_landing_recovery(synth_p1, 0x00U, 0x00U, 0x20U, 0U, 4U);
        if (!rec_pos90 || rec_pos90->target_address != kPlayerRunningStopDecelHandler || rec_pos90->field_60 ||
            !rec_f96 || rec_f96->target_address != kPlayerRunningStopDecelHandler || !rec_f96->field_60 || *rec_f96->field_60 != 0U ||
            !rec_ok || rec_ok->field_79 != 0xFFU || rec_ok->field_50 != kPlayerDefaultField50 ||
            rec_ok->field_90 != 0U || rec_ok->flags_98 != 0x05U || !rec_ok->field_60 || *rec_ok->field_60 != 0U ||
            !rec_ok->track || rec_ok->track->script_address != 0x002EE000U ||
            !rec_ok->upper_reset || rec_ok->upper_reset->field_7a != kPlayerUpperResetHandler ||
            rec_ok->target_address != kPlayerLandingRecoveryHandler ||
            !rec_neg_ok || rec_neg_ok->target_address != kPlayerLandingRecoveryHandler ||
            rec_neg_ok->flags_98 != 0U || rec_bad) {
            return stage_failure(__FILE__, __LINE__);
        }

        if (player_turn_completion_transition(kPlayerTurnTickHandler, true) != kPlayerRunningEntryHandler ||
            player_turn_completion_transition(kPlayerTurnTickHandler, false) != kPlayerTurnTickHandler) {
            return stage_failure(__FILE__, __LINE__);
        }

        const auto sjump = enter_player_standing_jump(synth_p1, 0U, 0U);
        const auto fall_ent = enter_player_fall(synth_p1, 0U, 0U);
        if (!sjump || sjump->field_30 != 0U || sjump->field_50 != kPlayerStandingJumpField50 ||
            sjump->field_8e != 2U || sjump->track.script_address != 0x002EE100U ||
            sjump->jump.field_34 != 0x000A9000U || sjump->jump.continuation != kPlayerJumpTickHandler ||
            enter_player_standing_jump(synth_p1, 0U, 4U) ||
            !fall_ent || fall_ent->field_50 != kPlayerDefaultField50 || fall_ent->field_78 != 0xFFU ||
            fall_ent->field_8e != 2U || fall_ent->field_76 != 0U ||
            fall_ent->track.script_address != 0x002EE100U || fall_ent->continuation != kPlayerJumpTickHandler ||
            enter_player_fall(synth_p1, 0U, 4U)) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Test restore_player_secondary (P1 0x094E8C..0x094EA1)
    {
        const PlayerSecondaryPositions base{0x0100U, 0x0200U, 0xFFFEU, 0x0002U};
        for (const std::uint8_t flags : {0x00U, 0x01U, 0x02U, 0x03U}) {
            const auto off = offset_player_secondary(base, 0x0005U, 0xFFF4U, flags);
            const auto res = restore_player_secondary(off, 0x0005U, 0xFFF4U, flags);
            if (res.field_3c != base.field_3c || res.field_40 != base.field_40 ||
                res.field_44 != base.field_44 || res.field_48 != base.field_48) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        const auto direct = restore_player_secondary(
            {0x0001U, 0x0002U, 0x0003U, 0x0004U}, 0x0005U, 0x0004U, 0x01U);
        if (direct.field_3c != 0x0006U || direct.field_40 != 0xFFFEU ||
            direct.field_44 != 0x0008U || direct.field_48 != 0x0000U) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
