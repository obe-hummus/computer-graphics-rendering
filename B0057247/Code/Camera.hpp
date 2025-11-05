#pragma once
#include <string>
#include <vector>

#include "Ray.hpp"
#include "SceneObject.hpp"
#include "Transforms.hpp"

// class Cylinder;  // forward declaration

class Camera : public SceneObject {
 public:
  std::string name;
  std::vector<double> translation;
  std::vector<double> rotation_euler;
  Transform transform;

  // lens / sensor settings
  double focal_length;
  double sensor_width;
  double sensor_height;

  // resolution
  int resolution_x;
  int resolution_y;

  // new Blender-accurate projection properties
  std::string sensor_fit;  // "AUTO", "HORIZONTAL", "VERTICAL"
  double fov_x_rad;        // Blender export: horizontal FOV in radians
  double fov_y_rad;        // Blender export: vertical FOV in radians
  double shift_x;          // Blender lens shift X
  double shift_y;          // Blender lens shift Y
  double clip_start;       // Near clip plane
  double clip_end;         // Far clip plane

  // full camera world transform matrix from Blender
  std::array<std::array<double, 4>, 4> matrix_world;

  Camera();
  // Camera(const std::string& name, const std::vector<double>& translation,
  //        const std::vector<double>& rotation_euler, double focal_length, double sensor_width,
  //        double sensor_height, int resolution_x, int resolution_y);

  Camera(const std::string& name, const std::vector<double>& translation,
         const std::vector<double>& rotation_euler, double focal_length, double sensor_width,
         double sensor_height, int resolution_x, int resolution_y, const std::string& sensor_fit,
         double fov_x_rad, double fov_y_rad, double shift_x, double shift_y, double clip_start,
         double clip_end, const std::array<std::array<double, 4>, 4>& matrix_world);

  Ray pixel_to_ray(float px, float py) const;

  void print() const override;
};