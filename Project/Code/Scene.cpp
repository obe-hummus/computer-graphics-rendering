#include "Scene.hpp"

#include <limits>

#include "BVH.hpp"
#include "MathUtils.hpp"

void Scene::add_point_light(std::shared_ptr<PointLight> point_light) {
  point_lights.push_back(point_light);
}

void Scene::add_shape(std::shared_ptr<Shape> shape) { shapes.push_back(shape); }

void Scene::add_material(std::shared_ptr<Material> material) { materials.push_back(material); }

bool Scene::find_closest_hit(const Ray& ray, Hit& closest_hit) const { return false; }

bool Scene::intersect(const Ray& ray, Hit& outHit) const {
  double closestDist = INFINITY;
  return intersectBVH(bvhRoot.get(), ray, outHit, closestDist);
}

bool Scene::is_in_shadow(const std::vector<double>& hit_intersection_point,
                         const std::vector<double> light_direction, double max_distance) const {
  std::vector<double> origin =
      MathUtils::add(hit_intersection_point, MathUtils::scale(light_direction, 1e-4));
  Ray shadow_ray("", origin, light_direction);
  Hit shadow_hit("shadow", shadow_ray, nullptr);
  if (intersect(shadow_ray, shadow_hit)) {
    if (shadow_hit.distance_along_ray < max_distance) {
      return true;  // blocker before the light
    }
  }
  return false;  // clear path to light
};

void Scene::build() {
  std::vector<Shape*> shapePtrs;
  shapePtrs.reserve(shapes.size());

  for (auto& s : shapes) {
    shapePtrs.push_back(s.get());  // shared_ptr -> raw pointer
  }

  bvhRoot = buildBVH(shapePtrs);  // ✅ build the acceleration structure
}
