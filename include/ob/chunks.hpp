#pragma once
#include "ob/payload.hpp"
namespace ob {
struct Chunk { std::uint64_t logical_offset, logical_size, physical_offset, physical_size; };
std::vector<std::uint8_t> read_chunked(const std::filesystem::path&,std::span<const Chunk>,std::uint64_t offset,std::size_t size);
}
