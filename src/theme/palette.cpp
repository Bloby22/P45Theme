#include "p45theme/theme/palette.hpp"
#include <sstream>
namespace p45theme::theme {
using core::Color;
Palette dark_palette() {
  return {"dark", {13,17,28,255}, {4,6,12,255}, {28,34,52,255}, {245,247,252,255},
          {245,247,252,255}, {166,176,196,255}, {0,112,209,255}, {84,169,255,255}, {255,255,255,255}};
}
Palette light_palette() {
  return {"light", {238,242,248,255}, {205,216,235,255}, {255,255,255,255}, {16,22,36,255},
          {16,22,36,255}, {92,104,128,255}, {0,94,184,255}, {0,150,214,255}, {0,94,184,255}};
}
Palette palette_by_name(const std::string& name) { return name == "light" ? light_palette() : dark_palette(); }
std::vector<std::pair<std::string, Color>> palette_entries(const Palette& p) {
  return {{"background_top",p.background_top},{"background_bottom",p.background_bottom},
          {"surface",p.surface},{"surface_focused",p.surface_focused},{"text",p.text},
          {"text_muted",p.text_muted},{"accent",p.accent},{"accent_secondary",p.accent_secondary},
          {"focus_ring",p.focus_ring}};
}
std::string palette_json(const Palette& p) {
  std::ostringstream out;
  out << "{\n  \"name\": \"" << p.name << "\",\n  \"colors\": {\n";
  const auto entries = palette_entries(p);
  for (std::size_t i = 0; i < entries.size(); ++i)
    out << "    \"" << entries[i].first << "\": \"" << core::to_hex(entries[i].second) << "\""
        << (i + 1 < entries.size() ? "," : "") << "\n";
  out << "  }\n}\n";
  return out.str();
}
std::string palette_css(const Palette& p) {
  std::ostringstream out;
  out << ":root {\n";
  for (const auto& [name, color] : palette_entries(p)) {
    std::string css_name = name;
    for (char& c : css_name) if (c == '_') c = '-';
    out << "  --p45-" << css_name << ": " << core::to_hex(color) << ";\n";
  }
  out << "}\n";
  return out.str();
}
}  // namespace p45theme::theme
