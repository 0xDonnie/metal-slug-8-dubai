// The machine player of tools/play_scripts.cpp on another ROM folder, quick and with pictures.
//   play <rom_dir> <mission 1..6> <players> <frames> <seed> <pictures' folder> <every so many frames> [still]
// still: the player only stands there, to look at what an event script does.
#define main play_scripts_main
#include "../play_scripts.cpp"
#undef main
#include "mslug2/runtime/mods.h"
#include "mslug2/recomp/diagnostics.h"
#include "mslug2/runtime/smooth_display.h"
#ifdef DUBAI_SCREEN                                             // DUBAI_GPU: the program's own window and graphics card, not to be seen
#include "mslug2/runtime/smooth_screen.h"
#include "platform/sdl3/sdl_platform.h"
#endif

int main(int argc, char** argv) {
    if (argc < 8) return EXIT_FAILURE;
    runtime::FileStorage storage;
    if (std::string error; !storage.load(argv[1], error)) { std::cerr << error << '\n'; return EXIT_FAILURE; }
    runtime::ModSet voices;                                     // DUBAI_VOICES=<mods folder>/<mod>: its sounds, for a changed ROM set that has none
    if (const char* const from = std::getenv("DUBAI_VOICES")) {
        const std::filesystem::path mod = from;
        if (!runtime::load_mods(storage.data(), mod.parent_path().string(), runtime::split_mod_list(mod.filename().string()), voices)) { std::cerr << voices.messages.front() << '\n'; return EXIT_FAILURE; }
        storage.set_replacement_sounds(voices.sounds);
    }
    const auto mission = static_cast<unsigned>(std::stoul(argv[2])), players = static_cast<unsigned>(std::stoul(argv[3]));
    const auto frames = std::stoull(argv[4]);
    const auto seed = static_cast<unsigned>(std::stoul(argv[5]));
    const std::filesystem::path folder = argv[6];
    const auto every = std::stoull(argv[7]);
    std::filesystem::create_directories(folder);
    auto session = std::make_unique<runtime::GameSession>(storage);
    auto picture = std::make_unique<hal::FrameBuffer>();
    session->set_pacing(runtime::Pacing::original);
    session->set_rules(&voices.rules);
    if (!session->power_on(runtime::PowerOn::machine)) return EXIT_FAILURE;
    // DUBAI_WIDE=<pixels on a line>: the wide and smooth display, and its pictures.
    std::unique_ptr<runtime::SmoothDisplay> wide;
    if (const char* const width = std::getenv("DUBAI_WIDE")) {
        wide = std::make_unique<runtime::SmoothDisplay>(*session, storage, &voices.rules, runtime::SmoothDisplay::Options{std::getenv("DUBAI_GLIDE") != nullptr, true});
        wide->set_shape(std::stod(width) / video::kScreenHeight);
    }
    runtime::SmoothDisplay::View seen{};
    std::vector<std::uint32_t> sides;
#ifdef DUBAI_SCREEN
    std::unique_ptr<platform::SdlPlatform> window;
    std::optional<runtime::SmoothScreen> screen;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* shot = nullptr;
    std::uint64_t slowest = 0U, shown = 0U, total = 0U;
    if (std::getenv("DUBAI_GPU") != nullptr) {
        window = std::make_unique<platform::SdlPlatform>();
        if (!window->open("Metal Slug 8 test", 3)) { std::cerr << window->error() << '\n'; return EXIT_FAILURE; }
        int count = 0;
        SDL_Window** const windows = SDL_GetWindows(&count);
        SDL_HideWindow(windows[0]);
        renderer = SDL_GetRenderer(windows[0]);
        SDL_free(windows);
        const auto facts = SDL_GetRendererProperties(renderer);
        std::cout << "RENDERER " << SDL_GetRendererName(renderer) << std::endl;
        (void)facts;
        window->fill_window(wide != nullptr);
        if (wide) { window->fit_window(wide->width()); (void)window->poll_events(); screen.emplace(*window, *window, 0.0); }
        int w = 0, h = 0;
        SDL_GetRenderOutputSize(renderer, &w, &h);
        shot = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, w, h);
        if (shot == nullptr || !SDL_SetRenderTarget(renderer, shot)) { std::cerr << SDL_GetError() << '\n'; return EXIT_FAILURE; }
    }
