// P1 actor states Mission 1 can reach but neither the recorded play-through nor the attract demos do: the SV-001's Slug
// Attack, the hiding rebel's attack and the bundle thrown to it, the grenadier's jumps, the armoured prop that leaves the
// screen, the charging rebel's melee, turn and retreat, the centipede's shot burst and flung segments, and the rocket's
// shot. Included by stage_data.cpp after attract_demo.inc, whose DemoActor supplies the shared cartridge routines.
namespace {
bool is_mission1_actor(std::uint32_t pc) noexcept {
    switch (pc) {
    case 0x6B358: case 0x6B38E: case 0x6B420: case 0x6B46C:                               // SV-001 Slug Attack
    case 0x6BC30: case 0x6BC48:                                                           // splash of the sunk SV-001
    case 0xB146: case 0xB2C2: case 0xB2D6: case 0xB328: case 0xB3DA: case 0xB3FE:         // hiding rebel attacks
    case 0xB9F0: case 0xBA2C: case 0xBA4A: case 0xBA60: case 0xBA78: case 0xBA8E:         // the bundle thrown to it
    case 0xBAA6: case 0xBAC6: case 0xBADE: case 0xBAFC:
    case 0x48730: case 0x48762: case 0x48786:                                             // grenadier jumps
    case 0x53FEC:                                                                         // armoured prop leaving
    case 0x8C534: case 0x8C54E: case 0x8C5B0: case 0x8C5CE: case 0x8C5E6:                 // charging rebel
    case 0xAC154: case 0xAC19C:                                                           // centipede shot burst
    case 0xACDE2: case 0xACDF2: case 0xACEA8: case 0xACF78: case 0xACFBE: case 0xAD04A:   // centipede segment flung
    case 0x4D29C: case 0x4D334: case 0x4D488: case 0x4D4CC:                               // rocket
    case 0x4D6C2: case 0x4D76C: case 0x4D22E: case 0x4D250: case 0x4D266:                 // its smoke and its impact
        return true;
    default: return false;
    }
}

struct Mission1Actor : DemoActor {
    std::uint32_t parent_of(std::uint32_t record) {   // the object pointer at record + 0x0C
        const auto address = ram_read_u32(r, record + 0x0CU);
        if (address >= 0x100000U && address <= 0x10FF00U && (address & 1U) == 0U) return address;
        ok = false;
        return a;
    }
    // 0x099EE2: slide along the ground at +0x60.
    std::optional<TerrainCollisionEntryResult> slide() {
        auto result = run_grounded_collision_entry_in_work_ram(r, p1, p2, a);
        if (!result) ok = false;
        return result;
    }
    // 0x05E442: slide while grounded, else fall. Returns the high word of the surface D7.
    std::uint16_t slide_or_fall() {
        std::optional<TerrainCollisionEntryResult> result;
        if (grounded()) {
            result = slide();
        } else {
            lng(0x34U, lng(0x34U) - 0x5000U);
            result = collide();
        }
        return result ? static_cast<std::uint16_t>(result->collision.surface >> 16U) : std::uint16_t{0U};
    }
    void snap_to_floor() { ok &= snap_actor_to_floor_in_work_ram(r, p1, a); }                                 // 0x09A01C
    void water_wake(std::uint16_t size) { ok &= spawn_water_wake_for_size_in_work_ram(r, a, size).valid; }    // 0x076D7E
    void release_palettes() { ok &= release_actor_palette_slots_in_work_ram(r, a).valid; }                    // 0x08617C
    void advance() { ok &= advance_motion_in_work_ram(r, a + 0x28U).has_value(); }                            // 0x002F46
    P2PolarVector polar(std::uint32_t speed, std::uint8_t angle) {                                            // P2 0x2E0506
        const auto vector = p2_polar_vector(p2, speed, angle);
        if (!vector) ok = false;
        return vector.value_or(P2PolarVector{});
    }
    // `jsr $2E0050` followed by a branch on N: the flag comes from the routine's closing eor.w into the lagged word.
    bool rng_minus() {
        rng();
        auto lag = ram_read_u32(r, kP2RngCursorPtrAddress) + 0x2EU;
        if (lag >= kP2RngCursorPtrAddress) lag -= kP2RngTableByteSize;
        return (ram_read_u16(r, lag) & 0x8000U) != 0U;
    }
    struct Strike { std::uint16_t hit_class; std::uint32_t target, miss_d0; };
    Strike strike(std::uint32_t box) {   // 0x077F98 with both results: D0 and the struck actor A0
        const auto hit = dispatch_combat_actor_attack_in_work_ram(r, p1, p2, a, box);
        ok &= hit.valid && !hit.trapped && !hit.debug_corner_plan && apply_combat_score_handoffs_in_work_ram(r, p1, hit);
        if (hit.clipped_out) return {0U, 0U, 0U};
        return {hit.max_hit_class_d0, hit.max_hp_target_a0, hit.miss_d0};
    }
    static std::uint32_t asr(std::uint32_t value, unsigned count) {
        return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> count);
    }
    // field += (goal - field) asr shift
    void ease(std::uint32_t field, std::uint32_t goal, unsigned shift) {
        lng(field, lng(field) + asr(goal - lng(field), shift));
    }

