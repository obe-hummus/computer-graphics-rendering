#pragma once
#include <memory>
#include <vector>

#include "AABB.hpp"
#include "Hit.hpp"
#include "Ray.hpp"
#include "Shape.hpp"

struct BVHNode {
  AABB box;
  std::unique_ptr<BVHNode> left;
  std::unique_ptr<BVHNode> right;
  std::vector<Shape*> shapes;  // Only non-empty at leaf nodes
};

std::unique_ptr<BVHNode> buildBVH(std::vector<Shape*>& shapes, int maxShapesPerLeaf = 2);

bool intersectBVH(const BVHNode* node, const Ray& ray, Hit& closestHit, double& closestDist);