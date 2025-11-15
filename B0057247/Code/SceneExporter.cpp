#include "SceneExporter.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Camera.hpp"
#include "Cube.hpp"
#include "Cylinder.hpp"
#include "Plane.hpp"
#include "PointLight.hpp"
#include "Ray.hpp"
#include "Sphere.hpp"

// === Helper functions ===
namespace {
// Convert vector<double> to JSON array string
std::string vec_to_json(const std::vector<double>& v) {
  std::ostringstream oss;
  oss << "[";
  for (size_t i = 0; i < v.size(); ++i) {
    oss << v[i];
    if (i + 1 < v.size()) oss << ", ";
  }
  oss << "]";
  return oss.str();
}

// Convert 4x4 matrix (std::array<std::array<double, 4>, 4>) to JSON
std::string matrix_to_json(const std::array<std::array<double, 4>, 4>& mat) {
  std::ostringstream oss;
  oss << "[\n";
  for (size_t r = 0; r < 4; ++r) {
    oss << "    [";
    for (size_t c = 0; c < 4; ++c) {
      oss << mat[r][c];
      if (c + 1 < 4) oss << ", ";
    }
    oss << "]";
    if (r + 1 < 4) oss << ",";
    oss << "\n";
  }
  oss << "  ]";
  return oss.str();
}

// Write a single key/value pair
template <typename T>
void write_kv(std::ofstream& out, const std::string& key, const T& value, bool comma = true) {
  out << "  \"" << key << "\": " << value;
  if (comma) out << ",";
  out << "\n";
}

// write string values of keys
template <>
void write_kv<std::string>(std::ofstream& out, const std::string& key, const std::string& value,
                           bool comma) {
  out << "  \"" << key << "\": \"" << value << "\"";
  if (comma) out << ",";
  out << "\n";
}

// Write a key/array pair
void write_array(std::ofstream& out, const std::string& key, const std::vector<double>& arr,
                 bool comma = true) {
  out << "  \"" << key << "\": " << vec_to_json(arr);
  if (comma) out << ",";
  out << "\n";
}
}  // namespace

// === Main export function ===
// bool export_scene_to_file(const std::string& filename, const Scene& scene) {
//   std::ofstream out(filename);
//   if (!out.is_open()) {
//     std::cerr << "❌ Error: could not open file for writing: " << filename << "\n";
//     return false;
//   }

//   out << std::fixed << std::setprecision(6);
//   out << "[\n";

//   for (size_t i = 0; i < scene.shapes.size(); ++i) {
//     const auto& shape = scene.shapes[i];
//     out << "{\n";