    // --- SV-001 0x06AD62: Slug Attack 0x06B358..0x06B4A9. The rider leaps off (0x0D410C, reason 1), the tank speeds up
    // by 0xB000 a frame to 6 px, and the first wall (+0x14 bit 0) is struck with 0x069BEC; it halts for six frames, then
    // rolls back the other way at 10 px. It leaves the list off the box 0x069B9C.
    void tank_wheels() {   // the animation runs at |+0x60| >> 9
        const auto speed = static_cast<std::int32_t>(lng(0x60U));
        word(0x26U, static_cast<std::uint32_t>(speed < 0 ? 0 - speed : speed) >> 9U);
    }
    void tank_move() { byte(0x89U) = slide_or_fall() == 5U ? 0xFFU : 0x00U; }   // 0x05E442; status 5 marks +0x89
    void tank_attack(std::uint32_t pc) {
        if (pc == 0x6B358U) {
            const std::uint32_t record = word(0x6CU) == 0U ? 0x10E882U : 0x10E8A6U;   // 0x0D410C with D1 = 1
            if (ram_read_u16(r, record) == static_cast<std::uint16_t>(a)) {
                ram_write_u16(r, record, 0U);
                at(record + 0x1CU) = 2U;
                at(record + 0x1DU) = 1U;
                if (byte(0x58U) != 0U) at(record + 0x1EU) = byte(0x58U);
            }
            byte(0x83U) = 0xFFU;
            bit(0x14U, 7U, true);
            anim(0x69C1CU);
            lng(0x60U, 0U);
            set(pc = 0x6B38EU);
        }
        if (pc == 0x6B38EU) {
            const auto speed = static_cast<std::int32_t>(lng(0x60U)) + 0xB000;
            lng(0x60U, static_cast<std::uint32_t>(speed > 0x60000 ? 0x60000 : speed));
            tank_move();
            attack(0x69BDCU);
            if (bit(0x14U, 0U)) {
                lng(0x60U, 6U);
                byte(0x1CU) = 0xC0U;
                word(0x26U, 0U);
                attack(0x69BECU);
                set(pc = 0x6B420U);
            } else {
                tank_wheels();
            }
        }
        if (pc == 0x6B420U) {
            lng(0x60U, lng(0x60U) - 1U);
            if (lng(0x60U) != 0xFFFFFFFFU) {
                tank_move();
            } else {
                lng(0x60U, 0xFFF60000U);
                byte(0x1CU) = 0xFFU;
                byte(0x13U) ^= 1U;
                set(pc = 0x6B46CU);
            }
        }
        if (pc == 0x6B46CU) {
            tank_move();
            tank_wheels();
        }
        tick();
        if (offscreen(0x69B9CU)) leave();
    }
    // 0x06BC30..0x06BC65: the splash around a sunk SV-001, until the hull's script clears +0x87.
    void tank_splash(std::uint32_t pc) {
        if (pc == 0x6BC30U) {
            snap_to_floor();
            stand();
            water_wake(0U);
            set(0x6BC48U);
        }
        stand();
        const auto hull = object(0x0CU);
        if (at(hull + 0x87U) != 0U) return;
        at(hull + 0x88U) = 0U;
        leave_with_children();
    }

