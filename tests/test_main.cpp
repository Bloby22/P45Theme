#include <cassert>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>
#include "p45theme/core/canvas.hpp"
#include "p45theme/core/color.hpp"
#include "p45theme/core/hash.hpp"
#include "p45theme/theme/builder.hpp"
#include "p45theme/theme/icons.hpp"
#include "p45theme/theme/layout.hpp"
#include "p45theme/theme/manifest.hpp"
#include "p45theme/theme/palette.hpp"
#include "p45theme/theme/validate.hpp"
#include "p45theme/p45theme.h"
#include "p45theme/util/text.hpp"
namespace {
int checks = 0;
void check(bool condition, const char* name) {
  ++checks;
  if (!condition) { std::cerr << "FAIL: " << name << "\n"; std::exit(1); }
}
}  // namespace
int main() {
  using namespace p45theme;
  check(core::parse_hex("#0070d1").has_value(), "parse hex");
  check(core::to_hex({0, 112, 209, 255}) == "#0070d1", "format hex");
  check(!core::parse_hex("nope").has_value(), "reject bad hex");
  check(core::lerp({0,0,0,255}, {255,255,255,255}, 0.5).r == 128, "lerp midpoint");
  check(core::contrast_ratio({255,255,255,255}, {0,0,0,255}) > 20.0, "contrast");
  check(core::sha256_hex("abc") ==
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", "sha256 abc");
  check(core::crc32("123456789") == 0xcbf43926U, "crc32 vector");
  check(core::fnv1a64("") == 1469598103934665603ULL, "fnv empty");
  const auto dark = theme::dark_palette();
  const auto light = theme::light_palette();
  check(dark.name == "dark" && light.name == "light", "palette names");
  check(util::contains(theme::palette_json(dark), "background_top"), "palette json");
  check(util::contains(theme::palette_css(dark), "--p45-accent"), "palette css");
  const auto layout = theme::default_layout();
  const auto cards = theme::card_rects(layout, 5);
  check(cards.size() == 5, "card count");
  check(cards.back().x + cards.back().width <= layout.screen_width, "cards fit screen");
  check(util::contains(theme::layout_json(layout), "1920"), "layout json");
  check(theme::icon_names().size() == 8, "icon count");
  for (const auto& name : theme::icon_names()) {
    const auto icon = theme::render_icon(name, dark, 128);
    check(icon.width() == 128 && icon.height() == 128, "icon size");
  }
  const auto wallpaper = theme::render_wallpaper(dark, 320, 180);
  check(wallpaper.width() == 320, "wallpaper size");
  const auto preview = theme::render_preview(dark, 640, 360);
  check(preview.height() == 360, "preview size");
  check(util::contains(theme::manifest_json({}, dark, layout), "\"signed\": false"), "manifest unsigned");
  check(util::json_escape("a\"b") == "a\\\"b", "json escape");
  const auto dir = std::filesystem::temp_directory_path() / "p45theme-test-bundle";
  std::filesystem::remove_all(dir);
  const auto built = theme::build_theme(dir, "dark", true);
  check(built.ok, "build bundle");
  check(built.files.size() == 16, "bundle file count");
  const auto valid = theme::validate_theme(dir);
  if (!valid.ok) for (const auto& p : valid.problems) std::cerr << p << "\n";
  check(valid.ok, "validate bundle");
  check(!theme::build_theme(dir, "dark", false).ok, "refuse overwrite");
  int width = 0, height = 0;
  check(core::read_bmp_size(dir / "wallpaper.bmp", width, height) && width == 1920 && height == 1080,
        "wallpaper bmp size");
  check(std::string(p45theme_version()) == "0.1.0", "C API version");
  char css_buffer[512];
  check(p45theme_palette_css("dark", css_buffer, sizeof(css_buffer)) > 0, "C API palette");
  check(util::contains(css_buffer, "--p45-accent"), "C API palette content");
  check(p45theme_build(dir.string().c_str(), "light", 1) == 0, "C API build");
  check(p45theme_validate(dir.string().c_str()) == 0, "C API validate");
  std::filesystem::remove_all(dir);
  std::cout << "all " << checks << " checks passed\n";
  return 0;
}
