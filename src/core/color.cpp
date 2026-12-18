#include "p45theme/core/color.hpp"
#include <algorithm>
#include <cmath>
namespace p45theme::core {
namespace {
std::uint8_t mix_channel(std::uint8_t a, std::uint8_t b, double t) {
  return static_cast<std::uint8_t>(std::lround(a + (b - a) * std::clamp(t, 0.0, 1.0)));
}
double linear(std::uint8_t v) {
  const double s = v / 255.0;
  return s <= 0.03928 ? s / 12.92 : std::pow((s + 0.055) / 1.055, 2.4);
}
}  // namespace
Color lerp(Color from, Color to, double t) {
  return {mix_channel(from.r, to.r, t), mix_channel(from.g, to.g, t),
          mix_channel(from.b, to.b, t), mix_channel(from.a, to.a, t)};
}
Color blend(Color base, Color overlay, double alpha) { return lerp(base, overlay, alpha); }
std::optional<Color> parse_hex(const std::string& text) {
  std::string s = text;
  if (!s.empty() && s.front() == '#') s.erase(s.begin());
  if (s.size() != 6 && s.size() != 8) return std::nullopt;
  try {
    std::size_t used = 0;
    const auto value = std::stoul(s, &used, 16);
    if (used != s.size()) return std::nullopt;
    if (s.size() == 6)
      return Color{static_cast<std::uint8_t>(value >> 16), static_cast<std::uint8_t>(value >> 8),
                   static_cast<std::uint8_t>(value), 255};
    return Color{static_cast<std::uint8_t>(value >> 24), static_cast<std::uint8_t>(value >> 16),
                 static_cast<std::uint8_t>(value >> 8), static_cast<std::uint8_t>(value)};
  } catch (...) { return std::nullopt; }
}
std::string to_hex(Color c) {
  const char* digits = "0123456789abcdef";
  std::string out = "#";
  for (std::uint8_t v : {c.r, c.g, c.b}) { out += digits[v >> 4]; out += digits[v & 15]; }
  return out;
}
double luminance(Color c) { return 0.2126 * linear(c.r) + 0.7152 * linear(c.g) + 0.0722 * linear(c.b); }
double contrast_ratio(Color a, Color b) {
  const double hi = std::max(luminance(a), luminance(b));
  const double lo = std::min(luminance(a), luminance(b));
  return (hi + 0.05) / (lo + 0.05);
}
}  // namespace p45theme::core
