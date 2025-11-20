#include "Cube.hpp"

#include <iostream>

#include "MathUtils.hpp"

Cube::Cube(const std::string& name_, int id_, const std::vector<double>& translation_,
           const std::vector<double>& rotation_euler_, const std::vector<double>& scale_,
           Material* mat_)
    : Shape(name_, "CUBE", id_, translation_, rotation_euler_, scale_, mat_) {}

bool Cube::intersect(Hit& hit) const {
  // === 1) Transform ray into local space ===
  auto ray_origin_local = transformPoint(transform, hit.the_ray.origin, true);
  auto ray_direction_local = transformDirection(transform, hit.the_ray.direction, true);

  const double tmin_init = 0.0;
  const double INF = std::numeric_limits<double>::infinity();

  double tmin = -INF;
  double tmax = INF;

  std::vector<double> normal_min(3, 0.0);
  std::vector<double> normal_max(3, 0.0);

  // Helper lambda for slab intersection
  auto slab = [&](int axis, double bound) {
    double o = ray_origin_local[axis];
    double d = ray_direction_local[axis];

    if (fabs(d) < 1e-6) {
      if (fabs(o - bound) > 0.5) return false;
      return true;
    }

    double t1 = (-1.0 - o) / d;
    double t2 = (1.0 - o) / d;

    std::vector<double> n1 = {0, 0, 0};
    std::vector<double> n2 = {0, 0, 0};
    n1[axis] = -1;
    n2[axis] = 1;

    if (t1 > t2) {
      std::swap(t1, t2);
      std::swap(n1, n2);
    }

    if (t1 > tmin) {
      tmin = t1;
      normal_min = n1;
    }
    if (t2 < tmax) {
      tmax = t2;
      normal_max = n2;
    }

    if (tmax < tmin) return false;

    return true;
  };

  // Test slabs on X, Y, Z
  if (!slab(0, ray_origin_local[0])) return false;
  if (!slab(1, ray_origin_local[1])) return false;
  if (!slab(2, ray_origin_local[2])) return false;

  // Choose nearest positive intersection
  double t_local = (tmin > tmin_init) ? tmin : tmax;
  if (t_local < 0) return false;  // cube behind camera

  // === 2) Compute local intersection point ===
  auto intersection_point_local =
      std::vector<double>{ray_origin_local[0] + t_local * ray_direction_local[0],
                          ray_origin_local[1] + t_local * ray_direction_local[1],
                          ray_origin_local[2] + t_local * ray_direction_local[2]};

  // === 3) Convert to world space ===
  auto intersection_point_world = transformPoint(transform, intersection_point_local, false);

  // === 4) Normal in world space ===
  std::vector<double> local_normal = (t_local == tmin ? normal_min : normal_max);

  auto world_normal = transformNormal(transform, local_normal);

  // === 5) Store in hit ===
  hit.intersection_point = intersection_point_world;
  hit.surface_normal = world_normal;
  auto diff = MathUtils::subtract(intersection_point_world, hit.the_ray.origin);
  hit.distance_along_ray = MathUtils::length(diff);
  hit.the_shape = this;
  hit.material = this->material;

  // set uv of hit object
  auto [u, v] = hit.the_shape->uv(hit);
  hit.u = u;
  hit.v = v;
  return true;
}

std::pair<double, double> Cube::uv(const Hit& hit) const {
  auto p_local = transformPoint(transform, hit.intersection_point, true);

  double x = p_local[0];
  double y = p_local[1];
  double z = p_local[2];

  std::cout << "p_local = (" << x << ", " << y << ", " << z << ")\n";

  // use surface normal for determining the face
  auto n_local = transformNormalInverse(transform, hit.surface_normal);

  double ax = std::abs(n_local[0]);
  double ay = std::abs(n_local[1]);
  double az = std::abs(n_local[2]);

  double u, v;
  // +X or -X face
  if (ax > ay && ax > az) {
    if (n_local[0] > 0) {
      // +X
      u = (z + 1.0) * 0.5;
      v = (y + 1.0) * 0.5;
    } else {
      // -X
      u = 1.0 - (z + 1.0) * 0.5;
      v = (y + 1.0) * 0.5;
    }
  }

  // +Y or -Y face
  else if (ay > ax && ay > az) {
    if (n_local[1] > 0) {
      // +Y (top)
      u = (x + 1.0) * 0.5;
      v = 1.0 - (z + 1.0) * 0.5;
    } else {
      // -Y (bottom)
      u = (x + 1.0) * 0.5;
      v = (z + 1.0) * 0.5;
    }
  }

  // +Z or -Z face
  else {
    if (n_local[2] > 0) {
      // +Z (front)
      u = (x + 1.0) * 0.5;
      v = (y + 1.0) * 0.5;
    } else {
      // -Z (back)
      u = 1.0 - (x + 1.0) * 0.5;
      v = (y + 1.0) * 0.5;
    }
  }

  return {u, v};
};

AABB Cube::bounding_box() const {
  AABB box;

  std::vector<std::vector<double>> local_corners = {
      {-1.0, -1.0, -1.0}, {1.0, -1.0, -1.0}, {1.0, 1.0, -1.0}, {-1.0, 1.0, -1.0},
      {-1.0, -1.0, 1.0},  {1.0, -1.0, 1.0},  {1.0, 1.0, 1.0},  {-1.0, 1.0, 1.0}};

  for (const auto& c : local_corners) {
    auto world = transformPoint(transform, c, false);
    for (int i = 0; i < 3; i++) {
      box.min[i] = std::min(box.min[i], world[i]);
      box.max[i] = std::max(box.max[i], world[i]);
    }
  }

  return box;
}

void Cube::print() const {
  std::cout << "name: " << name << ", id: " << id << ", translation: (" << translation[0] << ","
            << translation[1] << "," << translation[2] << ")"
            << ", rotation: (" << rotation_euler[0] << "," << rotation_euler[1] << ","
            << rotation_euler[2] << ")"
            << ", scale: (" << scale[0] << "," << scale[1] << "," << scale[2] << ")\n";
  if (material != nullptr) {
    material->print();
  }
  std::cout << std::endl;
}