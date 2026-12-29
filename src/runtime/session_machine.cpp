#include "mslug2/runtime/session_machine.h"

#include <span>
#include <utility>

namespace mslug2::runtime {

namespace {

class Hash {     // FNV-1a over 64-bit words: not against forgers, only against mistakes
public:
    void add(std::span<const std::uint8_t> bytes) {
        std::uint64_t word = bytes.size();
        std::size_t filled = 0U;
        for (const auto byte : bytes) {
            word = word << 8U | byte;
            if (++filled % 8U == 0U) mix(word);
        }
        mix(word);
    }
    void add(std::string_view text) { add(std::span(reinterpret_cast<const std::uint8_t*>(text.data()), text.size())); }
    void mix(std::uint64_t word) {
        value_ = (value_ ^ word) * 0x100000001B3U;
        value_ ^= value_ >> 32U;
    }
    [[nodiscard]] std::uint64_t value() const { return value_; }

private:
    std::uint64_t value_ = 0xCBF29CE484222325U;
};

}  // namespace

SessionMachine::SessionMachine(GameSession& session, std::function<void(const hal::PadState&)> show)
    : session_(session), show_(std::move(show)), snapshots_(std::make_unique<std::array<SessionSnapshot, Rollback::kSlots>>()),
      unseen_(std::make_unique<hal::FrameBuffer>()) {}

void SessionMachine::save(std::size_t slot) { session_.save((*snapshots_)[slot]); }

void SessionMachine::load(std::size_t slot) { session_.restore((*snapshots_)[slot]); }

void SessionMachine::run(const hal::PadState& input, bool shown) {
    if (shown) return show_(input);
    session_.observe_picture(nullptr, true);
    session_.run_period(input, *unseen_);
    session_.observe_picture(nullptr);
}

std::uint32_t SessionMachine::checksum(const SessionSnapshot& snapshot) {
    Hash hash;
    hash.add(snapshot.session.state_.ram.bytes);
    return static_cast<std::uint32_t>(hash.value() ^ hash.value() >> 32U);
}

std::uint64_t game_fingerprint(const hal::Storage& storage, const ModSet& mods) {
    Hash hash;
    for (const auto rom : {storage.p1_rom(), storage.p2_rom(), storage.sound_rom()}) hash.add(rom);
    hash.add(mods.rules_text);
    for (const auto& sound : mods.sounds) hash.mix(sound.request);
    return hash.value();
}

}  // namespace mslug2::runtime
