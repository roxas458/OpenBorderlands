#pragma once
#include <filesystem>
namespace ob {
enum class PackageStatus { valid_signature, invalid_signature, truncated, unreadable };
PackageStatus inspect_package(const std::filesystem::path& path);
}
