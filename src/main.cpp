#include "ob/package.hpp"
#include <iostream>
int main(int argc, char** argv) {
    std::cout << "OpenBorderlands 0.1.0\n";
    if (argc != 2) {
        std::cout << "Usage: OpenBorderlands <package-file>\n";
        return argc == 1 ? 0 : 2;
    }
    switch (ob::inspect_package(argv[1])) {
        case ob::PackageStatus::valid_signature: std::cout << "Unreal package signature detected (not validated).\n"; return 0;
        case ob::PackageStatus::invalid_signature: std::cerr << "Unknown signature\n"; break;
        case ob::PackageStatus::truncated: std::cerr << "Truncated file\n"; break;
        case ob::PackageStatus::unreadable: std::cerr << "Cannot read file\n"; break;
    }
    return 1;
}
