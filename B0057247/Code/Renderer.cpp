#include "Renderer.hpp"

#include <chrono>
#include <iostream>

#include "Colour.hpp"
#include "Hit.hpp"

Renderer::Renderer(std::shared_ptr<Camera> camera_, std::shared_ptr<Scene> scene_,
                   std::shared_ptr<Image> image_)
    : camera(std::move(camera_)), scene(std::move(scene_)), image(std::move(image_)) {}

void Renderer::render_brute() const {
  auto start = std::chrono::high_resolution_clock::now();

  const int camera_width = camera->resolution_x;
  const int camera_height = camera->resolution_y;

  for (int y = 0; y < camera_height; y++) {
    for (int x = 0; x < camera_width; x++) {
      // pixel center sampling
      const float px = static_cast<float>(x) + 0.5f;
      const float py = static_cast<float>(y) + 0.5f;

      // make a ray from the camera through this pixel
      Ray the_ray = camera->pixel_to_ray(px, py);

      double smallest_hit_distance_to_camera = INFINITY;
      Hit closest_hit_to_camera("", the_ray, nullptr);
      int closest_hit_shape_index = 0;

      // iterate over all shape-objects in scene
      for (size_t i = 0; i < scene->shape_objects.size(); i++) {
        const auto& shape = scene->shape_objects[i];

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

      // // colour shapes with primary colours
      // Colour pixel_colour(0, 0, 0);
      // if (closest_hit_to_camera.the_shape != nullptr) {
      //   int idx = closest_hit_shape_index + 1;
      //   pixel_colour = Colour((idx * 97) % 255, (idx * 151) % 255, (idx * 53) % 255);
      // };

      // do shading of pixel
      Colour pixel_colour(0, 0, 0);
      if (closest_hit_to_camera.the_shape != nullptr) {
        // call hit->shape->material->shade()
      };

      // write pixel
      image->set_pixel(x, y, pixel_colour);
    }
  }

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> elapsed = end - start;

  std::cout << "Render time *without* acceleration hierarchy: " << elapsed.count() << " seconds\n";

  // write image to file
  image->save("../Textures/rendered_image.ppm", false);
}

void Renderer::render_accelerated() const {
  auto start = std::chrono::high_resolution_clock::now();

  const int camera_width = camera->resolution_x;
  const int camera_height = camera->resolution_y;

  for (int y = 0; y < camera_height; y++) {
    for (int x = 0; x < camera_width; x++) {
      // pixel center sampling
      const float px = static_cast<float>(x) + 0.5f;
      const float py = static_cast<float>(y) + 0.5f;

      // make a ray from the camera through this pixel
      Ray the_ray = camera->pixel_to_ray(px, py);
      Hit hit("hit", the_ray, nullptr);
      bool found = scene->intersect(the_ray, hit);
      Colour pixel_colour(30, 30, 30);
      if (found && hit.the_shape != nullptr) {
        // hit object holds surface normal and pointer to shape
        // so it has all info to colour pixel
        int idx = hit.the_shape->id;
        pixel_colour = Colour((idx * 97) % 255, (idx * 151) % 255, (idx * 53) % 255);
      }

      // write pixel
      image->set_pixel(x, y, pixel_colour);
    }
  }

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> elapsed = end - start;

  std::cout << "Render time *with* acceleration hierarchy: " << elapsed.count() << " seconds\n";

  // write image to file
  image->save("../Textures/rendered_image.ppm", false);
}

void Renderer::print() const {
  std::cout << "Renderer state: start\n";
  std::cout << std::endl;
  std::cout << "Camera properties:\n";
  this->camera->print();
  std::cout << "Number of shapes in scene:  " << this->scene->shape_objects.size() << "\n";
  std::cout << std::endl;
  std::cout << "Renderer state: end\n";
  std::cout << std::endl;
};