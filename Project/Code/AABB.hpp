#pragma once
#include <algorithm>
#include <array>

#include "Ray.hpp"

struct AABB {
  std::array<double, 3> min;
  std::array<double, 3> max;

  AABB() {
    min = {INFINITY, INFINITY, INFINITY};
    max = {-INFINITY, -INFINITY, -INFINITY};
  }

  AABB(const std::array<double, 3>& min_, const std::array<double, 3>& max_)
      : min(min_), max(max_) {}

  // Expand this AABB to include another AABB
  void expand(const AABB& other) {
    for (int i = 0; i < 3; i++) {
      min[i] = std::min(min[i], other.min[i]);
      max[i] = std::max(max[i], other.max[i]);
    }
  }

  bool intersect(const Ray& ray, double t_min, double t_max) const {
    for (int axis = 0; axis < 3; axis++) {
      double invD = 1.0 / ray.direction[axis];
      double t0 = (min[axis] - ray.origin[axis]) * invD;
      double t1 = (max[axis] - ray.origin[axis]) * invD;

      if (invD < 0.0) std::swap(t0, t1);

      t_min = std::max(t_min, t0);
      t_max = std::min(t_max, t1);

      if (t_max <= t_min) return false;
    }
    return true;
  }
};