#include "mslug2/runtime/system_rom_display.h"

#include <algorithm>
#include <array>
#include <string_view>

namespace mslug2::runtime {

namespace {

constexpr std::size_t kFixMap = 0x7000U, kShrink = 0x8000U, kY = 0x8200U, kX = 0x8400U;
constexpr std::size_t kFixRows = 32U, kFixColumns = 40U, kSpriteRows = 32U, kTableSprites = 0x200U;
constexpr std::size_t kLogoColors = 0x0F1U, kBackdrop = 0xFFFU;
// Fix tile 0x20 is solid color 2, tile 0xFF is transparent.
constexpr std::uint16_t kSolidFix = 0x0020U, kClearFix = 0x00FFU, kBlankTile = 0x01FFU;
constexpr std::uint16_t kSticky = 0x0044U;                 // joined to the sprite on its left, four tiles high

// The hardware test's display writes: runs of consecutive words at a steady pace, in pixels since power-on. Its second
// pass over the VRAM after each fill writes what is there already and is left out.
enum class TestTarget : std::uint8_t { bank0, bank1, vram };
struct TestFill {
    std::uint32_t pixel;
    TestTarget target;
    std::uint16_t first, count, value, step;
    std::uint8_t spacing;
};
constexpr std::array<TestFill, 12> kTestFills{{
    {3868458U, TestTarget::bank1, 0U, 0x1000U, 0x5555U, 0U, 13U},
    {4024122U, TestTarget::bank1, 0U, 0x1000U, 0xAAAAU, 0U, 13U},
    {4179784U, TestTarget::bank1, 0U, 0x1000U, 0x0000U, 2U, 15U},
    {4351871U, TestTarget::bank0, 0U, 0x1000U, 0x5555U, 0U, 13U},
    {4507535U, TestTarget::bank0, 0U, 0x1000U, 0xAAAAU, 0U, 13U},
    {4663197U, TestTarget::bank0, 0U, 0x1000U, 0x0000U, 2U, 15U},
    {4835286U, TestTarget::vram, 0U, 0x8000U, 0x5555U, 0U, 13U},
    {6211568U, TestTarget::vram, 0U, 0x8000U, 0xAAAAU, 0U, 13U},
    {7587852U, TestTarget::vram, 0U, 0x8000U, 0x0000U, 1U, 15U},
    {9095231U, TestTarget::vram, 0x8000U, 0x0600U, 0x5555U, 0U, 13U},
    {9159769U, TestTarget::vram, 0x8000U, 0x0600U, 0xAAAAU, 0U, 13U},
    {9224309U, TestTarget::vram, 0x8000U, 0x0600U, 0x0000U, 1U, 15U},
}};
struct TestBank {
    std::uint32_t pixel;
    std::uint8_t bank;
};
constexpr std::array<TestBank, 5> kTestBanks{{{3868421U, 1U}, {4351834U, 0U}, {4835239U, 1U}, {24163165U, 0U}, {24174073U, 1U}}};
constexpr std::array<TestBank, 2> kTestClears{{{24163181U, 0U}, {24174089U, 1U}}};
constexpr std::uint32_t kTestStart = 55U;       // the LSPC mode
constexpr std::uint32_t kTestCartridgeFix = 24070615U, kTestCartridgeFixEnd = 24073306U;
constexpr std::uint32_t kPaletteWords = 0x1000U;

// The logo is drawn twice: sprites 1..18 mirrored (its back), sprites 19..36 as it reads. Four rows of tiles.
constexpr std::size_t kBack = 1U, kFront = 19U, kLogoColumns = 18U;

// Backdrop, letter and "SNK" shades while the logo turns, one row per two periods (palette 15 colors 1..5; color 5 is
// also the backdrop).
constexpr std::array<std::array<std::uint16_t, 5>, 32> kTurnColors{{
    {0x0000U, 0x0000U, 0x0FFFU, 0x0FFFU, 0x0FFFU},
    {0x7000U, 0x7333U, 0x7BBBU, 0x7DDDU, 0x7EEEU},
    {0x0111U, 0x0444U, 0x7BBBU, 0x7DDDU, 0x0EEEU},
    {0x7111U, 0x0444U, 0x7BBBU, 0x7DDDU, 0x7DDDU},
    {0x0222U, 0x7444U, 0x7BBBU, 0x7DDDU, 0x0DDDU},
    {0x7222U, 0x7444U, 0x7BBBU, 0x0DDDU, 0x7CCCU},
    {0x0333U, 0x0555U, 0x7BBBU, 0x0DDDU, 0x7CCCU},
    {0x7333U, 0x0555U, 0x7BBBU, 0x0DDDU, 0x0CCCU},
    {0x0444U, 0x7555U, 0x7BBBU, 0x7CCCU, 0x7BBBU},
    {0x7444U, 0x7555U, 0x7BBBU, 0x0CCCU, 0x0BBBU},
    {0x0555U, 0x0666U, 0x7BBBU, 0x7BBBU, 0x7AAAU},
    {0x7555U, 0x0666U, 0x7BBBU, 0x0BBBU, 0x0AAAU},
    {0x0666U, 0x7666U, 0x7BBBU, 0x7AAAU, 0x7999U},
    {0x7666U, 0x7666U, 0x7BBBU, 0x0AAAU, 0x0999U},
    {0x0777U, 0x0777U, 0x7BBBU, 0x7999U, 0x7888U},
    {0x7777U, 0x7777U, 0x7BBBU, 0x7999U, 0x7888U},
    {0x7888U, 0x7888U, 0x7BBBU, 0x7999U, 0x7888U},
    {0x0999U, 0x7888U, 0x7BBBU, 0x7999U, 0x0888U},
    {0x7999U, 0x7888U, 0x7BBBU, 0x0999U, 0x7777U},
    {0x0AAAU, 0x0999U, 0x0BBBU, 0x0999U, 0x0777U},
    {0x7AAAU, 0x0999U, 0x0BBBU, 0x7888U, 0x7666U},
    {0x0BBBU, 0x7999U, 0x0BBBU, 0x7888U, 0x0666U},
    {0x7BBBU, 0x7999U, 0x0BBBU, 0x7888U, 0x7555U},
    {0x0CCCU, 0x0AAAU, 0x0BBBU, 0x0888U, 0x0555U},
    {0x7CCCU, 0x7AAAU, 0x7AAAU, 0x7777U, 0x7444U},
    {0x0DDDU, 0x0BBBU, 0x7AAAU, 0x7777U, 0x0444U},
    {0x7DDDU, 0x7BBBU, 0x7AAAU, 0x0777U, 0x7333U},
    {0x0EEEU, 0x0CCCU, 0x7AAAU, 0x7666U, 0x0333U},
    {0x7EEEU, 0x7CCCU, 0x7AAAU, 0x0666U, 0x7222U},
    {0x0FFFU, 0x0DDDU, 0x7AAAU, 0x0666U, 0x0222U},
    {0x0FFFU, 0x0DDDU, 0x7AAAU, 0x7555U, 0x0111U},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x0000U},
}};

// The "SNK" mark lighting up, one row per two periods.
constexpr std::array<std::array<std::uint16_t, 5>, 17> kMarkColors{{
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x0000U},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x1002U},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x0004U},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x1005U},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x0007U},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x1008U},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x000BU},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x100DU},
    {0x1FFFU, 0x5CDDU, 0x0AAAU, 0x7555U, 0x302FU},
    {0x5EFFU, 0x0CDEU, 0x0AAAU, 0x7555U, 0x104FU},
    {0x1DFFU, 0x5BDEU, 0x58ABU, 0x2457U, 0x109FU},
    {0x5EFFU, 0x0CDEU, 0x0AAAU, 0x7555U, 0x10FFU},
    {0x1FFFU, 0x5CDDU, 0x0AAAU, 0x7555U, 0x10AFU},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x109FU},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x008FU},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x007FU},
    {0x0FFFU, 0x0DDDU, 0x0AAAU, 0x7555U, 0x306EU},
}};

