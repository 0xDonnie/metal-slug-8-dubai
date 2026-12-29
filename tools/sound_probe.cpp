// Runs the translated sound driver against recordings of the original (tools/capture_sound_reference.py). Opens no audio
// device.
//
//   sound_probe replay <241-m1.m1> <build/sound_reference/name>
//       Feeds the recorded commands and timer interrupts to the driver and compares, for every tick, its work RAM and
//       its YM2610 register writes with the original's.
//   sound_probe synth <241-v1.v1> <241-v2.v2> <build/sound_reference/name> [--from s] [--to s] [--window s] [--parts file]
//                   [--solo voice]
//       Feeds the recorded register writes to the native YM2610 and compares its sound with MAME's out.wav.
//   sound_probe session <rom directory> <boot|attract|start state> <periods> <script> [out.pcm]
//       Plays the game natively and lists the bytes written to the sound port as "COMMAND <period> <byte>". <script> is
//       "-" or "period:pad:start,..." with the bits in hex, or @file; "period:address=byte" writes work RAM, as in
//       display_probe. out.pcm gets the sound: 16-bit stereo at 55,555.56 Hz. "WEAPON <period> <weapon> <rounds> <vehicle>"
//       and "SAMPLE <period> <voice> <address>" tell when an ADPCM-A sample starts and when player 1's weapon (0x10C346), a gain of rounds (0x10C34C) or the vehicle (0x10E8A3) changes.
#include "mslug2/audio/ym2610.h"
#include "mslug2/recomp/sound_driver.h"
#include "mslug2/runtime/file_storage.h"
#include "mslug2/runtime/game_session.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <memory>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

using namespace mslug2::recomp;

mslug2::runtime::Pacing pacing = mslug2::runtime::Pacing::fixed;

std::vector<std::uint8_t> read_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

struct Event {  // tools/reference_sound.lua describes the kinds
    std::uint8_t kind{}, a{}, b{}, c{};
    std::uint64_t time{};
};

std::vector<Event> read_events(const std::string& directory) {
    const auto raw = read_file(directory + "/events.bin");
    std::vector<Event> events(raw.size() / 12U);
    for (std::size_t i = 0; i < events.size(); ++i) {
        const auto* at = raw.data() + i * 12U;
        events[i] = {at[0], at[1], at[2], at[3], 0U};
        for (int k = 7; k >= 0; --k) events[i].time = events[i].time << 8U | at[4 + k];
    }
    return events;
}

struct Write {
    std::uint8_t pair{}, reg{}, value{};
    bool operator==(const Write&) const = default;
};

// The part of a recording from the start of one pass of the main loop to the next one: what came in, and what went out.
struct Pass {
    struct Input {
        bool interrupt{};       // the timer interrupt, or else a command
        std::uint8_t value{};   // the sample end flags, or the command
        std::size_t after{};    // the number of register writes before it
    };
    std::vector<Input> inputs;
    std::vector<Write> writes;
    std::vector<std::uint8_t> replies, randoms;
    std::vector<std::pair<std::uint16_t, std::uint8_t>> pokes;     // what the recording script wrote into work RAM before it
};

class ReplayPorts final : public SoundDriverPorts {
public:
    SoundDriver* driver = nullptr;
    const Pass* pass = nullptr;
    // The recording gives an input's place among the register writes, not among the memory accesses between two writes.
    struct Place {
        bool late = false;      // just before the next write instead of just after the last one
        bool noted = false;     // and even after the driver noted the register of that write (0x0010..0x001A)
        unsigned voices = 0U;   // the interrupt came after the sample end flags of this many voices were looked at
        unsigned in_loop = 0U;  // the last interrupt came between two accesses of the wait loop (0x1E5A..0x1E66)
        std::size_t first_late = 0U;  // only the inputs from this one on were late
        bool torn = false;      // the interrupt came while the driver cleared the stream's end flag, which undoes the new flags
    } place;
    std::size_t input = 0, random = 0;
    std::vector<Write> writes;
    std::vector<std::uint8_t> replies;

