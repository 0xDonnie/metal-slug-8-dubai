// Does every attack of every boss begin, reach the player and kill? A soldier who only stands or walks to a place and never
// shoots, against a boss that never ends (its strength is set again), on the ROM set of `build.py --quick`.
// Lives and the clock are filled up again; being hit and dying are the game's own. Needs the counting copy of the actors
// (build/dubai/make_log.py).
//   attacks <rom_dir> <mission 1..6> <frames> <seed> <place: 0 far left, 1 middle, 2 close, 3 walks about and jumps>
#define main play_scripts_main
#include "../play_scripts.cpp"
#undef main
#include "../../build/dubai/attack_log.h"
AttackLog attack_log;

int main(int argc, char** argv) {
    if (argc < 6) return EXIT_FAILURE;
    runtime::FileStorage storage;
    if (std::string error; !storage.load(argv[1], error)) { std::cerr << error << '\n'; return EXIT_FAILURE; }
    const auto mission = static_cast<unsigned>(std::stoul(argv[2])), seed = static_cast<unsigned>(std::stoul(argv[4])), stance = static_cast<unsigned>(std::stoul(argv[5]));
    const auto frames = std::stoull(argv[3]);
    auto session = std::make_unique<runtime::GameSession>(storage);
    auto picture = std::make_unique<hal::FrameBuffer>();
    session->set_pacing(runtime::Pacing::original);
    if (!session->power_on(runtime::PowerOn::machine)) return EXIT_FAILURE;
    Script script("NUL");
    MachinePlayer player(*session, storage.p1_rom(), script, mission, 1U, seed);
    std::minstd_rand random(seed);
    const auto word = [&](u32 a) { return unsigned{session->ram().bytes[a & 0xFFFFU]} << 8U | session->ram().bytes[(a + 1U) & 0xFFFFU]; };
    const auto set = [&](u32 a, unsigned v) { session->poke(a, static_cast<u8>(v >> 8U)); session->poke(a + 1U, static_cast<u8>(v)); };
    const char* const only = std::getenv("DUBAI_ROLE");         // another enemy by its role, with `build.py --test`
    Place place;
    hal::PadState pads{};
    unsigned full = 0U, deaths = 0U, move = 0U;
    std::uint64_t met = 0U;
    bool was_dying = false;
    while (session->logic_frames() < frames && !session->stopped()) {
        const auto t = session->logic_frames();
        if (place.advance(*session)) {
            script.written.clear();
            if (met == 0U) pads = player.decide(place);          // it makes itself invulnerable: not from the boss on
            u32 boss = 0U;
            for (u32 slot = 0U; slot < kActorCount; ++slot) {
                const auto a = kActors + slot * kActorBytes;
                if ((word(a) << 16U | word(a + 2U)) == 0xDFF14U && (only != nullptr ? word(a + 0x6CU) == std::stoul(only) : word(a + 0x6CU) <= 5U || word(a + 0x6CU) == 15U)) boss = a;
            }
            const auto self = word(kPlayer1) << 16U | word(kPlayer1 + 2U);
            if (boss != 0U) {
                if (met == 0U) {
                    met = t;
                    session->poke(kPlayer1 + 0x14U, static_cast<u8>(session->ram().bytes[(kPlayer1 + 0x14U) & 0xFFFFU] & 0xBFU));
                    session->poke(0x10F000U, 0U);
                }
                if (session->ram().bytes[(kPlayer1 + 0x5FU) & 0xFFFFU] < 2U) session->poke(kPlayer1 + 0x5FU, 3U);
                session->poke(0x1013B4U, 58U);
                full = only != nullptr ? 4U : word(boss + 0x84U);
                set(boss + 0x4EU, only != nullptr || (t - met) / 1500U % 2U == 0U ? full : full * 4U / 10U);      // calm, then angry, then calm
                session->poke(boss + 0x14U, static_cast<u8>(session->ram().bytes[(boss + 0x14U) & 0xFFFFU] & 0x7FU));
                const int px = static_cast<std::int16_t>(word(kPlayer1 + kScreenX)), bx = static_cast<std::int16_t>(word(boss + kScreenX));
                if (t % 24U == 0U) move = random();
                const int goal = stance == 0U ? 0x30 : stance == 1U ? 0x80 : stance == 2U ? bx + (px < bx ? -84 : 84) : static_cast<int>(move % 0x110U) + 0x18;
                unsigned pad = px < goal - 5 ? hal::kPadRight : px > goal + 5 ? hal::kPadLeft : 0U;
                if (stance == 3U && t % 40U < 4U) pad |= hal::kPadB;
                pads = {};
                pads.pads[0] = static_cast<u8>(pad);
                if (t % 32U < 2U) pads.start_select = hal::kStart1;
                if (session->credits_bcd() < 5U && t % 32U >= 10U && t % 32U < 13U) pads.start_select |= hal::kCoin1;
            }
            const bool dying = self >= 0x9462EU && self < 0x94820U;
            if (met != 0U && dying && !was_dying) {
                ++deaths;
                const auto hit = attack_log.last.find(kPlayer1);
                if (hit != attack_log.last.end() && attack_log.now - hit->second.second <= 3U) ++attack_log.rows[hit->second.first].kills;
            }
            was_dying = dying;
        }
        attack_log.now = session->logic_frames();
        session->run_period(pads, *picture);
    }
    for (const auto& [name, row] : attack_log.rows)
        std::cout << "ATTACK " << name << " begun " << row.begun << " frames " << row.frames << " shots " << row.shots << " hits " << row.hits << " kills " << row.kills << '\n';
    std::cout << "END mission " << mission << " place " << stance << " deaths " << deaths << (session->stopped() ? " STOPPED" : "") << std::endl;
    return session->stopped() ? EXIT_FAILURE : EXIT_SUCCESS;
}
