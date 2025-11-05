#include "Camera.hpp"

#include <cmath>
#include <iostream>

#include "Cylinder.hpp"
#include "MathUtils.hpp"
#include "Ray.hpp"

// Camera::Camera(const std::string& name, const std::vector<double>& translation_,
//                const std::vector<double>& rotation_euler_, double focal_length_,
//                double sensor_width_, double sensor_height_, int resolution_x_, int resolution_y_)
//     : name(name),
//       translation(translation_),
//       rotation_euler(rotation_euler_),
//       focal_length(focal_length_),
//       sensor_width(sensor_width_),
//       sensor_height(sensor_height_),
//       resolution_x(resolution_x_),
//       resolution_y(resolution_y_) {
//   transform = Transform(translation, rotation_euler, {1.0, 1.0, 1.0});
// }

Camera::Camera(const std::string& name_, const std::vector<double>& translation_,
               const std::vector<double>& rotation_euler_, double focal_length_,
               double sensor_width_, double sensor_height_, int resolution_x_, int resolution_y_,
               const std::string& sensor_fit_, double fov_x_rad_, double fov_y_rad_,
               double shift_x_, double shift_y_, double clip_start_, double clip_end_,
               const std::array<std::array<double, 4>, 4>& matrix_world_)
    : name(name_),
      translation(translation_),
      rotation_euler(rotation_euler_),
      focal_length(focal_length_),
      sensor_width(sensor_width_),
      sensor_height(sensor_height_),
      resolution_x(resolution_x_),
      resolution_y(resolution_y_),
      sensor_fit(sensor_fit_),
      fov_x_rad(fov_x_rad_),
      fov_y_rad(fov_y_rad_),
      shift_x(shift_x_),
      shift_y(shift_y_),
      clip_start(clip_start_),
      clip_end(clip_end_),
      matrix_world(matrix_world_) {
  // ✅ Transform still initialized for now
  // (We will later replace this with direct use of matrix_world)
  transform = Transform(translation, rotation_euler, {1.0, 1.0, 1.0});
}

Ray Camera::pixel_to_ray(float px, float py) const {
  double u = (px + 0.5) / resolution_x;
  double v = (py + 0.5) / resolution_y;

  // Camera-space ray direction using Blender's exported FOV
  double x_cam = (2.0 * u - 1.0 + shift_x) * std::tan(fov_x_rad * 0.5);
  double y_cam = (1.0 - 2.0 * v + shift_y) * std::tan(fov_y_rad * 0.5);
  // double z_cam = -1.0;  // Blender forward
  double z_cam = 1.0;

  std::vector<double> dir_cam = {x_cam, y_cam, z_cam};
  dir_cam = MathUtils::normalize(dir_cam);

  // === Extract axes from matrix_world columns ===
  std::vector<double> right = {matrix_world[0][0], matrix_world[1][0], matrix_world[2][0]};
  std::vector<double> up = {matrix_world[0][1], matrix_world[1][1], matrix_world[2][1]};
  std::vector<double> forward = {matrix_world[0][2], matrix_world[1][2], matrix_world[2][2]};

  // === Adjust axis conventions ===
  forward = MathUtils::scale(forward, -1.0);  // Look into scene (+forward)

  // === Convert camera-local to world-space direction ===
  std::vector<double> dir_world = MathUtils::add(
      MathUtils::add(MathUtils::scale(right, dir_cam[0]), MathUtils::scale(up, dir_cam[1])),
      MathUtils::scale(forward, dir_cam[2]));

  dir_world = MathUtils::normalize(dir_world);
  // Ray origin
  std::vector<double> origin_world = {matrix_world[0][3], matrix_world[1][3], matrix_world[2][3]};

  return Ray("PixelRay", origin_world, dir_world);
}

void Camera::print() const {
  std::cout << "Camera: " << name << "\n"
            << "  translation: (" << translation[0] << ", " << translation[1] << ", "
            << translation[2] << ")\n"
            << "  rotation_euler: (" << rotation_euler[0] << ", " << rotation_euler[1] << ", "
            << rotation_euler[2] << ")\n"
            << "  sensor_width: " << sensor_width << " mm\n"
            << "  sensor_height: " << sensor_height << " mm\n"
            << "  focal_length: " << focal_length << " mm\n"
            << "  resolution: " << resolution_x << " x " << resolution_y << "\n"
            << "  sensor_fit: " << sensor_fit << "\n"
            << "  fov_x_rad: " << fov_x_rad << " rad\n"
            << "  fov_y_rad: " << fov_y_rad << " rad\n"
            << "  shift_x: " << shift_x << "\n"
            << "  shift_y: " << shift_y << "\n"
            << "  clip_start: " << clip_start << "\n"
            << "  clip_end: " << clip_end << "\n"
            << "  matrix_world:\n";

  for (int r = 0; r < 4; ++r) {
    std::cout << "    [ ";
    for (int c = 0; c < 4; ++c) {
      std::cout << matrix_world[r][c];
      if (c < 3) std::cout << ", ";
    }
    std::cout << " ]\n";
  }

  std::cout << "\n";
}