    void begin(const Pass& next, Place where) {
        pass = &next;
        place = where;
        stale_ = 0U;
        input = random = 0U;
        writes.clear();
        replies.clear();
    }
    // The inputs that came just after the last write.
    void deliver_early() { deliver(writes.size(), kept(), place.late ? place.first_late : ~std::size_t{0}); }
    void deliver(std::size_t written, std::size_t keep = 0U, std::size_t limit = ~std::size_t{0}) {
        while (!delivering_ && input < limit && input + keep < pass->inputs.size() && pass->inputs[input].after <= written) {
            const auto& next = pass->inputs[input++];
            delivering_ = true;
            if (next.interrupt) {
                const std::uint8_t before = driver->ram().bytes[0x0AU];
                driver->timer_interrupt(next.value);
                stale_ = static_cast<std::uint8_t>((before ^ next.value) & ((1U << place.voices) - 1U));
                driver->ram().bytes[0x0AU] ^= stale_;
                if (place.torn && !writes.empty() && writes.back() == Write{0U, 0x1CU, 0x80U}) driver->ram().bytes[0x0AU] = before;
            } else {
                driver->command(next.value);
            }
            delivering_ = false;
        }
    }
    [[nodiscard]] std::size_t kept() const { return place.in_loop != 0U && !pass->inputs.empty() && pass->inputs.back().interrupt; }
    // After the pass: the inputs that came at its end.
    void finish() {
        driver->ram().bytes[0x0AU] ^= stale_;
        stale_ = 0U;
        place.voices = 0U;
        deliver(~std::size_t{0}, kept());
    }
    void write_chip(std::uint8_t pair, std::uint8_t reg, std::uint8_t value) override {
        if (pair == 0U && reg == 0x27U) return;  // the timer interrupt's own write
        if (place.late && !delivering_) {
            auto& bytes = driver->ram().bytes;
            const auto port = bytes[0x0BU], last = bytes[0x0CU];
            deliver(writes.size(), kept());
            if (!place.noted) {
                bytes[0x0BU] = port;
                bytes[0x0CU] = last;
            }
        }
        writes.push_back({pair, reg, value});
        if (!delivering_) deliver_early();
    }
    void write_reply(std::uint8_t value) override { replies.push_back(value); }
    std::uint8_t read_refresh() override {  // the only input that is not logic: it follows from the new random byte
        const auto& bytes = driver->ram().bytes;
        const std::uint8_t next = random < pass->randoms.size() ? pass->randoms[random] : std::uint8_t{0U};
        ++random;
        return static_cast<std::uint8_t>((next ^ bytes[0x1DU]) - bytes[0x1CU]);
    }

private:
    bool delivering_ = false;
    std::uint8_t stale_ = 0U;  // the flags that the driver still sees as they were
};

