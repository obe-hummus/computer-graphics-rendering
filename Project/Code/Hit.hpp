#pragma once
#include <string>
#include <vector>

// #include "Material.hpp"
#include "Ray.hpp"

class Shape;
class Material;

class Hit {
 public:
  std::string name;
  Ray the_ray;
  const Shape* the_shape;
  std::vector<double> intersection_point;
  double distance_along_ray;
  std::vector<double> surface_normal;
  // 2d texture point that maps to 3d surface point
  double u;
  double v;
  Material* material = nullptr;

  Hit(const std::string& name_, const Ray& ray_, const Shape* shape_);

  void print() const;
};