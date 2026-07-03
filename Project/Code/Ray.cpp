#include "Ray.hpp"

#include <iostream>

Ray::Ray(const std::string& name_, const std::vector<double>& origin_,
         const std::vector<double>& direction_)
    : name(name_), origin(origin_), direction(direction_) {}

void Ray::print() const {
  std::cout << "Ray: " << name << " origin: (" << origin[0] << "," << origin[1] << "," << origin[2]
            << ")"
            << " direction: (" << direction[0] << "," << direction[1] << "," << direction[2]
            << ")\n";
}
