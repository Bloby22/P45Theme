#pragma once
#include <filesystem>
#include <string>
namespace p45theme::util {
std::string json_escape(const std::string& text);
bool write_text(const std::filesystem::path& path, const std::string& text);
std::string read_text(const std::filesystem::path& path);
bool contains(const std::string& haystack, const std::string& needle);
}  // namespace p45theme::util
