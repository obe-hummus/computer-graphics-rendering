#include "Sphere.hpp"

#include <iostream>

#include "Hit.hpp"
#include "Material.hpp"
#include "MathUtils.hpp"

Sphere::Sphere(const std::string& name_, int id_, const std::vector<double>& translation_,
               const std::vector<double>& rotation_euler_, const std::vector<double>& scale_,
               Material* mat_)
    : Shape(name_, "SPHERE", id_, translation_, rotation_euler_, scale_, mat_) {}

bool Sphere::intersect(Hit& hit) const {
  // === 1) Transform ray into local space ===
  auto ro = transformPoint(transform, hit.the_ray.origin, true);
  auto rd = transformDirection(transform, hit.the_ray.direction, true);

  // === 2) Sphere quadratic coefficients ===
  // Eq: |ro + t*rd|^2 = 0.25
  double a = MathUtils::dot(rd, rd);
  double b = 2.0 * MathUtils::dot(ro, rd);
  double c = MathUtils::dot(ro, ro) - 1.0;

  double disc = b * b - 4 * a * c;
  if (disc < 0.0) return false;  // no hit

  double sqrtD = std::sqrt(disc);
  double t1 = (-b - sqrtD) / (2 * a);
  double t2 = (-b + sqrtD) / (2 * a);

  // Pick smallest positive t
  double t_local = (t1 > 0.0) ? t1 : t2;
  if (t_local <= 0.0) return false;  // sphere behind camera

  // === 3) Intersection point in local space ===
  auto p_local = std::vector<double>{ro[0] + t_local * rd[0], ro[1] + t_local * rd[1],
                                     ro[2] + t_local * rd[2]};

  // === 4) Local normal = normalize(point) ===
  auto n_local = MathUtils::normalize(p_local);

  // === 5) Convert back to world space ===
  auto p_world = transformPoint(transform, p_local, false);
  auto n_world = transformNormal(transform, n_local);

  // === 6) Fill hit object ===
  hit.intersection_point = p_world;
  hit.surface_normal = n_world;

  auto diff = MathUtils::subtract(p_world, hit.the_ray.origin);
  hit.distance_along_ray = MathUtils::length(diff);
  hit.the_shape = this;
  hit.material = this->material;

  // set uv of hit object
  auto [u, v] = hit.the_shape->uv(hit);
  hit.u = u;
  hit.v = v;

  return true;
}

std::pair<double, double> Sphere::uv(const Hit& hit) const {
  std::vector<double> p_local = transformPoint(transform, hit.intersection_point, true);

  std::vector<double> p_local_n = MathUtils::normalize(p_local);

  double x = p_local_n[0];
  double y = p_local_n[1];
  double z = p_local_n[2];

  double u = 0.5 + (atan2(z, x) / (2 * M_PI));
  double v = 0.5 - (asin(y) / M_PI);

  return {u, v};
};

AABB Sphere::bounding_box() const {
  AABB box;

  const int samplesTheta = 8;  // around Z (longitude)
  const int samplesPhi = 4;    // from pole to pole (latitude)

  for (int i = 0; i <= samplesTheta; ++i) {
    double theta = (2.0 * M_PI * i) / samplesTheta;

    for (int j = 0; j <= samplesPhi; ++j) {
      double phi = (M_PI * j) / samplesPhi - M_PI * 0.5;  // -90° to +90°

      double x = cos(phi) * cos(theta);
      double y = cos(phi) * sin(theta);
      double z = sin(phi);

      std::vector<double> local = {x, y, z};

      auto world = transformPoint(transform, local, false);

      for (int k = 0; k < 3; k++) {
        box.min[k] = std::min(box.min[k], world[k]);
        box.max[k] = std::max(box.max[k], world[k]);
      }
    }
  }

  return box;
}

void Sphere::print() const {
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