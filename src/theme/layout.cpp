#include "p45theme/theme/layout.hpp"
#include <sstream>
namespace p45theme::theme {
Layout default_layout() { return {}; }
std::vector<core::Rect> card_rects(const Layout& layout, int count) {
  std::vector<core::Rect> rects;
  for (int i = 0; i < count; ++i)
    rects.push_back({layout.margin + i * (layout.card_width + layout.card_gap), layout.card_row_y,
                     layout.card_width, layout.card_height});
  return rects;
}
core::Rect focused_card_rect(const Layout& layout) {
  return {layout.margin - 14, layout.card_row_y - 14, layout.card_width + 28, layout.card_height + 28};
}
std::string layout_json(const Layout& l) {
  std::ostringstream out;
  out << "{\n"
      << "  \"screen\": {\"width\": " << l.screen_width << ", \"height\": " << l.screen_height << "},\n"
      << "  \"margin\": " << l.margin << ",\n"
      << "  \"top_bar_height\": " << l.top_bar_height << ",\n"
      << "  \"card\": {\"width\": " << l.card_width << ", \"height\": " << l.card_height
      << ", \"gap\": " << l.card_gap << ", \"radius\": " << l.card_radius
      << ", \"row_y\": " << l.card_row_y << "}\n}\n";
  return out.str();
}
}  // namespace p45theme::theme
