#pragma once

// Mods: folders with a file mod.txt, which change the loaded ROM data before the game starts, bring pictures and sounds, and
// add rules (mod_rules.h). docs/modding.md describes the format. Without a mod nothing here runs and the game is the original.

#include "mslug2/hal/storage.h"
#include "mslug2/runtime/file_storage.h"
#include "mslug2/runtime/mod_rules.h"

#include <cstdint>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace mslug2::runtime {

struct ModInfo {
    std::string id{};           // the folder's name: letters, digits, - and _
    std::string name{}, author{}, version{}, about{};
};

// Every folder of `directory` with a mod.txt, by name.
std::vector<ModInfo> find_mods(const std::filesystem::path& directory);
bool is_mod_id(std::string_view id);
// "a,b" or "a+b" as separate names.
std::vector<std::string> split_mod_list(std::string_view list);

// What the chosen mods bring along; has to stay as long as the game runs with them.
struct ModSet {
    std::vector<ModInfo> active{};
    ModRules rules{};
    std::vector<hal::ReplacementSound> sounds{};
    std::vector<std::vector<std::int16_t>> recordings{};    // what `sounds` shows
    std::string rules_text{};               // the lines of all rules, to compare them with another machine's
    std::vector<std::string> messages{};    // mistakes first, each with its file and line, then what may surprise

    [[nodiscard]] std::string names() const;    // "red+hard" for reports and input scripts; empty without mods
};

// Applies the mods one after the other to freshly loaded ROM data. A mod with a mistake is left out as a whole; then the result
// is false and `messages` says why.
bool load_mods(const FileStorage::Data& data, const std::filesystem::path& directory, std::span<const std::string> ids, ModSet& out);

// Whether the original keeps 68000 code there, which the native game does not read. Addresses as in mod.txt.
bool is_program_code(std::uint32_t address);

}  // namespace mslug2::runtime
