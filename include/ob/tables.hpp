#pragma once
#include "ob/summary.hpp"
#include <vector>
namespace ob {
struct NameRef { std::uint32_t index{}, number{}; };
struct Import { NameRef class_package, class_name; std::int32_t outer{}; NameRef object_name; };
struct PackageTables { std::vector<std::string> names; std::vector<Import> imports; };
PackageTables read_tables(const std::filesystem::path&, const PackageSummary&);
std::string resolve_name(const PackageTables&, NameRef);
}
