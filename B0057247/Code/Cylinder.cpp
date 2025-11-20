#include "Cylinder.hpp"

#include <iostream>
#include <limits>

#include "Hit.hpp"
#include "Material.hpp"
#include "MathUtils.hpp"
#include "Transforms.hpp"

Cylinder::Cylinder(const std::string& name_, int id_, const std::vector<double>& translation_,
                   const std::vector<double>& rotation_euler_, const std::vector<double>& scale_,
                   Material* mat_)
    : Shape(name_, "CYLINDER", id_, translation_, rotation_euler_, scale_, mat_) {}

bool Cylinder::intersect(Hit& hit) const {
  // === 1) Transform ray into local space ===
  auto ray_origin_local = transformPoint(transform, hit.the_ray.origin, true);
  auto ray_direction_local = transformDirection(transform, hit.the_ray.direction, true);

  const double INF = std::numeric_limits<double>::infinity();
  double t_side = INF;
  double t_cap = INF;

  // === 2) Side surface intersection (x^2 + y^2 = 0.25) ===
  double a = ray_direction_local[0] * ray_direction_local[0] +
             ray_direction_local[1] * ray_direction_local[1];
  double b = 2.0 * (ray_origin_local[0] * ray_direction_local[0] +
                    ray_origin_local[1] * ray_direction_local[1]);
  double c =
      ray_origin_local[0] * ray_origin_local[0] + ray_origin_local[1] * ray_origin_local[1] - 1.0;

  if (fabs(a) > 1e-6) {
    double disc = b * b - 4 * a * c;
    if (disc >= 0.0) {
      double sqrtD = std::sqrt(disc);
      double t1 = (-b - sqrtD) / (2 * a);
      double t2 = (-b + sqrtD) / (2 * a);

      // Pick smallest positive t that is within cylinder height
      auto checkT = [&](double t) {
        if (t > 0.0) {
          double z = ray_origin_local[2] + t * ray_direction_local[2];
          if (z >= -1.0 && z <= 1.0) return true;
        }
        return false;
      };

      if (checkT(t1)) {
        t_side = t1;
      }
      if (checkT(t2) && t2 < t_side) {
        t_side = t2;
      }
    }
  }

  // === 3) Cap intersections (z = ±0.5) ===
  auto checkCap = [&](double zCap) {
    if (fabs(ray_direction_local[2]) < 1e-6) {
      // Ray parallel to cap plane:
      // Only a hit if ray origin already lies within cap radius.
      if (ray_origin_local[2] == zCap && (ray_origin_local[0] * ray_origin_local[0] +
                                          ray_origin_local[1] * ray_origin_local[1]) <= 1.0) {
        return 0.0;  // technically a hit at the origin plane intersection
      }
      return INF;
    }
    double t = (zCap - ray_origin_local[2]) / ray_direction_local[2];
    if (t <= 0.0) return INF;

    double x = ray_origin_local[0] + t * ray_direction_local[0];
    double y = ray_origin_local[1] + t * ray_direction_local[1];
    if (x * x + y * y <= 1.0) return t;
    return INF;
  };

  double tCapTop = checkCap(+1.0);
  double tCapBot = checkCap(-1.0);
  t_cap = std::min(tCapTop, tCapBot);

  // === Choose nearest valid hit ===
  double t_local = std::min(t_side, t_cap);
  if (t_local == INF) return false;

  // === 4) Intersection point (local) ===
  auto intersection_point_local =
      std::vector<double>{ray_origin_local[0] + t_local * ray_direction_local[0],
                          ray_origin_local[1] + t_local * ray_direction_local[1],
                          ray_origin_local[2] + t_local * ray_direction_local[2]};

  // === 5) Normal in local space ===
  std::vector<double> local_normal(3, 0.0);
  if (t_local == t_side) {
    // Side normal = normalize(x, y, 0)
    local_normal = {intersection_point_local[0], intersection_point_local[1], 0.0};
    local_normal = MathUtils::normalize(local_normal);
  } else {
    // Cap normal = +Z or -Z
    local_normal = {0, 0, (intersection_point_local[2] > 0.0) ? 1.0 : -1.0};
  }

  // === 6) Convert back to world space ===
  auto intersection_point_world = transformPoint(transform, intersection_point_local, false);
  auto world_normal = transformNormal(transform, local_normal);

  // === 7) Fill hit data ===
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

std::pair<double, double> Cylinder::uv(const Hit& hit) const {
  auto p_local = transformPoint(transform, hit.intersection_point, true);
  double x = p_local[0];
  double y = p_local[1];
  double z = p_local[2];

  // check caps
  if (std::abs(y) > 0.999) {
    // top or bottom cap
    double u = (x + 1.0) * 0.5;
    double v = (z + 1.0) * 0.5;
    return {u, v};
  }

  // check side
  double u = 0.5 + atan2(z, x) / (2 * M_PI);
  double v = (y + 1.0) * 0.5;

  return {u, v};
};

AABB Cylinder::bounding_box() const {
  AABB box;

  const int samples = 8;  // 8-angle samples per end (0°,45°,...)
  const double r = 1.0;
  const double h = 1.0;
  const double step = 2.0 * M_PI / samples;

  // Sample around top and bottom circles
  for (int i = 0; i < samples; ++i) {
    double a = i * step;
    double x = r * cos(a);
    double y = r * sin(a);

    std::vector<std::vector<double>> pts = {
        {x, y, h},  // top
        {x, y, -h}  // bottom
    };

    for (auto& p : pts) {
      auto world = transformPoint(transform, p, false);
      for (int k = 0; k < 3; ++k) {
        box.min[k] = std::min(box.min[k], world[k]);
        box.max[k] = std::max(box.max[k], world[k]);
      }
    }
  }

  return box;
}

void Cylinder::print() const {
  std::cout << "name: " << name << ", id: " << id << ", translation=(" << translation[0] << ","
            << translation[1] << "," << translation[2] << ")"
            << ", rotation_euler=(" << rotation_euler[0] << "," << rotation_euler[1] << ","
            << rotation_euler[2] << ")"
            << ", scale=(" << scale[0] << "," << scale[1] << "," << scale[2] << ")"
            << "\n";
  if (material != nullptr) {
    material->print();
  }
  std::cout << std::endl;
}
