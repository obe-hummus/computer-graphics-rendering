#include "Renderer.hpp"

#include <chrono>
#include <iostream>

#include "Colour.hpp"
#include "Hit.hpp"
#include "MathUtils.hpp"

Renderer::Renderer(const Scene& scene_, Image& image_) : scene(scene_), image(image_) {}

void Renderer::render_brute() const {
  auto start = std::chrono::high_resolution_clock::now();

  const int camera_width = scene.camera.resolution_x;
  const int camera_height = scene.camera.resolution_y;

  // iterate over camera's pixels
  for (int y = 0; y < camera_height; y++) {
    for (int x = 0; x < camera_width; x++) {
      // pixel center sampling
      const float px = static_cast<float>(x) + 0.5f;
      const float py = static_cast<float>(y) + 0.5f;

      // make a ray from the camera through this pixel
      Ray the_ray = scene.camera.pixel_to_ray(px, py);

      double smallest_hit_distance_to_camera = INFINITY;
      Hit closest_hit_to_camera("", the_ray, nullptr);
      int closest_hit_shape_index = 0;

      // iterate over all shape-objects in scene
      for (size_t i = 0; i < scene.shapes.size(); i++) {
        const auto& shape = scene.shapes[i];

        // hit properties set in intersect method
        Hit hit("candidate", the_ray, shape.get());

        if (shape->intersect(hit)) {
          if (hit.distance_along_ray < smallest_hit_distance_to_camera) {
            smallest_hit_distance_to_camera = hit.distance_along_ray;
            closest_hit_to_camera = hit;
            closest_hit_shape_index = i;
          }
        }
      }

      // colour shapes with primary colours
      Colour pixel_colour(0.0, 0.0, 0.0);
      if (closest_hit_to_camera.the_shape != nullptr) {
        int idx = closest_hit_shape_index + 1;
        pixel_colour = Colour(((idx * 97) % 255) / 255.0, ((idx * 151) % 255) / 255.0,
                              ((idx * 53) % 255) / 255.0);
      };

      // cast to Colour8
      Colour8 pixel_colour8 = pixel_colour.to_8bit();

      // write pixel
      image.set_pixel(x, y, pixel_colour8);
    }
  }

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> elapsed = end - start;

  std::cout << "Render time *without* acceleration hierarchy: " << elapsed.count() << " seconds\n";

  // write image to file
  image.save("../Textures/rendered_image.ppm", false);
}

void Renderer::render_accelerated() const {
  auto start = std::chrono::high_resolution_clock::now();

  const int camera_width = scene.camera.resolution_x;
  const int camera_height = scene.camera.resolution_y;

  const int spp = 1;  // samples per pixel

  for (int y = 0; y < camera_height; y++) {
    for (int x = 0; x < camera_width; x++) {
      // pixel center sampling
      // const float px = static_cast<float>(x) + 0.5f;
      // const float py = static_cast<float>(y) + 0.5f;

      // do anti-aliasing
      Colour accumulated(0.0, 0.0, 0.0);

      // take samples of the pixel
      for (int s = 0; s < spp; s++) {
        // const float px = static_cast<float>(x) + MathUtils::gen_random_real_in_0_to_1();
        // const float py = static_cast<float>(y) + MathUtils::gen_random_real_in_0_to_1();

        const float px = static_cast<float>(x) + 0.5f;
        const float py = static_cast<float>(y) + 0.5f;

        // make a ray from the camera through this pixel
        Ray the_ray = scene.camera.pixel_to_ray(px, py);
        // trace the ray to compute pixel colour
        accumulated += trace_ray(the_ray);
      }

      // compute average of pixel colour
      Colour pixel_colour = accumulated / float(spp);

      // cast to Colour8
      Colour8 pixel_colour8 = pixel_colour.to_8bit();

      // write pixel
      image.set_pixel(x, y, pixel_colour8);
    }
  }

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> elapsed = end - start;

  std::cout << "Render time *with* acceleration hierarchy: " << elapsed.count() << " seconds\n";

  // write image to file
  image.save("../Textures/rendered_image.ppm", false);
}

