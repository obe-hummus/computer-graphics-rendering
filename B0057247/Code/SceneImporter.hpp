#ifndef SCENE_IMPORTER_HPP
#define SCENE_IMPORTER_HPP

#include <memory>
#include <string>
#include <vector>

#include "SceneObject.hpp"

bool load_scene_from_file(const std::string& filename,
                          std::vector<std::shared_ptr<SceneObject>>& scene_objects);

#endif