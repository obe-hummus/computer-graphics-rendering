#include "PointLight.hpp"

#include <iostream>

PointLight::PointLight(const std::string& name_, const std::vector<double>& location_,
                       double radiant_intensity_)
    : name(name_), location(location_), radiant_intensity(radiant_intensity_) {
  // Convert Blender's intensity → usable intensity in your ray tracer
  radiant_intensity = radiant_intensity_ * BLENDER_SCALE;
}

void PointLight::print() const {
  std::cout << "name: " << name << ", location: (" << location[0] << "," << location[1] << ","
            << location[2] << ")"
            << ", intensity: " << radiant_intensity << "\n";
  std::cout << std::endl;
}