int replay(const std::string& rom_path, const std::string& directory) {
    const auto rom = read_file(rom_path);
    const auto events = read_events(directory);
    const auto snapshots = read_file(directory + "/ram.bin");
    if (rom.size() != kSoundRomSize || events.empty() || snapshots.empty()) {
        std::puts("FAIL missing input");
        return 1;
    }
    ReplayPorts ports;
    SoundDriver driver(rom, ports);
    ports.driver = &driver;
    auto& ram = driver.ram();
    const auto snapshot = [&](std::size_t index) { return snapshots.data() + index * kSoundRamSize; };

    // The state at the start of a pass, just before the main loop counts it at 0xF800. The stack is not compared.
    const auto difference = [&](std::size_t index) {
        const auto* original = snapshot(index);
        for (std::size_t k = 0; k < kSoundRamSize; ++k) {
            if ((k < 0x716U || k >= 0x7F0U) && ram.bytes[k] != original[k]) return k;
        }
        return kSoundRamSize;
    };
    // What the main loop does between two passes (SoundDriver::tick), up to the point of the recorded state.
    const auto settle = [&] {
        auto& b = ram.bytes;
        const auto interrupt = [&](unsigned place) {
            if (ports.place.in_loop == place) ports.deliver(~std::size_t{0});
        };
        const std::uint8_t pending = b[1];
        if (pending == 0U) return false;
        interrupt(1U);
        b[1] = static_cast<std::uint8_t>(pending - 1U);
        interrupt(2U);
        const std::uint8_t count = b[2];
        interrupt(3U);
        b[2] = 0U;
        b[3] = count;
        interrupt(4U);
        return true;
    };
    std::uint8_t early_interrupts = 0U;  // interrupts that came after the tick was taken but before its pass
    const auto unsettle = [&] {
        auto& b = ram.bytes;
        ++b[1];
        early_interrupts = b[2];
        b[2] = b[3];
    };

    std::size_t passes = 0, resets = 0, bad = 0, cut_short = 0, hung = 0, writes = 0, randoms = 0, replies = 0, tick = 0;
    bool running = false;
    for (std::size_t i = 0; i < events.size();) {
        const auto& event = events[i];
        const bool reset = event.kind == 2U && event.a == 3U, stop = event.kind == 2U && event.a == 1U;
        const bool pass_start = event.kind == 5U;
        if (!pass_start && !reset && !stop) {
            ++i;
            continue;
        }
        // Collect the events up to the next pass. A reset runs the first pass itself.
        Pass pass;
        std::size_t end = i + 1U, starts = 0U;
        bool complete = false;
        for (; end < events.size(); ++end) {
            const auto& e = events[end];
            if (e.kind == 5U) {
                if (pass_start || starts == 1U) {  // 1 itself writes to 0xF800 as well
                    complete = true;
                    break;
                }
                ++starts;
            } else if (e.kind == 2U) {
                if (e.a == 1U || e.a == 3U) break;
                pass.inputs.push_back({false, e.a, pass.writes.size()});
            } else if (e.kind == 4U) {
                pass.inputs.push_back({true, e.a, pass.writes.size()});
            } else if (e.kind == 1U && (e.a != 0U || e.b != 0x27U)) {
                pass.writes.push_back({e.a, e.b, e.c});
            } else if (e.kind == 3U) {
                pass.replies.push_back(e.a);
            } else if (e.kind == 6U) {
                pass.randoms.push_back(e.b);
            } else if (e.kind == 9U && pass_start) {
                pass.pokes.emplace_back(static_cast<std::uint16_t>(e.a | e.b << 8U), e.c);
            }
        }
        const std::size_t next_tick = tick + (pass_start ? 1U : 0U) + starts;
        if (reset) {
            running = starts == 1U && complete;
            ++resets;
            if (running) std::copy_n(snapshot(tick), kSoundRamSize, ram.bytes.begin());  // what a reset leaves as it was
        }
        if (running && pass_start && pass.inputs.size() > 30U) {
            // The recording's extra commands can reach table entries that are no sounds, on which the original hangs.
            ++hung;
            running = complete;
            if (complete) {
                std::copy_n(snapshot(next_tick), kSoundRamSize, ram.bytes.begin());
                unsettle();
            }
        } else if (running && (reset || stop || !driver.stopped())) {
            for (const auto& [address, value] : pass.pokes) ram.bytes[address - kSoundRamBase] = value;
            const SoundRam before = ram;
            std::size_t first_bad = 0;
            bool same_writes = false, same_other = false;
            constexpr unsigned kWays = 16U, kPlaces = kWays * 5U;
            for (unsigned attempt = 0; attempt <= kPlaces; ++attempt) {  // one of the possible places must match completely
                ram = before;
                const unsigned way = attempt % kPlaces % kWays;  // if none did, report on the first one
                const bool split = way >= 11U && way < 15U;
                ports.begin(pass, {way == 1U || way == 2U || split, way == 2U || way == 12U || way == 14U, way >= 3U && way < 11U ? way - 2U : 0U,
                                   attempt % kPlaces / kWays, split ? (way - 9U) / 2U : 0U, way == 15U});
                if (reset) driver.command(3U);
                else if (stop) driver.command(1U);
                else {
                    // tick() takes the tick again, which has already happened here: count what has come since then after it.
                    const std::uint8_t count = ram.bytes[2];
                    --ram.bytes[1];  // an interrupt counts at most two waiting ticks, and this one was no longer waiting
                    ports.deliver_early();
                    ++ram.bytes[1];
                    const unsigned since = early_interrupts + ram.bytes[2] - count;
                    ram.bytes[2] = count;
                    driver.tick();
                    ram.bytes[2] = static_cast<std::uint8_t>(ram.bytes[2] + since);
                }
                ports.finish();
                same_writes = complete || stop ? ports.writes == pass.writes
                                               : pass.writes.size() <= ports.writes.size() &&
                                                     std::equal(pass.writes.begin(), pass.writes.end(), ports.writes.begin());
                same_other = !complete || (ports.replies == pass.replies && ports.random == pass.randoms.size());
                first_bad = !complete ? kSoundRamSize : settle() ? difference(next_tick) : 1U;
                if (same_writes && same_other && first_bad == kSoundRamSize) break;
            }
            ++passes;
            writes += pass.writes.size();
            randoms += pass.randoms.size();
            replies += pass.replies.size();
            cut_short += complete || stop ? 0U : 1U;
            if (!same_writes || !same_other || first_bad != kSoundRamSize) {
                if (++bad <= 8U) {
                    const auto [e, n] = std::mismatch(pass.writes.begin(), pass.writes.end(), ports.writes.begin(), ports.writes.end());
                    std::printf("pass %zu: writes %zu / %zu", tick, pass.writes.size(), ports.writes.size());
                    if (!same_writes && e != pass.writes.end()) std::printf(", original %u:%02X=%02X", e->pair, e->reg, e->value);
                    if (!same_writes && n != ports.writes.end()) std::printf(", native %u:%02X=%02X", n->pair, n->reg, n->value);
                    if (!same_other) std::printf(", replies %zu / %zu, random numbers %zu / %zu", pass.replies.size(),
                                                 ports.replies.size(), pass.randoms.size(), ports.random);
                    if (first_bad != kSoundRamSize) std::printf(", %04zX original %02X native %02X", first_bad + kSoundRamBase,
                                                                snapshot(next_tick)[first_bad], ram.bytes[first_bad]);
                    std::puts("");
                }
                if (complete) std::copy_n(snapshot(next_tick), kSoundRamSize, ram.bytes.begin());  // go on from the original
            }
            if (complete) unsettle();
        }
        tick = next_tick;
        i = end;
    }
    std::printf("%s  %zu passes of the main loop (%zu cut short by a reset or stop) after %zu resets: %zu differ, the original hung in %zu; %zu register "
                "writes, %zu random numbers, %zu replies\n",
                bad == 0U && passes != 0U ? "PASS" : "FAIL", passes, cut_short, resets, bad, hung, writes, randoms, replies);
    return bad == 0U && passes != 0U ? 0 : 1;
}

