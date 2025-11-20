#pragma once
#include <string>
#include <vector>

class PointLight {
 public:
  std::string name;
  std::vector<double> location;
  double radiant_intensity;

  static constexpr double BLENDER_SCALE = 0.005;

  PointLight(const std::string& name_, const std::vector<double>& location_,
             double radiant_intensity_);

  void print() const;
};