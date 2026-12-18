#include <iostream>
#include <string>
#include <vector>
#include "p45theme/theme/builder.hpp"
#include "p45theme/theme/icons.hpp"
#include "p45theme/theme/layout.hpp"
#include "p45theme/theme/palette.hpp"
#include "p45theme/theme/validate.hpp"
#include "p45theme/version.hpp"
namespace {
void usage() {
  std::cout
      << "P45Theme " << p45theme::kVersion << " - PS5-inspired theme assets for PS4\n\n"
      << "Usage:\n"
      << "  p45theme build <out-dir> [--variant dark|light] [--force]\n"
      << "  p45theme validate <theme-dir>\n"
      << "  p45theme preview <out.bmp> [--variant dark|light]\n"
      << "  p45theme wallpaper <out.bmp> [--variant dark|light]\n"
      << "  p45theme palette [--variant dark|light] [--css]\n"
      << "  p45theme layout\n"
      << "  p45theme icons\n"
      << "  p45theme version\n";
}
std::string option(const std::vector<std::string>& args, const std::string& name,
                   const std::string& fallback) {
  for (std::size_t i = 0; i + 1 < args.size(); ++i) if (args[i] == name) return args[i + 1];
  return fallback;
}
bool flag(const std::vector<std::string>& args, const std::string& name) {
  for (const auto& arg : args) if (arg == name) return true;
  return false;
}
}  // namespace
int main(int argc, char** argv) {
  using namespace p45theme;
  std::vector<std::string> args(argv + 1, argv + argc);
  if (args.empty() || args[0] == "--help" || args[0] == "-h" || args[0] == "help") { usage(); return 0; }
  const std::string variant = option(args, "--variant", "dark");
  if (variant != "dark" && variant != "light") { std::cerr << "variant must be dark or light\n"; return 2; }
  if (args[0] == "version" || args[0] == "--version") { std::cout << kName << ' ' << kVersion << "\n"; return 0; }
  if (args[0] == "palette") {
    const auto palette = theme::palette_by_name(variant);
    std::cout << (flag(args, "--css") ? theme::palette_css(palette) : theme::palette_json(palette));
    return 0;
  }
  if (args[0] == "layout") { std::cout << theme::layout_json(theme::default_layout()); return 0; }
  if (args[0] == "icons") { for (const auto& name : theme::icon_names()) std::cout << name << "\n"; return 0; }
  if (args[0] == "build") {
    if (args.size() < 2) { usage(); return 2; }
    const auto result = theme::build_theme(args[1], variant, flag(args, "--force"));
    if (!result.ok) { std::cerr << "build failed: " << result.error << "\n"; return 1; }
    std::cout << "Built " << variant << " P45Theme in " << args[1] << " (" << result.files.size() << " files)\n";
    for (const auto& file : result.files) std::cout << "  " << file << "\n";
    return 0;
  }
  if (args[0] == "validate") {
    if (args.size() < 2) { usage(); return 2; }
    const auto result = theme::validate_theme(args[1]);
    if (!result.ok) {
      for (const auto& problem : result.problems) std::cerr << "invalid: " << problem << "\n";
      return 1;
    }
    std::cout << "ok: valid P45Theme bundle (" << result.checked.size() << " files checked)\n";
    return 0;
  }
  if (args[0] == "preview" || args[0] == "wallpaper") {
    if (args.size() < 2) { usage(); return 2; }
    const auto palette = theme::palette_by_name(variant);
    const bool ok = args[0] == "preview" ? theme::render_preview(palette).write_bmp(args[1])
                                         : theme::render_wallpaper(palette).write_bmp(args[1]);
    if (!ok) { std::cerr << "failed to write " << args[1] << "\n"; return 1; }
    std::cout << "Wrote " << args[1] << "\n";
    return 0;
  }
  std::cerr << "unknown command: " << args[0] << "\n";
  usage();
  return 2;
}
