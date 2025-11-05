#pragma once
#include <string>
#include <vector>

#include "SceneObject.hpp"

class PointLight : public SceneObject {
 public:
  std::string name;
  std::vector<double> location;
  double radiant_intensity;

  PointLight(const std::string& name_, const std::vector<double>& location_,
             double radiant_intensity_);

  void print() const;
};