// Cartridge fix tiles of the two text lines (upper and lower half of each letter column) and of the mark.
constexpr std::array<std::array<std::uint16_t, 2>, 15> kFirstLine{{
    {0xF005U, 0xF006U},
    {0xF007U, 0xF008U},
    {0xF009U, 0xF00AU},
    {0xF00BU, 0xF00CU},
    {0xF00DU, 0xF00EU},
    {0xF00FU, 0xF014U},
    {0xF015U, 0xF016U},
    {0xF017U, 0xF018U},
    {0xF019U, 0xF01AU},
    {0xF01BU, 0xF01CU},
    {0xF01DU, 0xF01EU},
    {0xF01FU, 0xF040U},
    {0xF05EU, 0xF05FU},
    {0xF060U, 0xF07CU},
    {0xF07DU, 0xF07EU},
}};
constexpr std::array<std::array<std::uint16_t, 2>, 17> kSecondLine{{
    {0xF07FU, 0xF099U},
    {0xF09AU, 0xF09BU},
    {0xF09CU, 0xF09DU},
    {0xF09EU, 0xF09FU},
    {0xF0FFU, 0xF0BAU},
    {0xF0BBU, 0xF0BCU},
    {0xF0BDU, 0xF0BEU},
    {0xF0BFU, 0xF0D9U},
    {0xF0DAU, 0xF0DBU},
    {0xF0DCU, 0xF0DDU},
    {0xF0DEU, 0xF0DFU},
    {0xF0FAU, 0xF0FBU},
    {0xF0FCU, 0xF0FDU},
    {0xF100U, 0xF101U},
    {0xF102U, 0xF103U},
    {0xF104U, 0xF105U},
    {0xF106U, 0xF107U},
}};
constexpr std::array<std::array<std::uint16_t, 10>, 3> kMark{{
    {0xF200U, 0xF201U, 0xF202U, 0xF203U, 0xF204U, 0xF205U, 0xF206U, 0xF207U, 0xF208U, 0xF209U},
    {0xF20AU, 0xF20BU, 0xF20CU, 0xF20DU, 0xF20EU, 0xF20FU, 0xF214U, 0xF215U, 0xF216U, 0xF217U},
    {0xF218U, 0xF219U, 0xF21AU, 0xF21BU, 0xF21CU, 0xF21DU, 0xF21EU, 0xF21FU, 0xF240U, 0xF25EU},
}};

