#include <iostream>
#include <memory>
#include <random>
#include <vector>

#include "Camera.hpp"
#include "Colour.hpp"
#include "Cylinder.hpp"
#include "Image.hpp"
#include "PointLight.hpp"
#include "Ray.hpp"
#include "Renderer.hpp"
#include "Scene.hpp"
#include "SceneExporter.hpp"
#include "SceneImporter.hpp"
#include "Shape.hpp"

int main() {
  // client code to demonstrate my solutions to relevant module-2 tasks

  // import scene objects exported from blender
  std::cout << "=== Importing scene objects... ===\n";
  Scene scene = load_scene_from_file("../ASCII/scene_exported_from_blender.json");
  std::cout << std::endl;

  // print camera
  scene.camera.print();

  // print point lights
  for (const auto& point_light : scene.point_lights) {
    point_light->print();
  }

  // print shapes
  for (const auto& shape : scene.shapes) {
    shape->print();
  }

  // create an image object
  std::shared_ptr<Image> image = std::make_shared<Image>(1920, 1080, Colour(0.0, 0.0, 0.0));

  // create renderer object
  std::shared_ptr<Renderer> renderer = std::make_shared<Renderer>(scene.camera, scene, image);

  // call render method of renderer object

  // render brute
  // renderer->render_brute();

  // render accelerated
  scene.build();
  renderer->render_accelerated();

  std::cout << "=== Writing objects to json file ===\n";
  std::string output_file = "scene_export_from_cpp.json";
  if (export_scene_to_file(output_file, scene)) {
    std::cout << "Scene successfully exported to " << output_file << "\n";
  } else {
    std::cerr << "Failed to export scene.\n";
  }

  return 0;
}

//