#include <vector>

#include "Colour.hpp"

class Texture {
 public:
  int width;
  int height;
  std::vector<Colour> pixels;

  Colour sample(double u, double v) const {
    int x = u * (width - 1);
    int y = v * (height - 1);
    return pixels[y * width + x];
  }
};