// MAME runs the chip at 55,555 samples per second instead of 55,555.56 and turns them into the 55,556 of the recording:
// each of those is made of one or two of ours, in proportions that drift slowly. The recording
// comes two samples late.
int synth(const std::vector<std::uint8_t>& samples, const std::string& directory, double from, double to, double seconds,
          const char* parts, int solo) {
    const auto events = read_events(directory);
    const auto wav = read_file(directory + "/out.wav");
    if (samples.size() != 0x800000U || events.empty() || wav.size() < 100U) {
        std::puts("FAIL missing input");
        return 1;
    }
    const std::size_t recorded = (wav.size() - 44U) / 4U;
    const auto original = [&](std::size_t n, unsigned side) {
        const auto* at = wav.data() + 44U + n * 4U + side * 2U;
        return static_cast<std::int16_t>(at[0] | at[1] << 8U);
    };
    constexpr double kWavRate = 55556.0;
    constexpr std::uint64_t kStreamRate = 55555U;
    constexpr double kDelay = 2.0;
    const auto first = std::max<std::size_t>(static_cast<std::size_t>(from * kWavRate), 8U), last = std::min(recorded, static_cast<std::size_t>(to * kWavRate));
    std::vector<mslug2::audio::SampleParts> ours;
    ours.reserve(recorded + 16U);
    mslug2::audio::Ym2610 chip(samples);
    std::size_t flags = 0, bad_flags = 0;
    // One voice alone: FM channels 0..3, ADPCM-A voices 4..9, the stream 10, the square waves 11.
    const auto keep = [&](const Event& write) {
        const auto muted = [&](int voice, std::uint8_t bits) { return voice == solo ? write.c : static_cast<std::uint8_t>(write.c & bits); };
        if ((write.b & 0xFCU) == 0xB4U) return muted(write.a * 2 + (write.b & 3) - 1, 0x3FU);
        if (write.a == 1U && write.b >= 8U && write.b < 14U) return muted(write.b - 4, 0x3FU);
        if (write.a == 0U && write.b == 0x11U) return muted(10, 0U);
        if (write.a == 0U && write.b >= 8U && write.b < 11U) return muted(11, 0U);
        return write.c;
    };
    for (const auto& event : events) {
        if (event.kind != 1U && event.kind != 4U) continue;
        const std::size_t until = (event.time * kStreamRate + 7'999'999U) / 8'000'000U;
        if (until > last + 16U) break;
        while (ours.size() < until) ours.push_back(chip.render_parts());
        if (event.kind == 1U) {
            chip.write(event.a, event.b, solo < 0 ? event.c : keep(event));
        } else {
            ++flags;
            if (event.a != chip.sample_end_flags() && ++bad_flags <= 5U) {
                std::printf("%.3f s: sample end flags, original %02X native %02X\n", static_cast<double>(event.time) / 8e6, event.a,
                            chip.sample_end_flags());
            }
        }
    }
    while (ours.size() < last + 16U) ours.push_back(chip.render_parts());

    if (parts != nullptr) {  // for a closer look: left, right and square as 32-bit words
        std::ofstream(parts, std::ios::binary).write(reinterpret_cast<const char*>(ours.data()),
                                                     static_cast<std::streamsize>(ours.size() * sizeof(ours[0])));
    }

    // One line per window: the loudness of the original, and the levels and error of the best fit.
    const std::size_t window = static_cast<std::size_t>(kWavRate * seconds);
    double total_signal = 0, total_error = 0;
    std::size_t compared = 0, close = 0;
    int largest = 0;
    std::puts("  second  level(dB)   DAC gain  square gain  error(dB)");
    for (std::size_t start = first; start + window <= last; start += window) {
        double signal = 0;
        for (std::size_t n = start; n < start + window; ++n) signal += std::pow(original(n, 0), 2) + std::pow(original(n, 1), 2);
        if (signal / (2.0 * window) < 4.0) continue;
        double dd = 0, ds = 0, ss = 0, dy = 0, sy = 0;
        for (std::size_t n = start; n < start + window; ++n) {
            const double position = static_cast<double>(n) * (static_cast<double>(kStreamRate) / kWavRate) - kDelay;
            const auto k = static_cast<std::size_t>(position);
            const double f = position - static_cast<double>(k);
            const auto &a = ours[k], &b = ours[k + 1U];
            const double square = ((1 - f) * a.square + f * b.square) / 9.0;
            for (unsigned side = 0; side < 2U; ++side) {
                const double dac = side == 0U ? (1 - f) * a.left + f * b.left : (1 - f) * a.right + f * b.right;
                const double y = original(n, side);
                const int mixed = static_cast<int>(0.98 * dac + 0.56 * square), off = std::abs(mixed - static_cast<int>(y));
                ++compared;
                close += off <= 1 ? 1U : 0U;
                largest = std::max(largest, off);
                dd += dac * dac; ds += dac * square; ss += square * square; dy += dac * y; sy += square * y;
            }
        }
        double dac_gain = 0, square_gain = 0;
        const double det = dd * ss - ds * ds;
        if (det > 1e-9 * dd * ss && ss > 0) {
            dac_gain = (dy * ss - sy * ds) / det;
            square_gain = (sy * dd - dy * ds) / det;
        } else if (dd > 0) {
            dac_gain = dy / dd;
        } else if (ss > 0) {
            square_gain = sy / ss;
        }
        const double error = std::max(signal - dac_gain * dy - square_gain * sy, 0.0);
        total_signal += signal;
        total_error += error;
        const double level = 10.0 * std::log10(signal / (2.0 * window) / (32768.0 * 32768.0));
        std::printf("%8.3f %10.1f %10.4f %12.4f %10.1f\n", static_cast<double>(start) / kWavRate, level, dac_gain, square_gain,
                    10.0 * std::log10((error + 1e-9) / signal));
    }
    const double decibels = 10.0 * std::log10((total_error + 1e-9) / (total_signal + 1e-9));
    const bool good = bad_flags == 0U && compared != 0U && decibels < -70.0;
    if (solo < 0) {
        std::printf("%s  %.0f s of sound: error %.1f dB against the original's; %.4f%% of the samples within 1, largest difference "
                    "%d of 32768; %zu sample end flag reads, %zu differ\n",
                    good ? "PASS" : "FAIL", static_cast<double>(compared) / 2.0 / kWavRate, decibels,
                    100.0 * static_cast<double>(close) / static_cast<double>(std::max<std::size_t>(compared, 1U)), largest, flags, bad_flags);
    }
    return solo >= 0 || good ? 0 : 1;
}

