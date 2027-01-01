// One mission of Dubai at a time, for comparing Linux and Windows (WSL stops after a minute or so): DUBAI_START=0..5 picks it, a SUM line
// of memory and picture every 600 frames. Otherwise tools/dubai/whole.cpp as it was on 2027-01-01.
// A whole game from the first mission to the credits by a player that only presses buttons: nothing in the game's memory
// is written. It loads the original ROM and the mod folder as the program itself does (--missions --mods).
//   whole <roms> <mods folder> <mod> <frames> <seed> <output folder>
// DUBAI_LIGHT=1: only the log, no pictures and no sound. DUBAI_PLAYERS=2: two of them play together, and all of it is counted for both.
// Pictures and mono sound (sound.raw, 55560 Hz) are kept only while the new bosses and enemies are there.
#define main play_scripts_main
#include "../play_scripts.cpp"
#undef main
#include "mslug2/runtime/mods.h"
#ifdef DUBAI_ATTACKS
#include "../../build/dubai/attack_log.h"
AttackLog attack_log;
#endif

int main(int argc, char** argv) {
    if (argc < 7) return EXIT_FAILURE;
    runtime::FileStorage storage;
    if (std::string error; !storage.load(argv[1], error)) { std::cerr << error << '\n'; return EXIT_FAILURE; }
    runtime::ModSet mods;
    if (!runtime::load_mods(storage.data(), argv[2], runtime::split_mod_list(argv[3]), mods)) { std::cerr << mods.messages.front() << '\n'; return EXIT_FAILURE; }
    storage.set_replacement_sounds(mods.sounds);
    const auto frames = std::stoull(argv[4]);
    const auto seed = static_cast<unsigned>(std::stoul(argv[5]));
    const std::filesystem::path folder = argv[6];
    std::filesystem::create_directories(folder);
    const unsigned players = std::getenv("DUBAI_PLAYERS") != nullptr && *std::getenv("DUBAI_PLAYERS") == '2' ? 2U : 1U;
    const unsigned start = std::getenv("DUBAI_START") != nullptr ? static_cast<unsigned>(std::atoi(std::getenv("DUBAI_START"))) : 0U;
    std::uint64_t noted = 0U;
    const bool light = std::getenv("DUBAI_LIGHT") != nullptr;
    auto session = std::make_unique<runtime::GameSession>(storage);
    auto picture = std::make_unique<hal::FrameBuffer>();
    session->set_rules(&mods.rules);
    session->set_pacing(runtime::Pacing::original);
    if (!session->power_on(runtime::PowerOn::mission_menu)) return EXIT_FAILURE;
    Script script((folder / "script.txt").string());
    if (argc > 7) {                                             // a --record file of the program itself: the same buttons, the last picture
        std::vector<RecordedInput> inputs; std::ifstream file(argv[7]); std::string text;
        while (std::getline(file, text, ',')) {
            unsigned long long period = 0U; unsigned pad = 0U, start = 0U, pad2 = 0U;
            if (std::sscanf(text.c_str(), "%llu:%x:%x:%x", &period, &pad, &start, &pad2) < 3) { std::cout << "ENTRY " << text << '\n'; continue; }
            RecordedInput input; input.period = period;
            input.pads.pads = {static_cast<u8>(pad), static_cast<u8>(pad2)}; input.pads.start_select = static_cast<u8>(start);
            inputs.push_back(input);
        }
        hal::PadState now{}; std::size_t k = 0U;
        for (std::uint64_t period = 0U; period < frames; ++period) {
            while (k < inputs.size() && inputs[k].period <= period) now = inputs[k++].pads;
            session->run_period(now, *picture);
        }
        std::ofstream out(folder / "replay.ppm", std::ios::binary);
        out << "P6\n" << video::kScreenWidth << ' ' << video::kScreenHeight << "\n255\n";
        for (const auto pixel : picture->pixels) { out.put(static_cast<char>(pixel >> 16U)); out.put(static_cast<char>(pixel >> 8U)); out.put(static_cast<char>(pixel)); }
        std::cout << "REPLAYED " << k << " of " << inputs.size() << " changes, " << session->logic_frames() << " frames\n";
        return EXIT_SUCCESS;
    }
    MachinePlayer player(*session, storage.p1_rom(), script, 1U, players, seed);
    std::ofstream wav(folder / "sound.raw", std::ios::binary);
    std::ofstream commands(folder / "sound.txt");
    const auto word = [&](u32 a) { return unsigned{session->ram().bytes[a & 0xFFFFU]} << 8U | session->ram().bytes[(a + 1U) & 0xFFFFU]; };
    const auto report = [] {
#ifdef DUBAI_ATTACKS
        for (const auto& [name, row] : attack_log.rows) std::cout << "ATTACK " << name << " begun " << row.begun << " frames " << row.frames << " shots " << row.shots << " hits " << row.hits << " kills " << row.kills << '\n';
#endif
    };
    Place place;
    hal::PadState pads{};
    std::uint64_t next = 0U, moved = 0U, samples = 0U, entry = 0U;
    unsigned last_mission = 99U, last_area = 99U, last_progress = 0U, deaths = 0U, written = 0U, highest = 0U;
    bool playing = false;
    std::array<bool, 2> was_dying{}, joined{};
    std::array<unsigned, 2> fallen{};
    while (session->logic_frames() < frames && !session->stopped()) {
        const auto t = session->logic_frames();
        if (place.advance(*session)) {
            if (place.entry != entry) { std::cout << "ENTRY " << t << ' ' << place.entry << std::endl; entry = place.entry; }
            const auto self = word(kPlayer1) << 16U | word(kPlayer1 + 2U);
            if (!playing && self >= 0x90000U && self < 0xA0000U && t > 300U) { playing = true; std::cout << "PLAYING " << t << std::endl; }
            if (!playing) {                                     // the title and the mission menu, first line; then the soldier
                pads = {};
                if (t % 60U == 20U || t % 60U == 21U) pads.start_select = static_cast<u8>(hal::kStart1 | (players == 2U ? hal::kStart2 : 0U));
                if (t > 300U && (t % 60U == 40U || t % 60U == 41U)) pads.pads = {hal::kPadA, players == 2U ? hal::kPadA : std::uint8_t{0U}};
            } else {
                const auto before = session->ram().bytes;
                Place as_from_machine = place;
                as_from_machine.entry = 2U;
                if (written == 0U) as_from_machine.frame = 0U;
                written = 1U;
                script.written.clear();
                pads = player.decide(as_from_machine);
                for (const auto& [address, value] : script.written) session->poke(address, before[address & 0xFFFFU]);   // no help at all
                if (session->ram().bytes != before) { std::cout << "CHEAT " << t << std::endl; return EXIT_FAILURE; }
                const auto stuck = t - moved;
                for (unsigned who = 0U; who < players; ++who) {
                    const u32 me = who == 0U ? kPlayer1 : kPlayer2;
                    const auto mine = word(me) << 16U | word(me + 2U);
                    const auto t = session->logic_frames() + who * 23U;     // the two do not move as one
                    const int px = static_cast<std::int16_t>(word(me + kScreenX)), py = static_cast<std::int16_t>(word(me + kScreenY));
                    u32 boss = 0U; unsigned best = 700U;
                    for (u32 slot = 0U; slot < kActorCount; ++slot) {
                        const auto a = kActors + slot * kActorBytes;
                        const unsigned health = word(a + kHealth), sx = word(a + kScreenX);
                        const auto state = word(a) << 16U | word(a + 2U);
                        if (sx >= 0x160U && sx <= 0xFFC0U) continue;
                        if (state == 0xDFF14U && (word(a + 0x6CU) <= 5U || word(a + 0x6CU) == 15U)) { best = 0xFFFFU; boss = a; }
                        if (state > 0x6000U && state < 0x300000U && health > best && health < 0x2800U) { best = health; boss = a; }
                    }
                    if (boss != 0U) {
                        const int x = static_cast<std::int16_t>(word(boss + kScreenX)) - px, y = static_cast<std::int16_t>(word(boss + kScreenY)) - py;
                        unsigned pad = 0U;
                        if (std::abs(x) < 40 && y > 40) pad = hal::kPadUp;
                        else { const bool turn = std::abs(x) > 90 || t % 16U < 3U; pad = turn ? (x > 0 ? hal::kPadRight : hal::kPadLeft) : 0U; if (y > 50) pad |= t % 40U < 20U ? hal::kPadUp : 0U; }
                        if (t % 60U < 4U) pad |= hal::kPadB;
                        if (t % 90U == 50U || t % 90U == 51U) pad |= hal::kPadC;
                        if (t % 4U < 2U) pad |= hal::kPadA;
                        pads.pads[who] = static_cast<std::uint8_t>(pad);
                    } else if (stuck > 400U) {                  // no way on: jumps ahead, then the other way round, then up
                        const auto phase = t / 128U % 4U;
                        unsigned pad = phase == 1U ? hal::kPadLeft : phase == 3U ? hal::kPadUp : hal::kPadRight;
                        if (t % 40U < 12U) pad |= hal::kPadB;
                        if (t % 4U < 2U) pad |= hal::kPadA;
                        pads.pads[who] = static_cast<std::uint8_t>(pad);
                    }
                    if (!joined[who] && mine >= 0x90000U && mine < 0xA0000U) { joined[who] = true; std::cout << "JOINED " << who + 1U << " at " << session->logic_frames() << std::endl; }
                    // Its dying states begin at 0x9462E (MachinePlayer::alive).
                    const bool dying = mine >= 0x9462EU && mine < 0x94820U;
                    if (dying && !was_dying[who]) {
                        ++deaths; ++fallen[who];
                        std::cout << "DEATH " << deaths << " at " << session->logic_frames() << " mission " << word(kMission) + 1U << " progress " << std::hex << word(kCameraProgress) << std::dec << " player " << who + 1U;
#ifdef DUBAI_ATTACKS
                        const auto hit = attack_log.last.find(me);
                        if (hit != attack_log.last.end() && attack_log.now - hit->second.second <= 3U) { ++attack_log.rows[hit->second.first].kills; std::cout << " by " << hit->second.first; }
#endif
                        std::cout << std::endl;
                    }
                    was_dying[who] = dying;
                }
            }
            script.buttons(place, pads);
        }
        if (session->menu_open()) pads = {};                    // the frames stand still there: let go
        if (session->menu_open()) {
            static std::uint64_t opened = session->periods(); const auto since = session->periods() - opened;
            if (since % 40U >= 30U && since % 40U < 33U) { if (since / 40U < start) pads.pads[0] = hal::kPadDown; else pads.start_select = hal::kStart1; }
        }
        if (session->periods() > frames * 6U) { std::cout << "NO END" << std::endl; return EXIT_FAILURE; }
#ifdef DUBAI_ATTACKS
        attack_log.now = session->logic_frames();
#endif
        session->run_period(pads, *picture);
        const auto now = session->logic_frames();
        bool fresh = false; unsigned chief = 99U, roles = 0U;
        for (u32 slot = 0U; slot < kActorCount; ++slot) {
            const auto a = kActors + slot * kActorBytes;
            const auto state = word(a) << 16U | word(a + 2U);
            if (state < 0xDFF00U || state > 0xDFF14U) continue;
            fresh = true;
            const auto role = word(a + 0x6CU), sx = word(a + kScreenX);
            if (state == 0xDFF14U && role <= 15U && sx < 0x140U) { roles |= 1U << role; if (role <= 5U || role == 15U) chief = role; }
        }
        if (fresh && !light) {
            for (const auto& sample : session->sound()) {
                const auto mono = static_cast<std::int16_t>((int{sample.left} + int{sample.right}) / 2);
                wav.write(reinterpret_cast<const char*>(&mono), 2); ++samples;
            }
            for (const auto c : session->sound_commands()) commands << now << ' ' << samples << ' ' << std::hex << unsigned{c} << " roles " << roles << std::dec << '\n';
        }
        if (now < next) continue;
        next = now + 60U;
        if (now >= noted + 600U) {
            noted = now; std::uint64_t sum = 1469598103934665603ULL;
            for (const auto b : session->ram().bytes) sum = (sum ^ b) * 1099511628211ULL;
            for (const auto p : picture->pixels) sum = (sum ^ p) * 1099511628211ULL;
            std::cout << "SUM " << now << ' ' << std::hex << sum << std::dec << std::endl;
        }
        if (std::getenv("DUBAI_START") != nullptr && playing && word(kMission) == start + 1U) { std::cout << "MISSION DONE " << now << " deaths " << deaths << std::endl; return EXIT_SUCCESS; }
        const unsigned progress = word(kCameraProgress), mission = word(kMission), area = word(kArea);
        if (progress != last_progress) moved = now;
        last_progress = progress;
        if (mission != last_mission || area != last_area) { std::cout << "STAGE " << now << ' ' << mission + 1U << '.' << area << " entry " << place.entry << std::endl; moved = now; }
        const bool over = highest >= 5U && (mission < 5U || place.entry != 1U);
        last_mission = mission; last_area = area; highest = playing && mission < 8U ? std::max(highest, mission) : highest;
        if (light) {}
        else if (chief != 99U ? now / 60U % 2U == 0U : roles != 0U ? now / 60U % 5U == 0U : now / 60U % 30U == 0U) {
            char name[64];
            std::snprintf(name, sizeof name, "%06llu_%u%u_%04X_%04X.ppm", static_cast<unsigned long long>(now), mission + 1U, area, progress, roles);
            std::ofstream file(folder / name, std::ios::binary);
            file << "P6\n" << video::kScreenWidth << ' ' << video::kScreenHeight << "\n255\n";
            for (const auto pixel : picture->pixels) { file.put(static_cast<char>(pixel >> 16U)); file.put(static_cast<char>(pixel >> 8U)); file.put(static_cast<char>(pixel)); }
        }
        if (over) { std::cout << "END " << now << " deaths " << deaths << " (" << fallen[0] << " and " << fallen[1] << ")" << std::endl; report(); return EXIT_SUCCESS; }
    }
    report();
    if (session->stopped()) { std::cout << "STOP " << runtime::describe(session->stop()) << std::endl; return EXIT_FAILURE; }
    std::cout << "NOT FINISHED " << session->logic_frames() << " mission " << last_mission + 1U << " progress " << std::hex << last_progress << std::dec << " deaths " << deaths << std::endl;
    return EXIT_FAILURE;
}
