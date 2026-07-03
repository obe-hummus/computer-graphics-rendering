#pragma once
#include <vector>

#include "Shape.hpp"

class Cylinder : public Shape {
 public:
  Cylinder(const std::string& name_, int id_, const std::vector<double>& translation_,
           const std::vector<double>& rotation_euler_, const std::vector<double>& scale_,
           Material* mat_);

  virtual bool intersect(Hit& hit) const override;

  virtual std::pair<double, double> uv(const Hit& hit) const override;

  virtual AABB bounding_box() const override;

  void print() const override;
};