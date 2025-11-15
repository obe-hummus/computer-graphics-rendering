#pragma once
#include <string>
#include <vector>

class Ray {
 public:
  std::string name;
  std::vector<double> origin;
  std::vector<double> direction;

  Ray(const std::string& name_, const std::vector<double>& origin_,
      const std::vector<double>& direction_);

  void print() const;
};