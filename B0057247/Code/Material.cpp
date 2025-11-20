#include "Material.hpp"

#include <iostream>

#include "MathUtils.hpp"

Material::Material() = default;

Material::Material(const std::string& name_, const Colour& base_color_,
                   const Colour& specular_color_, double specular_, double specular_mix_,
                   double roughness_, double metallic_, double ior_, double alpha_,
                   const std::string& texture_filename_, const std::string& model_)
    : name(name_),
      base_color(base_color_),
      specular_color(specular_color_),
      specular(specular_),
      specular_mix(specular_mix_),
      roughness(roughness_),
      metallic(metallic_),
      ior(ior_),
      alpha(alpha_),
      texture_filename(texture_filename_),
      model(model_) {
  // shininess = std::max(1.0, 2.0 / (roughness * roughness) - 2.0);
  shininess = 1.0 / (roughness * roughness + 1e-4);
  shininess = std::clamp(shininess, 1.0, 200.0);
}

Colour Material::shade(const Hit& hit, const Scene& scene) {
  // std::vector<double> outgoing_radiance = {0.0, 0.0, 0.0};
  Colour outgoing_radiance = {0.0, 0.0, 0.0};
  std::vector<double> view_direction =
      MathUtils::normalize(MathUtils::scale(hit.the_ray.direction, -1.0));
  std::vector<double> hit_surface_normal_normalised = MathUtils::normalize(hit.surface_normal);

  // iterate over lights in scene
  for (const auto& point_light : scene.point_lights) {
    // direction and distance from surface to light
    std::vector<double> light_direction_raw =
        MathUtils::subtract(point_light->location, hit.intersection_point);
    double light_distance = MathUtils::length(light_direction_raw);
    std::vector<double> light_direction = MathUtils::normalize(light_direction_raw);

    // shadow test
    if (scene.is_in_shadow(hit.intersection_point, light_direction, light_distance))
      continue;  // this light does not contribute

    // set base color with albedo_texture
    // Colour base;
    if (hit.material->albedo_texture) {
      base_color = hit.material->albedo_texture->sample(hit.u, hit.v);
      std::cout << "material has albedo texture, base: ";
      base_color.print();
    } else {
      base_color = Colour(hit.material->base_color.r, hit.material->base_color.g,
                          hit.material->base_color.b);
      std::cout << "material has NO albedo texture, base: ";
      base_color.print();
    };

    // diffuse term
    // double normal_dot_light_direction =
    //     std::max(0.0, MathUtils::dot(hit_surface_normal_normalised, light_direction));
    // std::vector<double> diffuse = MathUtils::scale(base_color, kd() *
    // normal_dot_light_direction);
    double normal_dot_light_direction =
        std::max(0.0, MathUtils::dot(hit_surface_normal_normalised, light_direction));
    // std::vector<double> diffuse = MathUtils::scale(base, kd() * normal_dot_light_direction);
    Colour diffuse = base_color * (kd() * normal_dot_light_direction);

    // specular
    std::vector<double> half_vector_normalised =
        MathUtils::normalize(MathUtils::add(light_direction, view_direction));
    double normal_dot_half_vector =
        std::max(0.0, MathUtils::dot(hit_surface_normal_normalised, half_vector_normalised));
    double specular_factor = std::pow(normal_dot_half_vector, shininess);
    // std::vector<double> specular = MathUtils::scale(specular_color, ks() * specular_factor);
    // Colour specular_color_as_colour =
    //     Colour{specular_color[0], specular_color[1], specular_color[2]};
    Colour specular = specular_color * (ks() * specular_factor);

    // attenuation
    double attenuation = 1.0 / (1.0 + light_distance * light_distance);

    // light contribution
    double scaled_radiant_intensity = point_light->radiant_intensity * attenuation;
    Colour light_contribution = (diffuse + specular) * scaled_radiant_intensity;
    outgoing_radiance = outgoing_radiance + light_contribution;
  }
  // add ambient term to soften shadows
  Colour ambient = Colour(0.05, 0.05, 0.05) * kd();
  // return colour
  // Colour result = Colour(outgoing_radiance[0], outgoing_radiance[1], outgoing_radiance[2]);
  outgoing_radiance += ambient;
  return clamp01(outgoing_radiance);
}

void Material::print() const {
  std::cout << "material: "
            << "name=\"" << name << "\""
            << ", base_color=(" << base_color.r << "," << base_color.g << "," << base_color.b << ")"
            << ", specular_color=(" << specular_color.r << "," << specular_color.g << ","
            << specular_color.b << ")"
            << ", specular=" << specular << ", specular_mix=" << specular_mix
            << ", roughness=" << roughness << ", metallic=" << metallic << ", ior=" << ior
            << ", alpha=" << alpha << ", texture_filename=\"" << texture_filename << "\""
            << ", model=\"" << model << "\"";
  if (albedo_texture) {
    std::cout << ", ";
    albedo_texture->print();
  }
  std::cout << std::endl;
}