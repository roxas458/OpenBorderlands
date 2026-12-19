#pragma once
#include <filesystem>
#include <vector>
#include <cstdint>
#include <span>
namespace ob {
std::vector<std::uint8_t> read_payload(const std::filesystem::path&,std::uint64_t offset,std::uint64_t size);
std::vector<std::uint8_t> inflate_payload(std::span<const std::uint8_t>,std::size_t expected);
}
