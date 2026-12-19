#include "ob/package.hpp"
#include <array>
#include <fstream>
namespace ob {
PackageStatus inspect_package(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return PackageStatus::unreadable;
    std::array<unsigned char, 4> bytes{};
    if (!input.read(reinterpret_cast<char*>(bytes.data()), bytes.size()))
        return input.bad() ? PackageStatus::unreadable : PackageStatus::truncated;
    constexpr std::array<unsigned char, 4> little{0xc1, 0x83, 0x2a, 0x9e};
    constexpr std::array<unsigned char, 4> big{0x9e, 0x2a, 0x83, 0xc1};
    return bytes == little || bytes == big ? PackageStatus::valid_signature : PackageStatus::invalid_signature;
}
}
