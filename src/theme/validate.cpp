#include "p45theme/theme/validate.hpp"
#include <sstream>
#include "p45theme/core/canvas.hpp"
#include "p45theme/core/hash.hpp"
#include "p45theme/theme/icons.hpp"
#include "p45theme/util/text.hpp"
namespace p45theme::theme {
Validation validate_theme(const std::filesystem::path& dir) {
  Validation result;
  auto require_file = [&](const std::string& relative) {
    result.checked.push_back(relative);
    if (!std::filesystem::is_regular_file(dir / relative))
      result.problems.push_back("missing " + relative);
  };
  for (const char* file : {"theme.json", "palette.json", "palette.css", "layout.json",
                           "wallpaper.bmp", "preview.bmp", "README.txt", "checksums.sha256"})
    require_file(file);
  for (const auto& name : icon_names()) require_file("icons/" + name + ".bmp");
  const std::string manifest = util::read_text(dir / "theme.json");
  for (const char* field : {"\"id\"", "\"name\"", "\"version\"", "\"target\"", "\"wallpaper\"", "\"icons\""})
    if (!util::contains(manifest, field)) result.problems.push_back(std::string("theme.json missing ") + field);
  int width = 0, height = 0;
  if (core::read_bmp_size(dir / "wallpaper.bmp", width, height) && (width != 1920 || height != 1080))
    result.problems.push_back("wallpaper.bmp must be 1920x1080");
  if (core::read_bmp_size(dir / "preview.bmp", width, height) && (width != 1280 || height != 720))
    result.problems.push_back("preview.bmp must be 1280x720");
  for (const auto& name : icon_names())
    if (core::read_bmp_size(dir / "icons" / (name + ".bmp"), width, height) && (width != 512 || height != 512))
      result.problems.push_back("icons/" + name + ".bmp must be 512x512");
  std::istringstream sums(util::read_text(dir / "checksums.sha256"));
  std::string expected, relative;
  while (sums >> expected >> relative) {
    if (core::sha256_file_hex(dir / relative) != expected)
      result.problems.push_back("checksum mismatch for " + relative);
  }
  result.ok = result.problems.empty();
  return result;
}
}  // namespace p45theme::theme