Colour Renderer::trace_ray(const Ray& ray, int depth) const {
  const int MAX_DEPTH = 4;
  if (depth > MAX_DEPTH) {
    return scene.background_colour;
  }

  Hit hit("trace", ray, nullptr);

  if (!scene.intersect(ray, hit) || hit.the_shape == nullptr || hit.material == nullptr) {
    return scene.background_colour;
  }

  // local shading (Blinn-Phong)
  Colour local_colour = hit.material->shade(hit, scene);

  // prepare geometry and fresnel term
  std::vector<double> surface_normal = MathUtils::normalize(hit.surface_normal);
  std::vector<double> incident_direction = MathUtils::normalize(ray.direction);
  std::vector<double> view_direction =
      MathUtils::scale(incident_direction, -1.0);  // back toward camera

  double cos_theta = std::max(0.0, MathUtils::dot(incident_direction, surface_normal));

  // use material IOR to get a physically-plausible reflectance curve
  double fresnel_F = MathUtils::fresnel_schlick(cos_theta, hit.material->ior);

  // reflection
  Colour reflected_colour(0.0, 0.0, 0.0);

  if (hit.material->specular > 0.0) {
    std::vector<double> surface_normal = MathUtils::normalize(hit.surface_normal);

    std::vector<double> incident_dir = MathUtils::normalize(ray.direction);

    std::vector<double> reflected_dir =
        MathUtils::normalize(MathUtils::reflect(incident_dir, surface_normal));

    std::vector<double> reflected_origin =
        MathUtils::add(hit.intersection_point, MathUtils::scale(reflected_dir, 1e-4));

    Ray reflected_ray("refl", reflected_origin, reflected_dir);

    Colour reflected_sample = trace_ray(reflected_ray, depth + 1);

    double reflection_weight = fresnel_F * hit.material->specular;

    reflected_colour = reflected_sample * reflection_weight;
  }

  // refraction
  Colour refracted_colour(0.0, 0.0, 0.0);

  double transparency = 1.0 - hit.material->alpha;  // alpha 1.0 = opaque
  if (transparency > 0.0) {
    double n1 = 1.0;  // air
    double n2 = hit.material->ior;
    double eta = 0.0;

    double cosi = MathUtils::dot(incident_direction, surface_normal);
    std::vector<double> refract_normal = surface_normal;

    if (cosi < 0.0) {
      // light is entering material
      cosi = -cosi;
      eta = n1 / n2;
    } else {
      // light is exiting material
      refract_normal = MathUtils::scale(surface_normal, -1.0);
      eta = n2 / n1;
    }

    std::vector<double> refracted_dir;
    bool ok = MathUtils::refract(incident_direction, refract_normal, eta, refracted_dir);

    if (ok) {
      refracted_dir = MathUtils::normalize(refracted_dir);

      std::vector<double> refract_origin =
          MathUtils::add(hit.intersection_point, MathUtils::scale(refracted_dir, 1e-4));

      Ray refracted_ray("refracted_ray", refract_origin, refracted_dir);

      // refracted_colour = trace_ray(refracted_ray, depth + 1);
      double refraction_weight = (1.0 - fresnel_F) * transparency;
      refracted_colour = trace_ray(refracted_ray, depth + 1) * refraction_weight;
    }
  }

  // Local shading always contributes, but disappears if fully transparent
  Colour result = local_colour * (1.0 - transparency);

  // Add recursive reflection (already Fresnel-weighted)
  result += reflected_colour;

  // Add recursive refraction (already (1-Fresnel)*transparency weighted)
  result += refracted_colour;

  return clamp01(result);
};

void Renderer::print() const {
  std::cout << "Renderer state: start\n";
  std::cout << std::endl;
  std::cout << "Camera properties:\n";
  scene.camera.print();
  std::cout << "Number of shapes in scene:  " << scene.shapes.size() << "\n";
  std::cout << std::endl;
  std::cout << "Renderer state: end\n";
  std::cout << std::endl;
};