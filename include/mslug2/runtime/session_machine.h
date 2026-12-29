#pragma once

// The game as something that can go back (runtime/rollback.h).

#include "mslug2/runtime/game_session.h"
#include "mslug2/runtime/mods.h"
#include "mslug2/runtime/rollback.h"

#include <array>
#include <cstdint>
#include <functional>
#include <memory>

namespace mslug2::runtime {

class SessionMachine : public RollbackMachine {
public:
    // `show` runs one period of the session and shows it. The session must not write high scores or a memory card: a period
    // may turn out to be wrong.
    SessionMachine(GameSession& session, std::function<void(const hal::PadState&)> show);

    void save(std::size_t slot) override;
    void load(std::size_t slot) override;
    void run(const hal::PadState& input, bool shown) override;
    [[nodiscard]] std::uint32_t checksum(std::size_t slot) const override { return checksum((*snapshots_)[slot]); }
    [[nodiscard]] static std::uint32_t checksum(const SessionSnapshot& snapshot);     // of the work RAM

private:
    GameSession& session_;
    std::function<void(const hal::PadState&)> show_;
    std::unique_ptr<std::array<SessionSnapshot, Rollback::kSlots>> snapshots_;
    std::unique_ptr<hal::FrameBuffer> unseen_;
};

// The same on two machines whose game goes the same way from the same controls: the programs, the music and the rules of the
// mods, but not their pictures.
std::uint64_t game_fingerprint(const hal::Storage& storage, const ModSet& mods);

}  // namespace mslug2::runtime
