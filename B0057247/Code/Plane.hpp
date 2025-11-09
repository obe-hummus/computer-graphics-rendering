#pragma once
#include <vector>

#include "Shape.hpp"

class Plane : public Shape {
 public:
  Plane(const std::string& name_, int id_, const std::vector<double>& translation_,
        const std::vector<double>& rotation_, const std::vector<double>& scale_,
        const Material& mat_);

  virtual bool intersect(Hit& hit) const override;

  virtual AABB bounding_box() const override;

  void print() const override;
};