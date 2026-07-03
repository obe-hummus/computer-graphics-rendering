#pragma once
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

#include "Colour.hpp"

class Image {
 public:
  // instance variables
  int width = 0;
  int height = 0;
  int max_value = 255;
  std::vector<Colour8> pixels;

  // constructors
  Image() = default;
  explicit Image(const std::string& filename);
  Image(int width, int height, Colour8 fill = {0, 0, 0});

  // load image
  bool load(const std::string& filename);

  // save image
  bool save(const std::string& filename, bool binary) const;

  // accessor methods for pixels
  Colour8 get_pixel(int x, int y) const;
  void set_pixel(int x, int y, const Colour8& p);

 private:
  bool read_ascii_ppm(std::ifstream& file);
  bool write_ascii_ppm(std::ofstream& file) const;

  bool read_binary_ppm(std::ifstream& file);
  bool write_binary_ppm(std::ofstream& file) const;
};