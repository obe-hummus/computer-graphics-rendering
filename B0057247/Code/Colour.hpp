#pragma once

#include <cstdint>
#include <iostream>

struct Colour8 {
  uint8_t r, g, b;
  Colour8(uint8_t r_ = 0, uint8_t g_ = 0, uint8_t b_ = 0) : r(r_), g(g_), b(b_) {}
};

struct Colour {
  double r, g, b;

  Colour(double r_ = 0.0, double g_ = 0.0, double b_ = 0.0) : r(r_), g(g_), b(b_) {}

  inline Colour operator+(const Colour& other) const {
    return Colour(r + other.r, g + other.g, b + other.b);
  }

  inline Colour& operator+=(const Colour& other) {
    r += other.r;
    g += other.g;
    b += other.b;
    return *this;
  }

  inline Colour operator*(double s) const { return {r * s, g * s, b * s}; }

  inline Colour operator*(const Colour& other) const {
    return {r * other.r, g * other.g, b * other.b};
  }

  inline Colour operator/(double s) const { return Colour(r / s, g / s, b / s); }

  inline Colour8 to_8bit() {
    auto convert_float_to_uint8 = [](double x) {
      return static_cast<uint8_t>(std::clamp(int(x * 255.0), 0, 255));
    };
    return Colour8(convert_float_to_uint8(r), convert_float_to_uint8(g), convert_float_to_uint8(b));
  }

  std::vector<double> to_vec3() const { return {r, g, b}; }

  void print() const { std::cout << "Colour(" << r << ", " << g << ", " << b << ")\n"; }
};

inline Colour clamp01(const Colour& c) {
  return {std::clamp(c.r, 0.0, 1.0), std::clamp(c.g, 0.0, 1.0), std::clamp(c.b, 0.0, 1.0)};
}
