#pragma once
#include <filesystem>
#include <vector>
namespace ob {
std::vector<std::filesystem::path> index_packages(const std::filesystem::path& root);
}
