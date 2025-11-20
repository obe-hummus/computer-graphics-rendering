#include "SceneImporter.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <vector>

#include "Camera.hpp"
#include "Cube.hpp"
#include "Cylinder.hpp"
#include "Material.hpp"
#include "Plane.hpp"
#include "PointLight.hpp"
#include "Ray.hpp"
#include "Sphere.hpp"

namespace {
// Helper: trim whitespace from both ends
std::string trim(const std::string& s) {
  auto start = s.find_first_not_of(" \t\r\n");
  if (start == std::string::npos) return "";
  auto end = s.find_last_not_of(" \t\r\n");
  return s.substr(start, end - start + 1);
}

std::string parse_string(const std::string& line, std::ifstream& file) {
  std::string trimmed = trim(line);

  // Handle key: "value" or key: "value",
  auto first_quote = trimmed.find('"', trimmed.find(':'));
  if (first_quote == std::string::npos) return "";

  auto last_quote = trimmed.find('"', first_quote + 1);
  if (last_quote == std::string::npos) return "";

  std::string value = trimmed.substr(first_quote + 1, last_quote - first_quote - 1);
  return trim(value);
}

double parse_double(const std::string& line, std::ifstream& file) {
  std::string trimmed = trim(line);

  auto colon = trimmed.find(':');
  if (colon == std::string::npos) return 0.0;

  std::string num_str = trimmed.substr(colon + 1);

  // Remove trailing comma and whitespace
  num_str.erase(std::remove(num_str.begin(), num_str.end(), ','), num_str.end());
  num_str = trim(num_str);

  try {
    return std::stod(num_str);
  } catch (const std::invalid_argument&) {
    std::cerr << "⚠️ Warning: could not parse '" << num_str << "' as double.\n";
    return 0.0;
  }
}

std::vector<double> parse_array(const std::string& first_line, std::ifstream& file) {
  std::vector<double> values;
  std::string content = trim(first_line);

  std::string next_line;

  // keep reading until we find the closing bracket ']'
  while (content.find(']') == std::string::npos && std::getline(file, next_line)) {
    content += next_line;
  }

  // remove [ and ]
  size_t start = content.find('[');
  size_t end = content.find(']');
  if (start != std::string::npos && end != std::string::npos && end > start) {
    std::string inside = content.substr(start + 1, end - start - 1);

    std::stringstream ss(inside);
    std::string num;

    while (std::getline(ss, num, ',')) {
      num = trim(num);
      if (!num.empty()) {
        try {
          values.push_back(std::stod(num));
        } catch (const std::invalid_argument&) {
          std::cerr << "⚠️ Warning: could not parse '" << num << "' as double.\n";
        }
      }
    }
  }

  return values;
}
}  // namespace

