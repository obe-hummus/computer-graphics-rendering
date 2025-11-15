#pragma once
#include <string>
#include <vector>

// #include "Material.hpp"
#include "Ray.hpp"
#include "SceneObject.hpp"

class Shape;
class Material;

class Hit : public SceneObject {
 public:
  std::string name;
  Ray the_ray;
  const Shape* the_shape;
  std::vector<double> intersection_point;
  double distance_along_ray;
  std::vector<double> surface_normal;
  Material* material = nullptr;

  Hit(const std::string& name_, const Ray& ray_, const Shape* shape_);

  void print() const override;
};