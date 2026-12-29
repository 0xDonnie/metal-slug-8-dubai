// Unit tests of the YM2610 synthesis and the sound system around it. Synthetic data only: no ROM, no MAME, no sound device.
// tools/check_sound_driver.py compares both, and the translated driver, with recordings of the original.

#include "mslug2/audio/ym2610.h"
#include "mslug2/runtime/sound_system.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

namespace {

using namespace mslug2;

int failures = 0;

void check(bool condition, const char* what, int line) {
    if (condition) return;
    ++failures;
    std::cerr << "sound_tests.cpp:" << line << ": " << what << '\n';
}
#define CHECK(condition) check((condition), #condition, __LINE__)

void test_timer() {
    audio::Ym2610 chip{{}};
    chip.reset();
    // The driver's setting: 1024 - 691 = 333 samples.
    chip.write(0U, 0x24U, 0xACU);
    chip.write(0U, 0x25U, 0x03U);
    chip.write(0U, 0x27U, 0x35U);
    for (int round = 0; round < 3; ++round) {
        int samples = 0;
        while (!chip.interrupt() && samples < 2000) {
            (void)chip.render();
            ++samples;
        }
        CHECK(samples == 333);
        chip.write(0U, 0x27U, 0x35U);       // lowers the interrupt, does not restart the timer
        CHECK(!chip.interrupt());
    }
}

void test_silence() {
    audio::Ym2610 chip{{}};
    chip.reset();
    bool silent = true;
    for (int i = 0; i < 2000; ++i) {
        const auto parts = chip.render_parts();
        silent = silent && parts.left == 0 && parts.right == 0 && parts.square == 0;
    }
    CHECK(silent);
}

void test_square() {
    audio::Ym2610 chip{{}};
    chip.reset();
    chip.write(0U, 0x00U, 0x00U);
    chip.write(0U, 0x01U, 0x01U);           // period 256: 8 MHz / 64 / 256 = 488.3 Hz
    chip.write(0U, 0x07U, 0x3EU);           // tone on the first channel only, no noise
    chip.write(0U, 0x08U, 0x0FU);
    int edges = 0;
    std::int32_t highest = 0, before = 0;
    for (int i = 0; i < 55'556; ++i) {
        const auto level = chip.render_parts().square;
        highest = std::max(highest, level);
        edges += level != 0 && before == 0 ? 1 : 0;
        before = level;
    }
    CHECK(edges == 488 || edges == 489);
    CHECK(highest == 9 * 16'382);
    chip.write(0U, 0x08U, 0x00U);
    (void)chip.render();
    CHECK(chip.render_parts().square == 0);
}

void test_fm() {
    audio::Ym2610 chip{{}};
    chip.reset();
    for (std::uint8_t op = 0U; op < 4U; ++op) {
        const auto reg = [&](std::uint8_t base) { return static_cast<std::uint8_t>(base + op * 4U + 1U); };
        chip.write(0U, reg(0x30U), 0x01U);                              // multiple 1
        chip.write(0U, reg(0x40U), op == 3U ? 0x00U : 0x7FU);           // only the last operator sounds
        chip.write(0U, reg(0x50U), 0x1FU);                              // fastest attack, no decay
        chip.write(0U, reg(0x80U), 0x0FU);                              // fastest release
    }
    chip.write(0U, 0xB1U, 0x07U);                                       // four operators in parallel
    chip.write(0U, 0xB5U, 0x80U);                                       // left only
    chip.write(0U, 0xA5U, 0x24U);                                       // block 4, number 1083
    chip.write(0U, 0xA1U, 0x3BU);
    chip.write(0U, 0x28U, 0xF1U);
    int rising = 0;
    std::int32_t before = 0, highest = 0;
    bool right = false;
    for (int i = 0; i < 55'556; ++i) {
        const auto parts = chip.render_parts();
        rising += parts.left > 0 && before <= 0 ? 1 : 0;
        before = parts.left;
        highest = std::max(highest, parts.left);
        right = right || parts.right != 0;
    }
    const double expected = 1083.0 * 8.0 * audio::kSampleRateHz / (1 << 20);    // 459 Hz
    CHECK(std::abs(rising - expected) <= 2.0);
    CHECK(highest > 4'000 && !right);
    chip.write(0U, 0x28U, 0x01U);
    for (int i = 0; i < 2'000; ++i) (void)chip.render_parts();
    CHECK(chip.render_parts().left == 0);
}

void test_samples() {
    const std::vector<std::uint8_t> rom(0x400U, 0x77U);                 // rises for as long as it plays
    audio::Ym2610 chip{rom};
    chip.reset();
    chip.write(1U, 0x01U, 0x3FU);                                       // total level
    chip.write(1U, 0x0AU, 0xDFU);                                       // third voice: both sides, loudest
    chip.write(1U, 0x12U, 0x01U);                                       // the 256 bytes of block 1
    chip.write(1U, 0x1AU, 0x00U);
    chip.write(1U, 0x22U, 0x01U);
    chip.write(1U, 0x2AU, 0x00U);
    chip.write(0U, 0x1CU, 0x00U);
    CHECK(chip.sample_end_flags() == 0U);
    chip.write(1U, 0x00U, 0x04U);
    int samples = 0;
    bool heard = false;
    while (chip.sample_end_flags() == 0U && samples < 10'000) {
        const auto parts = chip.render_parts();
        heard = heard || parts.left != 0;
        CHECK(parts.left == parts.right);
        ++samples;
    }
    CHECK(heard && chip.sample_end_flags() == 0x04U);
    CHECK(samples >= 512 * 3 && samples <= 513 * 3 + 3);                // 512 steps at 18.5 kHz
    for (int i = 0; i < 6; ++i) (void)chip.render_parts();
    CHECK(chip.render_parts().left == 0);
    chip.write(0U, 0x1CU, 0x04U);                                       // clears the flag, and holds it down
    CHECK(chip.sample_end_flags() == 0U);
}

void test_mix() {
    CHECK(audio::Ym2610::mix({0, 0, 0}).left == 0);
    const auto loud = audio::Ym2610::mix({100'000, -100'000, 0});
    CHECK(loud.left == 32'767 && loud.right == -32'768);
    const auto square = audio::Ym2610::mix({0, 0, 9 * 16'382});
    CHECK(square.left == square.right && square.left > 9'000 && square.left < 9'300);   // 0.56 of a channel
}

class BlankCartridge final : public hal::Storage {
public:
    explicit BlankCartridge(std::size_t program) : program_(program), samples_(0x100U) {}
    std::span<const std::uint8_t> p1_rom() const override { return {}; }
    std::span<const std::uint8_t> p2_rom() const override { return {}; }
    std::span<const std::uint8_t> sound_rom() const override { return program_; }
    std::span<const std::uint8_t> sample_rom() const override { return samples_; }
    hal::TileSource& tiles() override { std::abort(); }

private:
    std::vector<std::uint8_t> program_, samples_;
};

void test_system() {
    BlankCartridge missing{0U};
    const auto none = std::make_unique<runtime::SoundSystem>(missing);
    CHECK(!none->power_on());
    none->command(3U);
    none->run_period();
    CHECK(none->samples().empty() && none->reply() == 0U && none->commands().size() == 1U);

    BlankCartridge blank{recomp::kSoundRomSize};
    const auto sound = std::make_unique<runtime::SoundSystem>(blank);
    CHECK(sound->power_on());
    std::size_t samples = 0U;
    for (int period = 0; period < 300; ++period) {
        sound->run_period();
        CHECK(sound->samples().size() == 938U || sound->samples().size() == 939U);
        samples += sound->samples().size();
    }
    CHECK(samples == 281'600U);             // 300 periods of 938 2/3 samples
    // Timer A keeps the driver going: a tick every 333 samples, counted in its first byte of work RAM.
    CHECK(sound->driver()->ram().bytes[0] == static_cast<std::uint8_t>(281'600U / 333U + 1U) ||
          sound->driver()->ram().bytes[0] == static_cast<std::uint8_t>(281'600U / 333U));
    // Command 1 stops the driver and 3 starts it again; the reply byte says so.
    sound->command(1U);
    CHECK(sound->reply() == 1U && sound->driver()->stopped());
    sound->run_period();
    CHECK(sound->commands().size() == 1U && sound->commands()[0] == 1U);
    sound->command(3U);
    CHECK(sound->reply() == 0U && !sound->driver()->stopped());
    sound->skip_period();
    CHECK(sound->samples().empty() && sound->commands().size() == 1U && sound->commands()[0] == 3U);
    sound->run_period();
    CHECK(sound->commands().empty());
}

}  // namespace

int main() {
    test_timer();
    test_silence();
    test_square();
    test_fm();
    test_samples();
    test_mix();
    test_system();
    if (failures != 0) {
        std::cerr << failures << " checks failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "sound tests passed\n";
    return EXIT_SUCCESS;
}
