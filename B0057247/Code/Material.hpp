#pragma once
#include <string>
#include <vector>

#include "Colour.hpp"
#include "Hit.hpp"
#include "Scene.hpp"
#include "Texture.hpp"

class Scene;

class Material {
 public:
  std::string name = "";
  std::vector<double> base_color = {1.0, 1.0, 1.0};
  std::vector<double> specular_color = {1.0, 1.0, 1.0};
  double specular = 0.5;
  double specular_mix = 0.5;
  double roughness = 0.5;
  double shininess = 0.0;
  double metallic = 0.0;
  double ior = 1.45;
  double alpha = 1.0;
  std::string texture_filename = "";
  std::shared_ptr<Texture> albedo_texture = nullptr;
  std::string model = "";

  // derived properties for Blinn-Phong
  inline double kd() const { return 1.0 - specular_mix; }
  inline double ks() const { return specular_mix; }

  Material();

  Material(const std::string& name_, const std::vector<double>& base_color_,
           const std::vector<double>& specular_color_, double specular_, double specular_mix_,
           double roughness_, double metallic_, double ior_, double alpha_,
           const std::string& texture_filename_, const std::string& model_);

  Colour shade(const Hit& hit, const Scene& scene);

  void print() const;
};