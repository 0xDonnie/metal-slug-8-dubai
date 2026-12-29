#pragma once

// What the operator of an arcade machine chooses for this game in the system ROM's menu ("SETTING UP THE SLOTS"). The machine
// keeps 16 bytes per game in its backup RAM (0xD00220) and copies them to 0x10FD84..0x10FD93 before every call of USER. Their
// defaults, names and choices are the cartridge's own (P1 0x000FF6 for Europe). What is not set here keeps the default.

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace mslug2::runtime {

class OperatorSettings {
public:
    static constexpr std::size_t kBytes = 16U;      // 0x10FD84..0x10FD93

    //   name          values                                  the cartridge's name, default
    //   lives         1 to 99                                 HERO, 3
    //   continues     off, on                                 CONTINUE, on
    //   difficulty    1 to 8                                  DIFFICULTY, 4
    //   play-time     60, 70, 80, 90                          PLAY TIME, 60
    //   demo-sound    off, on                                 DEMO SOUND, on
    //   how-to-play   off, on                                 PLAY MANUAL, on
    //   blood         off, on                                 BLOOD, off
    //   show          none, level, credits, both              CREDIT/LEVEL in the corners, credits
    //   language      japanese, english, portuguese, spanish  LANGUAGE, english
    // False, and nothing changes, for another name or value.
    bool set(std::string_view name, std::string_view value);
    // The same for a list "name=value,name=value".
    bool set_all(std::string_view list);
    static bool knows(std::string_view name);
    static bool is_switch(std::string_view name);   // off or on

    void apply(std::span<std::uint8_t, kBytes> block) const;
    // Every setting that was made as an entry "0:name=value" of an input script (display_probe), separated by commas.
    std::string script_entries() const;
    // Takes such an entry; false if it is none.
    bool parse_script_entry(std::string_view entry);

    // For another machine: which bytes were set, then the bytes.
    static constexpr std::size_t kWritten = kBytes + 2U;
    [[nodiscard]] std::array<std::uint8_t, kWritten> write() const;
    static OperatorSettings read(const std::array<std::uint8_t, kWritten>& written);

private:
    std::array<std::optional<std::uint8_t>, kBytes> bytes_{};
};

}  // namespace mslug2::runtime
