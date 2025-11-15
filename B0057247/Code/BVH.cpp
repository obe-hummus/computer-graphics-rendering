#include "BVH.hpp"

#include <algorithm>
#include <cassert>

std::unique_ptr<BVHNode> buildBVH(std::vector<Shape*>& shapes, int maxShapesPerLeaf) {
  assert(!shapes.empty());

  auto node = std::make_unique<BVHNode>();

  // Compute the bounding box of all shapes in this node
  for (auto* s : shapes) {
    node->box.expand(s->bounding_box());
  }

  // If few shapes, make this a leaf
  if (shapes.size() <= maxShapesPerLeaf) {
    node->shapes = shapes;
    return node;
  }

  // Find the longest axis to split
  std::array<double, 3> diag = {node->box.max[0] - node->box.min[0],
                                node->box.max[1] - node->box.min[1],
                                node->box.max[2] - node->box.min[2]};

  int axis = (diag[1] > diag[0]) ? 1 : 0;
  if (diag[2] > diag[axis]) axis = 2;

  // Sort shapes by bounding box center along chosen axis
  std::sort(shapes.begin(), shapes.end(), [axis](const Shape* a, const Shape* b) {
    auto ca = (a->bounding_box().min[axis] + a->bounding_box().max[axis]) * 0.5;
    auto cb = (b->bounding_box().min[axis] + b->bounding_box().max[axis]) * 0.5;
    return ca < cb;
  });

  // Split list into two halves
  size_t mid = shapes.size() / 2;
  std::vector<Shape*> leftShapes(shapes.begin(), shapes.begin() + mid);
  std::vector<Shape*> rightShapes(shapes.begin() + mid, shapes.end());

  // Recursively build subtrees
  node->left = buildBVH(leftShapes, maxShapesPerLeaf);
  node->right = buildBVH(rightShapes, maxShapesPerLeaf);

  return node;
}

// ✅ Recursive ray intersection
bool intersectBVH(const BVHNode* node, const Ray& ray, Hit& closestHit, double& closestDist) {
  // if (!node->box.intersect(ray, 0.0, closestDist)) return false;
  if (!node->box.intersect(ray, -std::numeric_limits<double>::infinity(),
                           std::numeric_limits<double>::infinity()))
    return false;

  bool hitAnything = false;

  if (!node->left && !node->right) {
    for (auto* the_shape : node->shapes) {
      Hit candidate("candidate", ray, the_shape);
      if (the_shape->intersect(candidate)) {
        if (candidate.distance_along_ray < closestDist) {
          closestDist = candidate.distance_along_ray;
          closestHit = candidate;
          hitAnything = true;
        }
      }
    }
    return hitAnything;
  }

  bool hitLeft = false, hitRight = false;
  if (node->left) hitLeft = intersectBVH(node->left.get(), ray, closestHit, closestDist);

  if (node->right) hitRight = intersectBVH(node->right.get(), ray, closestHit, closestDist);

  return hitLeft || hitRight;
}