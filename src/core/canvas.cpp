#include "p45theme/core/canvas.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
namespace p45theme::core {
Canvas::Canvas(int width, int height, Color fill_color)
    : width_(std::max(1, width)), height_(std::max(1, height)),
      pixels_(static_cast<std::size_t>(width_) * height_ * 3) { fill(fill_color); }
void Canvas::set(int x, int y, Color c) {
  if (x < 0 || y < 0 || x >= width_ || y >= height_) return;
  const std::size_t i = (static_cast<std::size_t>(y) * width_ + x) * 3;
  pixels_[i] = c.r; pixels_[i + 1] = c.g; pixels_[i + 2] = c.b;
}
Color Canvas::get(int x, int y) const {
  if (x < 0 || y < 0 || x >= width_ || y >= height_) return {};
  const std::size_t i = (static_cast<std::size_t>(y) * width_ + x) * 3;
  return {pixels_[i], pixels_[i + 1], pixels_[i + 2], 255};
}
void Canvas::fill(Color c) { for (int y = 0; y < height_; ++y) for (int x = 0; x < width_; ++x) set(x, y, c); }
void Canvas::vertical_gradient(Color top, Color bottom) {
  for (int y = 0; y < height_; ++y) {
    const Color c = lerp(top, bottom, height_ == 1 ? 0 : double(y) / (height_ - 1));
    for (int x = 0; x < width_; ++x) set(x, y, c);
  }
}
void Canvas::diagonal_gradient(Color a, Color b) {
  for (int y = 0; y < height_; ++y) for (int x = 0; x < width_; ++x)
    set(x, y, lerp(a, b, double(x + y) / std::max(1, width_ + height_ - 2)));
}
void Canvas::waves(Color color, double amplitude, double wavelength, double base_y, double alpha) {
  for (int x = 0; x < width_; ++x) {
    const double wave = base_y + std::sin(x / wavelength * 6.283185307) * amplitude;
    for (int y = static_cast<int>(wave); y < height_; ++y) set(x, y, blend(get(x, y), color, alpha));
  }
}
void Canvas::rect(Rect a, Color c) {
  for (int y = a.y; y < a.y + a.height; ++y) for (int x = a.x; x < a.x + a.width; ++x) set(x, y, c);
}
namespace {
bool inside_rounded(int x, int y, Rect a, int radius) {
  if (x < a.x || y < a.y || x >= a.x + a.width || y >= a.y + a.height) return false;
  const int r = std::min({radius, a.width / 2, a.height / 2});
  const int cx = std::clamp(x, a.x + r, a.x + a.width - r - 1);
  const int cy = std::clamp(y, a.y + r, a.y + a.height - r - 1);
  const int dx = x - cx, dy = y - cy;
  return dx * dx + dy * dy <= r * r;
}
}  // namespace
void Canvas::rounded_rect(Rect a, int radius, Color c) {
  for (int y = a.y; y < a.y + a.height; ++y) for (int x = a.x; x < a.x + a.width; ++x)
    if (inside_rounded(x, y, a, radius)) set(x, y, c);
}
void Canvas::rounded_outline(Rect a, int radius, int thickness, Color c) {
  const Rect inner{a.x + thickness, a.y + thickness, a.width - 2 * thickness, a.height - 2 * thickness};
  for (int y = a.y; y < a.y + a.height; ++y) for (int x = a.x; x < a.x + a.width; ++x)
    if (inside_rounded(x, y, a, radius) && !inside_rounded(x, y, inner, std::max(0, radius - thickness))) set(x, y, c);
}
void Canvas::circle(int cx, int cy, int radius, Color c) {
  for (int y = cy - radius; y <= cy + radius; ++y) for (int x = cx - radius; x <= cx + radius; ++x)
    if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= radius * radius) set(x, y, c);
}
void Canvas::ring(int cx, int cy, int radius, int thickness, Color c) {
  for (int y = cy - radius; y <= cy + radius; ++y) for (int x = cx - radius; x <= cx + radius; ++x) {
    const int d2 = (x - cx) * (x - cx) + (y - cy) * (y - cy);
    const int inner = std::max(0, radius - thickness);
    if (d2 <= radius * radius && d2 >= inner * inner) set(x, y, c);
  }
}
void Canvas::line(int x0, int y0, int x1, int y1, int thickness, Color c) {
  const int steps = std::max(std::abs(x1 - x0), std::abs(y1 - y0));
  for (int i = 0; i <= std::max(1, steps); ++i) {
    const int x = x0 + (x1 - x0) * i / std::max(1, steps);
    const int y = y0 + (y1 - y0) * i / std::max(1, steps);
    circle(x, y, std::max(1, thickness / 2), c);
  }
}
void Canvas::triangle(int x0, int y0, int x1, int y1, int x2, int y2, Color c) {
  const int min_x = std::min({x0, x1, x2}), max_x = std::max({x0, x1, x2});
  const int min_y = std::min({y0, y1, y2}), max_y = std::max({y0, y1, y2});
  auto edge = [](int ax, int ay, int bx, int by, int px, int py) {
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
  };
  for (int y = min_y; y <= max_y; ++y) for (int x = min_x; x <= max_x; ++x) {
    const int a = edge(x0, y0, x1, y1, x, y), b = edge(x1, y1, x2, y2, x, y), d = edge(x2, y2, x0, y0, x, y);
    if ((a >= 0 && b >= 0 && d >= 0) || (a <= 0 && b <= 0 && d <= 0)) set(x, y, c);
  }
}
namespace {
void put16(std::ofstream& out, std::uint16_t v) { out.put(char(v & 255)); out.put(char(v >> 8)); }
void put32(std::ofstream& out, std::uint32_t v) { for (int i = 0; i < 4; ++i) out.put(char((v >> (8 * i)) & 255)); }
}  // namespace
bool Canvas::write_bmp(const std::filesystem::path& path) const {
  std::ofstream out(path, std::ios::binary);
  if (!out) return false;
  const int row = ((width_ * 3 + 3) / 4) * 4;
  const std::uint32_t data_size = static_cast<std::uint32_t>(row * height_);
  out.put('B'); out.put('M'); put32(out, 54 + data_size); put16(out, 0); put16(out, 0); put32(out, 54);
  put32(out, 40); put32(out, static_cast<std::uint32_t>(width_)); put32(out, static_cast<std::uint32_t>(height_));
  put16(out, 1); put16(out, 24); put32(out, 0); put32(out, data_size);
  put32(out, 2835); put32(out, 2835); put32(out, 0); put32(out, 0);
  for (int y = height_ - 1; y >= 0; --y) {
    int written = 0;
    for (int x = 0; x < width_; ++x) { const Color c = get(x, y); out.put(char(c.b)); out.put(char(c.g)); out.put(char(c.r)); written += 3; }
    while (written++ < row) out.put(0);
  }
  return static_cast<bool>(out);
}
bool Canvas::write_ppm(const std::filesystem::path& path) const {
  std::ofstream out(path, std::ios::binary);
  if (!out) return false;
  out << "P6\n" << width_ << ' ' << height_ << "\n255\n";
  out.write(reinterpret_cast<const char*>(pixels_.data()), static_cast<std::streamsize>(pixels_.size()));
  return static_cast<bool>(out);
}
bool read_bmp_size(const std::filesystem::path& path, int& width, int& height) {
  std::ifstream in(path, std::ios::binary);
  char header[54]{};
  if (!in.read(header, 54) || header[0] != 'B' || header[1] != 'M') return false;
  auto u32 = [&](int offset) {
    return static_cast<int>(static_cast<unsigned char>(header[offset]) |
           (static_cast<unsigned char>(header[offset + 1]) << 8) |
           (static_cast<unsigned char>(header[offset + 2]) << 16) |
           (static_cast<unsigned char>(header[offset + 3]) << 24));
  };
  width = u32(18); height = u32(22);
  return width > 0 && height > 0;
}
}  // namespace p45theme::core
