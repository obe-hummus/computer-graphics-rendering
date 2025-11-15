#pragma once

#include "Camera.hpp"
#include "Hit.hpp"
#include "Image.hpp"
#include "Ray.hpp"
#include "Scene.hpp"

class Renderer {
 public:
  const Scene& scene;
  Image& image;

  Renderer(const Scene& scene_, Image& image_);

  void render_brute() const;

  void render_accelerated() const;

  void print() const;
};