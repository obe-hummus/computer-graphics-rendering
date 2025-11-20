#include "Hit.hpp"

#include <iostream>

#include "Material.hpp"
#include "Shape.hpp"

Hit::Hit(const std::string& name_, const Ray& ray_, const Shape* shape_)
    : name(name_),
      the_ray(ray_),
      the_shape(shape_),
      intersection_point(),
      distance_along_ray(0.0),
      surface_normal() {}

void Hit::print() const {
  std::cout << "Hit: " << name;

  if (intersection_point.size() == 3) {
    std::cout << " intersection_point: (" << intersection_point[0] << ", " << intersection_point[1]
              << ", " << intersection_point[2] << ")";
  } else {
    std::cout << " intersection_point: (unset)";
  }
  if (material && material->albedo_texture) {
    std::cout << " uv=(" << u << ", " << v << ")";
  } else {
    std::cout << " uv=(unset)";
  };
  std::cout << " distance_along_ray: " << distance_along_ray << "\n";
  if (material != nullptr) {
    material->print();
  }
}