//     // Detect type via RTTI (dynamic_cast)
//     if (auto sphere = std::dynamic_pointer_cast<Sphere>(shape)) {
//       write_kv(out, "type", std::string("SPHERE"));
//       write_kv(out, "name", sphere->name);
//       write_array(out, "translation", sphere->translation);
//       write_array(out, "rotation_euler", sphere->rotation_euler);
//       write_array(out, "scale", sphere->scale);
//       write_kv(out, "mat_name", sphere->material->name);
//       write_array(out, "mat_base_color", sphere->material->base_color);
//       write_array(out, "mat_specular_color", sphere->material->specular_color);
//       write_kv(out, "mat_specular", sphere->material->specular);
//       write_kv(out, "mat_specular_mix", sphere->material->specular_mix);
//       write_kv(out, "mat_roughness", sphere->material->roughness);
//       write_kv(out, "mat_metallic", sphere->material->metallic);
//       write_kv(out, "mat_ior", sphere->material->ior);
//       write_kv(out, "mat_alpha", sphere->material->alpha);
//       write_kv(out, "mat_texture", sphere->material->texture);
//       write_kv(out, "mat_model", sphere->material->model, false);
//     } else if (auto cylinder = std::dynamic_pointer_cast<Cylinder>(shape)) {
//       write_kv(out, "type", std::string("CYLINDER"));
//       write_kv(out, "name", cylinder->name);
//       write_array(out, "translation", cylinder->translation);
//       write_array(out, "rotation_euler", cylinder->rotation_euler);
//       write_array(out, "scale", cylinder->scale, false);
//       write_kv(out, "mat_name", cylinder->material->name);
//       write_array(out, "mat_base_color", cylinder->material->base_color);
//       write_array(out, "mat_specular_color", cylinder->material->specular_color);
//       write_kv(out, "mat_specular", cylinder->material->specular);
//       write_kv(out, "mat_specular_mix", cylinder->material->specular_mix);
//       write_kv(out, "mat_roughness", cylinder->material->roughness);
//       write_kv(out, "mat_metallic", cylinder->material->metallic);
//       write_kv(out, "mat_ior", cylinder->material->ior);
//       write_kv(out, "mat_alpha", cylinder->material->alpha);
//       write_kv(out, "mat_texture", cylinder->material->texture);
//       write_kv(out, "mat_model", cylinder->material->model, false);
//     } else if (auto plane = std::dynamic_pointer_cast<Plane>(shape)) {
//       write_kv(out, "type", std::string("PLANE"));
//       write_kv(out, "name", plane->name);
//       write_array(out, "translation", plane->translation);
//       write_array(out, "rotation_euler", plane->rotation_euler);
//       write_array(out, "scale", plane->scale);
//       write_kv(out, "mat_name", plane->material->name);
//       write_array(out, "mat_base_color", plane->material->base_color);
//       write_array(out, "mat_specular_color", plane->material->specular_color);
//       write_kv(out, "mat_specular", plane->material->specular);
//       write_kv(out, "mat_specular_mix", plane->material->specular_mix);
//       write_kv(out, "mat_roughness", plane->material->roughness);
//       write_kv(out, "mat_metallic", plane->material->metallic);
//       write_kv(out, "mat_ior", plane->material->ior);
//       write_kv(out, "mat_alpha", plane->material->alpha);
//       write_kv(out, "mat_texture", plane->material->texture);
//       write_kv(out, "mat_model", plane->material->model, false);
//     } else if (auto cube = std::dynamic_pointer_cast<Cube>(shape)) {
//       write_kv(out, "type", std::string("CUBE"));
//       write_kv(out, "name", cube->name);
//       write_array(out, "translation", cube->translation);
//       write_array(out, "rotation_euler", cube->rotation_euler);
//       write_array(out, "scale", cube->scale);
//       write_kv(out, "mat_name", cube->material->name);
//       write_array(out, "mat_base_color", cube->material->base_color);
//       write_array(out, "mat_specular_color", cube->material->specular_color);
//       write_kv(out, "mat_specular", cube->material->specular);
//       write_kv(out, "mat_specular_mix", cube->material->specular_mix);
//       write_kv(out, "mat_roughness", cube->material->roughness);
//       write_kv(out, "mat_metallic", cube->material->metallic);
//       write_kv(out, "mat_ior", cube->material->ior);
//       write_kv(out, "mat_alpha", cube->material->alpha);
//       write_kv(out, "mat_texture", cube->material->texture);
//       write_kv(out, "mat_model", cube->material->model, false);
//     } else if (auto pl = std::dynamic_pointer_cast<PointLight>(obj)) {
//       write_kv(out, "type", std::string("POINT_LIGHT"));
//       write_kv(out, "name", pl->name);
//       write_array(out, "location", pl->location);
//       write_kv(out, "radiant_intensity", pl->radiant_intensity, false);
//     } else if (auto cam = std::dynamic_pointer_cast<Camera>(obj)) {
//       write_kv(out, "type", std::string("CAMERA"));
//       write_kv(out, "name", cam->name);
//       write_array(out, "translation", cam->translation);
//       write_array(out, "rotation_euler", cam->rotation_euler);

//       // Existing
//       write_kv(out, "focal_length", cam->focal_length);
//       write_kv(out, "sensor_width", cam->sensor_width);
//       write_kv(out, "sensor_height", cam->sensor_height);
//       write_kv(out, "resolution_x", cam->resolution_x);
//       write_kv(out, "resolution_y", cam->resolution_y);

//       // ✅ Added Blender-accurate projection fields
//       write_kv(out, "sensor_fit", cam->sensor_fit);
//       write_kv(out, "fov_x_rad", cam->fov_x_rad);
//       write_kv(out, "fov_y_rad", cam->fov_y_rad);
//       write_kv(out, "shift_x", cam->shift_x);
//       write_kv(out, "shift_y", cam->shift_y);
//       write_kv(out, "clip_start", cam->clip_start);
//       write_kv(out, "clip_end", cam->clip_end);

//       // ✅ Added matrix_world
//       out << "  \"matrix_world\": " << matrix_to_json(cam->matrix_world) << "\n";
//     } else if (auto ray = std::dynamic_pointer_cast<Ray>(obj)) {
//       {
//         write_kv(out, "type", std::string("RAY"));
//         write_kv(out, "name", ray->name);
//         write_array(out, "origin", ray->origin);
//         write_array(out, "direction", ray->direction, false);
//       }
//     }

//     out << "}";
//     if (i + 1 < scene_objects.size()) out << ",";
//     out << "\n";
//   }

//   out << "]\n";
//   out.close();