std::uint16_t logo_tile(std::size_t row, std::size_t column) noexcept {
    // Two empty columns, then 14 or 15 tiles; the rows follow each other in the C ROM.
    constexpr std::array<std::uint16_t, 4> first{0x0100U, 0x010EU, 0x011DU, 0x012CU};
    constexpr std::array<std::size_t, 4> count{14U, 15U, 15U, 14U};
    return column >= 2U && column - 2U < count[row] ? static_cast<std::uint16_t>(first[row] + column - 2U) : kBlankTile;
}

}  // namespace

void place_system_logo(DisplayState& display) noexcept {
    auto& vram = display.lspc.vram;
    const auto cell = [&](std::size_t sprite, std::size_t row, std::uint16_t tile, std::uint16_t attribute) {
        vram[sprite * 2U * kSpriteRows + row * 2U] = tile;
        vram[sprite * 2U * kSpriteRows + row * 2U + 1U] = attribute;
    };
    for (std::size_t row = 0U; row < kSpriteRows; ++row) {
        cell(0U, row, kBlankTile, 0U);
        for (std::size_t column = 0U; column < kLogoColumns; ++column) {
            const bool drawn = row < 4U;
            cell(kBack + column, row, drawn ? logo_tile(row, kLogoColumns - 1U - column) : kBlankTile, drawn ? 0x0F01U : 0U);
            cell(kFront + column, row, drawn ? logo_tile(row, column) : kBlankTile, drawn ? 0x0F00U : 0U);
        }
    }
    std::fill_n(vram.begin() + kFixMap + kFixRows, (kFixColumns - 2U) * kFixRows, kClearFix);
    display.palettes.bank1.fill(0U);
    display.palettes.bank1[1] = 0x0DDDU;
}

