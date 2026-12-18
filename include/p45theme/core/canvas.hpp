#pragma once
#include <cstdint>
#include <filesystem>
#include <vector>
#include "p45theme/core/color.hpp"
namespace p45theme::core {
struct Rect { int x = 0, y = 0, width = 0, height = 0; };
class Canvas {
 public:
  Canvas(int width, int height, Color fill = {});
  int width() const { return width_; }
  int height() const { return height_; }
  void set(int x, int y, Color color);
  Color get(int x, int y) const;
  void fill(Color color);
  void vertical_gradient(Color top, Color bottom);
  void diagonal_gradient(Color top_left, Color bottom_right);
  void waves(Color color, double amplitude, double wavelength, double base_y, double alpha);
  void rect(Rect area, Color color);
  void rounded_rect(Rect area, int radius, Color color);
  void rounded_outline(Rect area, int radius, int thickness, Color color);
  void circle(int cx, int cy, int radius, Color color);
  void ring(int cx, int cy, int radius, int thickness, Color color);
  void line(int x0, int y0, int x1, int y1, int thickness, Color color);
  void triangle(int x0, int y0, int x1, int y1, int x2, int y2, Color color);
  bool write_bmp(const std::filesystem::path& path) const;
  bool write_ppm(const std::filesystem::path& path) const;
  const std::vector<std::uint8_t>& pixels() const { return pixels_; }
 private:
  int width_, height_;
  std::vector<std::uint8_t> pixels_;
};
bool read_bmp_size(const std::filesystem::path& path, int& width, int& height);
}  // namespace p45theme::core
