#pragma once

// How long the original's 68000 was busy with a logic frame. The game waits for the second VBlank after a frame began, or
// for the first one after its work was done: fades, crowded scenes and stage set-ups need three periods or more, and
// everything that counts logic frames (music cues, timers, motion) slows down with them.
//
// The translated code counts most of the cycles itself, exactly and along the way it takes (recomp::CartridgeRam::cycles):
// the palette update, the sort and output of the sprites, the VBlank interrupt, and the routines that the actors share, which
// are movement through the terrain, animation, sprite lists, hit tests, map drawing, palettes and objects. The rest is
// measured, not derived from the ROM: tools/measure_frame_cost.py records in MAME what each actor state takes besides
// those, and compares this model with the recorded frames (docs/runtime-plan.md, "Original pacing").

#include "mslug2/recomp/cartridge.h"
#include "mslug2/recomp/frame_runner.h"

#include <cstdint>
#include <vector>

namespace mslug2::runtime {

enum class Pacing {
    fixed,      // every logic frame takes two display periods
    original    // as many as the 68000 needed
};

class OriginalPacing final : public recomp::NativeActorObserver {
public:
    static constexpr std::int32_t kCyclesPerPeriod = 264 * 768;     // 12 MHz 68000, 6 MHz pixels

    // Cost of one frame of an actor whose handler long is `handler`: the cycles that its translation has `counted`, and the
    // average of the others for a frame that stays in that state or leaves it. A few states cost noticeably more for each of
    // the `sprites` that they add to the frame's list.
    static std::int32_t actor_cycles(std::uint32_t handler, bool leaves, std::int32_t sprites, std::int32_t counted);
    static std::int32_t timer_cycles(std::uint32_t callback);
    static constexpr std::int32_t kVblankCycles = 4480;             // the VBlank interrupt's own code and the system ROM's part of it
    static constexpr std::int32_t kRootCycles = 1508;               // the frame root and the scheduler's loop

    // Reference tooling only: what every actor frame drew, and the cycles that the translation counted by itself.
    struct ActorFrame {
        std::uint32_t handler, counted, sprites;
        bool leaves;
    };
    struct Trace {
        std::vector<ActorFrame> actors;
        std::vector<std::uint32_t> vblanks;
        std::uint32_t staging = 0U;
    };
    void trace(Trace* trace) { trace_ = trace; }

    void reset() { work_left_ = 0; holding_ = late_ = render_left_ = false; }
    // True while the original would still be working on the frame that has been computed.
    bool holding() const { return holding_; }
    // Reference tooling only: the next frame is shown at the VBlank after this many, whatever its model says, and its
    // palettes one VBlank earlier when `palettes_first`.
    void prescribe(int vblanks, bool palettes_first) { prescribed_next_ = vblanks; palettes_first_next_ = palettes_first; }
    // The frame that has just started; `next` still sees every actor. `in_last_period`: it began with what was left of the
    // period before the coming VBlank.
    void begin_frame(recomp::NativeActorObserver* next, bool in_last_period = false);
    void before_actor_frame(const recomp::CartridgeRam& ram, std::uint32_t actor_a6) override;
    // The frame's actors have run, its render is still to come. A frame that joins on to the last one is computed in two
    // parts, as the VBlank interrupt that shows the last frame changes what the render does.
    void end_actors(const recomp::CartridgeRam& ram);
    // The last frame's sprite list has not been shown yet. Only a frame that joins on, or the one before it, finds that.
    static bool last_list_waits(const recomp::CartridgeRam& ram);
    // Such a frame's render is still to come.
    bool render_left() const { return render_left_; }
    // True once the original would have got to that render.
    bool render_due() const;
    // The frame has been computed. Until the original would have been done, the VBlank interrupt must not see its
    // palettes and sprites: their ready flags in work RAM are held back.
    void end_frame(recomp::CartridgeRam& ram, const recomp::NativeFrameResult& frame);
    void release(recomp::CartridgeRam& ram);
    // The cartridge loses control. If it was still working on the frame, that frame's sprite list was not staged.
    void abandon(recomp::CartridgeRam& ram);

    // Around the period's VBlank interrupt.
    void before_vblank(const recomp::CartridgeRam& ram);
    void after_vblank(const recomp::CartridgeRam& ram);
    void timer_interrupt(const recomp::CartridgeRam& ram);
    void end_period();
    // After end_period and a render: lets the VBlank interrupt see what the original would have finished.
    void settle(recomp::CartridgeRam& ram);
    // Asked after the VBlank interrupt that ended the root's wait: true when showing the frame took it so long that the
    // next VBlank came before the root read the buttons (P1 0x07F9C4 copies up to 380 sprites). The frame then starts, once,
    // a period later.
    bool starts_late();
    bool late() const { return late_; }

private:
    void close_actor(const recomp::CartridgeRam& ram);
    void release_palettes(recomp::CartridgeRam& ram);

    recomp::NativeActorObserver* next_ = nullptr;
    std::int32_t work_left_ = 0;        // cycles until the frame's wait, at the start of the period
    std::int32_t staging_ = 0;          // the part of it that follows the palette update
    std::int32_t interrupts_ = 0;       // cycles the period's interrupts take
    std::int32_t spare_ = 0;            // cycles that the last period had left when the frame was done
    std::uint32_t actor_ = 0U, handler_ = 0U;   // the actor whose frame runs, and its state
    std::uint32_t list_ = 0U, sprites_ = 0U;    // work RAM offset of the list it draws into, and its sprites before that
    std::uint32_t cycles_ = 0U;         // CartridgeRam::cycles before that, or before the interrupt
    Trace* trace_ = nullptr;
    std::uint32_t sprite_flag_ = 0U;    // work RAM offset of the staged list's ready flag
    std::uint8_t held_palettes_ = 0U, held_sprites_ = 0U;
    bool holding_ = false, late_ = false;
    bool swapped_ = false;              // the frame's staging has swapped the sprite lists
    bool render_left_ = false;          // only its actors have run
    int prescribed_ = -1, prescribed_next_ = -1;    // -1: the model decides
    bool prescribing_ = false;
    bool palettes_first_ = false, palettes_first_next_ = false;
};

}  // namespace mslug2::runtime
