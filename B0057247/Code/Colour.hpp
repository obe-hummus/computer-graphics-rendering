#pragma once

#include <cstdint>

struct Colour {
  uint8_t r, g, b;

  Colour(uint8_t r_ = 0, uint8_t g_ = 0, uint8_t b_ = 0) : r(r_), g(g_), b(b_) {}

  inline Colour operator*(double s) const {
    return Colour(std::max(0.0, r * s), std::max(0.0, g * s), std::max(0.0, b * s));
  }

  inline Colour operator+(const Colour& other) const {
    return Colour(r + other.r, g + other.g, b + other.b);
  }

  inline Colour& operator+=(const Colour& other) {
    r += other.r;
    g += other.g;
    b += other.b;
    return *this;
  }

  inline Colour operator/(double s) { return Colour(r / s, g / s, b / s); }
};