// The driver and the chip once more, fed with the commands of a session: tells which ADPCM-A sample starts when.
class SampleLog final : public SoundDriverPorts {
public:
    SampleLog(std::span<const std::uint8_t> program, std::span<const std::uint8_t> samples) : chip_(samples), driver_(program, *this) {
        chip_.reset();
        driver_.reset();
    }
    void command(std::uint8_t value) { driver_.command(value); }
    void run_period(unsigned long period) {
        period_ = period;
        for (int i = 0; i < 939; ++i) {
            if (chip_.interrupt() && !driver_.stopped()) driver_.timer_interrupt(chip_.sample_end_flags());
            if (!driver_.stopped()) driver_.tick();
            (void)chip_.render();
        }
    }
    void write_chip(std::uint8_t pair, std::uint8_t reg, std::uint8_t value) override {
        chip_.write(pair, reg, value);
        if (pair == 0U) return;
        registers_[reg] = value;
        if (reg != 0U) return;
        for (unsigned voice = 0U; voice < 6U; ++voice) {
            if ((value >> voice & 1U) == 0U) continue;
            const unsigned at = (registers_[0x18U + voice] << 8U | registers_[0x10U + voice]) << 8U;
            if ((value & 0x80U) == 0U) std::printf("SAMPLE %lu %u %06x\n", period_, voice, at);
        }
    }
    void write_reply(std::uint8_t) override {}
    std::uint8_t read_refresh() override { return static_cast<std::uint8_t>(refresh_ = (refresh_ * 5U + 7U) & 0x7FU); }

private:
    mslug2::audio::Ym2610 chip_;
    SoundDriver driver_;
    std::array<std::uint8_t, 256> registers_{};
    unsigned long period_ = 0;
    unsigned refresh_ = 0;
};

