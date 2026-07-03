#pragma once

#include "Camera.hpp"
#include "Colour.hpp"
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

  Colour trace_ray(const Ray& ray, int depth = 0) const;

  void print() const;
};