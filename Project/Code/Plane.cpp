#include "Plane.hpp"

#include <iostream>

#include "Hit.hpp"
#include "Material.hpp"
#include "MathUtils.hpp"
#include "Transforms.hpp"

Plane::Plane(const std::string& name_, int id_, const std::vector<double>& translation_,
             const std::vector<double>& rotation_, const std::vector<double>& scale_,
             Material* mat_)
    : Shape(name_, "PLANE", id_, translation_, rotation_, scale_, mat_) {}

bool Plane::intersect(Hit& hit) const {
  // === 1) Transform ray into local space ===
  std::vector<double> ray_origin_local = transformPoint(transform, hit.the_ray.origin, true);
  std::vector<double> ray_direction_local =
      transformDirection(transform, hit.the_ray.direction, true);

  // Local plane: Z = 0
  double denominator = ray_direction_local[2];
  if (fabs(denominator) < 1e-6) {
    return false;  // Ray parallel to plane
  }

  double t_local = -ray_origin_local[2] / denominator;
  if (t_local < 0) {
    return false;  // Intersection behind camera
  }

  // Intersection point in local space
  std::vector<double> intersection_point_local = {
      ray_origin_local[0] + t_local * ray_direction_local[0],
      ray_origin_local[1] + t_local * ray_direction_local[1],
      ray_origin_local[2] + t_local * ray_direction_local[2]};

  // === 2) Bounds check ===
  if (fabs(intersection_point_local[0]) > 1.0 || fabs(intersection_point_local[1]) > 1.0) {
    return false;  // Hits infinite plane but outside quad
  }

  // === 3) Convert intersection back to world space ===
  std::vector<double> intersection_point_world =
      transformPoint(transform, intersection_point_local, false);

  // === 4) Compute world-space normal ===
  std::vector<double> local_normal = {0, 0, 1};
  std::vector<double> world_normal = transformNormal(transform, local_normal);

  // === 5) Store hit info ===
  hit.intersection_point = intersection_point_world;
  hit.surface_normal = world_normal;

  // Compute world t (distance along original ray)
  auto diff = MathUtils::subtract(intersection_point_world, hit.the_ray.origin);
  hit.distance_along_ray = MathUtils::length(diff);

  // hit object gets reference to the shape
  hit.the_shape = this;
  hit.material = this->material;

  // set uv of hit object
  auto [u, v] = hit.the_shape->uv(hit);
  hit.u = u;
  hit.v = v;
  return true;
}

std::pair<double, double> Plane::uv(const Hit& hit) const {
  std::vector<double> point_local = transformPoint(transform, hit.intersection_point, true);
  double u = point_local[0] * 0.5 + 0.5;
  double v = point_local[1] * 0.5 + 0.5;
  return {u, v};
};

AABB Plane::bounding_box() const {
  AABB box;

  // 1) Unit plane corners (example definition)
  std::vector<std::vector<double>> local_corners = {
      {-1, -1.0, 0.0}, {1.0, -1.0, 0}, {1.0, 1.0, 0}, {-1.0, 1.0, 0.0}};

  for (const auto& c : local_corners) {
    auto world = transformPoint(transform, c, /*toLocal=*/false);

    for (int i = 0; i < 3; i++) {
      box.min[i] = std::min(box.min[i], world[i]);
      box.max[i] = std::max(box.max[i], world[i]);
    }
  }

  // Ensure non-zero thickness based on plane world normal
  std::vector<double> normal = transformNormal(transform, {0, 0, 1});
  double eps = 1e-4;

  if (fabs(normal[0]) > 0.1) {
    box.min[0] -= eps;
    box.max[0] += eps;
  }
  if (fabs(normal[1]) > 0.1) {
    box.min[1] -= eps;
    box.max[1] += eps;
  }
  if (fabs(normal[2]) > 0.1) {
    box.min[2] -= eps;
    box.max[2] += eps;
  }

  return box;
}

void Plane::print() const {
  std::cout << "name: " << name << ", id: " << id << ", translation=(" << translation[0] << ","
            << translation[1] << "," << translation[2] << ")"
            << ", rotation_euler=(" << rotation_euler[0] << "," << rotation_euler[1] << ","
            << rotation_euler[2] << ")"
            << ", scaleVec=(" << scale[0] << "," << scale[1] << "," << scale[2] << ")"
            << "\n";
  if (material != nullptr) {
    material->print();
  }

  std::cout << std::endl;
}
