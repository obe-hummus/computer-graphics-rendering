#include "Material.hpp"

#include <iostream>

#include "MathUtils.hpp"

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
      model(model_) {
  shininess = 200.0 * (1.0 - roughness);
}

Colour Material::shade(const Hit& hit, const Scene& scene) {
  std::vector<double> E = {0.0, 0.0, 0.0};
  std::vector<double> view_direction = MathUtils::scale(hit.the_ray.direction, -1.0);

  // iterate over lights in scene
  for (auto point_light : scene.point_lights) {
    std::vector<double> light_direction =
        MathUtils::normalize(MathUtils::subtract(point_light->location, hit.intersection_point));
  }

  return Colour(E[0], E[1], E[2]);
}

void Material::print() const {
  std::cout << "material: "
            << "name=\"" << name << "\""
            << ", base_color=(" << base_color[0] << "," << base_color[1] << "," << base_color[2]
            << ")"
            << ", specular_color=(" << specular_color[0] << "," << specular_color[1] << ","
            << specular_color[2] << ")"
            << ", specular=" << specular << ", specular_mix=" << specular_mix
            << ", roughness=" << roughness << ", metallic=" << metallic << ", ior=" << ior
            << ", alpha=" << alpha << ", texture=\"" << texture << "\"" << ", model=\"" << model
            << "\"";
  std::cout << std::endl;
}