void run_hardware_test(DisplayState& display, std::uint32_t from, std::uint32_t to) noexcept {
    auto& banks = display.palettes;
    if (from <= kTestStart && kTestStart < to) display.lspc.mode = 0x4000U;
    for (const auto& turn : kTestBanks)
        if (from <= turn.pixel && turn.pixel < to) banks.active_bank = turn.bank;
    for (const auto& fill : kTestFills) {
        // Word n is written at pixel + n * spacing.
        const auto reached = [&fill](std::uint32_t pixel) {
            return pixel <= fill.pixel ? 0U : std::min<std::uint32_t>(fill.count, (pixel - fill.pixel + fill.spacing - 1U) / fill.spacing);
        };
        auto* const words = fill.target == TestTarget::vram ? display.lspc.vram.data()
            : fill.target == TestTarget::bank0 ? banks.bank0.data() : banks.bank1.data();
        for (auto n = reached(from), end = reached(to); n < end; ++n)
            words[fill.first + n] = static_cast<std::uint16_t>(fill.value + n * fill.step);
    }
    for (const auto& clear : kTestClears) {
        // Downwards, eight words per instruction and four instructions per round of the loop.
        for (std::uint32_t n = 0U; n < kPaletteWords; ++n) {
            const auto pixel = clear.pixel + n * 2U + n / 8U * 4U + n / 32U * 5U;
            if (pixel >= to) break;
            if (pixel >= from) (clear.bank == 0U ? banks.bank0 : banks.bank1)[kPaletteWords - 1U - n] = 0U;
        }
    }
}

bool hardware_test_shows_cartridge_fix(std::uint32_t pixel) noexcept {
    return pixel >= kTestCartridgeFix && pixel < kTestCartridgeFixEnd;
}

std::uint32_t hardware_test_time(int pixel, int card_pixels) noexcept {
    constexpr int kCardTest = 24048000;
    return static_cast<std::uint32_t>(pixel < kCardTest ? pixel : std::max(kCardTest, pixel - card_pixels));
}

void step_card_reminder(DisplayState& display, unsigned period) noexcept {
    constexpr std::string_view kText = "YOUR CARD IS STILL INSERTED.";
    constexpr std::size_t kPlace = kFixMap + 7U * 32U + 12U;
    constexpr unsigned kFirst = 3U, kSteps = 255U, kBlink = 32U, kLit = 22U;
    constexpr std::uint16_t kWhite = 0x0EEEU;
    if (period == kFirst) {     // letters two tiles high
        for (std::size_t i = 0U; i < kText.size(); ++i) {
            display.lspc.vram[kPlace + i * 32U] = static_cast<std::uint16_t>(0x0100U | static_cast<std::uint8_t>(kText[i]));
            display.lspc.vram[kPlace + i * 32U + 1U] = static_cast<std::uint16_t>(0x0200U | static_cast<std::uint8_t>(kText[i]));
        }
    }
    const unsigned left = kSteps - (period - kFirst);
    auto& banks = display.palettes;
    (banks.active_bank == 0U ? banks.bank0 : banks.bank1)[1] = left != 0U && left % kBlink < kLit ? kWhite : std::uint16_t{0U};
}