    // --- Hiding rebel 0x00AE3A: once nobody has looked at it for +0x82 frames (0x00B19A, native) it creeps up on the
    // nearest player and strikes; when seen for eight frames, or once the scroll passes its trigger +0x7C, it hides again.
    bool hider_called_off() {   // 0x00BB4C
        return word(0x7CU) != 0U && sword(0x7CU) <= static_cast<std::int16_t>(ram_read_u16(r, 0x10E7A0U));
    }
    bool hider_unseen() {   // 0x00BB90: a targetable player is present and none of them faces it (0x0034F0)
        const auto mask = build_player_targetable_mask_in_work_ram(r);
        if (mask.none_carry) return false;
        for (const auto& [which, player] : {std::pair{1U, 0x101494U}, std::pair{2U, 0x10153CU}}) {
            if ((mask.mask_d0 & which) == 0U) continue;
            const auto query = is_actor_target_in_front_in_work_ram(r, player, a);
            ok &= query.valid;
            if (query.carry) return false;
        }
        return true;
    }
    std::int16_t hider_gap() {   // the signed word X - player X of 0x00BCC6 (0x003400)
        return static_cast<std::int16_t>(word(0x3CU) - ram_read_u16(r, nearest().a0 + 0x3CU));
    }
    static std::int16_t magnitude(std::int16_t value) { return value >= 0 ? value : static_cast<std::int16_t>(-value); }
    void hider_hides() {
        bit(0x13U, 0U, false);
        lng(0x50U, 0U);
        set(0xB146U);
    }
    void hider_tail() {
        if (hurt()) byte(0x58U) = 0U;
        if (bit(0x14U, 7U)) set(0xB51CU);
        if (offscreen(0xC23AU)) leave();   // 0x00BB0E
    }
    void hider(std::uint32_t pc) {
        if (pc == 0xB146U) {
            anim(0xC32CU);
            word(0x86U, 0U);
            set(0xB19AU);
            run_handler();
            return;
        }
        if (pc == 0xB2C2U || pc == 0xB2D6U) {
            anim(pc == 0xB2C2U ? 0xC43EU : 0xC452U);
            lng(0x50U, 0xC242U);
            bit(0x13U, 0U, hider_gap() >= 0);
            const auto speed = static_cast<std::uint32_t>(word(0x84U)) << 8U;
            lng(0x60U, bit(0x13U, 0U) ? 0U - speed : speed);
            word(0x86U, 0U);
            set(pc = 0xB328U);
        } else if (pc == 0xB3DAU) {
            lng(0x50U, 0xC242U);
            anim(0xC4EAU);
            bit(0x5EU, 2U, false);
            set(pc = 0xB3FEU);
        }
        if (pc == 0xB328U) {
            slide_or_fall();
            tick();
            if (hider_called_off()) {
                hider_hides();
            } else if (!hider_unseen()) {
                word(0x86U, word(0x86U) + 1U);
                if (sword(0x86U) >= 8) hider_hides();
            } else {
                if (magnitude(hider_gap()) < 0x20) set(0xB3DAU);
                word(0x86U, 0U);
            }
            if (nearest().none) hider_hides();
        } else {   // 0x00B3FE
            stand();
            if (tick()) {
                if (hider_called_off() || !hider_unseen()) {
                    hider_hides();
                } else {   // 0x00BC72: too far away or facing the wrong way, it follows
                    const auto gap = hider_gap();
                    set((gap >= 0) == bit(0x13U, 0U) && magnitude(gap) < 0x20 ? 0xB3DAU : 0xB2D6U);
                }
            }
            if (bit(0x5EU, 2U)) attack(0xC25AU);
        }
        hider_tail();
    }
    // 0x00B9F0..0x00BB0D: the bundle thrown down to it: it drops, lands, unrolls, turns when mirrored and walks off.
    void bundle(std::uint32_t pc) {
        if (pc == 0xBAA6U) set(pc = bit(0x13U, 0U) ? 0xBADEU : pc);
        switch (pc) {
        case 0xB9F0U:
            release_palettes();
            palette(0x3FEU);
            depth(0x8820U);
            anim(0xCCD2U);
            bit(0x13U, 5U, true);
            set(0xBA2CU);
            [[fallthrough]];
        case 0xBA2CU:
            fall();
            tick();
            if (grounded()) set(0xBA4AU);
            break;
        case 0xBA4AU: case 0xBA78U: case 0xBAA6U:
            anim(pc == 0xBA4AU ? 0xCCF2U : pc == 0xBA78U ? 0xCC16U : 0xCB20U);
            pc += pc == 0xBAA6U ? 0x20U : 0x16U;
            set(pc);
            [[fallthrough]];
        case 0xBA60U: case 0xBA8EU: case 0xBAC6U:
            stand();
            if (tick()) set(pc == 0xBAC6U ? 0xBADEU : pc + 0x18U);
            break;
        case 0xBADEU:
            anim(0xCB50U);
            lng(0x60U, 0x20000U);
            set(0xBAFCU);
            [[fallthrough]];
        case 0xBAFCU:
            slide();
            tick();
            if (offscreen(0xC23AU)) leave();
            break;
        default: ok = false; break;
        }
    }

