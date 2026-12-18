#include "p45theme/theme/icons.hpp"
#include <algorithm>
#include <cmath>
namespace p45theme::theme {
using core::Canvas;
using core::Color;
std::vector<std::string> icon_names() {
  return {"games", "media", "store", "library", "trophies", "settings", "profile", "network"};
}
namespace {
Color tile_color(const std::string& name, const Palette& p) {
  if (name == "games") return p.accent;
  if (name == "media") return {122, 62, 190, 255};
  if (name == "store") return {0, 150, 160, 255};
  if (name == "trophies") return {196, 138, 24, 255};
  if (name == "settings") return {82, 92, 112, 255};
  if (name == "profile") return {38, 140, 92, 255};
  if (name == "network") return {36, 104, 196, 255};
  return {58, 74, 110, 255};  // library
}
}  // namespace
Canvas render_icon(const std::string& name, const Palette& palette, int size) {
  Canvas canvas(size, size, palette.background_bottom);
  const Color tile = tile_color(name, palette);
  canvas.diagonal_gradient(core::lerp(tile, {255,255,255,255}, 0.22), core::lerp(tile, {0,0,0,255}, 0.28));
  canvas.waves({255,255,255,255}, size * 0.035, size * 0.55, size * 0.78, 0.10);
  const Color ink{255, 255, 255, 255};
  const int c = size / 2, u = std::max(4, size / 64);
  if (name == "games") {
    canvas.rounded_rect({c - 16*u, c - 8*u, 32*u, 17*u}, 8*u, ink);
    canvas.circle(c - 8*u, c, 2*u, tile); canvas.circle(c + 8*u, c - 3*u, 2*u, tile);
    canvas.circle(c + 12*u, c + 1*u, 2*u, tile);
    canvas.rect({c - 10*u, c - 2*u, 6*u, 2*u}, tile); canvas.rect({c - 8*u, c - 4*u, 2*u, 6*u}, tile);
  } else if (name == "media") {
    canvas.triangle(c - 8*u, c - 13*u, c - 8*u, c + 13*u, c + 15*u, c, ink);
  } else if (name == "store") {
    canvas.ring(c, c - 8*u, 8*u, 3*u, ink);
    canvas.rounded_rect({c - 13*u, c - 6*u, 26*u, 21*u}, 3*u, ink);
    canvas.circle(c - 6*u, c - 1*u, 2*u, tile); canvas.circle(c + 6*u, c - 1*u, 2*u, tile);
  } else if (name == "library") {
    for (int row = 0; row < 2; ++row) for (int col = 0; col < 2; ++col)
      canvas.rounded_rect({c - 15*u + col * 17*u, c - 15*u + row * 17*u, 13*u, 13*u}, 3*u, ink);
  } else if (name == "trophies") {
    canvas.rounded_rect({c - 11*u, c - 16*u, 22*u, 18*u}, 4*u, ink);
    canvas.ring(c - 14*u, c - 8*u, 6*u, 3*u, ink); canvas.ring(c + 14*u, c - 8*u, 6*u, 3*u, ink);
    canvas.rect({c - 2*u, c + 2*u, 4*u, 8*u}, ink); canvas.rect({c - 9*u, c + 10*u, 18*u, 4*u}, ink);
  } else if (name == "settings") {
    for (int i = 0; i < 8; ++i) {
      const double angle = i * 3.1415926535 / 4.0;
      canvas.line(c, c, c + int(std::cos(angle) * 17*u), c + int(std::sin(angle) * 17*u), 5*u, ink);
    }
    canvas.circle(c, c, 11*u, ink); canvas.circle(c, c, 5*u, tile);
  } else if (name == "profile") {
    canvas.circle(c, c - 8*u, 9*u, ink);
    canvas.circle(c, c + 17*u, 14*u, ink);
  } else {  // network
    for (int r : {6, 12, 18}) canvas.ring(c, c + 10*u, r*u, 3*u, ink);
    canvas.circle(c, c + 10*u, 3*u, ink);
  }
  return canvas;
}
Canvas render_wallpaper(const Palette& palette, int width, int height) {
  Canvas canvas(width, height);
  canvas.diagonal_gradient(palette.background_top, palette.background_bottom);
  canvas.waves(palette.accent, height * 0.045, width * 0.42, height * 0.66, 0.20);
  canvas.waves(palette.accent_secondary, height * 0.035, width * 0.30, height * 0.78, 0.16);
  canvas.waves({255,255,255,255}, height * 0.025, width * 0.52, height * 0.88, 0.07);
  canvas.ring(width * 82 / 100, height * 24 / 100, height * 17 / 100, std::max(3, height / 180), palette.accent_secondary);
  canvas.ring(width * 82 / 100, height * 24 / 100, height * 11 / 100, std::max(2, height / 260), palette.text_muted);
  return canvas;
}
Canvas render_preview(const Palette& palette, int width, int height) {
  Canvas canvas = render_wallpaper(palette, width, height);
  const int margin = width * 5 / 100;
  const int top = height * 7 / 100;
  canvas.circle(margin + 18, top + 18, 18, palette.accent);
  canvas.rounded_rect({margin + 52, top + 8, width * 16 / 100, 20}, 10, palette.text_muted);
  canvas.circle(width - margin - 18, top + 18, 18, palette.surface_focused);
  const auto names = icon_names();
  const int card = width * 13 / 100;
  const int gap = width * 2 / 100;
  const int y = height * 30 / 100;
  for (std::size_t i = 0; i < 5 && i < names.size(); ++i) {
    const int x = margin + static_cast<int>(i) * (card + gap);
    const int size = card;
    const int yy = y;
    Canvas icon = render_icon(names[i], palette, 256);
    for (int py = 0; py < size; ++py) for (int px = 0; px < size; ++px)
      canvas.set(x + px, yy + py, icon.get(px * 256 / size, py * 256 / size));
    if (i == 0) canvas.rounded_outline({x - 5, yy - 5, size + 10, size + 10}, 24, 4, palette.focus_ring);
    canvas.rounded_rect({x, yy + size + 18, card * 2 / 3, 14}, 7, palette.text_muted);
  }
  canvas.rounded_rect({margin, height - height * 12 / 100, width * 34 / 100, 18}, 9, palette.text_muted);
  canvas.circle(width - margin - 90, height - height * 11 / 100, 13, palette.accent);
  canvas.rounded_rect({width - margin - 66, height - height * 12 / 100, 66, 18}, 9, palette.text_muted);
  return canvas;
}
}  // namespace p45theme::theme
