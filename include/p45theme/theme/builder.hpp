#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace p45theme::theme {
struct BuildResult { bool ok = false; std::vector<std::string> files; std::string error; };
BuildResult build_theme(const std::filesystem::path& out_dir, const std::string& variant, bool force);
}  // namespace p45theme::theme
