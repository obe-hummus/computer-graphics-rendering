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
  Colour background_colour = Colour(0.25, 0.25, 0.25);

  Scene() = default;

  void add_point_light(std::shared_ptr<PointLight> point_light);

  void add_shape(std::shared_ptr<Shape> shape);

  void add_material(std::shared_ptr<Material> material);

  bool find_closest_hit(const Ray& ray, Hit& closest_hit) const;

  bool intersect(const Ray& ray, Hit& outHit) const;

  bool is_in_shadow(const std::vector<double>& hit_intersection_point,
                    const std::vector<double> light_direction, double max_distance) const;

  void build();
};