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
  std::vector<std::shared_ptr<SceneObject>> scene_objects;
  if (!load_scene_from_file("../ASCII/scene_export_from_blender.json", scene_objects)) {
    std::cerr << "❌ Failed to load scene file.\n";
    return 1;
  }
  std::cout << std::endl;

  for (const auto& obj : scene_objects) {
    obj->print();
  }

  // get reference to camera object
  std::shared_ptr<Camera> camera_ptr = nullptr;
  for (const std::shared_ptr<SceneObject>& obj : scene_objects) {
    std::shared_ptr<Camera> cam = std::dynamic_pointer_cast<Camera>(obj);
    if (cam) {
      camera_ptr = cam;
      break;
    }
  }
  if (!camera_ptr) {
    std::cerr << "❌ Error: No camera found in scene. Cannot render.\n";
    return 1;
  }

  // create scene object
  std::shared_ptr<Scene> scene = std::make_shared<Scene>();
  // add all shapes to world
  for (const auto& obj : scene_objects) {
    if (auto shape = std::dynamic_pointer_cast<Shape>(obj)) {
      scene->add_shape_object(shape);
    }
  }

  // create an image object
  std::shared_ptr<Image> image = std::make_shared<Image>(1920, 1080, Colour(0.0, 0.0, 0.0));

  // create renderer object
  std::shared_ptr<Renderer> renderer = std::make_shared<Renderer>(camera_ptr, scene, image);

  // call render method of renderer object

  // render brute
  // renderer->render_brute();

  // render accelerated
  scene->build();
  renderer->render_accelerated();

  std::cout << "=== Writing objects to json file ===\n";
  std::string output_file = "scene_export_from_cpp.json";
  if (export_scene_to_file(output_file, scene_objects)) {
    std::cout << "Scene successfully exported to " << output_file << "\n";
  } else {
    std::cerr << "Failed to export scene.\n";
  }

  return 0;
}

//