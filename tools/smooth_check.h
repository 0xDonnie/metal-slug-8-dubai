#pragma once

// Plays beside a second session without the smooth display and compares the two in every period: work RAM, picture and sound.
// The smooth picture without any movement has to be the exact one, enlarged, and the look ahead has to be the next one. A wide
// picture has to be the exact one in its middle, and its sides must not be empty where the picture's edge is not.

#include "mslug2/runtime/smooth_display.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace mslug2::tools {

class SmoothCheck {
public:
    // Both sessions have been started in the same way. `pictures`: where to write what is shown from period `first` on,
    // `count` periods with `steps` pictures each; nothing for 0.
    SmoothCheck(runtime::GameSession& session, runtime::GameSession& plain, hal::Storage& storage, const runtime::ModRules* rules,
                std::filesystem::path pictures, std::uint64_t first, std::uint64_t count, unsigned steps, int scale, runtime::SmoothDisplay::Options options = {})
        : session_(session), plain_(plain), smooth_(session, storage, rules, options), pictures_(std::move(pictures)), first_(first), count_(count),
          steps_(steps), scale_(scale) {}

    void write_every(std::uint64_t periods) { every_ = std::max<std::uint64_t>(periods, 1U); }

    void run_period(const hal::PadState& pads, hal::FrameBuffer& frame) {
        const auto period = plain_.periods();
        const auto start = Clock::now();
        plain_.run_period(pads, *exact_);
        const auto middle = Clock::now();
        smooth_.run_period(pads, frame);
        const auto end = Clock::now();
        if (smooth_.available()) smooth_.exact_picture(frame);
        plain_time_ += middle - start;
        smooth_time_ += end - middle;
        worst_ = std::max(worst_, end - middle);
        ++periods_;
        ram_ += plain_.ram().bytes != session_.ram().bytes ? 1U : 0U;
        frames_ += exact_->pixels != frame.pixels ? 1U : 0U;
        const auto a = plain_.sound(), b = session_.sound();
        sounds_ += !std::equal(a.begin(), a.end(), b.begin(), b.end(), [](const auto& x, const auto& y) { return x.left == y.left && x.right == y.right; }) ? 1U : 0U;
        if (!smooth_.available()) {
            had_next_ = false;
            return;
        }
        ++shown_;
        // What the player does in this very period may show at once, like the credits.
        const bool same_input = pads.pads == last_pads_.pads && pads.start_select == last_pads_.start_select;
        last_pads_ = pads;
        if (had_next_ && same_input && next_ != to_vector(*exact_)) {
            if (++previews_ <= 5U) std::cout << "  look ahead differs in period " << period << '\n';
        }
        smooth_.draw_unmoved(false, Picture::original(1), 1, 0, video::kScreenHeight, resized(Picture::original(1), 1));
        if (big_ != to_vector(*exact_)) {
            if (++unmoved_ <= 5U) std::cout << "  unmoved picture differs in period " << period << '\n';
        }
        if (smooth_.wide()) check_wide(period);
        if (smooth_.glides()) {
            smooth_.draw_unmoved(true, Picture::original(1), 1, 0, video::kScreenHeight, resized(Picture::original(1), 1));
            next_ = big_;
            had_next_ = true;
        }
        if (period >= first_ && period < first_ + count_ && (period - first_) % every_ == 0U) write_pictures(period);   // before the tests mark it
        if (period % 32U == 7U) check_enlarged(period);
        if (smooth_.glides() && period % 8U < 2U) count_gaps(period);
        else if (smooth_.wide() && period % 8U < 2U) count_holes(period);
    }