int session(const std::string& roms, const std::string& start_at, unsigned long periods, std::string script, const char* pcm) {
    using namespace mslug2;
    struct Input { unsigned long period; hal::PadState pads; };
    std::vector<Input> inputs;
    struct Poke { unsigned long period; unsigned address, value; };
    std::vector<Poke> pokes;
    if (script.starts_with('@')) {
        std::ifstream file(script.substr(1));
        if (!std::getline(file, script)) {
            std::printf("cannot read the script\n");
            return 2;
        }
    }
    std::istringstream entries(script == "-" ? "" : script);
    for (std::string entry; std::getline(entries, entry, ',');) {
        unsigned long period = 0;
        unsigned pad = 0, start = 0;
        if (Poke poke{}; std::sscanf(entry.c_str(), "%lu:%x=%x", &poke.period, &poke.address, &poke.value) == 3) {
            pokes.push_back(poke);
            continue;
        }
        if (std::sscanf(entry.c_str(), "%lu:%x:%x", &period, &pad, &start) < 2) {
            std::printf("bad script entry %s\n", entry.c_str());
            return 2;
        }
        Input input{period, {}};
        input.pads.pads[0] = static_cast<std::uint8_t>(pad);
        input.pads.start_select = static_cast<std::uint8_t>(start);
        if (unsigned second = 0; std::sscanf(entry.c_str(), "%*u:%*x:%*x:%x", &second) == 1)
            input.pads.pads[1] = static_cast<std::uint8_t>(second);
        inputs.push_back(input);
    }
    runtime::FileStorage storage;
    std::string error;
    if (!storage.load(roms, error)) {
        std::puts(error.c_str());
        return 2;
    }
    std::ofstream out;
    if (pcm) out.open(pcm, std::ios::binary | std::ios::trunc);
    const auto game = std::make_unique<runtime::GameSession>(storage);
    game->set_pacing(pacing);
    const auto frame = std::make_unique<hal::FrameBuffer>();
    if (start_at == "boot" || start_at == "attract" || start_at == "machine") {
        if (!game->power_on(start_at == "machine" ? runtime::PowerOn::machine : start_at == "attract"
                ? runtime::PowerOn::attract : runtime::PowerOn::mission_menu)) return 1;
    } else {
        const auto state = std::make_unique<runtime::StartState>();
        if (!runtime::read_start_state(runtime::read_file(start_at), *state)) return 1;
        game->start(*state);
    }
    const auto log = std::make_unique<SampleLog>(storage.sound_rom(), storage.sample_rom());
    hal::PadState pads{};
    std::size_t samples = 0, next = 0;
    unsigned held[3]{};
    int peak = 0;
    while (game->periods() < periods && !game->stopped()) {
        for (; next < inputs.size() && inputs[next].period <= game->periods(); ++next) pads = inputs[next].pads;
        for (const auto& poke : pokes)
            if (poke.period == game->periods()) game->poke(poke.address, static_cast<std::uint8_t>(poke.value));
        const auto period = static_cast<unsigned long>(game->periods());
        game->run_period(pads, *frame);
        for (const auto command : game->sound_commands()) {
            std::printf("COMMAND %lu %02x\n", period, static_cast<unsigned>(command));
            log->command(command);
        }
        log->run_period(period);
        const auto& ram = game->ram().bytes;
        const unsigned now[]{ram[0xC346U], static_cast<unsigned>(ram[0xC34CU] << 8U | ram[0xC34DU]), ram[0xE8A3U]};
        if (now[0] != held[0] || now[1] > held[1] || now[2] != held[2]) std::printf("WEAPON %lu %u %u %u\n", period, now[0], now[1], now[2]);
        std::copy(std::begin(now), std::end(now), held);
        const auto sound = game->sound();
        samples += sound.size();
        for (const auto& sample : sound) peak = std::max({peak, std::abs(int{sample.left}), std::abs(int{sample.right})});
        if (out) out.write(reinterpret_cast<const char*>(sound.data()), static_cast<std::streamsize>(sound.size_bytes()));
    }
    std::printf("PERIODS %lu SAMPLES %zu PEAK %d %s\n", static_cast<unsigned long>(game->periods()), samples, peak,
                game->stopped() ? ("STOP " + runtime::describe(game->stop())).c_str() : "RUNNING");
    // The cost of the sound alone.
    const auto begin = std::chrono::steady_clock::now();
    runtime::SoundSystem sound(storage);
    sound.power_on();
    for (const std::uint8_t command : {0x00, 0x21}) sound.command(command);
    for (int i = 0; i < 1000; ++i) sound.run_period();
    std::printf("MS_PER_PERIOD %.4f for the sound of a song\n",
                std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - begin).count() / 1000.0);
    return 0;
}