    // --- Grenadier 0x0484BC: jump (0x048730, 16 px up) or step off an edge (0x048762). The X and Y speeds survive the
    // terrain entry (+0x78 / +0x7C), so nothing in its way slows it. Tail 0x0487EC: as in its ground states.
    void grenadier_jump(std::uint32_t pc) {
        if (pc != 0x48786U) {
            if (pc == 0x48730U) {
                lng(0x34U, 0x100000U);
                lng(0x70U, 0xFFFE6667U);
                lng(0x30U, bit(0x13U, 0U) ? 0x40000U : 0xFFFC0000U);
            } else {
                lng(0x70U, 0xFFFFB000U);
            }
            lng(0x78U, lng(0x30U));
            anim(0x4A834U);
            set(0x48786U);
        }
        lng(0x34U, lng(0x34U) + lng(0x70U));
        lng(0x7CU, lng(0x34U));
        collide();
        lng(0x30U, lng(0x78U));
        lng(0x34U, lng(0x7CU));
        if (sword(0x34U) < 0 && grounded()) set(0x484CAU);
        tick();
        const auto quarry = object(0x74U);
        if ((at(quarry + 0x14U) & 0x80U) != 0U || !targetable(quarry)) set(facing_away(quarry) ? 0x49DAEU : 0x49DB4U);
        else if (offscreen(0x48C02U, false)) set(0x48830U);
    }

    void prop_leaves() {   // 0x053FEC: the armoured prop 0x053E26 past its cull box; +0x67 = 0xFF is 0x090670
        bit(0x14U, 7U, true);
        byte(0x67U) = 0xFFU;
        set(0x53FFEU);
        run_handler();
    }

    // --- Charging rebel 0x08C310: melee 0x08C534, turn 0x08C5B0, and once out of patience 0x08C5E6 one of the common
    // rebel routines, picked by the N flag of a random draw.
    void charger(std::uint32_t pc) {
        if (pc == 0x8C5E6U) {
            const bool minus = rng_minus();
            set(byte(0x7AU) != 0U ? (minus ? 0x8E324U : 0x8E20EU) : (minus ? 0x8E21AU : 0x8E226U));   // 0x08E1FE: bra 0x08E324
            run_handler();
            return;
        }
        if (pc == 0x8C534U || pc == 0x8C5B0U) {
            anim(pc == 0x8C534U ? 0x8C286U : 0x8C2ECU);
            lng(0x60U, 0U);
            set(pc == 0x8C534U ? 0x8C54EU : 0x8C5CEU);
        }
        if (grounded()) {   // 0x08C2FA
            slide();
        } else {            // 0x08CABA
            ease(0x30U, lng(0x60U), 5U);
            ease(0x34U, 0xFFF00000U, 5U);
            collide();
        }
        if (tick()) set(0x8C496U);
        if (word(0x6EU) != 0U) word(0x6EU, word(0x6EU) - 1U);   // 0x08C61A
        hurt();
        if (bit(0x14U, 7U) && !killed(byte(0x7AU) != 0U)) return;
        if (offscreen(0x8C03CU)) leave();
    }
    bool killed(bool second_table) {   // 0x08B8A2 / 0x08B78E. False when the frame is over
        const auto reaction = apply_enemy_death_reaction_in_work_ram(r, p1, p2, a, second_table);
        if (reaction == EnemyDeathReaction::declined) ok = false;
        return ok && (reaction != EnemyDeathReaction::run_body || run_handler());
    }

