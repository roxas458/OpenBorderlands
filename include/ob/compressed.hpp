#pragma once
#include "ob/payload.hpp"
namespace ob {
std::vector<std::uint8_t> decode_ue3_zlib(std::span<const std::uint8_t> bytes,bool big_endian);
}