#endif
    Script script((folder / "script.txt").string());
    MachinePlayer player(*session, storage.p1_rom(), script, mission, players, seed);
    const bool still_player = argc > 8 && std::string_view(argv[8]) == "still";
    Place place;
    hal::PadState pads{};
    std::uint64_t next = 0U;
    unsigned last_mission = 99U, last_area = 99U, last_progress = 0U;
    std::uint64_t still = 0U;
    const bool fair = std::getenv("DUBAI_FAIR") != nullptr;
    unsigned last_lives = 99U, deaths = 0U;
    std::ofstream wav;
    if (std::getenv("DUBAI_WAV")) wav.open(folder / "sound.raw", std::ios::binary);
    const auto word = [&](u32 a) { return unsigned{session->ram().bytes[a & 0xFFFFU]} << 8U | session->ram().bytes[(a + 1U) & 0xFFFFU]; };
    while (session->logic_frames() < frames && !session->stopped()) {
        script.written.clear();
        if (place.advance(*session)) {
            const auto before = fair ? session->ram().bytes : decltype(session->ram().bytes){};
            pads = player.decide(place);
            if (fair) {                                     // what the machine player gives itself, and does to the bosses, does not count
                const auto undo = [&](u32 at) { session->poke(at, before[at & 0xFFFFU]); };
                for (u32 slot = 0U; slot < kActorCount; ++slot) {
                    const auto a = kActors + slot * kActorBytes;
                    if (a == kPlayer1 || a == kPlayer2) continue;
                    for (const u32 field : {kHealth, kHealth + 1U, kHitFlags, kDamage}) if (session->ram().bytes[(a + field) & 0xFFFFU] != before[(a + field) & 0xFFFFU]) undo(a + field);
                }
                session->poke(0x10F000U, 0U);
                for (const u32 at : {0x10C346U, 0x10C34CU, 0x10C34DU}) undo(at);
                const unsigned lives = session->ram().bytes[(kPlayer1 + 0x5FU) & 0xFFFFU], had = before[(kPlayer1 + 0x5FU) & 0xFFFFU];
                if (last_lives != 99U && had < last_lives) { ++deaths; std::cout << "DEATH " << session->logic_frames() << " at " << std::hex << word(kCameraProgress) << std::dec << " mission " << word(kMission) + 1U << " so far " << deaths << " lives " << last_lives << " to " << had << std::endl; }
                if (last_lives != lives) std::cout << "LIVES " << session->logic_frames() << " " << last_lives << " " << had << " " << lives << std::endl;
                last_lives = lives;
            }
            // DUBAI_AIM: at a boss it does what a person does: goes near, looks at the strongest enemy and shoots without a pause.
            if (std::getenv("DUBAI_AIM")) {
                u32 boss = 0U; unsigned best = 700U;
                for (u32 slot = 0U; slot < kActorCount; ++slot) {
                    const auto a = kActors + slot * kActorBytes;
                    const unsigned health = word(a + kHealth), sx = word(a + kScreenX);
                    const auto state = word(a) << 16U | word(a + 2U);
                    if (state == 0xDFF14U && (word(a + 0x6CU) <= 5U || word(a + 0x6CU) == 15U) && (sx < 0x160U || sx > 0xFFC0U)) { best = 0xFFFFU; boss = a; }   // one of the new bosses, however weak
                    if (state > 0x6000U && state < 0x300000U && health > best && health < 0x2800U && (sx < 0x160U || sx > 0xFFC0U)) { best = health; boss = a; }
                }
                if (boss != 0U) {
                    const int x = static_cast<std::int16_t>(word(boss + kScreenX)) - static_cast<std::int16_t>(word(kPlayer1 + kScreenX));
                    const int y = static_cast<std::int16_t>(word(boss + kScreenY)) - static_cast<std::int16_t>(word(kPlayer1 + kScreenY));
                    const auto t = session->logic_frames();
                    unsigned pad = 0U;
                    if (std::abs(x) < 40 && y > 40) pad = hal::kPadUp;
                    else { const bool turn = std::abs(x) > 90 || t % 16U < 3U; pad = turn ? (x > 0 ? hal::kPadRight : hal::kPadLeft) : 0U; if (y > 50) pad |= t % 40U < 20U ? hal::kPadUp : 0U; }
                    if (t % 60U < 4U) pad |= hal::kPadB;            // jumps now and then
                    if (t % 90U == 50U || t % 90U == 51U) pad |= hal::kPadC;
                    if (t % 4U < 2U) pad |= hal::kPadA;
                    pads.pads[0] = static_cast<std::uint8_t>(pad);
                }
            }
            if (still_player && session->logic_frames() > 620U) {
                pads = {};
                session->poke(kPlayer1 + 0x14U, static_cast<std::uint8_t>(session->ram().bytes[(kPlayer1 + 0x14U) & 0xFFFFU] | 0x40U));   // nothing hurts it
                session->poke(0x1013B4U, 58U);
            }
            // It gives itself weapons without taking them up, and those do not shoot: back to the pistol.
            if (word(0x10C34CU) == 200U) { session->poke(0x10C346U, 0xFFU); session->poke(0x10C34CU, 0xFFU); session->poke(0x10C34DU, 0xFFU); }
            // The machine player pushes right for ever, and stands where a heavy enemy wants to come in. A person steps back.
            // And it only looks to the right: when it gets no farther, it plays the other way round for a while.
            if (still > 600U && session->logic_frames() % 1024U < 512U)
                for (auto& pad : pads.pads) {
                    const auto sides = pad & (hal::kPadLeft | hal::kPadRight);
                    pad = static_cast<std::uint8_t>(pad & ~(hal::kPadLeft | hal::kPadRight));
                    if (sides == hal::kPadLeft) pad |= hal::kPadRight;
                    if (sides == hal::kPadRight) pad |= hal::kPadLeft;
                }
            if (still > 600U && session->logic_frames() % 1024U >= 512U) {                          // helicopters: below them, and up
                u32 prey = 0U;
                for (u32 slot = 0U; slot < kActorCount; ++slot) {
                    const auto a = kActors + slot * kActorBytes;
                    const auto state = word(a) << 16U | word(a + 2U);
                    if (state >= 0xABB00U && state < 0xAC900U && word(a + 0x66U) == 7U) prey = a;
                }
                if (prey != 0U) {
                    const int apart = static_cast<int>(word(prey + kScreenX)) - static_cast<int>(word(kPlayer1 + kScreenX));
                    const auto side = apart > 12 ? hal::kPadRight : apart < -12 ? hal::kPadLeft : std::uint8_t{0U};
                    pads.pads[0] = static_cast<std::uint8_t>(hal::kPadUp | side | (session->logic_frames() / 4U % 2U ? hal::kPadA : 0U));
                    if (session->logic_frames() % 128U < 8U) pads.pads[0] |= hal::kPadB;
                }
            }
            // DUBAI_HURRY: a button held during the staff roll, which makes it faster.
            if (std::getenv("DUBAI_HURRY") && session->ram().bytes[0xC31FU] == 6U) pads.pads[0] = hal::kPadA;
            script.buttons(place, pads);
        }
        // DUBAI_WEAK: the last ship has little strength left, to get to the ending soon.
        if (std::getenv("DUBAI_WEAK") && session->logic_frames() % 256U == 0U)
            for (u32 slot = 0U; slot < kActorCount; ++slot) {
                const auto a = kActors + slot * kActorBytes;
                const auto state = word(a) << 16U | word(a + 2U);
                if (state >= 0xA2E50U && state < 0xA3200U && word(a + 0x4EU) > 0x30U && word(a + 0x4EU) < 0x8000U) { session->poke(a + 0x4EU, 0U); session->poke(a + 0x4FU, 0x30U); }
            }
        if (wide) {
            wide->run_period(pads, *picture);
            const auto view = wide->unmoved_view(1);
            if (view.width != seen.width || view.continued != seen.continued) std::cout << "VIEW " << session->logic_frames() << " mission " << last_mission + 1U << " left " << view.left << " width " << view.width << (view.continued ? " continued" : "") << '\n';
            else if (std::abs(view.left - seen.left) > 24) std::cout << "JUMP " << session->logic_frames() << " mission " << last_mission + 1U << ' ' << seen.left << " to " << view.left << '\n';
            seen = view;
        } else session->run_period(pads, *picture);
#ifdef DUBAI_SCREEN
        if (window) {
            (void)window->poll_events();
            const auto began = SDL_GetTicksNS();
            if (wide) { for (const double phase : {0.0, 0.5}) if (!screen->show_at(*wide, phase, "")) { std::cout << "SCREEN " << window->error() << '\n'; return EXIT_FAILURE; } }
            else if (!window->present(*picture, "")) { std::cout << "SCREEN " << window->error() << '\n'; return EXIT_FAILURE; }
            const auto took = SDL_GetTicksNS() - began;
            slowest = std::max(slowest, took); total += took; ++shown;
        }
#endif
        if (std::getenv("DUBAI_HURRY") && session->logic_frames() % 60U == 0U && (word(0x10E758U) | word(0x10E75AU) | word(0x10E750U) | word(0x10E752U)) != 0U)
            std::cout << "LAYERS " << session->logic_frames() << ' ' << last_mission + 1U << ' ' << std::hex << word(0x10E758U) << ' ' << word(0x10E750U) << std::dec << '\n';
        if (wav.is_open())                                  // DUBAI_WAV: the sound as 16 bit stereo, without any sound device
            for (const auto& sample : session->sound()) { wav.write(reinterpret_cast<const char*>(&sample.left), 2); wav.write(reinterpret_cast<const char*>(&sample.right), 2); }
        const auto now = session->logic_frames();
        if (now < next) continue;
        next = now + every;
        if (const char* from = std::getenv("DUBAI_FROM"); from != nullptr && now < std::stoull(from)) next = now + 60U;
        const unsigned progress = word(kCameraProgress);
        if (std::getenv("DUBAI_LAYERS")) {
            for (const u32 layer : {0x10C538U, 0x10D5BEU, 0x10E644U}) {
                std::cout << now << ' ' << std::hex << layer;
                for (u32 k = 0U; k < 0x3CU; k += 2U) std::cout << ' ' << word(layer + k);
                std::cout << " / ";
                for (u32 k = 0x40U; k < 0x86U; k += 2U) std::cout << ' ' << word(layer + k);
                std::cout << std::dec << '\n';
            }
        }
        if (const char* dump = std::getenv("DUBAI_DUMP"); dump != nullptr && now / every == std::stoull(dump) / every) {
            std::ofstream(folder / "ram.bin", std::ios::binary).write(reinterpret_cast<const char*>(session->ram().bytes.data()), 0x10000);
            std::ofstream vram(folder / "vram.bin", std::ios::binary);
            for (const auto cell : session->display().lspc.vram) { vram.put(static_cast<char>(cell >> 8U)); vram.put(static_cast<char>(cell)); }
        }
        if (std::getenv("DUBAI_GUN")) {
            std::cout << "GUN " << now << std::hex << " at " << progress << " weapon";
            for (u32 a = 0x10C340U; a < 0x10C360U; a += 2U) std::cout << ' ' << word(a);
            std::cout << " state " << word(kPlayer1) << word(kPlayer1 + 2U) << " /";
            for (u32 a = 0x5CU; a < 0xA8U; a += 2U) std::cout << ' ' << word(kPlayer1 + a);
            std::cout << std::dec << '\n';
        }
        if (std::getenv("DUBAI_BOSS"))
            for (u32 slot = 0U; slot < kActorCount; ++slot) {
                const auto a = kActors + slot * kActorBytes;
                const auto state = word(a) << 16U | word(a + 2U);
                if (state >= 0xA2E50U && state < 0xA3200U)
                    std::cout << "BOSS " << now << std::hex << ' ' << state << " hp " << word(a + 0x4EU) << " screen " << word(a + 0x3CU) << ',' << word(a + 0x40U) << " 50 " << word(a + 0x50U) << word(a + 0x52U)
                              << " 58 " << word(a + 0x58U) << " 12 " << word(a + 0x12U) << ' ' << word(a + 0x14U) << " player " << word(0x1013B4U + 0U) << std::dec << '\n';
            }
        if (std::getenv("DUBAI_HP"))                        // everybody with much strength left
            for (u32 slot = 0U; slot < kActorCount; ++slot) {
                const auto a = kActors + slot * kActorBytes;
                if ((word(a) << 16U | word(a + 2U)) <= 0x5000U || word(a + 0x4EU) < 0x30U || word(a + 0x4EU) >= 0x8000U) continue;
                std::cout << "HP " << now << ' ' << slot << std::hex << ' ' << (word(a) << 16U | word(a + 2U)) << std::dec << ' ' << word(a + 0x4EU) << " at " << static_cast<std::int16_t>(word(a + kScreenX)) << ','
                          << static_cast<std::int16_t>(word(a + kScreenY)) << " player " << static_cast<std::int16_t>(word(kPlayer1 + kScreenX)) << ',' << static_cast<std::int16_t>(word(kPlayer1 + kScreenY)) << " weapon " << std::hex << word(0x10C34CU) << std::dec << '\n';
            }
        still = progress == last_progress ? still + (next - now) : 0U;
        last_progress = progress;
        if (word(kMission) != last_mission || word(kArea) != last_area) std::cout << "STAGE " << now << ' ' << word(kMission) + 1U << '.' << word(kArea) << std::endl;
        last_mission = word(kMission); last_area = word(kArea);
        if (const char* from = std::getenv("DUBAI_FROM"); from != nullptr && now < std::stoull(from)) continue;
        char name[64];
        std::snprintf(name, sizeof name, "%06llu_%u%u_%04X.ppm", static_cast<unsigned long long>(now), last_mission + 1U, last_area, progress);
#ifdef DUBAI_SCREEN
        if (window) {
            SDL_Surface* const got = SDL_RenderReadPixels(renderer, nullptr);
            if (got == nullptr) { std::cout << "SCREEN " << SDL_GetError() << '\n'; return EXIT_FAILURE; }
            SDL_SaveBMP(got, (folder / name).replace_extension(".bmp").string().c_str());
            SDL_DestroySurface(got);
        }
#endif
        if (wide && wide->available()) {
            const auto view = wide->unmoved_view(1);
            sides.assign(static_cast<std::size_t>(view.width * video::kScreenHeight), 0U);
            wide->draw_unmoved(false, view, 1, 0, video::kScreenHeight, sides);
            std::ofstream file(folder / name, std::ios::binary);
            file << "P6\n" << view.width << ' ' << video::kScreenHeight << "\n255\n";
            std::string bytes;
            for (const auto pixel : sides) { bytes += static_cast<char>(pixel >> 16U); bytes += static_cast<char>(pixel >> 8U); bytes += static_cast<char>(pixel); }
            file << bytes;
            continue;
        }
        std::ofstream file(folder / name, std::ios::binary);
        file << "P6\n" << video::kScreenWidth << ' ' << video::kScreenHeight << "\n255\n";
        for (const auto pixel : picture->pixels) { file.put(static_cast<char>(pixel >> 16U)); file.put(static_cast<char>(pixel >> 8U)); file.put(static_cast<char>(pixel)); }
    }
