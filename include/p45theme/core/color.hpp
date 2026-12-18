#pragma once
#include <cstdint>
#include <optional>
#include <string>
namespace p45theme::core {
struct Color {
  std::uint8_t r = 0, g = 0, b = 0, a = 255;
  bool operator==(const Color&) const = default;
};
Color lerp(Color from, Color to, double t);
Color blend(Color base, Color overlay, double alpha);
std::optional<Color> parse_hex(const std::string& text);
std::string to_hex(Color color);
double luminance(Color color);
double contrast_ratio(Color first, Color second);
}  // namespace p45theme::core