    // --- Centipede 0x0AC8F0. 0x0AC154..0x0AC1DB: a shot that hit somebody bursts at a random offset of -7..+8 px.
    void shot_burst(std::uint32_t pc) {
        if (pc == 0xAC154U) {
            byte(0x12U) = byte(0x1AU);
            word(0x28U, word(0x28U) + (rng() & 0xFU) - 7U);
            word(0x2CU, word(0x2CU) + (rng() & 0xFU) - 7U);
            depth(0xE0EDU);
            anim(0x7E90U);
            set(0xAC19CU);
        }
        refresh();
        if (tick() || word(0x3CU) >= 0x140U || static_cast<std::uint16_t>(word(0x40U) - 0x100U) >= 0x100U) leave();
    }
    // Segments 0x0ACDE2 (counted in the manager's +0x94) and 0x0ACDF2: half of them burst at once (0x0AD086), the others
    // fly off trailing smoke, spinning by their pose +0x94, until they land (0x0ACF78) or leave the box 0x0AE4C8. The
    // countdown +0x8A that would burst them in the air tests its high byte, which is always 0.
    void segment_lost() {   // the manager counts one segment less
        byte(0x5FU) = 0xFFU;
        if (byte(0x5EU) == 0U) return;
        auto& count = at(parent_of(object(0x0CU)) + 0x94U);
        count = static_cast<std::uint8_t>(count - 1U);
    }
    void segment(std::uint32_t pc) {
        if (pc == 0xACDE2U || pc == 0xACDF2U) {
            byte(0x5AU) = 0xFFU;
            byte(0x5EU) = pc == 0xACDE2U ? 0xFFU : 0x00U;
            ok &= rebase_and_refresh_actor_to_stage_in_work_ram(r, a, 0x108000U).has_value();   // 0x00305A
            word(0x26U, 0U);
            if ((rng() & 1U) == 0U) {   // 0x0AD086
                emitter(0xAE464U);
                for (const std::uint32_t blast : {0xAD13EU, 0xAD162U, 0xAD18AU, 0xAD1B2U}) place(spawn(blast, 0x2CU).a0, 0U, 0U);
                depth(0x1001U);
                release_palettes();
                segment_lost();
                still();
                sound(0x1021U);
                set(0x5096U);
                run_handler();
                return;
            }
            const auto speed = polar(0x50000U, static_cast<std::int32_t>(lng(0x30U)) < 0 ? 0x60U : 0x20U);
            lng(0x30U, speed.d0);
            lng(0x34U, speed.d1);
            emitter(0xAE476U);
            segment_puff(0x5096U);
            word(0x92U, 5U);
            word(0x8CU, 5U);
            word(0x8AU, (rng() & 0x1FU) + 0x10U);
            sound(0x1022U);
            set(pc = 0xACEA8U);
        }
        switch (pc) {
        case 0xACEA8U: {
            collide();
            lng(0x34U, lng(0x34U) - 0xE000U);
            const auto pose = byte(0x94U);
            if (static_cast<std::int8_t>(pose) >= 3) byte(0x94U) = static_cast<std::uint8_t>(pose - 3U);
            tick();
            byte(0x94U) = pose;
            if (sword(0x34U) < 0) {
                const auto floor = probe_terrain_floor_in_work_ram(r, p1, p2, a, word(0x34U));   // 0x09A21E
                if (!floor) ok = false;
                else if (floor->hit) set(0xACF78U);
            }
            word(0x8CU, word(0x8CU) - 1U);
            if (word(0x8CU) == 0U) {
                word(0x8CU, word(0x92U));
                segment_puff(0x5066U);
            }
            if (byte(0x8AU) != 0U) {
                word(0x8AU, word(0x8AU) - 1U);
                if (word(0x8AU) == 0U && (rng() & 1U) == 0U) set(0xACFBEU);
            }
            if (offscreen(0xAE4C8U)) {
                segment_lost();
                leave();
            }
            break;
        }
        case 0xACF78U: case 0xACFBEU:
            emitter(0xAE464U);
            depth(0x1001U);
            release_palettes();
            segment_lost();
            if (pc == 0xACFBEU) {
                still();
                sound(0x1021U);
                set(0x5096U);
                run_handler();
                break;
            }
            sound(0x1021U);
            anim(0x68B0U);   // 0x0AD00E
            palette(0x204U);
            if ((rng() & 2U) == 0U) byte(0x13U) ^= 1U;   // 0x0065A2
            bit(0x13U, 1U, false);
            lng(0x50U, 0U);
            still();
            set(0xAD04AU);
            [[fallthrough]];
        case 0xAD04AU:
            refresh();
            if (tick()) {
                byte(0x5FU) = 0xFFU;
                leave();
                break;
            }
            attack(0xAE508U);
            break;   // the box test 0x003170 (0x0AD07E) that follows has its result discarded
        default: ok = false; break;
        }
    }
    void segment_puff(std::uint32_t handler) {
        const auto puff = spawn(handler, 0x2CU).a0;
        place(puff, 0U, 0U);
        ram_write_u16(r, puff + 0x64U, 0x1001U);
        ram_write_u16(r, puff + 0x1EU, 0x1001U);
    }

