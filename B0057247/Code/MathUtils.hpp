#ifndef MATH_UTILS_HPP
#define MATH_UTILS_HPP

#include <cmath>
#include <vector>

namespace MathUtils {
inline std::vector<double> add(const std::vector<double>& a, const std::vector<double>& b) {
  return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
}

inline std::vector<double> subtract(const std::vector<double>& a, const std::vector<double>& b) {
  return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

inline std::vector<double> scale(const std::vector<double>& v, double s) {
  return {v[0] * s, v[1] * s, v[2] * s};
}

inline std::vector<double> cross(const std::vector<double>& a, const std::vector<double>& b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

inline double dot(const std::vector<double>& a, const std::vector<double>& b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

inline double length(const std::vector<double>& v) { return std::sqrt(dot(v, v)); }

inline std::vector<double> normalize(const std::vector<double>& v) {
  double len = length(v);
  if (len == 0.0) return {0.0, 0.0, 0.0};
  return {v[0] / len, v[1] / len, v[2] / len};
}

inline std::vector<double> reflect(const std::vector<double>& incident,
                                   const std::vector<double>& normal) {
  double d = dot(incident, normal);
  return subtract(incident, scale(normal, 2.0 * d));
}

}  // namespace MathUtils

#endif