// Every sound of the cartridge, alone: as it is, replaced by silence and replaced by a tone. Silence must leave nothing to be
// heard, whatever voices of the chip the original uses, and the tone must be heard at its own volume and pitch.
// `part` of `parts` of them.
int check_replaced(const char* roms, unsigned part, unsigned parts) {
    namespace runtime = mslug2::runtime;
    namespace hal = mslug2::hal;
    runtime::FileStorage storage;
    std::string error;
    if (!storage.load(roms, error)) { std::fprintf(stderr, "%s\n", error.c_str()); return 1; }
    constexpr unsigned periods = 200U;
    const auto play = [&](unsigned request) {
        runtime::SoundSystem sound(storage);
        sound.power_on();
        std::vector<int> levels;
        for (unsigned period = 0U; period < periods + 20U; ++period) {
            if (period == 20U) {
                sound.command(static_cast<std::uint8_t>(request >> 8U));
                sound.command(static_cast<std::uint8_t>(request));
            }
            sound.run_period();
            if (period >= 20U) for (const auto& sample : sound.samples()) levels.push_back(sample.left);
        }
        return levels;
    };
    const auto peak = [](const std::vector<int>& levels) {
        int high = 0;
        for (const int level : levels) high = std::max(high, std::abs(level));
        return high;
    };
    const std::vector<std::int16_t> silence(2U * 30000U);
    std::vector<std::int16_t> tone;     // 1000 steps of 48 samples: 1 kHz at 48 kHz
    for (int i = 0; i < 48000 * 4; ++i) tone.insert(tone.end(), 2U, static_cast<std::int16_t>(i % 48 < 24 ? 8000 : -8000));
    unsigned heard = 0U, wrong = 0U;
    for (const unsigned kind : {0x0000U, 0x1000U}) {
        for (unsigned low = 0x20U; low < 0x100U; ++low) {
            const unsigned request = kind | low;
            if (low % parts != part) continue;
            storage.set_replacement_sounds({});
            if (peak(play(request)) < 50) continue;     // no sound, or one that something else has to start
            ++heard;
            hal::ReplacementSound made{.request = static_cast<std::uint16_t>(request), .loops = false, .step = 1ULL << 32U, .samples = silence};
            storage.set_replacement_sounds({made});
            const int left = peak(play(request));
            made.step = static_cast<std::uint64_t>(48000.0 / hal::kAudioRateHz * 4294967296.0);
            made.samples = tone;
            storage.set_replacement_sounds({made});
            const auto levels = play(request);
            int turns = 0;
            for (std::size_t i = 1U; i < levels.size(); ++i) turns += levels[i - 1U] < 0 && levels[i] >= 0;
            const double pitch = turns / (static_cast<double>(levels.size()) / hal::kAudioRateHz);
            if (left > 2 || std::abs(peak(levels) - 8000) > 80 || std::abs(pitch - 1000.0) > 15.0) {
                ++wrong;
                std::printf("WRONG %04x: silence leaves %d, the tone has %d at %.0f Hz\n", request, left, peak(levels), pitch);
            }
        }
    }
    std::printf("SOUNDS %u WRONG %u\n", heard, wrong);
    return wrong == 0U ? 0 : 1;
}

}  // namespace

