#pragma once
#include <istream>
#include <string>
#include <cstdint>
namespace ob {
std::uint32_t read_u32(std::istream&, bool big);
std::string read_fstring(std::istream&, bool big);
}
