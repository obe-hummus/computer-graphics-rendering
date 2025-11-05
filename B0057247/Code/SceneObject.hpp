#pragma once

class SceneObject {
 public:
  virtual ~SceneObject() = default;
  virtual void print() const = 0;
};