    bool report() const {
        const auto ms = [this](Clock::duration time) { return std::chrono::duration<double, std::milli>(time).count() / static_cast<double>(std::max<std::uint64_t>(periods_, 1U)); };
        const auto& s = smooth_.statistics();
        std::cout << "SMOOTH periods " << periods_ << " shown " << shown_ << " ram " << ram_ << " picture " << frames_ << " sound " << sounds_
                  << " unmoved " << unmoved_ << " enlarged " << enlarged_ << " ahead " << previews_ << '\n'
                  << "COST plain " << ms(plain_time_) << " ms, smooth " << ms(smooth_time_) << " ms, worst "
                  << std::chrono::duration<double, std::milli>(worst_).count() << " ms, one picture at scale " << scale_ << ' '
                  << std::chrono::duration<double, std::milli>(draw_time_).count() / static_cast<double>(std::max<std::uint64_t>(draws_, 1U)) << " ms\n"
                  << "SPRITES moved " << s.moved << " still " << s.still << " appeared " << s.appeared << " strips that jumped " << s.jumped << '\n'
                  << "GAPS " << gaps_ << " pixels in " << gap_pictures_ << " of " << gap_tests_ << " pictures, more than 12 in " << wide_gaps_ << " of them; the largest:";
        for (const auto& gap : largest_) std::cout << ' ' << gap.pixels << " at " << gap.x << ',' << gap.y << " in period " << gap.period << ';';
        std::cout << '\n';
        if (smooth_.wide())
            std::cout << "WIDE middle " << middles_ << ", empty sides " << holes_ << " lines in " << hole_pictures_ << " of " << hole_tests_ << " pictures, strips beside " << strips_
                      << ", pictures with some " << strip_pictures_ << ", scenery ends left "
                      << ends_[0] << " right " << ends_[1] << ", view jumped " << jumps_ << " stretched " << stretched_ << " continued " << continued_ << " at least " << narrowest_ << ", most strips " << most_strips_ << '\n';
        return ram_ + frames_ + sounds_ + unmoved_ + enlarged_ + previews_ + middles_ == 0U;
    }

private:
    using Clock = std::chrono::steady_clock;
    using Picture = video::MovingPicture;
    using View = Picture::View;
    // As far as both sides go. The game's text is in its place there.
    static constexpr View kWhole{-video::kWideLeft, video::kScreenWidth + 2 * video::kWideLeft, true};
    static constexpr std::uint32_t kOpaque = 0xFF000000U, kMarked = 0xFFFF00FFU;
    static std::vector<std::uint32_t> to_vector(const hal::FrameBuffer& frame) {
        std::vector<std::uint32_t> out(frame.pixels.begin(), frame.pixels.end());
        for (auto& pixel : out) pixel |= kOpaque;
        return out;
    }
    std::span<std::uint32_t> resized(View view, int scale) {
        big_.resize(static_cast<std::size_t>(view.width) * static_cast<std::size_t>(video::kScreenHeight * scale));
        return big_;
    }
    // The middle of the wide picture. At its edges it shows what the original leaves out: the last 8 pixels of a strip that is
    // half outside.
    void check_wide(std::uint64_t period) {
        smooth_.draw_unmoved(false, kWhole, 1, 0, video::kScreenHeight, resized(kWhole, 1));
        for (int y = 0; y < video::kScreenHeight; ++y)
            for (int x = 8; x < video::kScreenWidth - 8; ++x)
                if (big_[static_cast<std::size_t>(y * kWhole.width - kWhole.left + x)] != (exact_->pixels[static_cast<std::size_t>(y * video::kScreenWidth + x)] | kOpaque)) {
                    if (++middles_ <= 5U) std::cout << "  the middle of the wide picture differs in period " << period << " at " << x << ',' << y << '\n';
                    return;
                }
        follow_view(period);
        const auto strips = session_.ram().sprites->shown.count;
        most_strips_ = std::max<std::uint64_t>(most_strips_, strips);
        strips_ += strips;
        strip_pictures_ += strips != 0U ? 1U : 0U;
    }
    // Where the scenery ends, the view stays with it. It has to slide with the scenery, not to jump, unless the scene has changed.
    void follow_view(std::uint64_t period) {
        const auto view = smooth_.unmoved_view(1);
        for (const std::size_t right : {0U, 1U}) ends_[right] += smooth_.ends()[right].place >= 0 ? 1U : 0U;
        if (view.width < smooth_.width()) ++stretched_;
        if (view.continued) ++continued_;
        narrowest_ = std::min(narrowest_, view.width);
        const int moved = std::max(std::abs(view.left - last_view_.left), std::abs(view.left + view.width - last_view_.left - last_view_.width));
        if (moved > 16 && ++jumps_ <= 40U)
            std::cout << "  the view jumps from " << last_view_.left << '+' << last_view_.width << " to " << view.left << '+' << view.width << " in period " << period << '\n';
        last_view_ = view;
    }
    // Lines whose edge shows something although a whole side beyond it shows only what is behind everything.
    void count_holes(std::uint64_t period) {
        const int margin = -kWhole.left, width = kWhole.width;
        smooth_.mark_backdrop(kMarked);
        smooth_.draw_unmoved(false, kWhole, 1, 0, video::kScreenHeight, resized(kWhole, 1));
        std::uint64_t holes = 0U;
        int first = 0;
        for (int y = 0; y < video::kScreenHeight; ++y)
            for (const bool right : {false, true}) {
                const auto* line = big_.data() + y * width;
                const auto* side = right ? line + width - margin : line;
                const auto* edge = right ? side - 8 : side + margin;
                if (!std::all_of(side, side + margin, [](std::uint32_t color) { return color == kMarked; }) ||
                    std::any_of(edge, edge + 8, [](std::uint32_t color) { return color == kMarked; })) continue;
                if (holes++ == 0U) first = right ? 1000 + y : y;
            }
        ++hole_tests_;
        holes_ += holes;
        if (holes != 0U && ++hole_pictures_ <= 12U) std::cout << "  empty side of " << holes << " lines in period " << period << ", " << (first >= 1000 ? "right " : "left ") << first % 1000 << '\n';
    }
    void check_enlarged(std::uint64_t period) {
        // In four parts, as threads draw it.
        const int height = video::kScreenHeight * scale_, width = video::kScreenWidth * scale_;
        const auto original = Picture::original(scale_);
        auto out = resized(original, scale_);
        const auto start = Clock::now();
        for (int part = 0; part < 4; ++part) {
            const int from = height * part / 4, to = height * (part + 1) / 4;
            smooth_.draw_unmoved(false, original, scale_, from, to, out.subspan(static_cast<std::size_t>(from) * static_cast<std::size_t>(width), static_cast<std::size_t>(to - from) * static_cast<std::size_t>(width)));
        }
        draw_time_ += Clock::now() - start;
        ++draws_;
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                if (out[static_cast<std::size_t>(y * width + x)] != (exact_->pixels[static_cast<std::size_t>(y / scale_ * video::kScreenWidth + x / scale_)] | kOpaque)) {
                    if (++enlarged_ <= 5U) std::cout << "  enlarged picture differs in period " << period << '\n';
                    return;
                }
    }
    // Where a picture in between shows the backdrop, the exact ones before, now or after must show it within reach, too.
    void count_gaps(std::uint64_t period) {
        constexpr int kHeight = video::kScreenHeight;
        if (smooth_.wide()) count_holes(period);
        smooth_.mark_backdrop(kMarked);
        const auto still = smooth_.unmoved_view(1);
        smooth_.draw_unmoved(false, still, 1, 0, kHeight, resized(still, 1));
        const auto exact = big_;
        for (const double phase : {0.25, 0.75}) {
            smooth_.prepare(phase, 2);
            const auto view = smooth_.view();
            smooth_.draw(0, kHeight * 2, resized(view, 2));
            // The same place of the scene in both.
            const int kWidth = view.width / 2, apart = view.left / 2 - still.left;
            std::uint64_t gaps = 0U;
            int first_x = 0, first_y = 0;
            for (int y = 0; y < kHeight; ++y)
                for (int x = 0; x < kWidth; ++x) {
                    if (big_[static_cast<std::size_t>(y * 2 * view.width + x * 2)] != kMarked) continue;
                    bool near = false;
                    constexpr int kReach = 6;
                    for (int dy = -kReach; dy <= kReach && !near; ++dy)
                        for (int dx = -kReach; dx <= kReach && !near; ++dx)
                            if (const int at = x + dx + apart; y + dy >= 0 && y + dy < kHeight && at >= 0 && at < still.width)
                                near = exact[static_cast<std::size_t>((y + dy) * still.width + at)] == kMarked;
                    if (near) continue;
                    if (gaps++ == 0U) { first_x = x; first_y = y; }
                }
            ++gap_tests_;
            gaps_ += gaps;
            if (gaps == 0U) continue;
            ++gap_pictures_;
            wide_gaps_ += gaps > 12U ? 1U : 0U;
            largest_.push_back({gaps, period, first_x, first_y});
            std::sort(largest_.begin(), largest_.end(), [](const Gap& a, const Gap& b) { return a.pixels > b.pixels; });
            if (largest_.size() > 12U) largest_.pop_back();
        }
    }
    void write_pictures(std::uint64_t period) {
        for (unsigned step = 0U; step < steps_; ++step) {
            smooth_.prepare((step + 0.5) / steps_, scale_);
            const int shown = smooth_.view().width, width = smooth_.width(scale_);
            smooth_.draw(0, video::kScreenHeight * scale_, resized(smooth_.view(), scale_));
            std::vector<std::uint8_t> rgb;
            rgb.reserve(static_cast<std::size_t>(width * video::kScreenHeight * scale_) * 3U);
            for (int y = 0; y < video::kScreenHeight * scale_; ++y)     // stretched as in the window
                for (int x = 0; x < width; ++x)
                    for (const int shift : {16, 8, 0}) rgb.push_back(static_cast<std::uint8_t>(big_[static_cast<std::size_t>(y * shown + x * shown / width)] >> shift));
            std::ofstream(pictures_ / (std::to_string(period) + "_" + std::to_string(step) + ".rgb"), std::ios::binary)
                .write(reinterpret_cast<const char*>(rgb.data()), static_cast<std::streamsize>(rgb.size()));
        }
    }

