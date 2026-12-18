#include "p45theme/p45theme.h"
#include <algorithm>
#include <cstring>
#include <string>
#include "p45theme/theme/builder.hpp"
#include "p45theme/theme/palette.hpp"
#include "p45theme/theme/validate.hpp"
#include "p45theme/version.hpp"
extern "C" {
const char* p45theme_version(void) { return p45theme::kVersion; }
int p45theme_palette_css(const char* variant, char* buffer, int buffer_size) {
  const std::string css =
      p45theme::theme::palette_css(p45theme::theme::palette_by_name(variant ? variant : "dark"));
  if (buffer && buffer_size > 0) {
    const std::size_t count =
        std::min(css.size(), static_cast<std::size_t>(buffer_size - 1));
    std::memcpy(buffer, css.data(), count);
    buffer[count] = '\0';
  }
  return static_cast<int>(css.size());
}
int p45theme_build(const char* out_dir, const char* variant, int force) {
  if (!out_dir) return 1;
  const auto result =
      p45theme::theme::build_theme(out_dir, variant ? variant : "dark", force != 0);
  return result.ok ? 0 : 1;
}
int p45theme_validate(const char* theme_dir) {
  if (!theme_dir) return 1;
  return p45theme::theme::validate_theme(theme_dir).ok ? 0 : 1;
}
}  // extern "C"
