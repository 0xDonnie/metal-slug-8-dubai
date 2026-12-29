#pragma once

// The real game played by two machines over a simulated network, compared with the same play on one machine.

#include "mslug2/runtime/session_machine.h"
#include "mslug2/runtime/smooth_display.h"
#include "simulated_network.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <string_view>
#include <vector>

namespace mslug2::tools {

// What a machine player pressed and changed in every period, and what came of it.
struct PlayedAlone {
    struct Period {
        hal::PadState pads{};
        std::vector<std::pair<std::uint32_t, std::uint8_t>> pokes{};
    };
    std::vector<Period> periods{};
    std::map<std::uint32_t, std::uint32_t> sums{};      // of the work RAM before a period
};

class OnlineCheck {
public:
    using MakeSession = std::function<std::unique_ptr<runtime::GameSession>()>;     // not yet switched on
    OnlineCheck(hal::Storage& storage, const PlayedAlone& alone, const MakeSession& make) : storage_(storage), alone_(alone) {
        for (auto& player : players_) player = std::make_unique<Player>(*this, make());
        // One of them has the smooth display on.
        players_[1]->smooth = std::make_unique<runtime::SmoothDisplay>(*players_[1]->session, storage, nullptr);
    }

    // Of a session's work RAM, as the online game compares it.
    static std::uint32_t sum(const runtime::GameSession& session) {
        runtime::SessionSnapshot snapshot;
        session.save(snapshot, false);
        return runtime::SessionMachine::checksum(snapshot);
    }

    // `alone`: the session that played alone, as it was when its play ended.
    bool play(const Conditions& conditions, unsigned seed, runtime::GameSession& alone) {
        const auto fingerprint = runtime::game_fingerprint(storage_, {});
        Match match(conditions, seed, *players_[0], *players_[1], fingerprint, fingerprint, [this](unsigned player, std::uint32_t period) {
            hal::PadState own{};
            if (period >= alone_.periods.size()) return own;
            const auto& both = alone_.periods[period].pads;
            own.pads[0] = both.pads[player];
            own.start_select = static_cast<std::uint8_t>(both.start_select & (player == 0U ? hal::kStart1 | hal::kSelect1 | hal::kCoin1 : hal::kStart2 | hal::kSelect2));
            return own;
        });
        match.games[0].host({}, 99U);
        match.games[1].join(7U);
        std::array<std::uint32_t, 2> checked{}, wrong{}, last{};
        // In the periods after the end nothing is pressed, so that nothing is left to correct.
        const auto end = static_cast<std::uint32_t>(alone_.periods.size()) + 40U;
        const auto start = std::chrono::steady_clock::now();
        for (std::uint64_t steps = 0U; steps < 8U * end && (match.games[0].rollback().now() < end || match.games[1].rollback().now() < end); ++steps) {
            match.step();
            for (std::size_t i = 0U; i < 2U; ++i) {
                const auto& check = match.games[i].rollback().check();
                if (check.period == last[i]) continue;
                last[i] = check.period;
                const auto known = alone_.sums.find(check.period);
                if (known == alone_.sums.end()) continue;
                ++checked[i];
                if (known->second != check.sum && ++wrong[i] <= 3U) std::cout << "  player " << i + 1U << " differs before period " << check.period << '\n';
            }
        }
        const auto time = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        bool good = true;
        for (std::size_t i = 0U; i < 2U; ++i) {
            const auto& game = match.games[i];
            const auto& statistics = game.rollback().statistics();
            std::cout << "ONLINE player " << i + 1U << ": periods " << game.rollback().now() << " checked " << checked[i] << " wrong " << wrong[i] << " delay " << game.delay()
                      << " waited " << match.waited[i] << " corrected " << statistics.corrections << " times, by up to " << statistics.farthest << " periods"
                      << (game.drifted() ? ", DRIFTED" : "") << (players_[i]->session->stopped() ? ", STOPPED" : "") << (players_[i]->smooth ? ", smooth" : "") << '\n';
            good = good && wrong[i] == 0U && checked[i] + 5U > end / runtime::Rollback::kCheckEvery && !game.drifted() && !players_[i]->session->stopped();
        }
        const auto after = std::make_unique<runtime::SessionSnapshot>();
        alone.save(*after);
        for (std::size_t i = 0U; i < 2U; ++i) {
            alone.restore(*after);
            good = same_from_here(alone, *players_[i], i + 1U) && good;
        }
        std::cout << "COST " << time / (2.0 * end) << " ms per period and machine, longest " << std::max(players_[0]->longest, players_[1]->longest) << " ms with corrections\n";
        return good;
    }

private:
    struct Player;
    // Everything else, too: pictures and sound of the next two seconds.
    static bool same_from_here(runtime::GameSession& alone, Player& player, std::size_t number) {
        const auto wanted = std::make_unique<hal::FrameBuffer>();
        while (alone.periods() < player.session->periods()) alone.run_period({}, *wanted);
        unsigned pictures = 0U, sounds = 0U, memories = 0U;
        constexpr unsigned kPeriods = 120U;
        for (unsigned i = 0U; i < kPeriods; ++i) {
            alone.run_period({}, *wanted);
            player.session->run_period({}, *player.frame);
            pictures += wanted->pixels != player.frame->pixels ? 1U : 0U;
            const auto a = alone.sound(), b = player.session->sound();
            sounds += std::equal(a.begin(), a.end(), b.begin(), b.end(), [](const auto& x, const auto& y) { return x.left == y.left && x.right == y.right; }) ? 0U : 1U;
            memories += alone.ram().bytes != player.session->ram().bytes ? 1U : 0U;
        }
        std::cout << "THEN player " << number << ": of " << kPeriods << " periods " << pictures << " with another picture, " << sounds << " with another sound, " << memories << " with another RAM\n";
        return pictures + sounds + memories == 0U;
    }

    // Applies the machine player's changes, too, which stand for what a real player would have managed without them.
    struct Player final : runtime::SessionMachine {
        Player(const OnlineCheck& check, std::unique_ptr<runtime::GameSession> made)
            : SessionMachine(*made, [this](const hal::PadState& input) { if (smooth) smooth->run_period(input, *frame); else session->run_period(input, *frame); }),
              session(std::move(made)), owner(check) {}
        void run(const hal::PadState& input, bool shown) override {
            const auto begin = std::chrono::steady_clock::now();
            if (const auto period = session->periods(); period < owner.alone_.periods.size())
                for (const auto& [address, value] : owner.alone_.periods[period].pokes) session->poke(address, value);
            SessionMachine::run(input, shown);
            spent += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - begin).count();
            if (shown) { longest = std::max(longest, spent); spent = 0.0; }
        }
        std::unique_ptr<runtime::GameSession> session;
        std::unique_ptr<runtime::SmoothDisplay> smooth{};
        std::unique_ptr<hal::FrameBuffer> frame = std::make_unique<hal::FrameBuffer>();
        const OnlineCheck& owner;
        double spent = 0.0, longest = 0.0;
    };

    hal::Storage& storage_;
    const PlayedAlone& alone_;
    std::array<std::unique_ptr<Player>, 2> players_{};
};

}  // namespace mslug2::tools