int main(int argc, char** argv) {
    // "--original-pacing" before the command: play slows down where the original did.
    if (argc > 1 && std::string_view(argv[1]) == "--original-pacing") {
        pacing = mslug2::runtime::Pacing::original;
        --argc;
        ++argv;
    }
    if (argc >= 5 && std::string_view(argv[1]) == "synth") {
        auto samples = read_file(argv[2]);
        const auto second = read_file(argv[3]);
        samples.insert(samples.end(), second.begin(), second.end());
        double from = 0, to = 1e9, seconds = 1;
        const char* parts = nullptr;
        int solo = -1;
        for (int i = 5; i + 1 < argc; i += 2) {
            const std::string_view option = argv[i];
            if (option == "--solo") {
                solo = std::atoi(argv[i + 1]);
                continue;
            }
            if (option == "--parts") {
                parts = argv[i + 1];
                continue;
            }
            (option == "--from" ? from : option == "--to" ? to : seconds) = std::atof(argv[i + 1]);
        }
        return synth(samples, argv[4], from, to, seconds, parts, solo);
    }
    if (argc == 5 && std::string_view(argv[1]) == "replaced")
        return check_replaced(argv[2], static_cast<unsigned>(std::atoi(argv[3])), static_cast<unsigned>(std::max(1, std::atoi(argv[4]))));
    if (argc == 4 && std::string_view(argv[1]) == "replay") return replay(argv[2], argv[3]);
    if ((argc == 6 || argc == 7) && std::string_view(argv[1]) == "session") {
        return session(argv[2], argv[3], std::strtoul(argv[4], nullptr, 10), argv[5],
                       argc == 7 ? argv[6] : nullptr);
    }
    std::puts("usage: sound_probe replay <241-m1.m1> <recording directory>\n"
              "       sound_probe synth <241-v1.v1> <241-v2.v2> <recording directory> [--from s] [--to s] [--window s]\n"
              "                   [--parts file] [--solo voice]\n"
              "       sound_probe replaced <rom directory> <part> <parts>\n"
              "       sound_probe session <rom directory> <boot|attract|start state> <periods> <script> [out.pcm]");
    return 2;
}
