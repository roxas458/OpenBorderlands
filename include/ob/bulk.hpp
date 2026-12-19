#pragma once
#include "ob/payload.hpp"
namespace ob {
struct BulkHeader {std::uint32_t flags, count, disk_size, offset;};
BulkHeader read_bulk_header(std::span<const std::uint8_t>,bool big);
std::vector<std::uint8_t> read_uncompressed_bulk(const std::filesystem::path&,BulkHeader);
}
