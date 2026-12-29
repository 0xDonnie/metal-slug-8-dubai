#include "mslug2/recomp/cartridge.h"
#include "mslug2/recomp/stage_data.h"
#include "mslug2/recomp/motion.h"

#include <cstdlib>
#include <array>
#include <iostream>
#include <memory>
#include <vector>

using namespace mslug2::recomp;

int test_post_spawn() {
    auto advance_ram=std::make_unique<CartridgeRam>();
    const auto put_advance=[&](std::uint32_t address,std::uint32_t value) {
        const auto at=address-0x100000U;
        for (unsigned i=0;i<4;++i) advance_ram->bytes[at+i]=static_cast<std::uint8_t>(value>>(24U-8U*i));
    };
    constexpr std::uint32_t advance_node=0x102028;
    put_advance(advance_node,0xffffffff); put_advance(advance_node+4,1);
    put_advance(advance_node+8,2); put_advance(advance_node+0xc,0xffffffff);
    advance_ram->bytes[0x5b0a]=3;
    const auto advanced=advance_motion_in_work_ram(*advance_ram,advance_node);
    if (!advanced || advanced->local_x!=1 || advanced->local_y!=0 || advanced->world_x!=1 ||
        advanced->world_y!=0 || advanced->previous_x!=1 || advanced->stamp!=3 ||
        advance_ram->bytes[0x202b]!=1 || advance_ram->bytes[0x203f]!=1) return EXIT_FAILURE;
    put_advance(advance_node+0x10,0x12345678);
    const auto advance_before=std::make_unique<CartridgeRam>(*advance_ram);
    if (advance_motion_in_work_ram(*advance_ram,advance_node) || advance_motion_in_work_ram(*advance_ram,advance_node+1) ||
        advance_motion_in_work_ram(*advance_ram,0x105b00) || advance_ram->bytes!=advance_before->bytes) return EXIT_FAILURE;
    auto refresh_ram=std::make_unique<CartridgeRam>();
    const auto put_refresh=[&](std::uint32_t address,std::uint32_t value) {
        const auto at=address-0x100000U;
        for (unsigned i=0;i<4;++i) refresh_ram->bytes[at+i]=static_cast<std::uint8_t>(value>>(24U-8U*i));
    };
    constexpr std::uint32_t refresh_node=0x102028, refresh_parent=0x103000;
    put_refresh(refresh_node,0x0001ffff); put_refresh(refresh_node+4,0x00020001);
    put_refresh(refresh_node+0x10,refresh_parent);
    put_refresh(refresh_parent+0x14,0x00010001); put_refresh(refresh_parent+0x18,0x0001ffff);
    refresh_ram->bytes[0x3025]=0x80; refresh_ram->bytes[0x5b0a]=7;
    const auto first_refresh=refresh_motion_in_work_ram(*refresh_ram,refresh_node);
    if (!first_refresh || first_refresh->world_x!=0x00030000 || first_refresh->world_y!=0x00040000 ||
        first_refresh->previous_x!=0x00030000 || first_refresh->previous_y!=0x00040000 ||
        first_refresh->stamp!=7 || first_refresh->fractional_carry!=0x83 ||
        refresh_ram->bytes[0x204c]!=7 || refresh_ram->bytes[0x204d]!=0x83) return EXIT_FAILURE;
    put_refresh(refresh_node,0x00050000); put_refresh(refresh_node+0x10,0);
    const auto same_frame=refresh_motion_in_work_ram(*refresh_ram,refresh_node);
    if (!same_frame || same_frame->world_x!=0x00050000 || same_frame->previous_x!=0x00030000 ||
        same_frame->fractional_carry!=0) return EXIT_FAILURE;
    refresh_ram->bytes[0x5b0a]=8;
    const auto next_frame=refresh_motion_in_work_ram(*refresh_ram,refresh_node);
    if (!next_frame || next_frame->stamp!=8 || next_frame->previous_x!=0x00050000) return EXIT_FAILURE;
    put_refresh(refresh_node+0x10,0x12345678);
    const auto refresh_before=std::make_unique<CartridgeRam>(*refresh_ram);
    if (refresh_motion_in_work_ram(*refresh_ram,refresh_node) ||
        refresh_motion_in_work_ram(*refresh_ram,refresh_node+1) ||
        refresh_motion_in_work_ram(*refresh_ram,0x105b00) || refresh_ram->bytes!=refresh_before->bytes)
        return EXIT_FAILURE;
    const auto guard_ok=plan_animation_inhibit_guard(0x108000);
    const auto guard_trap=plan_animation_inhibit_guard(0x108001);
    if (guard_ok.trap_15 || !guard_trap.trap_15 || guard_ok.continuation!=0x2a44 || guard_trap.continuation!=0x2a44)
        return EXIT_FAILURE;
    auto inhibit_ram=std::make_unique<CartridgeRam>(); inhibit_ram->bytes.fill(0x55);
    set_animation_inhibit_in_work_ram(*inhibit_ram);
    if (inhibit_ram->bytes[0x5b06]!=0x55 || inhibit_ram->bytes[0x5b07]!=0xff || inhibit_ram->bytes[0x5b08]!=0x55)
        return EXIT_FAILURE;
    auto parent_coord_ram=std::make_unique<CartridgeRam>();
    parent_coord_ram->bytes[0x203c]=0; parent_coord_ram->bytes[0x203d]=2;
    parent_coord_ram->bytes[0x2040]=0xff; parent_coord_ram->bytes[0x2041]=0xff;
    const auto parent_motion=plan_actor_motion_init_with_parent_in_work_ram(*parent_coord_ram,0x102000,
        0xabcdffff,0x12340001,0x102400);
    if (!parent_motion || parent_motion->d0!=0xabcd0001 || parent_motion->d1!=0x12340000 ||
        parent_motion->a0!=0x102428 || parent_motion->call!=0x2eaa ||
        plan_actor_motion_init_with_parent_in_work_ram(*parent_coord_ram,0x102001,0,0,0) ||
        plan_actor_motion_init_with_parent_in_work_ram(*parent_coord_ram,0x10ffc0,0,0,0)) return EXIT_FAILURE;
    parent_coord_ram->bytes[0xfffa]=0x12; parent_coord_ram->bytes[0xfffb]=0x34;
    parent_coord_ram->bytes[0xfffe]=0x56; parent_coord_ram->bytes[0xffff]=0x78;
    const auto parent_boundary=plan_actor_motion_init_with_parent_in_work_ram(*parent_coord_ram,0x10ffbe,0,0,0);
    if (!parent_boundary || parent_boundary->d0!=0x1234 || parent_boundary->d1!=0x5678) return EXIT_FAILURE;
    auto rebase_ram=std::make_unique<CartridgeRam>();
    const auto put_rebase=[&](std::uint32_t address,std::uint32_t value) {
        const auto at=address-0x100000U;
        for (unsigned i=0;i<4;++i) rebase_ram->bytes[at+i]=static_cast<std::uint8_t>(value>>(24U-8U*i));
    };
    put_rebase(0x102028,1000); put_rebase(0x10202c,2000); put_rebase(0x102030,3); put_rebase(0x102034,4);
    put_rebase(0x102038,0x103000);
    put_rebase(0x103014,100); put_rebase(0x103018,200); put_rebase(0x10301c,90); put_rebase(0x103020,180);
    put_rebase(0x10e77e,20); put_rebase(0x10e782,30); put_rebase(0x10e786,10); put_rebase(0x10e78a,15);
    auto chain_rebase=std::make_unique<CartridgeRam>(*rebase_ram); chain_rebase->bytes[0x5b0a]=7;
    const auto chain_result=rebase_and_refresh_actor_to_stage_in_work_ram(*chain_rebase,0x102000,0x108000);
    if (!chain_result || chain_result->rebase.motion.x!=1080 || chain_result->rebase.motion.y!=2165 ||
        chain_result->refreshed.world_x!=1100 || chain_result->refreshed.world_y!=2195 ||
        chain_result->refreshed.previous_x!=1100 || chain_result->refreshed.previous_y!=2195 ||
        chain_result->refreshed.stamp!=7 || chain_rebase->bytes[0x203e]!=0x04 || chain_rebase->bytes[0x203f]!=0x4c)
        return EXIT_FAILURE;
    const auto ram_rebase=rebase_actor_to_stage_reference_in_work_ram(*rebase_ram,0x102000,0x108000);
    if (!ram_rebase || ram_rebase->motion.x!=1080 || ram_rebase->motion.y!=2165 ||
        ram_rebase->motion.delta_x!=3 || ram_rebase->motion.delta_y!=9 || ram_rebase->parent_address!=0x10e76a ||
        rebase_ram->bytes[0x202a]!=0x04 || rebase_ram->bytes[0x202b]!=0x38 ||
        rebase_ram->bytes[0x2039]!=0x10 || rebase_ram->bytes[0x203a]!=0xe7 || rebase_ram->bytes[0x203b]!=0x6a)
        return EXIT_FAILURE;
    put_rebase(0x102038,0x12345678U);
    const auto chain_before_failure=std::make_unique<CartridgeRam>(*rebase_ram);
    if (rebase_and_refresh_actor_to_stage_in_work_ram(*rebase_ram,0x102000,0x12345678U-0x676aU) ||
        rebase_ram->bytes!=chain_before_failure->bytes) return EXIT_FAILURE;
    const auto same_opaque=rebase_actor_to_stage_reference_in_work_ram(*rebase_ram,0x102000,0x12345678U-0x676aU);
    if (!same_opaque || same_opaque->parent_address!=0x12345678U || same_opaque->motion.x!=1080) return EXIT_FAILURE;
    const auto rebase_before=std::make_unique<CartridgeRam>(*rebase_ram);
    if (rebase_actor_to_stage_reference_in_work_ram(*rebase_ram,0x102000,0x108000) ||
        rebase_actor_to_stage_reference_in_work_ram(*rebase_ram,0x102001,0x108000) || rebase_ram->bytes!=rebase_before->bytes)
        return EXIT_FAILURE;
    // Destination previous-Y overlaps the actor's X long; all reference reads must precede stores.
    auto alias_ram=std::make_unique<CartridgeRam>();
    const auto put_alias=[&](std::uint32_t address,std::uint32_t value) {
        const auto at=address-0x100000U;
        for (unsigned i=0;i<4;++i) alias_ram->bytes[at+i]=static_cast<std::uint8_t>(value>>(24U-8U*i));
    };
    constexpr std::uint32_t alias_actor=0x102000, alias_reference=0x102008;
    put_alias(alias_reference+0x14,20); put_alias(alias_reference+0x18,30);
    put_alias(alias_reference+0x1c,10); put_alias(alias_reference+0x20,1000);
    put_alias(alias_actor+0x2c,2000); put_alias(alias_actor+0x30,3); put_alias(alias_actor+0x34,4);
    put_alias(alias_actor+0x38,0);
    const auto alias_result=rebase_actor_to_stage_reference_in_work_ram(*alias_ram,alias_actor,alias_reference-0x676aU);
    if (!alias_result || alias_result->motion.x!=990 || alias_result->motion.y!=1000 ||
        alias_result->motion.delta_x!=0xfffffff9U || alias_result->motion.delta_y!=974 ||
        alias_result->parent_address!=alias_reference) return EXIT_FAILURE;
    auto coord_ram=std::make_unique<CartridgeRam>();
    coord_ram->bytes[0xe77e]=0; coord_ram->bytes[0xe77f]=2;
    coord_ram->bytes[0xe782]=0xff; coord_ram->bytes[0xe783]=0xff;
    const auto stage_reference=add_stage_coordinate_reference_in_work_ram(*coord_ram,0xabcdffff,0x12340001);
    if (stage_reference.d0!=0xabcd0001 || stage_reference.d1!=0x12340000 || stage_reference.a0!=0x10e76a)
        return EXIT_FAILURE;
    coord_ram->bytes[0x200c]=0xff; coord_ram->bytes[0x200d]=0xff;
    coord_ram->bytes[0x200e]=0xff; coord_ram->bytes[0x200f]=0xf0;
    const auto parent_tail_ram=plan_parent_motion_tail_in_work_ram(*coord_ram,0x102000);
    if (!parent_tail_ram || parent_tail_ram->a1!=0x18 || parent_tail_ram->target!=0x2ea6 ||
        plan_parent_motion_tail_in_work_ram(*coord_ram,0x102001) ||
        plan_parent_motion_tail_in_work_ram(*coord_ram,0x10fff2)) return EXIT_FAILURE;
    auto parent_flags=std::make_unique<CartridgeRam>(); parent_flags->bytes.fill(0xa5);
    parent_flags->bytes[0x200c]=0; parent_flags->bytes[0x200d]=0x10;
    parent_flags->bytes[0x200e]=0x30; parent_flags->bytes[0x200f]=1;
    parent_flags->bytes[0x3014]=0xfe;
    const auto copied_flags=copy_parent_low_flags_in_work_ram(*parent_flags,0x102000,0x12345678,0x87654321);
    if (!copied_flags || copied_flags->parent_address!=0x103001 || copied_flags->child_flags!=2 ||
        copied_flags->d0!=0x12345602 || copied_flags->d1!=0x87654302 || parent_flags->bytes[0x2013]!=2)
        return EXIT_FAILURE;
    for (unsigned value=0;value<256;++value) {
        parent_flags->bytes[0x3014]=static_cast<std::uint8_t>(value);
        parent_flags->bytes[0x2013]=0xff;
        const auto flags=copy_parent_low_flags_in_work_ram(*parent_flags,0x102000,0xaabbccdd,0x11223344);
        if (!flags || flags->child_flags!=(value&3U) || flags->d0!=(0xaabbcc00U|(value&3U)) ||
            flags->d1!=(0x11223300U|(value&3U)) || parent_flags->bytes[0x2013]!=(value&3U)) return EXIT_FAILURE;
    }
    const auto flags_before=std::make_unique<CartridgeRam>(*parent_flags);
    if (copy_parent_low_flags_in_work_ram(*parent_flags,0x102001,0,0) ||
        copy_parent_low_flags_in_work_ram(*parent_flags,0x10ffee,0,0) || parent_flags->bytes!=flags_before->bytes)
        return EXIT_FAILURE;
    parent_flags->bytes[0x200c]=0xff;
    const auto flags_invalid_before=std::make_unique<CartridgeRam>(*parent_flags);
    if (copy_parent_low_flags_in_work_ram(*parent_flags,0x102000,0,0) || parent_flags->bytes!=flags_invalid_before->bytes)
        return EXIT_FAILURE;
    if (sprite_attribute_reset_calls()!=std::array<std::uint32_t,3>{0x7a802,0x9abcc,0x27f4}) return EXIT_FAILURE;
    auto sprite_reset=std::make_unique<CartridgeRam>(); sprite_reset->bytes.fill(0xa5);
    finish_sprite_attribute_reset_in_work_ram(*sprite_reset);
    if (sprite_reset->bytes[0x5aff]!=0xa5 || sprite_reset->bytes[0x5b00]!=0 || sprite_reset->bytes[0x5b01]!=0 ||
        sprite_reset->bytes[0x5b02]!=1 || sprite_reset->bytes[0x5b03]!=0x7c || sprite_reset->bytes[0x5b04]!=0xa5)
        return EXIT_FAILURE;
    auto delay_init=std::make_unique<CartridgeRam>(); delay_init->bytes.fill(0x55);
    delay_init->bytes[0x1502]=0; delay_init->bytes[0x1503]=0;
    const auto init_zero=initialize_player_initial_delay_in_work_ram(*delay_init,0x101494);
    if (!init_zero || *init_zero!=0x92e58 || delay_init->bytes[0x1512]!=0 || delay_init->bytes[0x1513]!=0 ||
        delay_init->bytes[0x14c4]!=0 || delay_init->bytes[0x14cb]!=0 || delay_init->bytes[0x1495]!=9 ||
        delay_init->bytes[0x1496]!=0x2e || delay_init->bytes[0x1497]!=0x58) return EXIT_FAILURE;
    delay_init->bytes[0x1502]=0x80; delay_init->bytes[0x1503]=0;
    if (!initialize_player_initial_delay_in_work_ram(*delay_init,0x101494) || delay_init->bytes[0x1513]!=0x0f)
        return EXIT_FAILURE;
    const auto init_before=std::make_unique<CartridgeRam>(*delay_init);
    if (initialize_player_initial_delay_in_work_ram(*delay_init,0x10ff82) ||
        initialize_player_initial_delay_in_work_ram(*delay_init,0x101495) || delay_init->bytes!=init_before->bytes)
        return EXIT_FAILURE;
    delay_init->bytes[0x1502]=0; delay_init->bytes[0x1503]=0;
    const auto first_slot=initialize_and_tick_player_initial_delay_in_work_ram(*delay_init,0x101494);
    if (!first_slot || !first_slot->allocation_called || first_slot->timer_7e!=0xffff ||
        first_slot->continuation!=0x92e70 || delay_init->bytes[0x1512]!=0xff || delay_init->bytes[0x1513]!=0xff)
        return EXIT_FAILURE;
    delay_init->bytes[0x1503]=1;
    const auto second_slot=initialize_and_tick_player_initial_delay_in_work_ram(*delay_init,0x101494);
    if (!second_slot || second_slot->allocation_called || second_slot->timer_7e!=14 ||
        second_slot->continuation!=0x92eec || delay_init->bytes[0x1512]!=0 || delay_init->bytes[0x1513]!=14)
        return EXIT_FAILURE;
    const auto chain_before=std::make_unique<CartridgeRam>(*delay_init);
    if (initialize_and_tick_player_initial_delay_in_work_ram(*delay_init,0x10ff82) || delay_init->bytes!=chain_before->bytes)
        return EXIT_FAILURE;
    auto expired_ram=std::make_unique<CartridgeRam>(); expired_ram->bytes[0x1525]=3; expired_ram->bytes[0x1530]=6;
    const auto expired=apply_player_initial_delay_expired_in_work_ram(*expired_ram,0x101494,{});
    if (!expired || expired->handler!=0x9327a || expired->extra_spawn || expired_ram->bytes[0x1495]!=9 ||
        expired_ram->bytes[0x1496]!=0x32 || expired_ram->bytes[0x1497]!=0x7a || expired_ram->bytes[0x1517]!=0x78 ||
        expired_ram->bytes[0x14f8]!=0x88 || expired_ram->bytes[0x14f9]!=0x34 || expired_ram->bytes[0x1530]!=6) return EXIT_FAILURE;
    expired_ram->bytes[0x1530]=0; const auto expired_before=std::make_unique<CartridgeRam>(*expired_ram);
    if (apply_player_initial_delay_expired_in_work_ram(*expired_ram,0x101494,{}) ||
        apply_player_initial_delay_expired_in_work_ram(*expired_ram,0x10ff64,{}) || expired_ram->bytes!=expired_before->bytes)
        return EXIT_FAILURE;
    std::vector<std::uint8_t> spawn_table(0x92f0c);
    spawn_table[0x92ef8]=0x12; spawn_table[0x92ef9]=0x34;
    spawn_table[0x92efa]=0x56; spawn_table[0x92efb]=0x78;
    expired_ram->bytes[0x1530]=1;
    const auto spawn=apply_player_initial_delay_expired_in_work_ram(*expired_ram,0x101494,spawn_table);
    if (!spawn || !spawn->extra_spawn || spawn->extra_spawn->handler!=0x12345678 ||
        spawn->extra_spawn->allocation_call!=0x2344 || expired_ram->bytes[0x1530]!=1) return EXIT_FAILURE;
    expired_ram->bytes[0x1530]=2;
    const auto empty_spawn=apply_player_initial_delay_expired_in_work_ram(*expired_ram,0x101494,spawn_table);
    if (!empty_spawn || !empty_spawn->field_9c_written || empty_spawn->extra_spawn || expired_ram->bytes[0x1530]!=0)
        return EXIT_FAILURE;
    auto initial_delay_ram=std::make_unique<CartridgeRam>(); initial_delay_ram->bytes[0x1513]=1;
    const auto initial_delay_one=tick_player_initial_delay_in_work_ram(*initial_delay_ram,0x101494);
    const auto initial_delay_zero=tick_player_initial_delay_in_work_ram(*initial_delay_ram,0x101494);
    if (!initial_delay_one || initial_delay_one->allocation_called || initial_delay_one->timer_7e!=0 ||
        !initial_delay_zero || !initial_delay_zero->allocation_called || initial_delay_zero->timer_7e!=0xffff ||
        initial_delay_ram->bytes[0x1512]!=0xff || initial_delay_ram->bytes[0x1513]!=0xff) return EXIT_FAILURE;
    const auto initial_delay_before=std::make_unique<CartridgeRam>(*initial_delay_ram);
    if (tick_player_initial_delay_in_work_ram(*initial_delay_ram,0x10ff82) || initial_delay_ram->bytes!=initial_delay_before->bytes)
        return EXIT_FAILURE;
    auto initial_finish_ram=std::make_unique<CartridgeRam>(); initial_finish_ram->bytes.fill(0x55);
    const auto initial_finish=finish_player_initial_entry_in_work_ram(*initial_finish_ram,0x101494);
    if (!initial_finish || *initial_finish!=0x92c60 || initial_finish_ram->bytes[0x150c]!=0 ||
        initial_finish_ram->bytes[0x150d]!=0 || initial_finish_ram->bytes[0x1495]!=9 ||
        initial_finish_ram->bytes[0x1496]!=0x2c || initial_finish_ram->bytes[0x1497]!=0x60) return EXIT_FAILURE;
    const auto initial_finish_before=std::make_unique<CartridgeRam>(*initial_finish_ram);
    if (finish_player_initial_entry_in_work_ram(*initial_finish_ram,0x10ff88) ||
        initial_finish_ram->bytes!=initial_finish_before->bytes) return EXIT_FAILURE;
    auto spawn_reset_ram=std::make_unique<CartridgeRam>(); spawn_reset_ram->bytes.fill(0x55);
    spawn_reset_ram->bytes[0x1502]=0x12; spawn_reset_ram->bytes[0x1503]=0x35;
    spawn_reset_ram->bytes[0x1525]=0; spawn_reset_ram->bytes[0x14a7]=0xff; spawn_reset_ram->bytes[0x14a8]=1;
    const auto spawn_reset=reset_player_initial_spawn_in_work_ram(*spawn_reset_ram,0x101494);
    if (!spawn_reset || spawn_reset->next_call!=0x23ba || spawn_reset_ram->bytes[0x14a7]!=0xfe || spawn_reset_ram->bytes[0x14a8]!=0x81 ||
        spawn_reset_ram->bytes[0x1530]!=0 || spawn_reset_ram->bytes[0xc343]!=0 || spawn_reset_ram->bytes[0xc341]!=0 ||
        spawn_reset_ram->bytes[0xc347]!=0xff || spawn_reset_ram->bytes[0xc34e]!=0xff || spawn_reset_ram->bytes[0xc34f]!=0xff)
        return EXIT_FAILURE;
    spawn_reset_ram->bytes[0x1525]=1; spawn_reset_ram->bytes[0xc347]=0x44; spawn_reset_ram->bytes[0xc34f]=0x33;
    const auto spawn_keep=reset_player_initial_spawn_in_work_ram(*spawn_reset_ram,0x101494);
    if (!spawn_keep || spawn_keep->weapon.resets_to_handgun || spawn_reset_ram->bytes[0xc347]!=0x44 || spawn_reset_ram->bytes[0xc34f]!=0x33)
        return EXIT_FAILURE;
    const auto spawn_reset_before=std::make_unique<CartridgeRam>(*spawn_reset_ram);
    if (reset_player_initial_spawn_in_work_ram(*spawn_reset_ram,0x10c300) ||
        reset_player_initial_spawn_in_work_ram(*spawn_reset_ram,0x10ff64) || spawn_reset_ram->bytes!=spawn_reset_before->bytes)
        return EXIT_FAILURE;
    auto weapon_reset_ram=std::make_unique<CartridgeRam>(); weapon_reset_ram->bytes.fill(0x55);
    weapon_reset_ram->bytes[0x1502]=0; weapon_reset_ram->bytes[0x1503]=1;
    const auto weapon_reset=reset_player_weapons_in_work_ram(*weapon_reset_ram,0x101494);
    if (!weapon_reset || weapon_reset_ram->bytes[0x1525]!=0 || weapon_reset_ram->bytes[0x1526]!=0xff ||
        weapon_reset_ram->bytes[0x1527]!=0 || weapon_reset_ram->bytes[0x152c]!=0 || weapon_reset_ram->bytes[0xc349]!=10 ||
        weapon_reset_ram->bytes[0xc34b]!=1 || weapon_reset_ram->bytes[0xc352]!=0 || weapon_reset_ram->bytes[0xc353]!=0 ||
        weapon_reset_ram->bytes[0xc348]!=0x55 || weapon_reset->helper_09280e_target!=0x9280e) return EXIT_FAILURE;
    auto invalid_weapon=std::make_unique<CartridgeRam>(*weapon_reset_ram); invalid_weapon->bytes[0x1503]=2;
    const auto invalid_weapon_before=std::make_unique<CartridgeRam>(*invalid_weapon);
    if (reset_player_weapons_in_work_ram(*invalid_weapon,0x101494) || reset_player_weapons_in_work_ram(*invalid_weapon,0x10c300) ||
        invalid_weapon->bytes!=invalid_weapon_before->bytes) return EXIT_FAILURE;
    auto prelude_ram=std::make_unique<CartridgeRam>(); prelude_ram->bytes[0x1503]=9;
    prelude_ram->bytes[0x14a8]=0x11; prelude_ram->bytes[0x14ef]=0x20;
    const auto prelude=initialize_player_entry_prelude_in_work_ram(*prelude_ram,0x101494,0xabcd0000);
    if (!prelude || prelude->d0!=0xabcd0009 || prelude_ram->bytes[0x14a8]!=0x91 || prelude_ram->bytes[0x14ef]!=0x22 ||
        prelude_ram->bytes[0x14f8]!=0x88 || prelude_ram->bytes[0x14f9]!=0x34 || prelude_ram->bytes[0x14b2]!=0x88 ||
        prelude_ram->bytes[0x14b3]!=0x34 || prelude_ram->bytes[0x14e5]!=0x0f || prelude_ram->bytes[0x14e6]!=0x77 ||
        prelude_ram->bytes[0x14e7]!=0x14) return EXIT_FAILURE;
    const auto prelude_before=std::make_unique<CartridgeRam>(*prelude_ram);
    if (initialize_player_entry_prelude_in_work_ram(*prelude_ram,0x10ff92,0) || prelude_ram->bytes!=prelude_before->bytes)
        return EXIT_FAILURE;
    auto initial_chain_ram=std::make_unique<CartridgeRam>(); initial_chain_ram->bytes[0x1503]=1;
    initial_chain_ram->bytes[0x14a8]=0x11; initial_chain_ram->bytes[0x14ef]=0x20;
    const auto initial_chain=initialize_player_entry_through_weapon_reset(*initial_chain_ram,0x101494,0xabcd1234);
    if (!initial_chain || initial_chain->prelude.d0!=0xabcd0001 || initial_chain_ram->bytes[0x14a8]!=0x91 ||
        initial_chain_ram->bytes[0x14ef]!=0x22 || initial_chain_ram->bytes[0x1526]!=0xff || initial_chain_ram->bytes[0xc349]!=10 ||
        initial_chain_ram->bytes[0xc34b]!=1 || initial_chain->reset.helper_09280e_target!=0x9280e) return EXIT_FAILURE;
    auto invalid_chain=std::make_unique<CartridgeRam>(); invalid_chain->bytes[0x1503]=2;
    const auto invalid_chain_before=std::make_unique<CartridgeRam>(*invalid_chain);
    if (initialize_player_entry_through_weapon_reset(*invalid_chain,0x101494,0) ||
        initialize_player_entry_through_weapon_reset(*invalid_chain,0x10c300,0) || invalid_chain->bytes!=invalid_chain_before->bytes)
        return EXIT_FAILURE;
    auto mode_ram=std::make_unique<CartridgeRam>(); mode_ram->bytes[0x150c]=0x27;
    const auto mode_one=dispatch_player_initial_mode_in_work_ram(*mode_ram,0x101494,0xabcd0001,0);
    if (!mode_one || mode_one->field_78_write_count!=2 || mode_ram->bytes[0x150c]!=0xff ||
        mode_ram->bytes[0x1495]!=9 || mode_ram->bytes[0x1496]!=0x39 || mode_ram->bytes[0x1497]!=0x0a) return EXIT_FAILURE;
    const auto mode_four=dispatch_player_initial_mode_in_work_ram(*mode_ram,0x101494,4,0xabcd1234);
    if (!mode_four || !mode_four->field_7e_written || mode_ram->bytes[0x1512]!=0x12 || mode_ram->bytes[0x1513]!=0x34 ||
        mode_ram->bytes[0x1496]!=0x2d || mode_ram->bytes[0x1497]!=0xd8) return EXIT_FAILURE;
    const auto mode_before=std::make_unique<CartridgeRam>(*mode_ram);
    if (dispatch_player_initial_mode_in_work_ram(*mode_ram,0x10ff64,0,0) || mode_ram->bytes!=mode_before->bytes)
        return EXIT_FAILURE;
    auto timer_ram=std::make_unique<CartridgeRam>(); timer_ram->bytes[0x1517]=0x12;
    timer_ram->bytes[0x152c]=4; timer_ram->bytes[0x14ab]=0x17; timer_ram->bytes[0x14ac]=0x18;
    const auto timer_result=update_player_post_timer_in_work_ram(*timer_ram,0x101494);
    if (!timer_result || timer_ram->bytes[0x1517]!=0x11 || timer_ram->bytes[0x14a8]!=0x40 || timer_ram->bytes[0x14a6]!=0x18)
        return EXIT_FAILURE;
    const auto timer_before=std::make_unique<CartridgeRam>(*timer_ram);
    if (update_player_post_timer_in_work_ram(*timer_ram,0x10ffff) || timer_ram->bytes!=timer_before->bytes) return EXIT_FAILURE;
    auto status_ram_test=std::make_unique<CartridgeRam>(); status_ram_test->bytes[0x1503]=1;
    status_ram_test->bytes[0xe7e9]=1; status_ram_test->bytes[0x14a8]=0x80; status_ram_test->bytes[0x14ec]=0x55;
    const auto status_result=resolve_player_post_status_in_work_ram(*status_ram_test,0x101494);
    if (!status_result || !status_result->slot.carry || status_result->slot.selected_address!=0x10e7e6 ||
        status_ram_test->bytes[0x14a8]!=0x40 || status_ram_test->bytes[0x14ec]!=0) return EXIT_FAILURE;
    const auto status_before=std::make_unique<CartridgeRam>(*status_ram_test);
    if (resolve_player_post_status_in_work_ram(*status_ram_test,0x10e7d0) ||
        resolve_player_post_status_in_work_ram(*status_ram_test,0x10eff0) || status_ram_test->bytes!=status_before->bytes)
        return EXIT_FAILURE;
    const std::array<std::uint8_t,16> transition_table{0xff,1,2,3,0,1,2,3,0,0xff,0xff,3,0,0xff,0xff,0xff};
    auto transition_ram=std::make_unique<CartridgeRam>();
    transition_ram->bytes[0x1526]=3; transition_ram->bytes[0x1503]=1;
    transition_ram->bytes[0x14a8]=0x81; transition_ram->bytes[0x14ec]=0x58;
    const auto transition_state3=dispatch_player_post_transition_in_work_ram(*transition_ram,0x101494,transition_table);
    if (!transition_state3 || !transition_state3->three || transition_ram->bytes[0x1525]!=3 || transition_ram->bytes[0x1526]!=0xff ||
        transition_ram->bytes[0xc347]!=0xff || transition_ram->bytes[0xc34e]!=0xff || transition_ram->bytes[0xc34f]!=0xff ||
        transition_ram->bytes[0x14a8]!=0x41 || transition_ram->bytes[0x14ec]!=0 || transition_ram->bytes[0x1517]!=0x14 ||
        transition_ram->bytes[0x1495]!=9 || transition_ram->bytes[0x1496]!=0x31 || transition_ram->bytes[0x1497]!=0x6a) return EXIT_FAILURE;
    auto unsupported_transition=std::make_unique<CartridgeRam>();
    unsupported_transition->bytes[0x1526]=1; unsupported_transition->bytes[0x14a7]=0x40;
    unsupported_transition->bytes[0x150f]=9; unsupported_transition->bytes[0x1510]=0x4e; unsupported_transition->bytes[0x1511]=0xf0;
    const auto unsupported_before=std::make_unique<CartridgeRam>(*unsupported_transition);
    if (dispatch_player_post_transition_in_work_ram(*unsupported_transition,0x101494,transition_table) ||
        dispatch_player_post_transition_in_work_ram(*unsupported_transition,0x10c300,transition_table) ||
        unsupported_transition->bytes!=unsupported_before->bytes) return EXIT_FAILURE;
    auto masked_transition=std::make_unique<CartridgeRam>(*unsupported_transition);
    masked_transition->bytes[0x14a8]=0x81; masked_transition->bytes[0x152d]=0x80; masked_transition->bytes[0x152e]=0xff;
    masked_transition->bytes[0xc346]=0xff; masked_transition->bytes[0xe7d7]=3; masked_transition->bytes[0xe7d9]=2;
    const auto mask_dispatch=dispatch_player_post_transition_with_mask_in_work_ram(*masked_transition,0x101494,transition_table);
    if (!mask_dispatch || !mask_dispatch->mask || mask_dispatch->mask->d0!=0x00020003 ||
        masked_transition->bytes[0x1525]!=1 || masked_transition->bytes[0x1526]!=0xff || masked_transition->bytes[0x152b]!=6 ||
        masked_transition->bytes[0x14a8]!=0xb1 || masked_transition->bytes[0x152d]!=0x83 ||
        masked_transition->bytes[0x1495]!=9 || masked_transition->bytes[0x1496]!=0x3c || masked_transition->bytes[0x1497]!=0x44)
        return EXIT_FAILURE;
    auto masked_other=std::make_unique<CartridgeRam>(*unsupported_transition);
    masked_other->bytes[0x1525]=1; masked_other->bytes[0x1526]=0; masked_other->bytes[0x14a7]=0x41;
    masked_other->bytes[0x152e]=0xff; masked_other->bytes[0xc340]=2; masked_other->bytes[0xc342]=5; masked_other->bytes[0xc344]=4;
    for (int i=0;i<4;++i) masked_other->bytes[0xe7d6+i]=0xff;
    const auto mask_other=dispatch_player_post_transition_with_mask_in_work_ram(*masked_other,0x101494,transition_table);
    if (!mask_other || !mask_other->mask || mask_other->mask->d0!=0xffafffaf || masked_other->bytes[0x1525]!=0 ||
        masked_other->bytes[0x1526]!=0xff || masked_other->bytes[0x14a8]!=0x30 || masked_other->bytes[0x152c]!=8 ||
        masked_other->bytes[0x152d]!=0xaf || masked_other->bytes[0x1495]!=9 || masked_other->bytes[0x1496]!=0x3c ||
        masked_other->bytes[0x1497]!=0x20) return EXIT_FAILURE;
    auto masked_slot_one=std::make_unique<CartridgeRam>(*unsupported_transition); masked_slot_one->bytes[0x1503]=1;
    masked_slot_one->bytes[0x152e]=0xff; masked_slot_one->bytes[0xc347]=0xff;
    masked_slot_one->bytes[0xe7dd]=3; masked_slot_one->bytes[0xe7df]=2;
    const auto slot_one_dispatch=dispatch_player_post_transition_with_mask_in_work_ram(*masked_slot_one,0x101494,transition_table);
    if (!slot_one_dispatch || !slot_one_dispatch->mask || slot_one_dispatch->mask->mask_address!=0x10e7dc ||
        slot_one_dispatch->mask->d0!=0x00020003 || masked_slot_one->bytes[0x1497]!=0x44) return EXIT_FAILURE;
    auto helper_free=std::make_unique<CartridgeRam>(); helper_free->bytes[0x1526]=2; helper_free->bytes[0x14a7]=0x40;
    const auto helper_free_dispatch=dispatch_player_post_transition_with_mask_in_work_ram(*helper_free,0x101494,transition_table);
    if (!helper_free_dispatch || helper_free_dispatch->mask || !helper_free_dispatch->dispatch.two ||
        helper_free->bytes[0x1495]!=9 || helper_free->bytes[0x1496]!=0x37 || helper_free->bytes[0x1497]!=0x36) return EXIT_FAILURE;
    auto invalid_masked=std::make_unique<CartridgeRam>(*unsupported_transition); invalid_masked->bytes[0x1503]=2;
    const auto invalid_masked_before=std::make_unique<CartridgeRam>(*invalid_masked);
    if (dispatch_player_post_transition_with_mask_in_work_ram(*invalid_masked,0x101494,transition_table) ||
        dispatch_player_post_transition_with_mask_in_work_ram(*invalid_masked,0x10e750,transition_table) ||
        invalid_masked->bytes!=invalid_masked_before->bytes) return EXIT_FAILURE;
    auto motion_ram=std::make_unique<CartridgeRam>(); motion_ram->bytes[0x5b0a]=3;
    const auto initialized_motion=initialize_child_motion_in_work_ram(*motion_ram,0x101494,0x101b24,0,0x10);
    if (!initialized_motion || initialized_motion->node.local_y!=0x100000 || initialized_motion->node.world_y!=0x100000 ||
        initialized_motion->node.previous_y!=0x100000 || initialized_motion->node.stamp!=3 ||
        motion_ram->bytes[0x1b51]!=0x10 || motion_ram->bytes[0x1b5e]!=0xe7 || motion_ram->bytes[0x1b5f]!=0x6a ||
        motion_ram->bytes[0x1b70]!=3) return EXIT_FAILURE;
    const auto before_invalid_motion=std::make_unique<CartridgeRam>(*motion_ram);
    if (initialize_child_motion_in_work_ram(*motion_ram,0x101b24,0x101b24,0,0) ||
        initialize_child_motion_in_work_ram(*motion_ram,0x10e742,0x101b24,0,0) ||
        initialize_child_motion_in_work_ram(*motion_ram,0x101494,0x10ffb4,0,0) || motion_ram->bytes!=before_invalid_motion->bytes)
        return EXIT_FAILURE;
    const auto rejected=plan_object_allocation({0xabcd002c,0x12345678,0x964be,0,0,0,0,0x2c,0,0});
    const auto allocated=plan_object_allocation({0xabcd002c,0x12345678,0x964be,0x1013ec,0x101b24,0x101c00,0x1013ec,0x30,0xffff,0x42});
    const auto aliased=plan_object_allocation({0x2c,0,0x964be,0x1013ec,0x1013ec,0,0x1013ec,0x30,0,0});
    if (!rejected || rejected->a0!=0x1015e4 || rejected->d7!=0x12345600 || rejected->carry || rejected->write_count!=0 ||
        !allocated || allocated->a0!=0x101b24 || allocated->a1!=0x1013ec || allocated->a5!=0x108000 ||
        allocated->d0!=0xabcd0000 || !allocated->carry || allocated->write_count!=10 ||
        allocated->writes[0].address!=0x105acc || allocated->writes[0].value!=0x101c00 ||
        allocated->writes[1].address!=0x105ad0 || allocated->writes[1].value!=0x2f ||
        allocated->writes[9].address!=0x101b8a || allocated->writes[9].value!=0x42 || aliased) return EXIT_FAILURE;
    auto allocation_storage=std::make_unique<CartridgeRam>(); auto& allocation_ram=*allocation_storage;
    const auto allocation_put32=[&](std::uint32_t address,std::uint32_t value) {
        for (int i=0;i<4;++i) allocation_ram.bytes[address-0x100000+i]=static_cast<std::uint8_t>(value>>(24-8*i));
    };
    allocation_put32(0x105acc,0x101b24); allocation_ram.bytes[0x5ad1]=0x30;
    allocation_put32(0x101b2c,0x101c00); allocation_put32(0x1013f4,0x1013ec);
    allocation_ram.bytes[0x13fc]=0xff; allocation_ram.bytes[0x13fd]=0xff; allocation_ram.bytes[0x1452]=0x42;
    auto spawned_ram=std::make_unique<CartridgeRam>(allocation_ram); spawned_ram->bytes[0x1500]=0xbe; spawned_ram->bytes[0x1501]=0xef;
    const auto spawned=allocate_player_post_spawn(*spawned_ram,0x101494,0xabcd1234,0x12345678);
    if (!spawned || spawned->allocation.a0!=0x101b24 || spawned->allocation.d0!=0xabcd0000 ||
        spawned_ram->bytes[0x1b90]!=0xbe || spawned_ram->bytes[0x1b91]!=0xef ||
        spawned->followup.first_callback!=0x2f9c || spawned->followup.second_callback!=0x2ffa) return EXIT_FAILURE;
    auto initialized_ram=std::make_unique<CartridgeRam>(allocation_ram);
    initialized_ram->bytes[0x1500]=0xbe; initialized_ram->bytes[0x1501]=0xef;
    initialized_ram->bytes[0x14a7]=0xfd; initialized_ram->bytes[0x1b37]=0xaa;
    const auto initialized=initialize_player_post_spawn(*initialized_ram,0x101494,0xabcd1234,0x12345678);
    if (!initialized || initialized->spawn.allocation.a0!=0x101b24 || initialized->flags.d0!=0xabcd0001 ||
        initialized->flags.child_flags_13!=1 || initialized->flags.zero || initialized_ram->bytes[0x1b37]!=1 ||
        initialized_ram->bytes[0x1b90]!=0xbe || initialized_ram->bytes[0x1b91]!=0xef) return EXIT_FAILURE;
    auto completed_ram=std::make_unique<CartridgeRam>(allocation_ram); completed_ram->bytes[0x14a7]=0xfd;
    completed_ram->bytes[0x1500]=0xbe; completed_ram->bytes[0x1501]=0xef; completed_ram->bytes[0x5b0a]=3;
    const auto completed=complete_player_post_spawn(*completed_ram,0x101494,0xabcd1234,0x12345678);
    if (!completed || completed->initialized.flags.child_flags_13!=1 || completed->motion.parent_address!=0x10e76a ||
        completed->motion.node.world_y!=0x100000 || completed_ram->bytes[0x1b37]!=1 ||
        completed_ram->bytes[0x1b90]!=0xbe || completed_ram->bytes[0x1b91]!=0xef || completed_ram->bytes[0x1b70]!=3)
        return EXIT_FAILURE;
    auto motion_alias_ram=std::make_unique<CartridgeRam>(allocation_ram);
    for (int i=0;i<4;++i) motion_alias_ram->bytes[0x5acc+i]=static_cast<std::uint8_t>(0x10e750U>>(24-8*i));
    const auto before_motion_alias=std::make_unique<CartridgeRam>(*motion_alias_ram);
    if (complete_player_post_spawn(*motion_alias_ram,0x101494,0,0) || motion_alias_ram->bytes!=before_motion_alias->bytes)
        return EXIT_FAILURE;
    auto rejected_spawn_ram=std::make_unique<CartridgeRam>(); rejected_spawn_ram->bytes[0x1500]=0x12; rejected_spawn_ram->bytes[0x1501]=0x34;
    const auto rejected_spawn=allocate_player_post_spawn(*rejected_spawn_ram,0x101494,0,0x12345678);
    if (!rejected_spawn || rejected_spawn->allocation.a0!=0x1015e4 || rejected_spawn->allocation.carry ||
        rejected_spawn_ram->bytes[0x1650]!=0x12 || rejected_spawn_ram->bytes[0x1651]!=0x34) return EXIT_FAILURE;
    rejected_spawn_ram->bytes[0x14a7]=0xfe;
    const auto initialized_rejected=initialize_player_post_spawn(*rejected_spawn_ram,0x101494,0xabcd0000,0x12345678);
    if (!initialized_rejected || initialized_rejected->spawn.allocation.a0!=0x1015e4 ||
        initialized_rejected->flags.d0!=0xabcd0002 || rejected_spawn_ram->bytes[0x15f7]!=2) return EXIT_FAILURE;
    const auto completed_rejected=complete_player_post_spawn(*rejected_spawn_ram,0x101494,0xabcd0000,0x12345678);
    if (!completed_rejected || completed_rejected->initialized.spawn.allocation.a0!=0x1015e4 ||
        completed_rejected->initialized.flags.child_flags_13!=2 || completed_rejected->motion.node.world_y!=0x100000 ||
        rejected_spawn_ram->bytes[0x15f7]!=2 || rejected_spawn_ram->bytes[0x1650]!=0x12 || rejected_spawn_ram->bytes[0x1651]!=0x34)
        return EXIT_FAILURE;
    const auto invalid_spawn_before=std::make_unique<CartridgeRam>(*rejected_spawn_ram);
    if (allocate_player_post_spawn(*rejected_spawn_ram,0x10ffff,0,0) || rejected_spawn_ram->bytes!=invalid_spawn_before->bytes)
        return EXIT_FAILURE;
    if (initialize_player_post_spawn(*rejected_spawn_ram,0x10ffff,0,0) || rejected_spawn_ram->bytes!=invalid_spawn_before->bytes)
        return EXIT_FAILURE;
    const auto allocated_ram=allocate_object_in_work_ram(allocation_ram,0xabcd002c,0x12345678,0x964be,0x1013ec);
    if (!allocated_ram || !allocated_ram->carry || allocation_ram.bytes[0x5ad1]!=0x2f ||
        allocation_ram.bytes[0x1b24]!=0 || allocation_ram.bytes[0x1b25]!=9 || allocation_ram.bytes[0x1b26]!=0x64 ||
        allocation_ram.bytes[0x1b27]!=0xbe || allocation_ram.bytes[0x1b8a]!=0x42 ||
        allocation_ram.bytes[0x1b34]!=0 || allocation_ram.bytes[0x1b35]!=0) return EXIT_FAILURE;
    auto aliased_storage=std::make_unique<CartridgeRam>(); auto& aliased_ram=*aliased_storage; aliased_ram.bytes[0x5ad1]=0x30;
    for (int i=0;i<4;++i) {
        aliased_ram.bytes[0x5acc+i]=static_cast<std::uint8_t>(0x1013ecU>>(24-8*i));
        aliased_ram.bytes[0x13f4+i]=static_cast<std::uint8_t>(0x1013ecU>>(24-8*i));
    }
    const auto alias_before=std::make_unique<CartridgeRam>(aliased_ram);
    if (allocate_object_in_work_ram(aliased_ram,0x2c,0,0x964be,0x1013ec) || aliased_ram.bytes!=alias_before->bytes) return EXIT_FAILURE;
    CartridgeRam empty_allocation{}; const auto empty_before=empty_allocation;
    const auto rejected_ram=allocate_object_in_work_ram(empty_allocation,0x2c,0x12345678,0x964be,0);
    if (!rejected_ram || rejected_ram->a0!=0x1015e4 || rejected_ram->d7!=0x12345600 || empty_allocation.bytes!=empty_before.bytes) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int main() {
    if (test_post_spawn()!=EXIT_SUCCESS) return EXIT_FAILURE;
    for (const std::uint8_t initial : {std::uint8_t{0}, std::uint8_t{0x55}, std::uint8_t{0xFF}}) {
        CartridgeRam ram;
        ram.bytes.fill(initial);
        const auto before = ram;
        coin_sound_entry(ram);
        for (std::size_t i = 0; i < ram.bytes.size(); ++i) {
            const auto expected = i == 0xF002 ? std::uint8_t{0xFF} : before.bytes[i];
            if (ram.bytes[i] != expected) {
                std::cerr << "Coin entry changed unexpected RAM byte " << i << '\n';
                return EXIT_FAILURE;
            }
        }
        const auto after_coin = ram;
        demo_end_entry(ram);
        if (ram.bytes != after_coin.bytes) {
            std::cerr << "Demo-end entry changed RAM\n";
            return EXIT_FAILURE;
        }
    }
    CartridgeRam ram{};
    ram.bytes[0xF002] = 0xD3;
    ram.bytes[0x5AF9] = 5;
    ram.bytes[0x5AFB] = 6;
    ram.bytes[0x5ADD] = 0x42;
    auto result = dispatch_sound(ram, 0xA5);
    if (!result.valid || result.command != 0x0F || ram.bytes[0xF002] != 0x53 ||
        ram.bytes[0x5AFD] != 0xA5 || ram.bytes[0x5AF9] != 5) return EXIT_FAILURE;
    result = dispatch_sound(ram, 0x62);
    if (!result.valid || result.command != 0x42 || ram.bytes[0x5AF9] != 6 || ram.bytes[0x5AFD] != 0x62) return EXIT_FAILURE;
    result = dispatch_sound(ram, 0x19);
    if (!result.valid || result.command.has_value() || ram.bytes[0x5AFD] != 0x19) return EXIT_FAILURE;
    ram.bytes[0x5AF9] = 31;
    ram.bytes[0x5AFB] = 0;
    ram.bytes[0x5AF7] = 0x91;
    result = dispatch_sound(ram, 0x20);
    if (!result.valid || result.command != 0x91 || ram.bytes[0x5AF9] != 0) return EXIT_FAILURE;
    ram.bytes[0x5AF8] = 1;
    const auto before_invalid = ram;
    result = dispatch_sound(ram, 0xFF);
    if (result.valid || ram.bytes != before_invalid.bytes) return EXIT_FAILURE;

    CartridgeRam queue{};
    queue.bytes[0xF002] = 0xFF;
    initialize_sound_queue(queue);
    if (queue.bytes[0xF002] != 0x7F || queue.bytes[0x5AFB] != 2 ||
        queue.bytes[0x5AD8] != 3 || queue.bytes[0x5AD9] != 0x0F || queue.bytes[0x5AFC] != 0x0F) return EXIT_FAILURE;
    const auto before_duplicate = queue;
    if (enqueue_sound(queue, 0x0F) != QueueResult::duplicate || queue.bytes != before_duplicate.bytes) return EXIT_FAILURE;
    if (enqueue_sound(queue, 0xE1) != QueueResult::queued || queue.bytes[0x5ADA] != 0xE1 ||
        queue.bytes[0x5AFB] != 3 || queue.bytes[0x5AFC] != 0x0F) return EXIT_FAILURE;
    queue.bytes[0x5AF9] = 4;
    if (enqueue_sound(queue, 0x10) != QueueResult::full || queue.bytes[0x5ADB] != 0x10 ||
        queue.bytes[0x5AFB] != 3 || queue.bytes[0x5AFC] != 0xFF) return EXIT_FAILURE;
    queue.bytes[0x5AF9] = 1;
    queue.bytes[0x5AFB] = 31;
    if (enqueue_sound(queue, 0xE2) != QueueResult::queued || queue.bytes[0x5AF7] != 0xE2 || queue.bytes[0x5AFB] != 0) return EXIT_FAILURE;
    queue.bytes[0x5AFA] = 1;
    const auto before_invalid_queue = queue;
    if (enqueue_sound(queue, 0x11) != QueueResult::invalid_index || queue.bytes != before_invalid_queue.bytes) return EXIT_FAILURE;
    CartridgeRam no_coin{};
    initialize_sound_queue(no_coin);
    if (no_coin.bytes[0x5AFB] != 1 || no_coin.bytes[0x5AD8] != 3 || no_coin.bytes[0x5AFC] != 3) return EXIT_FAILURE;

    CartridgeRam request_ram{};
    request_ram.bytes[0x5AFC] = 0xFF;
    auto filtered = [&](std::uint16_t command, std::uint8_t bios) {
        const auto before = request_ram;
        const auto outcome = request_sound(request_ram, command, bios);
        return outcome == SoundRequestResult::filtered && request_ram.bytes == before.bytes;
    };
    for (auto command : {0x0020, 0x0120, 0x0220, 0x0320, 0x2000, 0x101F}) {
        if (command == 0x0020) continue; // Valid unless the game-mode guard is set.
        if (!filtered(static_cast<std::uint16_t>(command), 0)) return EXIT_FAILURE;
    }
    request_ram.bytes[0x0088] = 1;
    if (!filtered(0x0020, 0) || !filtered(0x1020, 0)) return EXIT_FAILURE;
    request_ram.bytes[0xFD8D] = 1;
    request_ram.bytes[0xFD82] = 1;
    if (!filtered(0x1020, 1)) return EXIT_FAILURE;
    request_ram.bytes[0xFD82] = 0;
    request_ram.bytes[0x5AFF] = 1;
    if (!filtered(0x1020, 0)) return EXIT_FAILURE;
    request_ram.bytes[0x5AFF] = 0;
    if (request_sound(request_ram, 0x10E1, 0) != SoundRequestResult::processed ||
        request_ram.bytes[0x5AD8] != 0x10 || request_ram.bytes[0x5AD9] != 0xE1 ||
        request_ram.bytes[0x5AFB] != 2) return EXIT_FAILURE;
    request_ram.bytes[0x5AFA] = 1;
    const auto before_bad_request = request_ram;
    if (request_sound(request_ram, 0x10E1, 0) != SoundRequestResult::invalid_index || request_ram.bytes != before_bad_request.bytes) return EXIT_FAILURE;

    CartridgeRam status_ram{};
    status_ram.bytes[0x5AFD] = 0x81;
    if (poll_sound_status(status_ram) != 0 || status_ram.bytes[0x5AFE] != 0x81) return EXIT_FAILURE;
    if (poll_sound_status(status_ram) != 0xFF) return EXIT_FAILURE;
    status_ram.bytes[0x5AFD] = 0xFE;
    if (poll_sound_status(status_ram) != 0x3F || status_ram.bytes[0x5AFE] != 0xFE) return EXIT_FAILURE;
    status_ram.bytes[0x5AFD] = 0x7F;
    if (poll_sound_status(status_ram) != 0xFF || status_ram.bytes[0x5AFE] != 0x7F) return EXIT_FAILURE;

    for (int decimal = 0; decimal <= 99; ++decimal) {
        CartridgeRam player{};
        player.bytes[0xFDAF] = 1;
        player.bytes[0xFDB4] = 1;
        player.bytes[0xF003] = 1;
        player.bytes[4] = static_cast<std::uint8_t>(((decimal / 10) << 4) | (decimal % 10));
        if (!player_start_entry(player)) return EXIT_FAILURE;
        const auto expected = decimal == 0 ? 0 : (((decimal - 1) / 10) << 4) | ((decimal - 1) % 10);
        if (player.bytes[4] != expected || player.bytes[0xFDB4] != (decimal ? 1 : 0) ||
            player.bytes[0xF004] != (decimal ? 1 : 0) || player.bytes[0xFDAF] != (decimal ? 2 : 1)) return EXIT_FAILURE;
    }
    CartridgeRam player{};
    player.bytes[0xFDAF] = 1;
    player.bytes[0xFDB4] = 0x0F;
    player.bytes[0xF003] = 0x0F;
    player.bytes[0xF004] = 0x80;
    player.bytes[0xFDB7] = 1;
    player.bytes[0xFDB8] = 2;
    player.bytes[0xFDB9] = 3;
    player.bytes[4] = 0x10;
    if (!player_start_entry(player) || player.bytes[4] != 0x09 || player.bytes[0xFDB4] != 0x05 ||
        player.bytes[0xF004] != 0x85 || player.bytes[0xFDAF] != 2) return EXIT_FAILURE;
    if (commit_pending_players(player) != 0x85 || player.bytes[0xF004] != 0x80 ||
        player.bytes[0xFDB6] != 1 || player.bytes[0xFDB7] != 1 || player.bytes[0xFDB8] != 1 || player.bytes[0xFDB9] != 3 || player.bytes[0x0088] != 2) return EXIT_FAILURE;
    player.bytes[0xFDAF] = 0;
    player.bytes[0xFDB4] = 0xFF;
    if (!player_start_entry(player) || player.bytes[0xFDB4] != 0 || player.bytes[0xF004] != 0x80) return EXIT_FAILURE;
    player.bytes[0xFDAF] = 1;
    player.bytes[0xFDB4] = 1;
    player.bytes[0xF003] = 1;
    player.bytes[0xFDB6] = 0;
    player.bytes[4] = 0x1A;
    const auto before_bad_credit = player;
    if (player_start_entry(player) || player.bytes != before_bad_credit.bytes) return EXIT_FAILURE;
    player.bytes[0xFD82] = 1;
    if (!player_start_entry(player) || player.bytes[4] != 0x1A || player.bytes[0xFDB4] != 1) return EXIT_FAILURE;
    CartridgeRam active{};
    active.bytes[0xF003] = 3;
    if (players_active_or_pending(active) || active.bytes[0xF003] != 0) return EXIT_FAILURE;
    active.bytes[0xF003] = 3;
    active.bytes[0xF004] = 1;
    if (!players_active_or_pending(active) || active.bytes[0xF003] != 3) return EXIT_FAILURE;
    active.bytes[0xF004] = 0;
    active.bytes[0xFDB7] = 2;
    if (!players_active_or_pending(active) || active.bytes[0xF003] != 3) return EXIT_FAILURE;
    active.bytes[0xF004] = 0x80;
    request_players(active, 3);
    if (active.bytes[0xFDAF] != 2 || active.bytes[0xF004] != 0x83) return EXIT_FAILURE;
    CartridgeRam init;
    init.bytes.fill(0xA5);
    initialize_user_flag(init);
    initialize_frame_scheduler(init);
    for (size_t i = 0; i < init.bytes.size(); ++i) {
        const auto expected = i == 0xFD8B ? 2 :
            (i >= 0x008A && i <= 0x008D) ? 0 :
            i == 0x1092 ? 0 : i == 0x1093 || i == 0x1094 ? 0x10 : i == 0x1095 ? 0x92 : 0xA5;
        if (init.bytes[i] != expected) return EXIT_FAILURE;
    }
    const std::array<std::uint8_t, 12> descriptor = {0x00, 0x21, 0xcd, 0xf0, 0x00, 0x27, 0xd6, 0x98, 0x00, 0xf0, 0x00, 0x12};
    const auto map = parse_stage_map(descriptor, 0, 0x200000);
    if (!map || map->rom_address != 0x21CDF0 || map->auxiliary_address != 0x27D698 ||
        map->columns != 240 || map->rows != 18 || map->p2_offset != 0x11CDF0) return EXIT_FAILURE;
    if (parse_stage_map(descriptor, 1, 0x200000) || parse_stage_map(descriptor, 0, 0x11CDF0)) return EXIT_FAILURE;
    const std::array<std::uint8_t, 14> palette = {0, 0x10, 0x04, 0x02, 0, 0, 0, 0xff, 0x04, 0x02, 0, 0, 0xff, 0xff};
    const auto entries = parse_stage_palettes(palette, 0);
    if (!entries || entries->size() != 2 || (*entries)[0].slot != 0x10 || (*entries)[0].palette != 0x402 ||
        (*entries)[1].slot != 0xFF || (*entries)[1].palette != 0x402) return EXIT_FAILURE;
    if (parse_stage_palettes(std::span(palette).first(12), 0)) return EXIT_FAILURE;
    const StageMapDescriptor small_map{0x200000, 0, 2, 2, 0};
    const std::array<std::uint8_t, 16> cells = {0,1,0x10,0, 0,2,0x11,0, 0x12,0x34,0x22,0x33, 0,4,0x13,0};
    const auto cell = read_stage_cell(cells, small_map, 1, 0);
    if (!cell || cell->tile_low != 0x1234 || cell->palette_slot != 0x22 || cell->attributes != 0x33 || cell->tile_index != 0x31234) return EXIT_FAILURE;
    if (read_stage_cell(cells, small_map, 2, 0) || read_stage_cell(std::span(cells).first(10), small_map, 1, 0)) return EXIT_FAILURE;
    const auto visible = clip_stage_rect(7, 2, 1, 1, 7, 5, 72, 5);
    if (!visible || visible->x != 7 || visible->y != 2 || visible->width != 1 || visible->height != 1 || visible->ring_x != 7 || visible->ring_y != 26) return EXIT_FAILURE;
    const auto clipped = clip_stage_rect(0x0FFE, 0x0FFF, 5, 4, 30, 31, 2, 2);
    if (!clipped || clipped->x != 0 || clipped->y != 0 || clipped->width != 2 || clipped->height != 2 || clipped->ring_x != 0 || clipped->ring_y != 1) return EXIT_FAILURE;
    const auto original_clip = clip_stage_rect(0xFFFC, 0xFFF3, 32, 32, 0xFFFC, 0x0016, 64, 6);
    if (!original_clip || original_clip->x != 0 || original_clip->y != 0 || original_clip->width != 28 ||
        original_clip->height != 6 || original_clip->ring_x != 0 || original_clip->ring_y != 22) return EXIT_FAILURE;
    if (clip_stage_rect(10, 0, 1, 1, 0, 0, 10, 10) || clip_stage_rect(0x0FFF, 0, 1, 1, 0, 0, 10, 10) ||
        clip_stage_rect(0, 0, 2048, 1, 0, 0, 10, 10)) return EXIT_FAILURE;
    std::array<std::uint8_t, 64> column_offsets{};
    column_offsets[62] = 0xF9; // -7, arithmetic shift gives -1.
    const StageClip tile_clip{0, 0, 2, 2, 31, 1};
    const auto plan = plan_stage_cells(cells, small_map, tile_clip, 10, column_offsets, 0);
    if (!plan || plan->size() != 4 || (*plan)[0].sprite_column != 42 || (*plan)[0].row_slot != 0 ||
        (*plan)[1].row_slot != 1 || (*plan)[2].sprite_column != 11 || (*plan)[2].row_slot != 1 ||
        (*plan)[2].cell.tile_index != 0x31234) return EXIT_FAILURE;
    if (plan_stage_cells(cells, small_map, tile_clip, 0x1E0, column_offsets, 0) ||
        plan_stage_cells(std::span(cells).first(8), small_map, tile_clip, 10, column_offsets, 0)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
