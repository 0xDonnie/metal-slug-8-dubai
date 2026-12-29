// The SDL3 window (src/platform/sdl3/sdl_platform.h) in several shapes, read back pixel by pixel. SDL's dummy driver: nothing is
// to be seen on the screen, and no sound device is opened.

#include "../src/platform/sdl3/sdl_platform.h"

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string_view>
#include <vector>

namespace {

using namespace mslug2;

int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; std::cerr << "window_tests.cpp:" << __LINE__ << ": " << #condition << '\n'; } } while (false)

constexpr std::uint32_t kRed = 0xFFFF0000U, kGreen = 0xFF00FF00U, kBlue = 0xFF0000FFU;

struct Shown {
    int width = 0, height = 0;
    std::vector<std::uint32_t> pixels{};
    [[nodiscard]] std::uint32_t at(int x, int y) const { return pixels[static_cast<std::size_t>(y * width + x)] & 0xFFFFFFU; }
    [[nodiscard]] int black() const {
        int count = 0;
        for (const auto pixel : pixels) count += (pixel & 0xFFFFFFU) == 0U ? 1 : 0;
        return count;
    }
};

Shown read_back() {
    int count = 0;
    SDL_Window** const windows = SDL_GetWindows(&count);
    Shown shown;
    if (windows != nullptr && count == 1) {
        auto* const renderer = SDL_GetRenderer(windows[0]);
        SDL_SetRenderLogicalPresentation(renderer, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
        SDL_Surface* const raw = SDL_RenderReadPixels(renderer, nullptr);
        SDL_Surface* const surface = raw != nullptr ? SDL_ConvertSurface(raw, SDL_PIXELFORMAT_XRGB8888) : nullptr;
        if (surface != nullptr) {
            shown.width = surface->w;
            shown.height = surface->h;
            for (int y = 0; y < surface->h; ++y) {
                const auto* const line = reinterpret_cast<const std::uint32_t*>(static_cast<const std::uint8_t*>(surface->pixels) + y * surface->pitch);
                shown.pixels.insert(shown.pixels.end(), line, line + surface->w);
            }
        }
        SDL_DestroySurface(surface);
        SDL_DestroySurface(raw);
    }
    SDL_free(windows);
    return shown;
}

// A window of this size. read_back() changes how the renderer is set, so that each picture has a window of its own.
std::unique_ptr<platform::SdlPlatform> open(int width, int height) {
    // SDL_Quit forgets them, so before each window.
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
    auto window = std::make_unique<platform::SdlPlatform>();
    CHECK(window->open("window_tests", 1));
    if (SDL_GetCurrentVideoDriver() == nullptr || std::string_view(SDL_GetCurrentVideoDriver()) != "dummy") std::exit(EXIT_FAILURE);
    int count = 0;
    SDL_Window** const windows = SDL_GetWindows(&count);
    if (windows != nullptr && count == 1) CHECK(SDL_SetWindowSize(windows[0], width, height) && SDL_SyncWindow(windows[0]));
    SDL_free(windows);
    (void)window->poll_events();
    return window;
}

// Green with a red line at the left and a blue one at the right edge.
std::vector<std::uint32_t> picture(int width, int height, int edge) {
    std::vector<std::uint32_t> pixels(static_cast<std::size_t>(width * height), kGreen);
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < edge; ++x) {
            pixels[static_cast<std::size_t>(y * width + x)] = kRed;
            pixels[static_cast<std::size_t>(y * width + width - 1 - x)] = kBlue;
        }
    return pixels;
}

void test_original(int width, int height, int scale) {
    const auto window = open(width, height);
    CHECK(window->scale(video::kScreenWidth) == scale);
    const auto frame = std::make_unique<hal::FrameBuffer>();
    const auto pixels = picture(video::kScreenWidth, video::kScreenHeight, 1);
    std::copy(pixels.begin(), pixels.end(), frame->pixels.begin());
    CHECK(window->present(*frame, "") && window->present(*frame, ""));      // SDL draws the first one in the window's old size
    const auto shown = read_back();
    CHECK(shown.width == width && shown.height == height);
    if (shown.width != width || shown.height != height) return;
    // Square pixels of one size in the middle, black around them.
    const int across = video::kScreenWidth * scale, down = video::kScreenHeight * scale, left = (width - across) / 2, top = (height - down) / 2;
    CHECK(shown.black() == width * height - across * down);
    CHECK(shown.at(left, top) == (kRed & 0xFFFFFFU) && shown.at(left + scale, top) == (kGreen & 0xFFFFFFU) && shown.at(left + across - 1, top + down - 1) == (kBlue & 0xFFFFFFU));
}

void test_filled(int width, int height, int picture_width, int scale) {
    const auto window = open(width, height);
    window->fill_window(true);
    CHECK(std::abs(window->shape() - static_cast<double>(width) / height) < 1e-9);
    // First a larger one, so that the texture has room for something that must not be seen.
    CHECK(window->present_enlarged(std::vector<std::uint32_t>(static_cast<std::size_t>((picture_width + 40) * video::kScreenHeight * scale), 0xFF000000U), picture_width + 40, scale, ""));
    CHECK(window->present_enlarged(picture(picture_width, video::kScreenHeight * scale, 2 * scale), picture_width, scale, ""));
    const auto shown = read_back();
    CHECK(shown.width == width && shown.height == height && shown.black() == 0);
    if (shown.pixels.empty()) return;
    bool edges = true;
    for (int y = 0; y < shown.height; ++y) edges = edges && shown.at(0, y) == (kRed & 0xFFFFFFU) && shown.at(shown.width - 1, y) == (kBlue & 0xFFFFFFU);
    CHECK(edges);
}

void test_filled_menu(int width, int height) {
    const auto window = open(width, height);
    window->fill_window(true);
    const auto frame = std::make_unique<hal::FrameBuffer>();
    frame->pixels.fill(kGreen);
    CHECK(window->present(*frame, "") && window->present(*frame, ""));      // SDL draws the first one in the window's old size
    CHECK(read_back().black() == 0);
}

}  // namespace

int main() {
    test_original(320, 224, 1);
    test_original(1000, 700, 3);
    test_original(1920, 1080, 4);
    test_filled(1920, 1080, 1593, 4);       // full screen
    test_filled(1920, 1009, 1705, 4);       // the same window with its title bar
    test_filled(1920, 1080, 1280, 4);       // a picture that has to be stretched
    test_filled(640, 480, 960, 3);
    test_filled(700, 900, 960, 3);
    test_filled(2560, 1080, 1792, 4);
    test_filled_menu(1920, 1080);
    test_filled_menu(500, 700);
    if (failures == 0) std::cout << "window_tests: all passed\n";
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
