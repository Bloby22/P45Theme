#pragma once
#include <string>
#include "p45theme/theme/layout.hpp"
#include "p45theme/theme/palette.hpp"
namespace p45theme::theme {
struct Manifest {
  std::string id = "p45theme";
  std::string name = "P45Theme";
  std::string version = "0.1.0";
  std::string author = "Bloby22";
  std::string target = "ps4";
  std::string style = "ps5-inspired";
};
std::string manifest_json(const Manifest& manifest, const Palette& palette, const Layout& layout);
}  // namespace p45theme::theme
