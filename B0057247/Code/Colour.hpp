#pragma once

#include <cstdint>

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

  inline Colour operator/(double s) { return Colour(r / s, g / s, b / s); }

  inline Colour8 to_8bit() {
    auto convert = [](double x) {
      return static_cast<uint8_t>(std::clamp(int(x * 255.0), 0, 255));
    };
    return Colour8(convert(r), convert(g), convert(b));
  }
};

struct Colour8 {
  uint8_t r, g, b;
  Colour8(uint8_t r_ = 0, uint8_t g_ = 0, uint8_t b_ = 0) : r(r_), g(g_), b(b_) {}
};