    runtime::GameSession& session_;
    runtime::GameSession& plain_;
    runtime::SmoothDisplay smooth_;
    std::filesystem::path pictures_;
    std::uint64_t first_, count_, every_ = 1U;
    unsigned steps_;
    int scale_;
    std::unique_ptr<hal::FrameBuffer> exact_ = std::make_unique<hal::FrameBuffer>();
    std::vector<std::uint32_t> big_{}, next_{};
    bool had_next_ = false;
    hal::PadState last_pads_{};
    std::uint64_t periods_ = 0, shown_ = 0, ram_ = 0, frames_ = 0, sounds_ = 0, unmoved_ = 0, enlarged_ = 0, previews_ = 0, draws_ = 0;
    std::uint64_t gaps_ = 0, gap_pictures_ = 0, gap_tests_ = 0, wide_gaps_ = 0;
    struct Gap { std::uint64_t pixels = 0, period = 0; int x = 0, y = 0; };
    std::vector<Gap> largest_{};
    std::array<std::uint64_t, 2> ends_{};
    View last_view_{};
    std::uint64_t jumps_ = 0U, stretched_ = 0U, continued_ = 0U, most_strips_ = 0U;
    int narrowest_ = video::kScreenWidth * 2;
    std::uint64_t middles_ = 0, holes_ = 0, hole_pictures_ = 0, hole_tests_ = 0, strips_ = 0, strip_pictures_ = 0;
    Clock::duration plain_time_{}, smooth_time_{}, worst_{}, draw_time_{};
};

}  // namespace mslug2::tools
