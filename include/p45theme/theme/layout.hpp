#pragma once
#include <string>
#include <vector>
#include "p45theme/core/canvas.hpp"
namespace p45theme::theme {
struct Layout {
  int screen_width = 1920, screen_height = 1080;
  int margin = 96, top_bar_height = 88;
  int card_width = 300, card_height = 300, card_gap = 28, card_radius = 36;
  int card_row_y = 300;
};
Layout default_layout();
std::vector<core::Rect> card_rects(const Layout& layout, int count);
core::Rect focused_card_rect(const Layout& layout);
std::string layout_json(const Layout& layout);
}  // namespace p45theme::theme
