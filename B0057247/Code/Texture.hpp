#include <iostream>
#include <vector>

#include "Colour.hpp"
#include "Image.hpp"

class Texture {
 public:
  std::shared_ptr<Image> image;

  explicit Texture(const std::string& filename) {
    image = std::make_shared<Image>();
    if (!image->load(filename)) {
      std::cerr << "failed to load texture: " << filename << "\n";
      image.reset();
    }
  }

  Colour sample(double u, double v) const {
    if (!image) {
      return Colour{1.0, 1.0, 1.0};  // fallback colour
    }

    // clamp uvs to [0,1] and convert to pixel indices
    u = std::clamp(u, 0.0, 1.0);
    v = std::clamp(v, 0.0, 1.0);

    int x = static_cast<int>(u * (image->width - 1));
    int y = static_cast<int>((1.0 - v) * (image->height - 1));  // flip v

    Colour8 p = image->get_pixel(x, y);

    // convert 0-255 byte colour to 0-1 floating colour
    return Colour{p.r / 255.0, p.g / 255.0, p.b / 255.0};
  }

  void print() const {
    if (!image) {
      std::cout << "Texture is invalid\n";
      return;
    }

    std::cout << "Texture: " << image->width << " x " << image->height
              << " (max=" << image->max_value << ")\n";
  }
};
