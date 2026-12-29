#pragma once

// Keep argument evaluation and trail storage entirely out of non-Debug builds.
#if defined(MSLUG_DEV_DIAGNOSTICS)
#include <array>
#include <source_location>
#include <cstddef>

namespace mslug2::recomp::diagnostics {
struct Event {
    const char* category;
    const char* reason;
    std::source_location site;
    unsigned detail;
};
struct Trail {
    std::array<Event, 24> events{};
    std::size_t count{};
    std::size_t dropped{};
};
inline thread_local Trail trail;
using Site = std::source_location;
inline void reset() noexcept { trail.count = trail.dropped = 0; }
inline void note(const char* category, const char* reason,
                 std::source_location site = std::source_location::current(), unsigned detail = 0) noexcept {
    if (trail.count == trail.events.size()) { ++trail.dropped; return; }
    trail.events[trail.count++] = {category, reason, site, detail};
}
}
#define MSLUG_NOTE(kind, reason) ::mslug2::recomp::diagnostics::note(kind, reason)
#define MSLUG_DETAIL(kind, reason, value) ::mslug2::recomp::diagnostics::note(kind, reason, std::source_location::current(), value)
#define MSLUG_DETAIL_AT(kind, reason, value, site) ::mslug2::recomp::diagnostics::note(kind, reason, site, value)
#define MSLUG_RESET_TRAIL() ::mslug2::recomp::diagnostics::reset()
#else
namespace mslug2::recomp::diagnostics {
struct Site { static constexpr Site current() noexcept { return {}; } };   // where a note was made: Debug only
}
#define MSLUG_NOTE(kind, reason) ((void)0)
#define MSLUG_DETAIL(kind, reason, value) ((void)0)
#define MSLUG_DETAIL_AT(kind, reason, value, site) ((void)0)
#define MSLUG_RESET_TRAIL() ((void)0)
#endif
