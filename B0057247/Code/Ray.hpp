#pragma once
#include <string>
#include <vector>

#include "SceneObject.hpp"

class Ray : public SceneObject {
 public:
  std::string name;
  std::vector<double> origin;
  std::vector<double> direction;

  Ray(const std::string& name_, const std::vector<double>& origin_,
      const std::vector<double>& direction_);

  void print() const override;
};