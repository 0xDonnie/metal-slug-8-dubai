#pragma once
#include <cstdint>
#include <map>
#include <string>
struct AttackLog {
    struct Row { unsigned begun = 0, frames = 0, shots = 0, hits = 0, kills = 0; };
    std::map<std::string, Row> rows;
    std::map<std::uint32_t, std::string> owner;      // shot -> attack
    std::map<std::uint32_t, std::pair<std::string, std::uint64_t>> last;   // player -> attack that hit it, when
    std::uint64_t now = 0;
};
extern AttackLog attack_log;
