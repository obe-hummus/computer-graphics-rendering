#pragma once
#include <memory>
#include <vector>

#include "BVH.hpp"
#include "Camera.hpp"
#include "Hit.hpp"
#include "Material.hpp"
#include "PointLight.hpp"
#include "Ray.hpp"
#include "Shape.hpp"

class Scene {
 public:
  Camera camera;
  std::vector<std::shared_ptr<PointLight>> point_lights;
  std::vector<std::shared_ptr<Shape>> shapes;
  std::vector<std::shared_ptr<Material>> materials;
  std::unique_ptr<BVHNode> bvhRoot;

  Scene() = default;

  void add_point_light(std::shared_ptr<PointLight> point_light);

  void add_shape(std::shared_ptr<Shape> shape);

  void add_material(std::shared_ptr<Material> material);

  bool find_closest_hit(const Ray& ray, Hit& closest_hit) const;

  void build();

  bool intersect(Ray& ray, Hit& outHit) const;
};