Scene load_scene_from_file(const std::string& filename) {
  Scene scene;

  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << "\n";
    return scene;
  }

  std::string line;

  // Skip opening '['
  while (std::getline(file, line)) {
    line = trim(line);
    if (line.empty()) continue;
    if (line == "[") break;
  }

  // temporary fields
  std::string current_type;
  std::string current_name;
  int resolution_x = 0;
  int resolution_y = 0;
  double radiant_intensity = 0.0;
  double focal_length = 0.0;
  double sensor_width = 0.0;
  double sensor_height = 0.0;
  std::vector<double> location;
  std::vector<double> translation;
  std::vector<double> rotation_euler;
  std::vector<double> scale;

  // temp material fields
  std::string mat_name = "";
  std::vector<double> mat_base_color = {1.0, 1.0, 1.0};
  std::vector<double> mat_specular_color = {1.0, 1.0, 1.0};
  double mat_specular = 0.5;
  double mat_specular_mix = 0.5;
  double mat_roughness = 0.5;
  double mat_metallic = 0.0;
  double mat_ior = 1.45;
  double mat_alpha = 1.0;
  std::string mat_texture_filename = "";
  std::string mat_model = "";

  // ✅ new camera fields
  std::string sensor_fit;
  double fov_x_rad = 0.0;
  double fov_y_rad = 0.0;
  double shift_x = 0.0;
  double shift_y = 0.0;
  double clip_start = 0.0;
  double clip_end = 0.0;
  std::array<std::array<double, 4>, 4> matrix_world{};
  bool matrix_world_pending = false;
  int matrix_row_index = 0;

  int next_shape_id = 1;

  while (std::getline(file, line)) {
    line = trim(line);
    if (line.empty()) continue;

    // Skip closing bracket of the main array
    if (line == "]" || line == "],") continue;

    // Detect type
    if (line.find("\"type\"") != std::string::npos) {
      auto pos = line.find(":");
      current_type = trim(line.substr(pos + 1));
      current_type.erase(std::remove(current_type.begin(), current_type.end(), '\"'),
                         current_type.end());
      current_type.erase(std::remove(current_type.begin(), current_type.end(), ','),
                         current_type.end());
    }
    // Detect name
    else if (line.find("\"name\"") != std::string::npos) {
      auto pos = line.find(":");
      current_name = trim(line.substr(pos + 1));
      current_name.erase(std::remove(current_name.begin(), current_name.end(), '\"'),
                         current_name.end());
      current_name.erase(std::remove(current_name.begin(), current_name.end(), ','),
                         current_name.end());
    }
    // SPHERE
    else if (current_type == "SPHERE") {
      if (line.find("\"translation\"") != std::string::npos) {
        translation = parse_array(line, file);
      } else if (line.find("\"rotation_euler\"") != std::string::npos) {
        rotation_euler = parse_array(line, file);
      } else if (line.find("\"scale\"") != std::string::npos) {
        // auto pos = line.find(":");
        scale = parse_array(line, file);
      } else if (line.find("\"mat_name\"") != std::string::npos) {
        mat_name = parse_string(line, file);
      } else if (line.find("\"mat_base_color\"") != std::string::npos) {
        mat_base_color = parse_array(line, file);
      } else if (line.find("\"mat_specular_color\"") != std::string::npos) {
        mat_specular_color = parse_array(line, file);
      } else if (line.find("\"mat_specular\"") != std::string::npos) {
        mat_specular = parse_double(line, file);
      } else if (line.find("\"mat_specular_mix\"") != std::string::npos) {
        mat_specular_mix = parse_double(line, file);
      } else if (line.find("\"mat_roughness\"") != std::string::npos) {
        mat_roughness = parse_double(line, file);
      } else if (line.find("\"mat_metallic\"") != std::string::npos) {
        mat_metallic = parse_double(line, file);
      } else if (line.find("\"mat_ior\"") != std::string::npos) {
        mat_ior = parse_double(line, file);
      } else if (line.find("\"mat_alpha\"") != std::string::npos) {
        mat_alpha = parse_double(line, file);
      } else if (line.find("\"mat_texture_filename\"") != std::string::npos) {
        mat_texture_filename = parse_string(line, file);
      } else if (line.find("\"mat_model\"") != std::string::npos) {
        mat_model = parse_string(line, file);
      }
    }
    // CYLINDER
    else if (current_type == "CYLINDER") {
      if (line.find("\"translation\"") != std::string::npos) {
        translation = parse_array(line, file);
      } else if (line.find("\"rotation_euler\"") != std::string::npos) {
        rotation_euler = parse_array(line, file);
      } else if (line.find("\"scale\"") != std::string::npos) {
        // auto pos = line.find(":");
        scale = parse_array(line, file);
      } else if (line.find("\"mat_name\"") != std::string::npos) {
        mat_name = parse_string(line, file);
      } else if (line.find("\"mat_base_color\"") != std::string::npos) {
        mat_base_color = parse_array(line, file);
      } else if (line.find("\"mat_specular_color\"") != std::string::npos) {
        mat_specular_color = parse_array(line, file);
      } else if (line.find("\"mat_specular\"") != std::string::npos) {
        mat_specular = parse_double(line, file);
      } else if (line.find("\"mat_specular_mix\"") != std::string::npos) {
        mat_specular_mix = parse_double(line, file);
      } else if (line.find("\"mat_roughness\"") != std::string::npos) {
        mat_roughness = parse_double(line, file);
      } else if (line.find("\"mat_metallic\"") != std::string::npos) {
        mat_metallic = parse_double(line, file);
      } else if (line.find("\"mat_ior\"") != std::string::npos) {
        mat_ior = parse_double(line, file);
      } else if (line.find("\"mat_alpha\"") != std::string::npos) {
        mat_alpha = parse_double(line, file);
      } else if (line.find("\"mat_texture_filename\"") != std::string::npos) {
        mat_texture_filename = parse_string(line, file);
      } else if (line.find("\"mat_model\"") != std::string::npos) {
        mat_model = parse_string(line, file);
      }
    }
    // PLANE
    else if (current_type == "PLANE") {
      if (line.find("\"translation\"") != std::string::npos) {
        translation = parse_array(line, file);
      } else if (line.find("\"rotation_euler\"") != std::string::npos) {
        rotation_euler = parse_array(line, file);
      } else if (line.find("\"scale\"") != std::string::npos) {
        // auto pos = line.find(":");
        scale = parse_array(line, file);
      } else if (line.find("\"mat_name\"") != std::string::npos) {
        mat_name = parse_string(line, file);
      } else if (line.find("\"mat_base_color\"") != std::string::npos) {
        mat_base_color = parse_array(line, file);
      } else if (line.find("\"mat_specular_color\"") != std::string::npos) {
        mat_specular_color = parse_array(line, file);
      } else if (line.find("\"mat_specular\"") != std::string::npos) {
        mat_specular = parse_double(line, file);
      } else if (line.find("\"mat_specular_mix\"") != std::string::npos) {
        mat_specular_mix = parse_double(line, file);
      } else if (line.find("\"mat_roughness\"") != std::string::npos) {
        mat_roughness = parse_double(line, file);
      } else if (line.find("\"mat_metallic\"") != std::string::npos) {
        mat_metallic = parse_double(line, file);
      } else if (line.find("\"mat_ior\"") != std::string::npos) {
        mat_ior = parse_double(line, file);
      } else if (line.find("\"mat_alpha\"") != std::string::npos) {
        mat_alpha = parse_double(line, file);
      } else if (line.find("\"mat_texture_filename\"") != std::string::npos) {
        mat_texture_filename = parse_string(line, file);
      } else if (line.find("\"mat_model\"") != std::string::npos) {
        mat_model = parse_string(line, file);
      }
    }
    // CUBE
    else if (current_type == "CUBE") {
      if (line.find("\"translation\"") != std::string::npos) {
        translation = parse_array(line, file);
      } else if (line.find("\"rotation_euler\"") != std::string::npos) {
        rotation_euler = parse_array(line, file);
      } else if (line.find("\"scale\"") != std::string::npos) {
        // auto pos = line.find(":");
        scale = parse_array(line, file);
      } else if (line.find("\"mat_name\"") != std::string::npos) {
        mat_name = parse_string(line, file);
      } else if (line.find("\"mat_base_color\"") != std::string::npos) {
        mat_base_color = parse_array(line, file);
      } else if (line.find("\"mat_specular_color\"") != std::string::npos) {
        mat_specular_color = parse_array(line, file);
      } else if (line.find("\"mat_specular\"") != std::string::npos) {
        mat_specular = parse_double(line, file);
      } else if (line.find("\"mat_specular_mix\"") != std::string::npos) {
        mat_specular_mix = parse_double(line, file);
      } else if (line.find("\"mat_roughness\"") != std::string::npos) {
        mat_roughness = parse_double(line, file);
      } else if (line.find("\"mat_metallic\"") != std::string::npos) {
        mat_metallic = parse_double(line, file);
      } else if (line.find("\"mat_ior\"") != std::string::npos) {
        mat_ior = parse_double(line, file);
      } else if (line.find("\"mat_alpha\"") != std::string::npos) {
        mat_alpha = parse_double(line, file);
      } else if (line.find("\"mat_texture_filename\"") != std::string::npos) {
        mat_texture_filename = parse_string(line, file);
      } else if (line.find("\"mat_model\"") != std::string::npos) {
        mat_model = parse_string(line, file);
      }
    }
    // POINT_LIGHT
    else if (current_type == "POINT_LIGHT") {
      if (line.find("\"location\"") != std::string::npos) {
        location = parse_array(line, file);
      } else if (line.find("\"radiant_intensity\"") != std::string::npos) {
        auto pos = line.find(":");
        radiant_intensity = std::stod(trim(line.substr(pos + 1)));
      }
    }
    // CAMERA
    else if (current_type == "CAMERA") {
      if (line.find("\"translation\"") != std::string::npos) {
        translation = parse_array(line, file);
      } else if (line.find("\"rotation_euler\"") != std::string::npos) {
        rotation_euler = parse_array(line, file);
      } else if (line.find("\"focal_length\"") != std::string::npos) {
        auto pos = line.find(":");
        focal_length = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"sensor_width\"") != std::string::npos) {
        auto pos = line.find(":");
        sensor_width = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"sensor_height\"") != std::string::npos) {
        auto pos = line.find(":");
        sensor_height = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"resolution_x\"") != std::string::npos) {
        auto pos = line.find(":");
        resolution_x = std::stoi(trim(line.substr(pos + 1)));
      } else if (line.find("\"resolution_y\"") != std::string::npos) {
        auto pos = line.find(":");
        resolution_y = std::stoi(trim(line.substr(pos + 1)));
      }  // ✅ parse new camera fields
      else if (line.find("\"sensor_fit\"") != std::string::npos) {
        auto pos = line.find(":");
        sensor_fit = trim(line.substr(pos + 1));
        sensor_fit.erase(std::remove(sensor_fit.begin(), sensor_fit.end(), '\"'), sensor_fit.end());
        sensor_fit.erase(std::remove(sensor_fit.begin(), sensor_fit.end(), ','), sensor_fit.end());
      } else if (line.find("\"fov_x_rad\"") != std::string::npos) {
        auto pos = line.find(":");
        fov_x_rad = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"fov_y_rad\"") != std::string::npos) {
        auto pos = line.find(":");
        fov_y_rad = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"shift_x\"") != std::string::npos) {
        auto pos = line.find(":");
        shift_x = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"shift_y\"") != std::string::npos) {
        auto pos = line.find(":");
        shift_y = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"clip_start\"") != std::string::npos) {
        auto pos = line.find(":");
        clip_start = std::stod(trim(line.substr(pos + 1)));
      } else if (line.find("\"clip_end\"") != std::string::npos) {
        auto pos = line.find(":");
        clip_end = std::stod(trim(line.substr(pos + 1)));
      }

      // ✅ begin reading matrix_world
      else if (line.find("\"matrix_world\"") != std::string::npos) {
        matrix_world_pending = true;
        matrix_row_index = 0;
      } else if (matrix_world_pending) {
        if (line.find("[") != std::string::npos) {
          auto row_values = parse_array(line, file);
          if (row_values.size() == 4 && matrix_row_index < 4) {
            for (int i = 0; i < 4; i++) matrix_world[matrix_row_index][i] = row_values[i];
            matrix_row_index++;
          }
        }
        if (line.find("]") != std::string::npos && matrix_row_index >= 4) {
          matrix_world_pending = false;
        }
      }
    }

    // End of object
    if (line == "}" || line == "},") {
      if (!current_type.empty() && !current_name.empty()) {
        if (current_type == "SPHERE" || current_type == "CYLINDER" || current_type == "PLANE" ||
            current_type == "CUBE") {
          // build material
          auto mat = std::make_shared<Material>();
          mat->name = mat_name;
          mat->base_color = Colour(mat_base_color[0], mat_base_color[1], mat_base_color[2]);
          mat->specular_color =
              Colour(mat_specular_color[0], mat_specular_color[1], mat_specular_color[2]);
          mat->specular = mat_specular;
          mat->specular_mix = mat_specular_mix;
          mat->roughness = mat_roughness;
          mat->metallic = mat_metallic;
          mat->ior = mat_ior;
          mat->alpha = mat_alpha;
          mat->texture_filename = mat_texture_filename;
          mat->model = mat_model;

          std::cout << "ds-mat_texture_filename: " << mat_texture_filename << "\n";

          // load texture if filename provided
          if (!mat->texture_filename.empty()) {
            std::string full_path = "../Textures/" + mat->texture_filename;

            // std::cout << "ds-full-path: " << full_path << "\n";

            mat->albedo_texture = std::make_shared<Texture>(full_path);

            // std::cout << "ds: printing material props\n";
            mat->print();
          }

          // add material to scene
          scene.add_material(mat);

          if (current_type == "SPHERE") {
            scene.shapes.push_back(std::make_shared<Sphere>(
                current_name, next_shape_id++, translation, rotation_euler, scale, mat.get()));
          } else if (current_type == "CYLINDER") {
            scene.shapes.push_back(std::make_shared<Cylinder>(
                current_name, next_shape_id++, translation, rotation_euler, scale, mat.get()));
          } else if (current_type == "PLANE") {
            scene.shapes.push_back(std::make_shared<Plane>(
                current_name, next_shape_id++, translation, rotation_euler, scale, mat.get()));
          } else if (current_type == "CUBE") {
            scene.shapes.push_back(std::make_shared<Cube>(
                current_name, next_shape_id++, translation, rotation_euler, scale, mat.get()));
          }
        }

        else if (current_type == "CAMERA") {
          std::cout << "Creating object: CAMERA" << std::endl;
          scene.camera =
              Camera(current_name, translation, rotation_euler, focal_length, sensor_width,
                     sensor_height, resolution_x, resolution_y, sensor_fit, fov_x_rad, fov_y_rad,
                     shift_x, shift_y, clip_start, clip_end, matrix_world);
          std::cout << "Created object: CAMERA" << std::endl;
        } else if (current_type == "POINT_LIGHT") {
          scene.point_lights.push_back(
              std::make_shared<PointLight>(current_name, location, radiant_intensity));
        }

        // Reset fields
        current_type.clear();
        current_name.clear();
        location.clear();
        translation.clear();
        rotation_euler.clear();
        scale.clear();
        radiant_intensity = focal_length = sensor_width = sensor_height = 0.0;
        resolution_x = resolution_y = 0;
        sensor_fit.clear();
        fov_x_rad = fov_y_rad = shift_x = shift_y = 0.0;
        clip_start = clip_end = 0.0;
        matrix_world = {};
        mat_name = "";
        mat_base_color = {1.0, 1.0, 1.0};
        mat_specular_color = {1.0, 1.0, 1.0};
        mat_specular = 0.5;
        mat_specular_mix = 0.5;
        mat_roughness = 0.5;
        mat_metallic = 0.0;
        mat_ior = 1.45;
        mat_alpha = 1.0;
        mat_texture_filename = "";
        mat_model = "";
      }
    }
  }

  if (scene.shapes.empty()) {
    std::cout << "⚠️ No shapes found in the scene.\n";
  } else {
    std::cout << "✅ Scene loaded successfully. Shapes: " << scene.shapes.size() << "\n";
  }

  return scene;
}
