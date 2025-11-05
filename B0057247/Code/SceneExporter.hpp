#pragma once
#include <memory>
#include <string>
#include <vector>

#include "SceneObject.hpp"

bool export_scene_to_file(const std::string& filename,
                          const std::vector<std::shared_ptr<SceneObject>>& scene_objects);