#pragma once

// Reads ZIP archives, so that the ROM set can be used as it is. Files that are stored or deflated, as every packer writes them;
// no encryption, and no archives of 4 GB or more. A damaged archive gives an error, never wrong data.

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace mslug2::runtime {

// Decompresses deflated data (RFC 1951) that must give exactly `size` bytes. Empty if it does not.
std::vector<std::uint8_t> inflate(std::span<const std::uint8_t> packed, std::size_t size);

class ZipFile {
public:
    struct Entry {
        std::string name;
        std::uint32_t crc = 0U, packed = 0U, size = 0U, at = 0U;
        std::uint16_t method = 0U, flags = 0U;
    };

    // False if `data` is not an archive.
    bool open(std::vector<std::uint8_t> data);
    [[nodiscard]] const std::vector<Entry>& entries() const { return entries_; }
    // A file's contents, or an empty vector if they are damaged or packed in another way.
    [[nodiscard]] std::vector<std::uint8_t> read(const Entry& entry) const;

private:
    std::vector<std::uint8_t> data_;
    std::vector<Entry> entries_;
};

}  // namespace mslug2::runtime
