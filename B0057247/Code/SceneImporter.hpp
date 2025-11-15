#ifndef SCENE_IMPORTER_HPP
#define SCENE_IMPORTER_HPP

#include <memory>
#include <string>
#include <vector>

#include "Scene.hpp"

Scene load_scene_from_file(const std::string& filename);

#endif