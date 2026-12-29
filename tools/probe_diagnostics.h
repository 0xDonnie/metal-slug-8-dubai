#pragma once
#include "mslug2/recomp/diagnostics.h"
#if defined(MSLUG_DEV_DIAGNOSTICS)
#include <iostream>
#include <iomanip>
#include <string_view>

namespace probe {
void reset_allocations() noexcept;
void print_allocations();
inline void string(std::string_view input) {
    std::cerr << '"';
    for (const unsigned char c : input) {
        if (c == '"' || c == '\\') std::cerr << '\\';
        if (c >= 32) std::cerr << c;
        else std::cerr << "\\u00" << "0123456789abcdef"[c >> 4] << "0123456789abcdef"[c & 15];
    }
    std::cerr << '"';
}

inline void report(int argc, char** argv, const mslug2::runtime::SessionStop& stop, std::size_t period) {
    const auto& trail = mslug2::recomp::diagnostics::trail;
    std::cerr << "DIAGNOSTIC {\"revision\":";
    string(MSLUG_REVISION);
    std::cerr << ",\"period\":" << period << ",\"handler\":" << stop.handler
              << ",\"actor\":" << stop.actor << ",\"stage\":" << static_cast<int>(stop.stage)
              << ",\"actor_stop\":" << static_cast<int>(stop.actor_stop) << ",\"summary\":";
    string(mslug2::runtime::describe(stop));
    std::cerr << ",\"reproduce\":[";
    for (int i = 0; i < argc; ++i) { if (i) std::cerr << ','; string(argv[i]); }
    std::cerr << "],\"dropped\":" << trail.dropped << ",\"causes\":[";
    for (std::size_t i = 0; i < trail.count; ++i) {
        const auto& e = trail.events[i];
        if (i) std::cerr << ',';
        std::cerr << "{\"class\":"; string(e.category);
        std::cerr << ",\"reason\":"; string(e.reason);
        std::cerr << ",\"file\":"; string(e.site.file_name());
        std::cerr << ",\"line\":" << e.site.line() << ",\"detail\":" << e.detail << ",\"function\":";
        string(e.site.function_name());
        std::cerr << '}';
    }
    std::cerr << "]}\n";
}
}
#endif
