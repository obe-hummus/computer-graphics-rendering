#include "Image.hpp"

#include <iostream>
#include <limits>

#include "Colour.hpp"

// constructor
Image::Image(const std::string& filename) { load(filename); }

Image::Image(int width_, int height_, Colour8 fill)
    : width(width_), height(height_), max_value(255), pixels(width_ * height_, fill) {}

// public methods
bool Image::load(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    std::cerr << "❌ Could not open file: " << filename << "\n";
    return false;
  }

  std::string format;
  file >> format;

  if (format == "P3") {
    return read_ascii_ppm(file);
  } else if (format == "P6") {
    return read_binary_ppm(file);
  } else {
    std::cerr << "❌ Unsupported PPM format: " << format << "\n";
    return false;
  }

  file >> width >> height >> max_value;

  pixels.resize(width * height);
  for (int i = 0; i < width * height; i++) {
    int r, g, b;
    file >> r >> g >> b;
    pixels[i] = {static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b)};
  }

  std::cout << "✅ Loaded " << width << "x" << height << " image (" << filename << ")\n";
  return true;
}

bool Image::save(const std::string& filename, bool binary) const {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "❌ Could not open file for writing: " << filename << "\n";
    return false;
  }
  if (binary)
    return write_binary_ppm(file);
  else {
    return write_ascii_ppm(file);
  }
}

Colour8 Image::get_pixel(int x, int y) const { return pixels[y * width + x]; }

void Image::set_pixel(int x, int y, const Colour8& p) { pixels[y * width + x] = p; }

bool Image::read_ascii_ppm(std::ifstream& file) {
  file >> width >> height >> max_value;

  pixels.resize(width * height);

  for (int i = 0; i < width * height; ++i) {
    int r, g, b;
    file >> r >> g >> b;
    pixels[i] = {static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b)};
  }

  return file.good();
}

bool Image::write_ascii_ppm(std::ofstream& file) const {
  file << "P3\n";
  file << width << " " << height << "\n";
  file << max_value << "\n";

  for (int i = 0; i < width * height; ++i) {
    const Colour8& p = pixels[i];
    file << static_cast<int>(p.r) << " " << static_cast<int>(p.g) << " " << static_cast<int>(p.b)
         << "\n";
  }

  return file.good();
}

bool Image::read_binary_ppm(std::ifstream& file) {
  // Skip whitespace/newlines left after header parsing
  file >> width >> height >> max_value;
  file.get();  // consume single whitespace or newline

  pixels.resize(width * height);

  // Read all RGB triplets as raw bytes
  file.read(reinterpret_cast<char*>(pixels.data()), width * height * 3);

  return file.good();
}

bool Image::write_binary_ppm(std::ofstream& file) const {
  file << "P6\n";
  file << width << " " << height << "\n";
  file << max_value << "\n";

  // Write raw RGB bytes
  file.write(reinterpret_cast<const char*>(pixels.data()), width * height * 3);

  return file.good();
}