void clear_system_display(DisplayState& display) noexcept {
    auto& vram = display.lspc.vram;
    for (std::size_t row = 0U; row < kSpriteRows; ++row) {
        vram[row * 2U] = 0x00FFU;
        vram[row * 2U + 1U] = 0U;
    }
    std::fill_n(vram.begin() + kFixMap, kFixColumns * kFixRows, kSolidFix);
    std::fill_n(vram.begin() + kShrink, kTableSprites, std::uint16_t{0x0FFFU});
    std::fill_n(vram.begin() + kY, kTableSprites, std::uint16_t{0U});
    std::fill_n(vram.begin() + kX, kTableSprites, std::uint16_t{0xBE00U});
    auto& banks = display.palettes;
    (banks.active_bank == 0U ? banks.bank0 : banks.bank1).fill(0U);
}

void step_system_logo(DisplayState& display, unsigned period, bool hold_colors) noexcept {
    auto& vram = display.lspc.vram;
    auto& palette = display.palettes.bank1;
    const auto word = [](unsigned value) { return static_cast<std::uint16_t>(value); };
    const auto colors = [&](const std::array<std::uint16_t, 5>& row, bool backdrop = true) {
        if (hold_colors) return;
        std::copy(row.begin(), row.end(), palette.begin() + kLogoColors);
        if (backdrop) palette[kBackdrop] = row.back();
    };
    if (period == kLogoStartPeriod) {
        display.palettes.active_bank = 1U;
    } else if (period == 4U) {
        vram[kY + kBack] = 0xE404U;
        vram[kX + kBack] = 0x4B80U;
        vram[kX + kFront] = 0x0800U;
        for (std::size_t column = 0U; column < kLogoColumns; ++column) {
            vram[kShrink + kBack + column] = 0x00FFU;
            if (column == 0U) continue;
            vram[kY + kBack + column] = vram[kY + kFront + column] = kSticky;
            vram[kX + kBack + column] = vram[kX + kFront + column] = 0U;
        }
        for (std::size_t row = 0U; row < kMark.size(); ++row)
            for (std::size_t column = 0U; column < kMark[row].size(); ++column)
                vram[kFixMap + (15U + column) * kFixRows + 22U + row] = kMark[row][column];
        colors(kTurnColors.front());
    } else if (period >= 6U && period <= 34U && period % 2U == 0U) {      // the back widens
        const auto step = (period - 4U) / 2U;
        for (std::size_t column = 0U; column < kLogoColumns; ++column) vram[kShrink + kBack + column] = word(step << 8U | 0xFFU);
        vram[kX + kBack] = word(0x4B80U - step * 0x0480U);
    } else if (period >= 46U && period <= 108U && period % 2U == 0U) {    // it turns over to the front
        const auto step = (period - 44U) / 2U;
        if (step < 16U) {
            vram[kShrink + kBack] = word(0x0FFFU - step * 0x10U);
            vram[kY + kBack] = word(0xE404U - step * 0x0100U);
        } else {
            if (step == 16U) {
                vram[kShrink + kBack] = 0x0FFFU;
                vram[kY + kBack] = 0x6404U;
            }
            const auto lines = step - 16U;
            vram[kShrink + kFront] = word(0x0F00U + (lines == 0U ? 0U : lines * 0x10U - 1U));
            vram[kY + kFront] = word(0xD404U + lines * 0x0100U);
        }
        colors(kTurnColors[(period - 46U) / 2U]);
    } else if (period >= 112U && period <= 236U && period % 4U == 0U) {   // the two text lines, letter by letter
        const auto letter = (period - 112U) / 4U;
        const bool first = letter < kFirstLine.size();
        const auto& halves = first ? kFirstLine[letter] : kSecondLine[letter - kFirstLine.size()];
        const auto at = first ? 0x71B0U + letter * kFixRows : 0x7192U + (letter - kFirstLine.size()) * kFixRows;
        vram[at] = halves[0];
        vram[at + 1U] = halves[1];
    } else if (period >= 256U && period <= 288U && period % 2U == 0U) {
        colors(kMarkColors[(period - 256U) / 2U], false);
    } else if (period == 287U) {
        vram[0x7469U] = 0x007BU;
    }
}

}  // namespace mslug2::runtime
