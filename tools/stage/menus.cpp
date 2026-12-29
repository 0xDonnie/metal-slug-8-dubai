#include "support.h"

int stage_menus() {
    // Slice AK: Neo Geo input polling, auto-repeat, attract demo recorder/RLE replayer, & Fix VRAM rect fill.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) -> std::uint8_t {
            return ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)] = v;
        };
        const auto r16 = [&](std::uint32_t addr) -> std::uint16_t {
            const std::size_t at = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram->bytes[at]) << 8U) |
                                              ram->bytes[at + 1U]);
        };
        const auto r32 = [&](std::uint32_t addr) -> std::uint32_t {
            return (static_cast<std::uint32_t>(r16(addr)) << 16U) | r16(addr + 2U);
        };

        std::vector<std::uint8_t> ak_p1(kInputDemoStreamPointerTableOffset + kInputDemoStreamPointerTableSize, 0U);
        const auto put32 = [&](std::size_t off, std::uint32_t v) {
            ak_p1[off + 0U] = static_cast<std::uint8_t>((v >> 24U) & 0xFFU);
            ak_p1[off + 1U] = static_cast<std::uint8_t>((v >> 16U) & 0xFFU);
            ak_p1[off + 2U] = static_cast<std::uint8_t>((v >> 8U) & 0xFFU);
            ak_p1[off + 3U] = static_cast<std::uint8_t>(v & 0xFFU);
        };
        put32(kInputDemoStreamPointerTableOffset + 0U, 0x00000200U);
        put32(kInputDemoStreamPointerTableOffset + 4U, 0x00000400U);
        put32(kInputDemoStreamPointerTableOffset + 8U, 0x00000600U);

        // Pre-dirty RAM to confirm init clears buffers & sets 0x1002 repeat timing.
        w8(kInputDemoModeAddress, 1U);
        w8(kInputActiveP1Address + 2U, 0xAAU);
        w8(kInputRawP2Address + 4U, 0x55U);
        if (!init_input_system_in_work_ram(*ram, ak_p1) ||
            is_input_demo_active_in_work_ram(*ram) ||
            r16(kInputRepeatTimingAddress) != kInputDefaultRepeatTiming ||
            r8(kInputActiveP1Address + 2U) != 0U ||
            r8(kInputRawP2Address + 4U) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }
        {
            CartridgeRam frame_ram{};
            if (!init_input_system_in_work_ram(frame_ram, ak_p1)) return stage_failure(__FILE__, __LINE__);
            frame_ram.bytes[0x1099U] = 1U;
            request_players(frame_ram, 1U);
            const auto prelude = run_frame_input_prelude_in_work_ram(
                frame_ram, ak_p1, HardwareInputPorts{0x7fU, 0xffU, 0xfdU});
            if (!prelude.input_completed || prelude.committed_players != 1U ||
                frame_ram.bytes[0xfdb6U] != 1U || frame_ram.bytes[0x652cU] != 0x80U ||
                !prelude.pause.entered_pause) {
                std::cerr << "input prelude failed: " << prelude.input_completed << ' '
                          << static_cast<unsigned>(prelude.committed_players) << ' '
                          << static_cast<unsigned>(frame_ram.bytes[0xfdb6U]) << ' '
                          << static_cast<unsigned>(frame_ram.bytes[0x652cU]) << ' '
                          << prelude.pause.entered_pause << '\n';
                return stage_failure(__FILE__, __LINE__);
            }
            CartridgeRam failed_ram{};
            if (!init_input_system_in_work_ram(failed_ram, ak_p1)) return stage_failure(__FILE__, __LINE__);
            request_players(failed_ram, 1U);
            failed_ram.bytes[0x6544U] = 1U;
            failed_ram.bytes[0x1096U] = 0xffU;
            failed_ram.bytes[0x109cU] = 7U;
            const auto failed = run_frame_input_prelude_in_work_ram(
                failed_ram, ak_p1, HardwareInputPorts{}, 0U, 1U);
            if (failed.input_completed || failed.committed_players != 1U ||
                failed_ram.bytes[0xfdb6U] != 1U || failed_ram.bytes[0x109cU] != 7U)
                return stage_failure(__FILE__, __LINE__);
            CartridgeRam combined{};
            if (!init_input_system_in_work_ram(combined, ak_p1)) return stage_failure(__FILE__, __LINE__);
            combined.bytes[0x008eU] = 1U;
            request_players(combined, 1U);
            const auto cycle = run_frame_input_and_root_in_work_ram(
                combined, 0x1010a4U, ak_p1, HardwareInputPorts{});
            if (!cycle.valid_actor || !cycle.prelude.input_completed ||
                cycle.prelude.committed_players != 1U || !cycle.root.parity_ticked ||
                combined.bytes[0xfdb6U] != 1U || combined.bytes[0x000fU] != 1U ||
                combined.bytes[0x10a4U+0x6dU] != 1U || combined.bytes[0x5b0aU] != 1U)
                return stage_failure(__FILE__, __LINE__);
            const auto invalid_cycle = run_frame_input_and_root_in_work_ram(
                combined, 0U, ak_p1, HardwareInputPorts{});
            if (invalid_cycle.valid_actor || combined.bytes[0x000fU] != 1U) return stage_failure(__FILE__, __LINE__);
            CartridgeRam combined_pause{};
            if (!init_input_system_in_work_ram(combined_pause, ak_p1)) return stage_failure(__FILE__, __LINE__);
            combined_pause.bytes[0x008eU] = 1U;
            combined_pause.bytes[0x1099U] = 1U;
            combined_pause.bytes[0xc247U] = 1U;
            request_players(combined_pause, 1U);
            const auto paused_cycle = run_frame_input_root_and_start_wait_in_work_ram(
                combined_pause, 0x1010a4U, ak_p1, {}, HardwareInputPorts{0x7fU,0xffU,0xfdU});
            if (!paused_cycle.frame.valid_actor || !paused_cycle.frame.prelude.pause.entered_pause ||
                !paused_cycle.frame.root.waiting_for_vblank || !paused_cycle.frame.root.palette_dim_requested ||
                paused_cycle.frame.root.parity_ticked || !paused_cycle.wait || !paused_cycle.wait->palette_completed ||
                paused_cycle.wait->next_address!=0x16b4U || combined_pause.bytes[0x008eU] != 0U ||
                combined_pause.bytes[0x10a4U+0x6eU] != 0xffU || combined_pause.bytes[0xc22dU] != 3U ||
                combined_pause.bytes[0xc220U] != 0xf0U) return stage_failure(__FILE__, __LINE__);
            CartridgeRam resumed_frame{};
            CartridgeRam frame_wait_input{};
            if (!init_input_system_in_work_ram(frame_wait_input,ak_p1)) return stage_failure(__FILE__, __LINE__);
            frame_wait_input.bytes[0x008eU]=1U;
            frame_wait_input.bytes[0x008aU]=3U;
            request_players(frame_wait_input,1U);
            bool frame_video_in_order=false;
            const auto frame_sink=[&](std::uint32_t address,std::uint32_t value) {
                frame_video_in_order=address==0x3c0000U && value==0x82000000U &&
                    frame_wait_input.bytes[0x008aU]==0U && frame_wait_input.bytes[0x008bU]==3U &&
                    frame_wait_input.bytes[0xf004U]==1U;
            };
            const auto pending_frame=poll_frame_vblank_and_run_input_in_work_ram(
                frame_wait_input,0x1010a4U,ak_p1,HardwareInputPorts{},frame_sink);
            if (!pending_frame.valid || pending_frame.wait.next_pc!=0x1650U || frame_video_in_order ||
                frame_wait_input.bytes[0x008aU]!=3U || frame_wait_input.bytes[0xfdb6U]!=0U) return stage_failure(__FILE__, __LINE__);
            frame_wait_input.bytes[0x008dU]=0x80U;
            const auto no_sink_frame=poll_frame_vblank_and_run_input_in_work_ram(
                frame_wait_input,0x1010a4U,ak_p1,HardwareInputPorts{},{});
            if (no_sink_frame.valid || frame_wait_input.bytes[0x008dU]!=0x80U) return stage_failure(__FILE__, __LINE__);
            const auto ready_frame=poll_frame_vblank_and_run_input_in_work_ram(
                frame_wait_input,0x1010a4U,ak_p1,HardwareInputPorts{},frame_sink);
            if (!ready_frame.valid || !ready_frame.wait.vblank.ready || !frame_video_in_order ||
                !ready_frame.frame.root.parity_ticked || frame_wait_input.bytes[0xfdb6U]!=1U) return stage_failure(__FILE__, __LINE__);
            CartridgeRam frame_pause_wait{};
            if (!init_input_system_in_work_ram(frame_pause_wait,ak_p1)) return stage_failure(__FILE__, __LINE__);
            frame_pause_wait.bytes[0x008eU]=1U;
            frame_pause_wait.bytes[0x008aU]=2U;
            frame_pause_wait.bytes[0x1099U]=1U;
            frame_pause_wait.bytes[0xc247U]=1U;
            request_players(frame_pause_wait,1U);
            const auto pause_sink=[](std::uint32_t,std::uint32_t){};
            const auto wait_before_pause=poll_frame_vblank_and_start_pause_wait_in_work_ram(
                frame_pause_wait,0x1010a4U,ak_p1,{},HardwareInputPorts{0x7fU,0xffU,0xfdU},pause_sink);
            if (!wait_before_pause.input.valid || wait_before_pause.input.wait.vblank.ready ||
                wait_before_pause.pause_wait || frame_pause_wait.bytes[0x008aU]!=2U) return stage_failure(__FILE__, __LINE__);
            frame_pause_wait.bytes[0x008dU]=0x80U;
            const auto entered_pause=poll_frame_vblank_and_start_pause_wait_in_work_ram(
                frame_pause_wait,0x1010a4U,ak_p1,{},HardwareInputPorts{0x7fU,0xffU,0xfdU},pause_sink);
            if (!entered_pause.input.wait.vblank.ready || !entered_pause.input.frame.prelude.pause.entered_pause ||
                !entered_pause.pause_wait || !entered_pause.pause_wait->palette_completed ||
                entered_pause.pause_wait->next_address!=0x16b4U || frame_pause_wait.bytes[0xc22dU]!=3U)
                return stage_failure(__FILE__, __LINE__);
            // Controlled reference shape: pause flag already set while the root mode is still running.
            CartridgeRam forced_pause_wait{};
            if (!init_input_system_in_work_ram(forced_pause_wait,ak_p1)) return stage_failure(__FILE__, __LINE__);
            forced_pause_wait.bytes[0x008eU]=1U;
            forced_pause_wait.bytes[0x008aU]=2U;
            forced_pause_wait.bytes[0x008dU]=0x80U;
            forced_pause_wait.bytes[0x1096U]=0xffU;
            forced_pause_wait.bytes[0x109cU]=0x1eU;
            forced_pause_wait.bytes[0xc247U]=1U;
            std::uint32_t forced_video=0U;
            const auto forced_entry=poll_frame_vblank_and_start_pause_wait_in_work_ram(
                forced_pause_wait,0x1010a4U,ak_p1,{},HardwareInputPorts{},
                [&](std::uint32_t,std::uint32_t value){forced_video=value;});
            if (!forced_entry.input.wait.vblank.ready || forced_video!=0x82000000U ||
                forced_entry.input.frame.prelude.pause.entered_pause ||
                forced_entry.input.frame.prelude.pause.return_mode_d0!=0U ||
                !forced_entry.input.frame.root.palette_dim_requested || !forced_entry.pause_wait ||
                !forced_entry.pause_wait->palette_called || forced_entry.pause_wait->next_address!=0x16b4U ||
                forced_pause_wait.bytes[0x008eU]!=0U || forced_pause_wait.bytes[0x10a4U+0x6eU]!=0xffU ||
                forced_pause_wait.bytes[0x109cU]!=0x1fU || forced_pause_wait.bytes[0x008bU]!=2U)
                return stage_failure(__FILE__, __LINE__);
            if (!init_input_system_in_work_ram(resumed_frame, ak_p1)) return stage_failure(__FILE__, __LINE__);
            resumed_frame.bytes[0x008eU]=1U;
            resumed_frame.bytes[0x008aU]=2U;
            request_players(resumed_frame,1U);
            bool video_in_order=false;
            const auto resumed_full=resume_pause_and_run_frame_in_work_ram(
                resumed_frame,0x1010a4U,ak_p1,HardwareInputPorts{},
                [&](std::uint32_t address,std::uint32_t value) {
                    video_in_order=address==0x3c0000U && value==0x82000000U &&
                        resumed_frame.bytes[0x008aU]==0U && resumed_frame.bytes[0x008bU]==2U &&
                        resumed_frame.bytes[0xf004U]==1U;
                });
            if (!resumed_full.resumed || !video_in_order || !resumed_full.frame.root.parity_ticked ||
                resumed_frame.bytes[0xfdb6U]!=1U) return stage_failure(__FILE__, __LINE__);
            resumed_frame.bytes[0x008aU]=1U;
            const auto still_waiting=resume_pause_and_run_frame_in_work_ram(
                resumed_frame,0x1010a4U,ak_p1,HardwareInputPorts{},[](std::uint32_t,std::uint32_t){});
            if (still_waiting.resumed || resumed_frame.bytes[0x008aU]!=1U) return stage_failure(__FILE__, __LINE__);
            CartridgeRam remain_paused{};
            if (!init_input_system_in_work_ram(remain_paused,ak_p1)) return stage_failure(__FILE__, __LINE__);
            remain_paused.bytes[0x008aU]=2U;
            remain_paused.bytes[0x1096U]=0xffU;
            remain_paused.bytes[0x1097U]=0U;
            remain_paused.bytes[0x1099U]=0U;
            remain_paused.bytes[0xc22dU]=4U;
            remain_paused.bytes[0xc247U]=1U;
            const auto next_wait=resume_pause_and_continue_wait_in_work_ram(
                remain_paused,0x1010a4U,ak_p1,{},HardwareInputPorts{},[](std::uint32_t,std::uint32_t){});
            if (!next_wait.resume.resumed || !next_wait.resume.frame.root.waiting_for_vblank ||
                !next_wait.wait || next_wait.wait->palette_called || next_wait.wait->next_address!=0x16b4U ||
                remain_paused.bytes[0xc22dU]!=4U) return stage_failure(__FILE__, __LINE__);
        }
        set_input_repeat_timing_in_work_ram(*ram, 0x0402U);
        if (r16(kInputRepeatTimingAddress) != 0x0402U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Live polling: active-low inversion, BIOS start/select copy, edge, initial repeat delay (4), interval (2).
        w8(kBiosP1StartSelectAddress, 0x03U);
        w8(kBiosP2StartSelectAddress, 0x0CU);
        // Frame 1: P1 bit 0 & bit 4 pressed -> hw 0xEE; Status B low bits pressed -> 0xF5 -> ~ & 0x0F = 0x0A.
        if (!poll_inputs_frame_in_work_ram(*ram, ak_p1, HardwareInputPorts{0xEEU, 0xFEU, 0xF5U}) ||
            r8(kInputStatusBAddress) != 0x0AU || r8(kInputStatusBEdgeAddress) != 0x0AU ||
            r8(kInputActiveP1Address + 0U) != 0x03U || r8(kInputActiveP1Address + 2U) != 0x11U ||
            r8(kInputActiveP1Address + 3U) != 0x11U || r8(kInputActiveP1Address + 4U) != 0x11U ||
            r8(kInputActiveP1Address + 5U) != 4U ||
            r8(kInputActiveP2Address + 0U) != 0x0CU || r8(kInputRawP1Address + 4U) != 0x11U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Frames 2..4: held -> repeat byte (+4) stays 0 until timer hits 0 on frame 5.
        for (int f = 0; f < 3; ++f) {
            if (!poll_inputs_frame_in_work_ram(*ram, ak_p1, HardwareInputPorts{0xEEU, 0xFEU, 0xF5U}) ||
                r8(kInputActiveP1Address + 3U) != 0U || r8(kInputActiveP1Address + 4U) != 0U ||
                r8(kInputStatusBEdgeAddress) != 0U) {
                return stage_failure(__FILE__, __LINE__);
            }
        }
        if (!poll_inputs_frame_in_work_ram(*ram, ak_p1, HardwareInputPorts{0xEEU, 0xFEU, 0xF5U}) ||
            r8(kInputActiveP1Address + 4U) != 0x11U || r8(kInputActiveP1Address + 5U) != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Repeat interval = 2: frame 6 is 0, frame 7 fires 0x11 again.
        if (!poll_inputs_frame_in_work_ram(*ram, ak_p1, HardwareInputPorts{0xEEU, 0xFEU, 0xF5U}) ||
            r8(kInputActiveP1Address + 4U) != 0U ||
            !poll_inputs_frame_in_work_ram(*ram, ak_p1, HardwareInputPorts{0xEEU, 0xFEU, 0xF5U}) ||
            r8(kInputActiveP1Address + 4U) != 0x11U) {
            return stage_failure(__FILE__, __LINE__);
        }
        reset_input_repeat_timing_in_work_ram(*ram);
        if (r16(kInputRepeatTimingAddress) != 0x1002U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Demo record -> RLE replay round-trip covering short holds, multi-bit simultaneous transitions,
        // >15 frame header overflow (0x0F), >255 frame continuation overflow (0xFF), and immediate transitions after 0x0F.
        std::vector<std::uint8_t> rec_buf(kInputDemoStreamSize, 0x11U);
        if (!init_input_demo_in_work_ram(*ram, ak_p1, 1U, 1U, rec_buf) ||
            !is_input_demo_active_in_work_ram(*ram) ||
            r32(kInputDemoStreamPtrAddress) != 0x00000400U ||
            rec_buf[0] != 0xFFU || rec_buf[511] != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        std::vector<std::pair<std::uint8_t, std::uint8_t>> script;
        for (int i = 0; i < 3; ++i) script.push_back({0xFFU, 0xFFU});      // 3 frames idle (< 15)
        for (int i = 0; i < 2; ++i) script.push_back({0xFAU, 0xFDU});      // press bits 10 & 8 (P1=0x05) and bit 1 (P2=0x02) -> 0x0502
        for (int i = 0; i < 275; ++i) script.push_back({0xFEU, 0xFFU});    // hold P1=0x01 for 275 frames (hits 0x0F + 0xFF)
        for (int i = 0; i < 15; ++i) script.push_back({0xFDU, 0xFFU});     // change P1=0x02 for 15 frames
        script.push_back({0xFBU, 0xFFU});                                  // frame right on 0x0F boundary
        for (int i = 0; i < 5; ++i) script.push_back({0xFFU, 0x7FU});      // P2 bit 7 only (0x0080)

        for (const auto& [p1p, p2p] : script) {
            if (!poll_inputs_frame_in_work_ram(*ram, ak_p1, HardwareInputPorts{p1p, p2p, 0xFFU}, 1U, rec_buf)) {
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // Now initialize replay (dev_record_flag = 0) and verify every frame reproduces exact held word and active edges!
        auto replay_ram = std::make_unique<CartridgeRam>();
        if (!init_input_system_in_work_ram(*replay_ram, ak_p1) ||
            !init_input_demo_in_work_ram(*replay_ram, ak_p1, 1U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        for (std::size_t idx = 0U; idx < script.size(); ++idx) {
            const std::uint8_t expected_p1 = static_cast<std::uint8_t>(~script[idx].first);
            const std::uint8_t expected_p2 = static_cast<std::uint8_t>(~script[idx].second);
            const std::uint16_t expected_word = static_cast<std::uint16_t>(
                (static_cast<std::uint16_t>(expected_p1) << 8U) | expected_p2);
            if (!poll_inputs_frame_in_work_ram(
                    *replay_ram, ak_p1, HardwareInputPorts{0xFFU, 0xFFU, 0xFFU}, 0U, {}, rec_buf)) {
                return stage_failure(__FILE__, __LINE__);
            }
            const std::size_t h_at = static_cast<std::size_t>(kInputDemoHeldWordAddress - kWorkRamBaseAddress);
            const std::uint16_t got_word = static_cast<std::uint16_t>(
                (static_cast<std::uint16_t>(replay_ram->bytes[h_at]) << 8U) | replay_ram->bytes[h_at + 1U]);
            if (got_word != expected_word ||
                replay_ram->bytes[static_cast<std::size_t>(kInputActiveP1Address + 2U - kWorkRamBaseAddress)] != expected_p1 ||
                replay_ram->bytes[static_cast<std::size_t>(kInputActiveP2Address + 2U - kWorkRamBaseAddress)] != expected_p2) {
                return stage_failure(__FILE__, __LINE__);
            }
        }

        // Buffer-full transition to mode 2 and active P1/P2 zeroing.
        std::vector<std::uint8_t> end_buf(kInputDemoStreamSize, 0x00U);
        if (!init_input_demo_in_work_ram(*replay_ram, ak_p1, 0U, 0U)) {
            return stage_failure(__FILE__, __LINE__);
        }
        replay_ram->bytes[static_cast<std::size_t>(kInputDemoStreamOffsetAddress - kWorkRamBaseAddress)] = 0x02U;
        replay_ram->bytes[static_cast<std::size_t>(kInputDemoStreamOffsetAddress + 1U - kWorkRamBaseAddress)] = 0x00U;
        replay_ram->bytes[static_cast<std::size_t>(kInputActiveP1Address + 2U - kWorkRamBaseAddress)] = 0x55U;
        if (!poll_inputs_frame_in_work_ram(*replay_ram, ak_p1, HardwareInputPorts{}, 0U, {}, end_buf) ||
            replay_ram->bytes[static_cast<std::size_t>(kInputDemoModeAddress - kWorkRamBaseAddress)] != 2U ||
            replay_ram->bytes[static_cast<std::size_t>(kInputActiveP1Address + 2U - kWorkRamBaseAddress)] != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Fix VRAM rect fill: normal multi-column, empty width/height, and >= 0x7500 trap guard.
        const auto f_ok = plan_fix_fill_rect(0x7086U, 0x66F1U, 3U, 2U);
        if (f_ok.trapped || !f_ok.watchdog_kicked || f_ok.watchdog_value != 0x86U ||
            !f_ok.reset_vram_mod || !f_ok.wrote_tail_8200 || f_ok.next_vram_d0 != 0x70E6U ||
            f_ok.writes.size() != 6U ||
            f_ok.writes[0].vram_address != 0x7086U || f_ok.writes[1].vram_address != 0x7087U ||
            f_ok.writes[2].vram_address != 0x70A6U || f_ok.writes[5].vram_address != 0x70C7U ||
            f_ok.writes[5].tile_word != 0x66F1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto f_empty = plan_fix_fill_rect(0x7100U, 0x0020U, 0U, 5U);
        if (f_empty.trapped || !f_empty.writes.empty() || !f_empty.wrote_tail_8200 || f_empty.next_vram_d0 != 0x7100U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto f_trap = plan_fix_fill_rect(0x74FFU, 0x1234U, 1U, 2U);
        if (!f_trap.trapped || f_trap.writes.size() != 1U ||
            f_trap.writes[0].vram_address != 0x74FFU || f_trap.wrote_tail_8200 ||
            f_trap.next_vram_d0 != 0x74FFU) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AL: AES/Console Main Menu, Option Submenu (Players / Difficulty / Language / Exit), & actor init/tick.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) -> std::uint8_t {
            return ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)] = v;
        };
        const auto w32 = [&](std::uint32_t addr, std::uint32_t v) {
            const std::size_t at = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[at + 0U] = static_cast<std::uint8_t>((v >> 24U) & 0xFFU);
            ram->bytes[at + 1U] = static_cast<std::uint8_t>((v >> 16U) & 0xFFU);
            ram->bytes[at + 2U] = static_cast<std::uint8_t>((v >> 8U) & 0xFFU);
            ram->bytes[at + 3U] = static_cast<std::uint8_t>(v & 0xFFU);
        };
        const auto r32 = [&](std::uint32_t addr) -> std::uint32_t {
            const std::size_t at = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return (static_cast<std::uint32_t>(ram->bytes[at + 0U]) << 24U) |
                   (static_cast<std::uint32_t>(ram->bytes[at + 1U]) << 16U) |
                   (static_cast<std::uint32_t>(ram->bytes[at + 2U]) << 8U) |
                   ram->bytes[at + 3U];
        };

        std::vector<std::uint8_t> al_p1(kAesOptionLanguagePtrTableOffset + 0x40U, 0U);
        const char* hex_lut = "0123456789ABCDEF ";
        for (std::size_t i = 0U; i < 17U; ++i) {
            al_p1[kFixHexDigitsAsciiTableOffset + i] = static_cast<std::uint8_t>(hex_lut[i]);
        }
        const auto put16 = [&](std::size_t off, std::uint16_t v) {
            al_p1[off + 0U] = static_cast<std::uint8_t>((v >> 8U) & 0xFFU);
            al_p1[off + 1U] = static_cast<std::uint8_t>(v & 0xFFU);
        };
        const auto put32 = [&](std::size_t off, std::uint32_t v) {
            al_p1[off + 0U] = static_cast<std::uint8_t>((v >> 24U) & 0xFFU);
            al_p1[off + 1U] = static_cast<std::uint8_t>((v >> 16U) & 0xFFU);
            al_p1[off + 2U] = static_cast<std::uint8_t>((v >> 8U) & 0xFFU);
            al_p1[off + 3U] = static_cast<std::uint8_t>(v & 0xFFU);
        };
        const auto put_str = [&](std::size_t off, const char* s) {
            for (std::size_t i = 0U; ; ++i) {
                al_p1[off + i] = static_cast<std::uint8_t>(s[i]);
                if (s[i] == '\0') break;
            }
        };
        put_str(0x0861F4U, "GAME START   ");
        put_str(0x086202U, "  OPTION     ");
        put_str(0x086210U, "HOW TO PLAY  ");
        // Main menu descriptor at 0x08621E
        put32(0x08621EU, 0x00000000U); put16(0x086222U, 0U);
        put32(0x086224U, 0x00086246U); put16(0x086228U, 0U);
        put32(0x08622AU, 0x000861F4U); put32(0x08622EU, 0x00086280U);
        put32(0x086232U, 0x00086202U); put32(0x086236U, 0x000862BAU);
        put32(0x08623AU, 0x00086210U); put32(0x08623EU, 0x000862A2U);
        put32(0x086242U, 0xFFFFFFFFU);

        put_str(0x0862D4U, "        OPTION           ");
        put_str(0x0862EEU, "PLAYERS    :           ");
        put_str(0x086306U, "DIFFICULTY :           ");
        put_str(0x08631EU, "EASY      ");
        put_str(0x086329U, "NORMAL    ");
        put_str(0x086334U, "MVS       ");
        put_str(0x08633FU, "HARD      ");
        put_str(0x08634AU, "LANGUAGE   :           ");
        put_str(0x086362U, "JAPANESE  ");
        put_str(0x08636DU, "ENGLISH   ");
        put_str(0x086378U, "PORTUGUSE ");
        put_str(0x086383U, "SPANISH   ");
        put_str(0x08638EU, "EXIT");
        // Option menu descriptor at 0x086394
        put32(0x086394U, 0x00000000U); put16(0x086398U, 0U);
        put32(0x08639AU, 0x00086246U); put16(0x08639EU, 0U);
        put32(0x0863A0U, 0x000862D4U);
        put32(0x086484U + 0U, 0x0008631EU); put32(0x086484U + 4U, 0x00086329U);
        put32(0x086484U + 8U, 0x00086334U); put32(0x086484U + 12U, 0x0008633FU);
        const std::array<std::uint8_t, 8> d_map{0x00U, 0xFFU, 0x01U, 0x02U, 0xFFU, 0x03U, 0xFFU, 0xFFU};
        for (std::size_t i = 0U; i < 8U; ++i) al_p1[0x086494U + i] = d_map[i];
        put32(0x086558U + 0U, 0x00086362U); put32(0x086558U + 4U, 0x0008636DU);
        put32(0x086558U + 8U, 0x00086378U); put32(0x086558U + 12U, 0x00086383U);

        const std::array<std::uint16_t, 36> opt_desc_words{
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x6246U, 0x0000U, 0x0008U, 0x62D4U,
            0x0000U, 0x0000U, 0xFFFFU, 0xFFFEU, 0x0000U, 0x0000U, 0x0008U, 0x62EEU,
            0x0008U, 0x63DCU, 0x0008U, 0x6306U, 0x0008U, 0x64EEU, 0x0008U, 0x634AU,
            0x0008U, 0x6568U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x638EU,
            0x0008U, 0x65F4U, 0xFFFFU, 0xFFFFU,
        };
        for (std::size_t i = 0U; i < opt_desc_words.size(); ++i) {
            put16(0x086394U + i * 2U, opt_desc_words[i]);
        }

        constexpr std::uint32_t kParentActor = 0x00104100U;
        constexpr std::uint32_t kChildActor = 0x00104200U;
        w32(kChildActor + 0x0CU, kParentActor);

        const auto actor_init = init_aes_main_menu_actor_in_work_ram(*ram, al_p1, kChildActor);
        if (!actor_init.valid ||
            actor_init.actor_table_callee != 0x000028F2U ||
            actor_init.actor_table_address != 0x000866CCU ||
            actor_init.scene_script_callee != 0x0009B180U ||
            actor_init.scene_script_address != 0x00086730U ||
            actor_init.char_draw_callback != 0x000798FEU ||
            actor_init.next_handler_address != 0x0008664AU ||
            r32(kChildActor) != 0x0008664AU ||
            !actor_init.root_menu.pushed || actor_init.root_menu.item_count != 3U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Player mask test across all 4 BIOS_PLAYER_MOD1/2 pairs.
        w8(kBiosPlayerMode1Address, 1U); w8(kBiosPlayerMode2Address, 0U);
        if (update_aes_menu_active_player_mask_in_work_ram(*ram) != 1U) return stage_failure(__FILE__, __LINE__);
        w8(kBiosPlayerMode1Address, 2U); w8(kBiosPlayerMode2Address, 3U);
        if (update_aes_menu_active_player_mask_in_work_ram(*ram) != 2U) return stage_failure(__FILE__, __LINE__);
        w8(kBiosPlayerMode1Address, 3U); w8(kBiosPlayerMode2Address, 1U);
        if (update_aes_menu_active_player_mask_in_work_ram(*ram) != 3U) return stage_failure(__FILE__, __LINE__);

        // Game Start & How To Play write parent[+0x5E] = 1 and 2 respectively.
        const auto gs_mv = handle_aes_main_menu_game_start_in_work_ram(*ram, kChildActor, 0U);
        const auto gs_ok = handle_aes_main_menu_game_start_in_work_ram(*ram, kChildActor, 3U);
        const auto hp_ok = handle_aes_main_menu_how_to_play_in_work_ram(*ram, kChildActor, 3U);
        if (!gs_mv.valid || gs_mv.sound_requests != 1U || gs_mv.last_sound_id != 0x10FCU ||
            !gs_ok.valid || !gs_ok.updated_parent || gs_ok.last_sound_id != 0x1124U ||
            !hp_ok.valid || !hp_ok.updated_parent || r8(kParentActor + 0x5EU) != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Push Option submenu at (7, 4), test Players (wrap 1..5), Difficulty ({0,2,3,5}), Language (0..3 + 0x100000), Exit.
        const auto opt_open = handle_aes_main_menu_option_in_work_ram(*ram, al_p1, 3U);
        if (!opt_open.valid || !opt_open.pushed_menu || opt_open.last_sound_id != 0x10E3U ||
            opt_open.push_result.item_count != 7U) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (!set_menu_cursor_index_in_work_ram(*ram, al_p1, 2U).valid) return stage_failure(__FILE__, __LINE__); // row 2 = PLAYERS
        w8(kSoftDipPlayersAddress, 1U);
        const auto p_left = handle_aes_option_players_in_work_ram(*ram, al_p1, 1U);
        const auto p_right = handle_aes_option_players_in_work_ram(*ram, al_p1, 2U);
        const auto p_draw = handle_aes_option_players_in_work_ram(*ram, al_p1, 5U);
        if (!p_left.valid || p_left.updated_value != 5U || p_left.drawn_text != "05" ||
            !p_right.valid || p_right.updated_value != 1U || p_right.drawn_text != "01" ||
            !p_draw.valid || !p_draw.redrawn || p_draw.writes.size() != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }

        if (!set_menu_cursor_index_in_work_ram(*ram, al_p1, 3U).valid) return stage_failure(__FILE__, __LINE__); // row 3 = DIFFICULTY
        w8(kSoftDipDifficultyAddress, 1U); // invalid -> resolve_aes_option_difficulty_label snaps +1 -> NORMAL (2)
        const auto d_snap = handle_aes_option_difficulty_in_work_ram(*ram, al_p1, 5U);
        const auto d_fwd = handle_aes_option_difficulty_in_work_ram(*ram, al_p1, 2U); // 2 -> 3 (MVS)
        const auto d_fwd2 = handle_aes_option_difficulty_in_work_ram(*ram, al_p1, 2U); // 3 -> 5 (HARD)
        const auto d_wrap = handle_aes_option_difficulty_in_work_ram(*ram, al_p1, 2U); // 5 -> 0 (EASY)
        const auto d_back = handle_aes_option_difficulty_in_work_ram(*ram, al_p1, 1U); // 0 -> 5 (HARD)
        if (!d_snap.valid || d_snap.updated_value != 2U || d_snap.drawn_text != "NORMAL    " ||
            !d_fwd.valid || d_fwd.updated_value != 3U || d_fwd.drawn_text != "MVS       " ||
            !d_fwd2.valid || d_fwd2.updated_value != 5U || d_fwd2.drawn_text != "HARD      " ||
            !d_wrap.valid || d_wrap.updated_value != 0U || d_wrap.drawn_text != "EASY      " ||
            !d_back.valid || d_back.updated_value != 5U || d_back.drawn_text != "HARD      ") {
            return stage_failure(__FILE__, __LINE__);
        }

        if (!set_menu_cursor_index_in_work_ram(*ram, al_p1, 4U).valid) return stage_failure(__FILE__, __LINE__); // row 4 = LANGUAGE
        w8(kSoftDipLanguageAddress, 0U);
        const auto l_back = handle_aes_option_language_in_work_ram(*ram, al_p1, 1U); // 0 -> 3 (SPANISH)
        const auto l_wrap = handle_aes_option_language_in_work_ram(*ram, al_p1, 2U); // 3 -> 0 (JAPANESE)
        const auto l_eng = handle_aes_option_language_in_work_ram(*ram, al_p1, 2U);  // 0 -> 1 (ENGLISH)
        const auto l_pt = handle_aes_option_language_in_work_ram(*ram, al_p1, 2U);   // 1 -> 2 (PORTUGUSE)
        if (!l_back.valid || l_back.updated_value != 3U || l_back.drawn_text != "SPANISH   " ||
            !l_wrap.valid || l_wrap.updated_value != 0U || l_wrap.drawn_text != "JAPANESE  " ||
            !l_eng.valid || l_eng.updated_value != 1U || l_eng.drawn_text != "ENGLISH   " ||
            !l_pt.valid || l_pt.updated_value != 2U || l_pt.drawn_text != "PORTUGUSE " ||
            r8(kWorkRamBaseAddress) != 2U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Exit & cancel close Option submenu, then tick empty stack resets actor handler to 0x08662A.
        const auto ex_ok = handle_aes_option_exit_in_work_ram(*ram, 3U);
        if (!ex_ok.valid || !ex_ok.closed_menu || ex_ok.last_sound_id != 0x10E2U) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Clear top menu window pointer to empty stack to test tick re-push return.
        w32(kMenuTopWindowPtrAddress, 0U);
        const auto tick_empty = tick_aes_main_menu_actor_in_work_ram(*ram, al_p1, kChildActor);
        if (!tick_empty.valid || !tick_empty.repush_scheduled ||
            tick_empty.next_handler_address != 0x0008662AU || r32(kChildActor) != 0x0008662AU) {
            return stage_failure(__FILE__, __LINE__);
        }
    }

    // Slice AM: AES Memory Card Load/Save, Checksum, Stage Select (Mission 1..6), & boot/post-game scene launchers.
    {
        auto ram = std::make_unique<CartridgeRam>();
        const auto r8 = [&](std::uint32_t addr) -> std::uint8_t {
            return ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)];
        };
        const auto w8 = [&](std::uint32_t addr, std::uint8_t v) {
            ram->bytes[static_cast<std::size_t>(addr - kWorkRamBaseAddress)] = v;
        };
        const auto r16 = [&](std::uint32_t addr) -> std::uint16_t {
            const std::size_t at = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram->bytes[at]) << 8U) |
                                              ram->bytes[at + 1U]);
        };
        const auto w16 = [&](std::uint32_t addr, std::uint16_t v) {
            const std::size_t at = static_cast<std::size_t>(addr - kWorkRamBaseAddress);
            ram->bytes[at + 0U] = static_cast<std::uint8_t>((v >> 8U) & 0xFFU);
            ram->bytes[at + 1U] = static_cast<std::uint8_t>(v & 0xFFU);
        };
        const auto r32 = [&](std::uint32_t addr) -> std::uint32_t {
            return (static_cast<std::uint32_t>(r16(addr)) << 16U) | r16(addr + 2U);
        };
        const auto w32 = [&](std::uint32_t addr, std::uint32_t v) {
            w16(addr, static_cast<std::uint16_t>((v >> 16U) & 0xFFFFU));
            w16(addr + 2U, static_cast<std::uint16_t>(v & 0xFFFFU));
        };

        std::vector<std::uint8_t> am_p1(kAesCardSaveHeaderStringOffset + kAesCardSaveHeaderStringSize, 0U);
        const auto put16 = [&](std::size_t off, std::uint16_t v) {
            am_p1[off + 0U] = static_cast<std::uint8_t>((v >> 8U) & 0xFFU);
            am_p1[off + 1U] = static_cast<std::uint8_t>(v & 0xFFU);
        };
        const auto put_str = [&](std::size_t off, const char* s) {
            for (std::size_t i = 0U; ; ++i) {
                am_p1[off + i] = static_cast<std::uint8_t>(s[i]);
                if (s[i] == '\0') break;
            }
        };
        put_str(0x086814U, "DATA LOAD ?  ");
        put_str(0x086822U, "DATA SAVE ?  ");
        put_str(0x086830U, "LOAD OK.");
        put_str(0x086839U, "LOAD NG.");
        put_str(0x086842U, "SAVE OK.");
        put_str(0x08684BU, "NO SAVE.");
        put_str(0x086854U, "   YES ");
        put_str(0x08685CU, "   NO  ");
        put_str(0x086864U, "STAGE SELECT  ");
        put_str(0x086873U, "MISSION 1");
        put_str(0x08687DU, "MISSION 2");
        put_str(0x086887U, "MISSION 3");
        put_str(0x086891U, "MISSION 4");
        put_str(0x08689BU, "MISSION 5");
        put_str(0x0868A5U, "MISSION 6");
        put_str(0x086CDEU, "METAL SLUG 2        ");

        const auto put_words = [&](std::size_t off, std::span<const std::uint16_t> words) {
            for (std::size_t i = 0U; i < words.size(); ++i) put16(off + i * 2U, words[i]);
        };
        const std::array<std::uint16_t, 24> card_load_words{
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x68E0U, 0x0000U, 0x0008U, 0x6814U,
            0x0000U, 0x0000U, 0xFFFFU, 0xFFFEU, 0x0000U, 0x0000U, 0x0008U, 0x6854U,
            0x0008U, 0x6968U, 0x0008U, 0x685CU, 0x0008U, 0x693EU, 0xFFFFU, 0xFFFFU,
        };
        put_words(0x0868B0U, card_load_words);
        const std::array<std::uint16_t, 24> card_load_result_words{
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x68E0U, 0x0000U, 0x0008U, 0x6839U,
            0x0008U, 0x693EU, 0xFFFFU, 0xFFFFU,
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x68E0U, 0x0000U, 0x0008U, 0x6830U,
            0x0008U, 0x6A42U, 0xFFFFU, 0xFFFFU,
        };
        put_words(0x086A12U, card_load_result_words);
        const std::array<std::uint16_t, 40> stage_sel_words{
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x68E0U, 0x0000U, 0x0008U, 0x6864U,
            0x0000U, 0x0000U, 0xFFFFU, 0xFFFEU, 0x0000U, 0x0000U,
            0x0008U, 0x6873U, 0x0008U, 0x6ADAU,
            0x0008U, 0x687DU, 0x0008U, 0x6ADAU,
            0x0008U, 0x6887U, 0x0008U, 0x6ADAU,
            0x0008U, 0x6891U, 0x0008U, 0x6ADAU,
            0x0008U, 0x689BU, 0x0008U, 0x6ADAU,
            0x0008U, 0x68A5U, 0x0008U, 0x6ADAU,
            0xFFFFU, 0xFFFFU,
        };
        put_words(0x086A8AU, stage_sel_words);
        const std::array<std::uint16_t, 24> card_save_words{
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x68E0U, 0x0000U, 0x0008U, 0x6822U,
            0x0000U, 0x0000U, 0xFFFFU, 0xFFFEU, 0x0000U, 0x0000U, 0x0008U, 0x6854U,
            0x0008U, 0x6BACU, 0x0008U, 0x685CU, 0x0008U, 0x693EU, 0xFFFFU, 0xFFFFU,
        };
        put_words(0x086B7CU, card_save_words);
        const std::array<std::uint16_t, 24> card_save_result_words{
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x68E0U, 0x0000U, 0x0008U, 0x6842U,
            0x0008U, 0x693EU, 0xFFFFU, 0xFFFFU,
            0x0000U, 0x0000U, 0x0000U, 0x0008U, 0x68E0U, 0x0000U, 0x0008U, 0x684BU,
            0x0008U, 0x693EU, 0xFFFFU, 0xFFFFU,
        };
        put_words(0x086C6CU, card_save_result_words);

        // 1. Default save buffer & checksum (0xADDF) + authentic 33-byte clear guard.
        w8(kAesCardChecksumAddress + 2U, 0x77U);
        const auto def_chk = init_aes_card_default_save_buffer_in_work_ram(*ram, am_p1);
        if (!def_chk || *def_chk != 0xADDFU || r16(kAesCardChecksumAddress) != 0xADDFU ||
            r8(kAesCardChecksumAddress + 2U) != 0U ||
            compute_aes_card_checksum_in_work_ram(*ram) != 0xADDFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // 2. Initialize Card sub-actor -> Load Yes (valid checksum & bad checksum) -> Stage Select -> Save Yes.
        constexpr std::uint32_t kParentActor = 0x00104100U;
        constexpr std::uint32_t kChildActor = 0x00104200U;
        w32(kChildActor + 0x0CU, kParentActor);
        w32(kChildActor + 0x6CU, kAesCardLoadMenuDescAddress);
        w16(kChildActor + 0x70U, 4U);
        w16(kChildActor + 0x72U, 4U);
        const auto sub_init = init_aes_card_sub_actor_in_work_ram(*ram, am_p1, kChildActor);
        if (!sub_init.valid || sub_init.next_handler_address != 0x00086CC6U ||
            r32(kChildActor) != 0x00086CC6U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Card menu tick: timeout hit, player mask update, and close on +0x76 != 0.
        w8(kBiosPlayerMode1Address, 1U); w8(kBiosPlayerMode2Address, 0U);
        w16(kChildActor + 0x74U, 1U);
        const auto ct_to = tick_aes_card_menu_in_work_ram(*ram, kChildActor);
        if (!ct_to.valid || !ct_to.timeout_triggered || ct_to.closed_menu || ct_to.applied_mask != 1U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto no_e6 = handle_aes_card_item_no_in_work_ram(*ram, kChildActor, 6U);
        if (!no_e6.valid || r16(kChildActor + 0x74U) != 0x001EU) return stage_failure(__FILE__, __LINE__);

        if (!set_menu_cursor_index_in_work_ram(*ram, am_p1, 2U).valid) return stage_failure(__FILE__, __LINE__);
        const auto load_e6 = handle_aes_card_load_yes_in_work_ram(*ram, am_p1, kChildActor, 6U);
        if (!load_e6.valid || load_e6.return_d0 != 2U || r16(kChildActor + 0x74U) != 0x0A8CU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Good card answer (0) + matching checksum -> LOAD OK & 0x10C25C = 0xFF.
        const auto load_ok = handle_aes_card_load_yes_in_work_ram(*ram, am_p1, kChildActor, 3U, std::uint8_t{0U});
        if (!load_ok.valid || !load_ok.bios_card_called || !load_ok.checksum_matched ||
            !load_ok.pushed_menu || load_ok.pushed_desc_address != kAesCardLoadOkDescAddress ||
            r8(kAesCardLoadedFlagAddress) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Corrupted checksum -> restores 0xADDF defaults and pushes LOAD NG.
        w8(kAesCardUnlockedStageAddress, 4U); // breaks checksum against stored 0xADDF
        const auto load_ng = handle_aes_card_load_yes_in_work_ram(*ram, am_p1, kChildActor, 3U, std::uint8_t{0U});
        if (!load_ng.valid || load_ng.checksum_matched || !load_ng.restored_defaults ||
            load_ng.pushed_desc_address != kAesCardLoadNgDescAddress ||
            r8(kAesCardUnlockedStageAddress) != 0U) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Stage select trigger when unlocked == 0 -> closes; when unlocked == 2 -> pushes Stage Select.
        const auto trig_closed = handle_aes_stage_select_trigger_or_no_in_work_ram(*ram, am_p1, kChildActor, 3U);
        if (!trig_closed.valid || !trig_closed.closed_menu || r8(kChildActor + 0x76U) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kChildActor + 0x76U, 0U);
        w8(kAesCardUnlockedStageAddress, 2U);
        const auto trig_open = handle_aes_stage_select_trigger_or_no_in_work_ram(*ram, am_p1, kChildActor, 3U);
        if (!trig_open.valid || !trig_open.pushed_menu ||
            trig_open.pushed_desc_address != kAesStageSelectMenuDescAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto stg_init = handle_aes_stage_select_item_in_work_ram(*ram, am_p1, kChildActor, 6U);
        if (!stg_init.valid || !stg_init.cursor_jumped) return stage_failure(__FILE__, __LINE__);
        // Unlocked cursor row (cursor 4 -> stage 2) plays move SFX on event 0 & commits on event 3.
        const auto stg_unlocked_mv = handle_aes_stage_select_item_in_work_ram(*ram, am_p1, kChildActor, 0U);
        if (!stg_unlocked_mv.valid || !stg_unlocked_mv.played_move_sfx ||
            stg_unlocked_mv.cursor_stepped_past_locked) {
            return stage_failure(__FILE__, __LINE__);
        }
        // Locked cursor row (cursor 6 -> stage 4 > unlocked=2) dims with 0x0F30 on event 5 & skips on event 0.
        if (!set_menu_cursor_index_in_work_ram(*ram, am_p1, 6U).valid) return stage_failure(__FILE__, __LINE__);
        const auto stg_dim = handle_aes_stage_select_item_in_work_ram(*ram, am_p1, kChildActor, 5U);
        const auto stg_skip = handle_aes_stage_select_item_in_work_ram(*ram, am_p1, kChildActor, 0U);
        if (!stg_dim.valid || !stg_dim.dimmed_locked_draw || stg_dim.dim_attr != 0x0F30U ||
            stg_dim.dimmed_text != "MISSION 5" ||
            !stg_skip.valid || !stg_skip.cursor_stepped_past_locked) {
            return stage_failure(__FILE__, __LINE__);
        }
        if (!set_menu_cursor_index_in_work_ram(*ram, am_p1, 4U).valid) return stage_failure(__FILE__, __LINE__);
        const auto stg_pick = handle_aes_stage_select_item_in_work_ram(*ram, am_p1, kChildActor, 3U);
        if (!stg_pick.valid || !stg_pick.selected_stage || stg_pick.selected_stage_index != 2U ||
            stg_pick.stage_commit_callee != 0x0008F042U || !stg_pick.closed_menu) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Tick card menu with +0x76 != 0 closes menu and zeroes input mask.
        const auto ct_close = tick_aes_card_menu_in_work_ram(*ram, kChildActor);
        if (!ct_close.valid || !ct_close.closed_menu || ct_close.applied_mask != 0U) return stage_failure(__FILE__, __LINE__);

        // Save Yes: timeout + SAVE OK / NO SAVE paths.
        w32(kChildActor + 0x6CU, kAesCardSaveMenuDescAddress);
        if (!init_aes_card_sub_actor_in_work_ram(*ram, am_p1, kChildActor).valid) return stage_failure(__FILE__, __LINE__);
        const auto sv_e6 = handle_aes_card_save_yes_in_work_ram(*ram, am_p1, kChildActor, 6U);
        if (!sv_e6.valid || !sv_e6.cursor_stepped || r16(kChildActor + 0x74U) != 0x012CU) return stage_failure(__FILE__, __LINE__);
        const auto sv_ok = handle_aes_card_save_yes_in_work_ram(*ram, am_p1, kChildActor, 3U, std::uint8_t{0U});
        const auto sv_ng = handle_aes_card_save_yes_in_work_ram(*ram, am_p1, kChildActor, 3U, std::uint8_t{1U});
        if (!sv_ok.valid || !sv_ok.bios_card_delete_called || !sv_ok.bios_card_called ||
            sv_ok.pushed_desc_address != kAesCardSaveOkDescAddress ||
            !sv_ng.valid || sv_ng.pushed_desc_address != kAesCardNoSaveDescAddress) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Card sub-actor tick notifies parent[+0x5E] = 0xFF when menu stack is empty.
        w32(kMenuTopWindowPtrAddress, 0U);
        const auto sub_done = tick_aes_card_sub_actor_in_work_ram(*ram, am_p1, kChildActor);
        if (!sub_done.valid || !sub_done.notified_parent || r8(kParentActor + 0x5EU) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }

        // Boot Load & Post-Game Save scene initializers (immediate exit vs spawning 0x086C9C child).
        w16(0x105AD0U, 10U);
        w32(0x105ACCU, 0x00104400U);
        w32(kParentActor + 0x08U, kParentActor);
        w32(0x00104408U, 0x00104600U);
        w8(kParentActor + 0x5EU, 0U);
        const auto boot_skip = init_aes_card_boot_load_scene_in_work_ram(
            *ram, am_p1, kParentActor, std::uint8_t{1U}, std::uint16_t{1U});
        if (!boot_skip.valid || !boot_skip.exited_immediately || r8(kParentActor + 0x5EU) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        w8(kParentActor + 0x5EU, 0U);
        const auto boot_ok = init_aes_card_boot_load_scene_in_work_ram(
            *ram, am_p1, kParentActor, std::uint8_t{0U}, std::uint16_t{1U});
        if (!boot_ok.valid || !boot_ok.spawned_menu_actor ||
            boot_ok.spawned_child_address != 0x00104400U ||
            boot_ok.child_desc_address != kAesCardLoadMenuDescAddress ||
            r32(0x0010446CU) != kAesCardLoadMenuDescAddress ||
            r16(0x00104470U) != 4U || r16(0x00104472U) != 4U) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto save_skip = init_aes_card_post_game_save_scene_in_work_ram(
            *ram, kParentActor, std::uint8_t{0x80U});
        if (!save_skip.valid || !save_skip.exited_immediately || r8(kParentActor + 0x5EU) != 0xFFU) {
            return stage_failure(__FILE__, __LINE__);
        }
        const auto save_ok = init_aes_card_post_game_save_scene_in_work_ram(
            *ram, kParentActor, std::uint8_t{0U});
        if (!save_ok.valid || !save_ok.spawned_menu_actor ||
            save_ok.spawned_child_address != 0x00104600U ||
            save_ok.child_desc_address != kAesCardSaveMenuDescAddress ||
            r32(0x0010466CU) != kAesCardSaveMenuDescAddress) {
            return stage_failure(__FILE__, __LINE__);
        }
    }
    return EXIT_SUCCESS;
}
