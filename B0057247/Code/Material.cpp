#include "Material.hpp"

#include <iostream>

Material::Material() = default;

Material::Material(const std::string& name_, const std::vector<double>& base_color_,
                   const std::vector<double>& specular_color_, double specular_,
                   double specular_mix_, double roughness_, double metallic_, double ior_,
                   double alpha_, const std::string& texture_, const std::string& model_)
    : name(name_),
      base_color(base_color_),
      specular_color(specular_color_),
      specular(specular_),
      specular_mix(specular_mix_),
      roughness(roughness_),
      metallic(metallic_),
      ior(ior_),
      alpha(alpha_),
      texture(texture_),
      model(model_) {}

void Material::print() const {
  std::cout << "Material("
            << "name=\"" << name << "\""
            << ", model=\"" << model << "\""
            << ", base_color=(" << base_color[0] << "," << base_color[1] << "," << base_color[2]
            << ")"
            << ", specular_color=(" << specular_color[0] << "," << specular_color[1] << ","
            << specular_color[2] << ")"
            << ", specular=" << specular << ", specular_mix=" << specular_mix
            << ", roughness=" << roughness << ", metallic=" << metallic << ", ior=" << ior
            << ", alpha=" << alpha << ", texture=\"" << texture << "\""
            << ")" << std::endl;
}