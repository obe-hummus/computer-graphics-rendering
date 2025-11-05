#pragma once
#include <memory>
#include <vector>

#include "BVH.hpp"
#include "Hit.hpp"
#include "Ray.hpp"
#include "Shape.hpp"

class Scene {
 public:
  std::vector<std::shared_ptr<Shape>> shape_objects;

  std::unique_ptr<BVHNode> bvhRoot;

  Scene() = default;

  void add_shape_object(std::shared_ptr<Shape> shape);

  bool find_closest_hit(const Ray& ray, Hit& closest_hit) const;

  void build();

  bool intersect(Ray& ray, Hit& outHit) const;
};