#include "Shape.hpp"

Shape::Shape(const std::string& name_, const std::string& type_, int id_,
             const std::vector<double>& translation_, const std::vector<double>& rotation_euler_,
             const std::vector<double>& scale_, const Material& mat_)
    : name(name_),
      type(type_),
      id(id_),
      translation(translation_),
      rotation_euler(rotation_euler_),
      scale(scale_),
      transform(translation_, rotation_euler_, scale_),
      material(mat_) {}