#pragma once
#include <string>
#include <vector>
#include "p45theme/core/canvas.hpp"
#include "p45theme/theme/palette.hpp"
namespace p45theme::theme {
std::vector<std::string> icon_names();
core::Canvas render_icon(const std::string& name, const Palette& palette, int size = 512);
core::Canvas render_wallpaper(const Palette& palette, int width = 1920, int height = 1080);
core::Canvas render_preview(const Palette& palette, int width = 1280, int height = 720);
}  // namespace p45theme::theme
