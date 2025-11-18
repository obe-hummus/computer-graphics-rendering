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
};
