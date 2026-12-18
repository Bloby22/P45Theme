#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
namespace p45theme::core {
std::uint64_t fnv1a64(const std::string& data);
std::uint32_t crc32(const std::string& data);
std::string sha256_hex(const std::string& data);
std::string sha256_file_hex(const std::filesystem::path& path);
}  // namespace p45theme::core
