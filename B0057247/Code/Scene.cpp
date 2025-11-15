#include "Scene.hpp"

#include <limits>

#include "BVH.hpp"

void Scene::add_point_light(std::shared_ptr<PointLight> point_light) {
  point_lights.push_back(point_light);
}

void Scene::add_shape(std::shared_ptr<Shape> shape) { shapes.push_back(shape); }

void Scene::add_material(std::shared_ptr<Material> material) { materials.push_back(material); }

bool Scene::find_closest_hit(const Ray& ray, Hit& closest_hit) const { return false; }

void Scene::build() {
  std::vector<Shape*> shapePtrs;
  shapePtrs.reserve(shapes.size());

  for (auto& s : shapes) {
    shapePtrs.push_back(s.get());  // shared_ptr -> raw pointer
  }

  bvhRoot = buildBVH(shapePtrs);  // ✅ build the acceleration structure
}

bool Scene::intersect(Ray& ray, Hit& outHit) const {
  double closestDist = INFINITY;
  return intersectBVH(bvhRoot.get(), ray, outHit, closestDist);
}