//   std::cout << "✅ Scene exported successfully to " << filename << " (" << scene_objects.size()
//             << " objects)\n";
//   return true;
// }

bool export_scene_to_file(const std::string& filename, const Scene& scene) {
  std::ofstream out(filename);
  if (!out.is_open()) {
    std::cerr << "❌ Error: could not open file for writing: " << filename << "\n";
    return false;
  }

  out << std::fixed << std::setprecision(6);
  out << "[\n";

  size_t index = 0;
  auto comma = [&](void) {
    if (index > 0) out << ",\n";
    index++;
  };

  // ============================================================
  // 1. SHAPES
  // ============================================================
  for (const auto& shape : scene.shapes) {
    comma();
    out << "{\n";

    Material* m = shape->material;

    if (auto sphere = std::dynamic_pointer_cast<Sphere>(shape)) {
      write_kv(out, "type", "SPHERE");
      write_kv(out, "name", sphere->name);
      write_array(out, "translation", sphere->translation);
      write_array(out, "rotation_euler", sphere->rotation_euler);
      write_array(out, "scale", sphere->scale);
    } else if (auto cylinder = std::dynamic_pointer_cast<Cylinder>(shape)) {
      write_kv(out, "type", "CYLINDER");
      write_kv(out, "name", cylinder->name);
      write_array(out, "translation", cylinder->translation);
      write_array(out, "rotation_euler", cylinder->rotation_euler);
      write_array(out, "scale", cylinder->scale);
    } else if (auto plane = std::dynamic_pointer_cast<Plane>(shape)) {
      write_kv(out, "type", "PLANE");
      write_kv(out, "name", plane->name);
      write_array(out, "translation", plane->translation);
      write_array(out, "rotation_euler", plane->rotation_euler);
      write_array(out, "scale", plane->scale);
    } else if (auto cube = std::dynamic_pointer_cast<Cube>(shape)) {
      write_kv(out, "type", "CUBE");
      write_kv(out, "name", cube->name);
      write_array(out, "translation", cube->translation);
      write_array(out, "rotation_euler", cube->rotation_euler);
      write_array(out, "scale", cube->scale);
    }

    // --- Material ---
    write_kv(out, "mat_name", m->name);
    write_array(out, "mat_base_color", m->base_color);
    write_array(out, "mat_specular_color", m->specular_color);
    write_kv(out, "mat_specular", m->specular);
    write_kv(out, "mat_specular_mix", m->specular_mix);
    write_kv(out, "mat_roughness", m->roughness);
    write_kv(out, "mat_metallic", m->metallic);
    write_kv(out, "mat_ior", m->ior);
    write_kv(out, "mat_alpha", m->alpha);
    write_kv(out, "mat_texture", m->texture);
    write_kv(out, "mat_model", m->model, false);

    out << "}";
  }

  // ============================================================
  // 2. POINT LIGHTS
  // ============================================================
  for (const auto& light : scene.point_lights) {
    comma();
    out << "{\n";

    write_kv(out, "type", "POINT_LIGHT");
    write_kv(out, "name", light->name);
    write_array(out, "location", light->location);
    write_kv(out, "radiant_intensity", light->radiant_intensity, false);

    out << "}";
  }

  // ============================================================
  // 3. CAMERA
  // ============================================================
  comma();
  out << "{\n";
  const Camera& cam = scene.camera;

  write_kv(out, "type", "CAMERA");
  write_kv(out, "name", cam.name);
  write_array(out, "translation", cam.translation);
  write_array(out, "rotation_euler", cam.rotation_euler);

  write_kv(out, "focal_length", cam.focal_length);
  write_kv(out, "sensor_width", cam.sensor_width);
  write_kv(out, "sensor_height", cam.sensor_height);
  write_kv(out, "resolution_x", cam.resolution_x);
  write_kv(out, "resolution_y", cam.resolution_y);

  write_kv(out, "sensor_fit", cam.sensor_fit);
  write_kv(out, "fov_x_rad", cam.fov_x_rad);
  write_kv(out, "fov_y_rad", cam.fov_y_rad);
  write_kv(out, "shift_x", cam.shift_x);
  write_kv(out, "shift_y", cam.shift_y);
  write_kv(out, "clip_start", cam.clip_start);
  write_kv(out, "clip_end", cam.clip_end);

  out << "  \"matrix_world\": " << matrix_to_json(cam.matrix_world) << "\n";
  out << "}";

  // ============================================================
  // END
  // ============================================================
  out << "\n]\n";
  out.close();

  std::cout << "✅ Scene exported successfully to " << filename << " (" << index << " objects)\n";

  return true;
}
