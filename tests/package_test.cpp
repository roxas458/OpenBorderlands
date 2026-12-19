#include "ob/package.hpp"
#include <fstream>
#include <array>
int main() {
    const std::filesystem::path path = "ob_package_test.bin";
    auto check = [&](const char* data, std::streamsize size, ob::PackageStatus expected) {
        { std::ofstream out(path, std::ios::binary); out.write(data, size); }
        return ob::inspect_package(path) == expected;
    };
    bool ok = check("\xc1\x83\x2a\x9e", 4, ob::PackageStatus::valid_signature)
        && check("\x9e\x2a\x83\xc1", 4, ob::PackageStatus::valid_signature)
        && check("abcd", 4, ob::PackageStatus::invalid_signature)
        && check("a", 1, ob::PackageStatus::truncated);
    std::filesystem::remove(path);
    return ok && ob::inspect_package(path) == ob::PackageStatus::unreadable ? 0 : 1;
}
