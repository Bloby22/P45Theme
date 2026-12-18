#include "p45theme/theme/builder.hpp"
#include <algorithm>
#include <sstream>
#include "p45theme/core/hash.hpp"
#include "p45theme/theme/icons.hpp"
#include "p45theme/theme/layout.hpp"
#include "p45theme/theme/manifest.hpp"
#include "p45theme/theme/palette.hpp"
#include "p45theme/util/text.hpp"
namespace p45theme::theme {
BuildResult build_theme(const std::filesystem::path& out_dir, const std::string& variant, bool force) {
  BuildResult result;
  std::error_code ec;
  if (std::filesystem::exists(out_dir) && !std::filesystem::is_empty(out_dir) && !force) {
    result.error = "output directory is not empty (use --force)";
    return result;
  }
  std::filesystem::create_directories(out_dir / "icons", ec);
  if (ec) { result.error = ec.message(); return result; }
  const Palette palette = palette_by_name(variant);
  const Layout layout = default_layout();
  auto add_text = [&](const std::string& relative, const std::string& text) {
    if (!util::write_text(out_dir / relative, text)) return false;
    result.files.push_back(relative); return true;
  };
  bool ok = true;
  ok &= add_text("theme.json", manifest_json(Manifest{}, palette, layout));
  ok &= add_text("palette.json", palette_json(palette));
  ok &= add_text("palette.css", palette_css(palette));
  ok &= add_text("layout.json", layout_json(layout));
  ok &= render_wallpaper(palette).write_bmp(out_dir / "wallpaper.bmp");
  result.files.emplace_back("wallpaper.bmp");
  ok &= render_preview(palette).write_bmp(out_dir / "preview.bmp");
  result.files.emplace_back("preview.bmp");
  for (const auto& name : icon_names()) {
    const std::string relative = "icons/" + name + ".bmp";
    ok &= render_icon(name, palette).write_bmp(out_dir / relative);
    result.files.push_back(relative);
  }
  ok &= add_text("README.txt",
      "P45Theme\n========\n\nOriginal PS5-inspired theme assets for a PS4-style home screen.\n"
      "This bundle is unsigned and is not a retail-installable signed PS4 theme.\n"
      "Use the wallpaper, preview and icons as original artwork, or feed theme.json\n"
      "to a homebrew theme loader that accepts unsigned assets.\n");
  if (!ok) { result.error = "failed to write one or more theme files"; return result; }
  std::sort(result.files.begin(), result.files.end());
  std::ostringstream sums;
  for (const auto& relative : result.files)
    sums << core::sha256_file_hex(out_dir / relative) << "  " << relative << "\n";
  if (!util::write_text(out_dir / "checksums.sha256", sums.str())) {
    result.error = "failed to write checksums.sha256"; return result;
  }
  result.files.emplace_back("checksums.sha256");
  result.ok = true;
  return result;
}
}  // namespace p45theme::theme
