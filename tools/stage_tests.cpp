#include "stage/support.h"
#include <fstream>
#include <string_view>

#define STAGE_GROUP(name) int stage_##name();
#include "stage/groups.inc"
#undef STAGE_GROUP

namespace {
struct Group { const char* name; int (*run)(); };
constexpr Group groups[] = {
#define STAGE_GROUP(name) {#name, stage_##name},
#include "stage/groups.inc"
#undef STAGE_GROUP
};
const char* active = "";
}

int stage_failure(const char* file, int line) {
    std::cerr << "recomp_stage." << active << " failed at " << file << ':' << line << '\n';
    std::ifstream source(file);
    std::string text, assertion;
    for (int n = 1; n <= line && std::getline(source, text); ++n) {
        if (text.find("if (") != std::string::npos || text.find("if(") != std::string::npos)
            assertion.clear();
        if (assertion.size() > 4096) assertion.clear();
        assertion += text + "\n";
    }
    std::cerr << assertion;
    return EXIT_FAILURE;
}

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "Usage: stage_tests [group]\n";
        return EXIT_FAILURE;
    }
    bool found = false;
    for (const auto& group : groups) {
        if (argc == 2 && std::string_view(argv[1]) != group.name) continue;
        found = true;
        active = group.name;
        const int code = group.run();
        if (code != EXIT_SUCCESS) return code;
    }
    if (!found) std::cerr << "Unknown stage group: " << argv[1] << '\n';
    return found ? EXIT_SUCCESS : EXIT_FAILURE;
}
