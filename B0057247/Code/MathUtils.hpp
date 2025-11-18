#ifndef MATH_UTILS_HPP
#define MATH_UTILS_HPP

#include <cmath>
#include <random>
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

inline bool refract(const std::vector<double>& incident, const std::vector<double>& normal,
                    double eta,                          // n1/n2
                    std::vector<double>& refracted_out)  // OUTPUT
{
  double cosi = std::clamp(dot(incident, normal), -1.0, 1.0);
  double k = 1.0 - eta * eta * (1.0 - cosi * cosi);

  if (k < 0.0) {
    return false;  // total internal reflection
  }

  // r = η * I − (η * cosi + sqrt(k)) * N
  std::vector<double> term1 = scale(incident, eta);
  std::vector<double> term2 = scale(normal, eta * cosi + std::sqrt(k));

  refracted_out = subtract(term1, term2);
  return true;
}

inline double fresnel_schlick(double cos_theta, double ior) {
  // Clamp input to valid range
  cos_theta = std::clamp(cos_theta, -1.0, 1.0);

  // Compute base reflectivity F₀ = ((n1 - n2) / (n1 + n2))²
  double r0 = (1.0 - ior) / (1.0 + ior);
  r0 = r0 * r0;

  // Schlick approximation: F = F0 + (1 - F0)*(1 - cosθ)^5
  return r0 + (1.0 - r0) * std::pow(1.0 - std::abs(cos_theta), 5.0);
}

inline double gen_random_real_in_0_to_1() {
  // generates random real in [0,1)
  static std::uniform_real_distribution<double> dist(0.0, 1.0);
  static std::mt19937 gen(std::random_device{}());
  return dist(gen);
}

}  // namespace MathUtils

#endif