#ifdef DUBAI_SCREEN
    if (window) std::cout << "SHOWN " << shown << " average ms " << static_cast<double>(total) / 1e6 / static_cast<double>(std::max<std::uint64_t>(shown, 1U)) << " slowest " << static_cast<double>(slowest) / 1e6 << '\n';
#endif
    const auto long_ = [&](u32 a) { return word(a) << 16U | word(a + 2U); };
    std::cout << std::hex << "COUNTS";
    for (u32 k = 0U; k < 9U; ++k) std::cout << ' ' << word(0x10C32EU + 2U * k);
    std::cout << '\n';
    for (u32 slot = 0U; slot < kActorCount; ++slot) {
        const auto a = kActors + slot * kActorBytes;
        if (long_(a) != kFreeSlot && long_(a) > 0x5000U)
            std::cout << "ACTOR " << long_(a) << " at " << word(a + kX) << ',' << word(a + kY) << " screen " << word(a + kScreenX) << ',' << word(a + kScreenY) << " group " << word(a + 0x66U) << '\n';
    }
    std::cout << std::dec;
#if defined(MSLUG_DEV_DIAGNOSTICS)
    if (session->stopped())
        for (std::size_t k = 0U; k < recomp::diagnostics::trail.count; ++k) {
            const auto& e = recomp::diagnostics::trail.events[k];
            std::cout << "NOTE " << e.category << ": " << e.reason << ' ' << std::hex << e.detail << std::dec << " at " << e.site.file_name() << ':' << e.site.line() << '\n';
        }
#endif
    if (session->stopped()) { std::cout << "STOP " << runtime::describe(session->stop()) << std::endl; return EXIT_FAILURE; }
    std::cout << "FRAMES " << session->logic_frames() << " progress " << std::hex << last_progress << std::endl;
    return EXIT_SUCCESS;
}
