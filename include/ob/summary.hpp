#pragma once
#include <filesystem>
#include <cstdint>
#include <string>
namespace ob {
struct PackageSummary {
    bool big_endian{};
    std::uint16_t version{}, licensee_version{};
    std::uint32_t header_size{}, flags{}, name_count{}, name_offset{}, export_count{}, export_offset{}, import_count{}, import_offset{};
    std::string folder;
};
PackageSummary read_summary(const std::filesystem::path&);
}