    // --- Rocket 0x04D29C (normal and rebel-suit form; the fat form's 0x04D4E4 is Mission 4's). +0x6C is its angle:
    // 0 / 0x80 flies level and bobs around the Y of whatever the search box 0x04D170 finds; otherwise it flies up or down
    // and drifts toward the target's X. It speeds up by 0x6000 a frame and leaves smoke.
    void slot_release(std::uint8_t weapon) {   // 0x09295C: one shot of the weapon D1 less in flight
        const auto slot = word(0x6EU);
        if (slot > 1U) { ok = false; return; }
        auto& flying = at(0x10C342U + slot);
        if (at(0x10C346U + slot) == weapon && flying != 0U) flying = static_cast<std::uint8_t>(flying - 1U);
    }
    std::uint32_t target_centre_y(std::uint32_t target) {   // 0x0035C8's D1 over the target's Y fraction
        auto y = ram_read_u16(r, target + 0x40U);
        const auto hurtbox = ram_read_u32(r, target + 0x50U);
        if (hurtbox != 0U) {
            const auto half = static_cast<std::int16_t>(rom16(hurtbox + 8U)) >> 1;
            const auto dy = static_cast<std::uint16_t>(half + rom16(hurtbox + 4U));
            y = static_cast<std::uint16_t>(bit(0x13U, 1U) ? y - dy : y + dy);
        }
        return (static_cast<std::uint32_t>(y) << 16U) | ram_read_u16(r, target + 0x42U);
    }
    void rocket_shot(std::uint32_t pc) {
        const bool level = (byte(0x6CU) & 0x7FU) == 0U;
        if (pc == 0x4D29CU) {
            sound(0x10F5U);
            depth(0xE000U);
            bit(0x13U, 5U, true);
            palette(0x37CU);
            lng(0x74U, level ? 0x4D170U : 0x4D180U);
            anim(level ? 0x4CF3EU : 0x4CF02U);
            if (level) {
                lng(0x7CU, 0xFFFF0000U);
                lng(0x80U, 0U);
            } else if (bit(0x6CU, 7U)) {
                bit(0x13U, 1U, true);
            }
            lng(0x34U, 0U);
            word(0x72U, 0U);
            set(0x4D334U);
            return;
        }
        if (pc == 0x4D334U) {
            const auto [hit_class, target, miss_d0] = strike(lng(0x74U));
            if (level) {
                const auto pull = target != 0U ? asr(target_centre_y(target) - lng(0x40U), 2U) : miss_d0;
                lng(0x34U, lng(0x34U) + asr(pull - lng(0x34U), 6U) + lng(0x7CU));
                lng(0x80U, lng(0x80U) + lng(0x7CU));
                lng(0x7CU, lng(0x7CU) - asr(asr(lng(0x80U), 1U) + lng(0x7CU), 2U));
                lng(0x30U, bit(0x13U, 0U) ? lng(0x30U) - 0x6000U : lng(0x30U) + 0x6000U);
            } else {
                const auto pull = target != 0U ? asr(ram_read_u32(r, target + 0x3CU) - lng(0x3CU), 2U) : 0U;
                ease(0x30U, pull, 6U);
                lng(0x34U, bit(0x13U, 1U) ? lng(0x34U) - 0x6000U : lng(0x34U) + 0x6000U);
            }
            collide();
            if (!bit(0x13U, 7U) || (grounded() && static_cast<std::int32_t>(lng(0x7CU)) < 0)) {
                tick();
                if ((strike(level ? 0x4D150U : 0x4D160U).hit_class & 0xFFU) != 0U) set(0x4D488U);
                if (offscreen(0x4D28CU, false)) {
                    slot_release(1U);
                    leave();
                    return;
                }
                const bool puff = byte(0x72U) < 0x70U;
                byte(0x72U) = static_cast<std::uint8_t>(byte(0x72U) - 0x70U);
                if (puff) place(spawn(0x4D6C2U, 0x2CU).a0, 0U, 0U);
                return;
            }
            pc = 0x4D488U;
        }
        if (pc == 0x4D488U) {
            slot_release(1U);
            anim(level ? 0x4CFF6U : 0x4D036U);
            set(0x4D4CCU);
        }
        refresh();
        if (tick()) leave();
    }
    void rocket_smoke(std::uint32_t pc) {   // 0x04D6C2..0x04D7AB
        if (pc == 0x4D6C2U) {
            palette(0x37CU);
            depth(0x1001U);
            anim(0x4D08EU);
            const auto shot = object(0x0CU);
            lng(0x30U, asr(ram_read_u32(r, shot + 0x30U), 1U));
            lng(0x34U, asr(ram_read_u32(r, shot + 0x34U), 1U));
            const auto lift = polar(0x2000U, at(shot + 0x70U));
            lng(0x6CU, (at(shot + 0x13U) & 1U) != 0U ? 0U - lift.d0 : lift.d0);
            lng(0x70U, (at(shot + 0x13U) & 2U) != 0U ? 0U - lift.d1 : lift.d1);
            const auto drift = static_cast<std::int16_t>(rng());
            if (drift < 0) bit(0x13U, 0U, true);
            lng(0x30U, lng(0x30U) + static_cast<std::uint32_t>(static_cast<std::int32_t>(drift) >> 2));
            rng();   // 0x04D75A adds D1 (the lift), not this draw
            lng(0x34U, lng(0x34U) + lng(0x70U));
            refresh();
            set(0x4D76CU);
            return;
        }
        const auto next = object(0x04U);   // the list neighbour at +0x04
        lng(0x30U, lng(0x30U) + asr(ram_read_u32(r, next + 0x3CU) - lng(0x3CU), 8U) + lng(0x6CU));
        lng(0x34U, lng(0x34U) + asr(ram_read_u32(r, next + 0x40U) - lng(0x40U), 8U) + lng(0x70U));
        advance();
        if (tick()) leave();
    }
    void rocket_impact(std::uint32_t pc) {   // 0x04D22E..0x04D28B: a flash that strikes once with the box +0x6C
        if (pc == 0x4D22EU) {
            palette(0x363U);
            depth(0x1001U);
            set(0x4D250U);
            return;
        }
        if (pc == 0x4D250U) {
            refresh();
            attack(lng(0x6CU));
            set(0x4D266U);
        }
        if (tick() || offscreen(0x4D226U, false)) leave();
    }

