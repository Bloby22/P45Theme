#pragma once
#include <string>
#include <vector>
#include "p45theme/core/color.hpp"
namespace p45theme::theme {
struct Palette {
  std::string name;
  core::Color background_top, background_bottom, surface, surface_focused;
  core::Color text, text_muted, accent, accent_secondary, focus_ring;
};
Palette dark_palette();
Palette light_palette();
Palette palette_by_name(const std::string& name);
std::vector<std::pair<std::string, core::Color>> palette_entries(const Palette& palette);
std::string palette_json(const Palette& palette);
std::string palette_css(const Palette& palette);
}  // namespace p45theme::theme
