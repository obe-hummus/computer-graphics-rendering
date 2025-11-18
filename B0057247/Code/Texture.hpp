#include <vector>

#include "Colour.hpp"

class Texture {
 public:
  int width;
  int height;
  std::vector<Colour8> pixels;
};