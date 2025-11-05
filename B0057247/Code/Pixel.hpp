#pragma once

#include <cstdint>

struct Pixel {
  uint8_t r, g, b;

  Pixel(uint8_t r_ = 0, uint8_t g_ = 0, uint8_t b_ = 0) : r(r_), g(g_), b(b_) {}
};
