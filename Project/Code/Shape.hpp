#pragma once
#include <string>

#include "AABB.hpp"
// #include "Hit.hpp"
// #include "Material.hpp"
#include "Transforms.hpp"

class Material;
class Hit;

class Shape {
 public:
  // set to agree with blender's canonical extent
  static constexpr double CANONICAL_EXTENT = 1.0;
  std::string name;
  std::string type;
  int id;
  std::vector<double> translation = {0.0, 0.0, 0.0};
  std::vector<double> rotation_euler = {0.0, 0.0, 0.0};  // euler rotation in radians
  std::vector<double> scale = {1.0, 1.0, 1.0};           // renamed from scale to avoid name clash
  Transform transform;
  Material* material;

  virtual ~Shape() = default;

  Shape(const std::string& name_, const std::string& type_, int id_,
        const std::vector<double>& translation_, const std::vector<double>& rotation_euler_,
        const std::vector<double>& scale_, Material* material_);

  virtual bool intersect(Hit& hit) const = 0;

  virtual std::pair<double, double> uv(const Hit& hit) const = 0;

  virtual AABB bounding_box() const = 0;

  virtual void print() const = 0;
};