#pragma once

#include "Camera.hpp"
#include "Hit.hpp"
#include "Image.hpp"
#include "Ray.hpp"
#include "Scene.hpp"

class Renderer {
 public:
  std::shared_ptr<Camera> camera;
  std::shared_ptr<Scene> scene;
  std::shared_ptr<Image> image;

  Renderer(std::shared_ptr<Camera> camera_, std::shared_ptr<Scene> scene_,
           std::shared_ptr<Image> image_);

  void render_brute() const;

  void render_accelerated() const;

  void print() const;
};