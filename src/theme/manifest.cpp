#include "p45theme/theme/manifest.hpp"
#include <sstream>
#include "p45theme/theme/icons.hpp"
#include "p45theme/util/text.hpp"
namespace p45theme::theme {
std::string manifest_json(const Manifest& m, const Palette& palette, const Layout& layout) {
  std::ostringstream out;
  out << "{\n"
      << "  \"schema\": 1,\n"
      << "  \"id\": \"" << util::json_escape(m.id) << "\",\n"
      << "  \"name\": \"" << util::json_escape(m.name) << "\",\n"
      << "  \"version\": \"" << util::json_escape(m.version) << "\",\n"
      << "  \"author\": \"" << util::json_escape(m.author) << "\",\n"
      << "  \"target\": \"" << util::json_escape(m.target) << "\",\n"
      << "  \"style\": \"" << util::json_escape(m.style) << "\",\n"
      << "  \"variant\": \"" << palette.name << "\",\n"
      << "  \"screen\": {\"width\": " << layout.screen_width << ", \"height\": " << layout.screen_height << "},\n"
      << "  \"wallpaper\": \"wallpaper.bmp\",\n"
      << "  \"preview\": \"preview.bmp\",\n"
      << "  \"palette\": \"palette.json\",\n"
      << "  \"layout\": \"layout.json\",\n"
      << "  \"icons\": [";
  const auto names = icon_names();
  for (std::size_t i = 0; i < names.size(); ++i)
    out << (i ? ", " : "") << "\"icons/" << names[i] << ".bmp\"";
  out << "],\n"
      << "  \"signed\": false,\n"
      << "  \"note\": \"Original unsigned theme assets. Not a retail-installable signed PS4 theme.\"\n"
      << "}\n";
  return out.str();
}
}  // namespace p45theme::theme
