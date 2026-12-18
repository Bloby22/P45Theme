#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace p45theme::theme {
struct Validation { bool ok = false; std::vector<std::string> problems; std::vector<std::string> checked; };
Validation validate_theme(const std::filesystem::path& dir);
}  // namespace p45theme::theme