    void run(std::uint32_t pc) {
        if (pc >= 0x6B358U && pc <= 0x6B46CU) tank_attack(pc);
        else if (pc == 0x6BC30U || pc == 0x6BC48U) tank_splash(pc);
        else if (pc >= 0xB146U && pc <= 0xB3FEU) hider(pc);
        else if (pc >= 0xB9F0U && pc <= 0xBAFCU) bundle(pc);
        else if (pc >= 0x48730U && pc <= 0x48786U) grenadier_jump(pc);
        else if (pc == 0x53FECU) prop_leaves();
        else if (pc >= 0x8C534U && pc <= 0x8C5E6U) charger(pc);
        else if (pc == 0xAC154U || pc == 0xAC19CU) shot_burst(pc);
        else if (pc >= 0xACDE2U && pc <= 0xAD04AU) segment(pc);
        else if (pc >= 0x4D29CU && pc <= 0x4D4CCU) rocket_shot(pc);
        else if (pc == 0x4D6C2U || pc == 0x4D76CU) rocket_smoke(pc);
        else if (pc >= 0x4D22EU && pc <= 0x4D266U) rocket_impact(pc);
        else ok = false;
    }
};

bool run_mission1_actor(CartridgeRam& ram, std::span<const std::uint8_t> p1, std::span<const std::uint8_t> p2,
                        std::uint32_t a, std::uint32_t pc, const NativeActorHost& host, NativeActorDispatchResult& out) {
    if (p1.size() != 0x100000U || p2.size() != 0x200000U) return false;
    ScopedRamTransaction tx(ram);
    Mission1Actor actor{{tx.ram(), p1, p2, a, host, out}};
    actor.run(pc);
    if (!actor.ok) return false;
    tx.commit();
    return true;
}
}  // namespace
