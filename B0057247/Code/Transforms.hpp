#pragma once
#include <array>
#include <vector>

// --- Basic matrix structs ---
struct Mat4 {
  std::array<std::array<double, 4>, 4> m{};
};

struct Mat3 {
  std::array<std::array<double, 3>, 3> m{};
};

// ---- Composite Transform stored per-shape ----
struct Transform {
  Mat4 M;      // local -> world  (T * R * S)
  Mat4 M_inv;  // world -> local  (S^-1 * R^T * T^-1)
  Mat3 N;      // normal matrix   (R * S^-1)
  Mat3 N_inv;  // world -> local normal matrix (S * R^T), inverse of N

  Transform() {}
  Transform(const std::vector<double>& translation, const std::vector<double>& rotationEuler,
            const std::vector<double>& scaleVec);
};

// ---- Apply transforms ----
std::vector<double> transformPoint(const Transform& tr, const std::vector<double>& p, bool toLocal);

std::vector<double> transformDirection(const Transform& tr, const std::vector<double>& d,
                                       bool toLocal);

std::vector<double> transformNormal(const Transform& tr, const std::vector<double>& n);

std::vector<double> transformNormalInverse(const Transform& tr, const std::vector<double>& n);

// --- Matrix operations ---
Mat4 mat4Multiply(const Mat4& A, const Mat4& B);
std::vector<double> mat4MultiplyVec(const Mat4& M, const std::vector<double>& v);

Mat3 mat3Multiply(const Mat3& A, const Mat3& B);
std::vector<double> mat3MultiplyVec(const Mat3& M, const std::vector<double>& v);

Mat3 mat3Transpose(const Mat3& M);

// --- Build matrices from TRS parameters ---
Mat4 makeTranslation(const std::vector<double>& T);
Mat4 makeRotationXYZ(const std::vector<double>& euler);
Mat4 makeScale(const std::vector<double>& S);

// ---- Inverse helpers for TRS (affine) ----
Mat4 makeTranslationInv(const std::vector<double>& T);
Mat4 makeRotationXYZInv(const std::vector<double>& euler);  // transpose of R
Mat4 makeScaleInv(const std::vector<double>& S);

// Full affine inverse for M = T*R*S
Mat4 mat4InverseTRS(const std::vector<double>& translation, const std::vector<double>& euler,
                    const std::vector<double>& scaleVec);

// 3x3 helpers
Mat3 mat3FromMat4RS(const Mat4& M);  // take upper-left 3x3
Mat3 mat3Multiply(const Mat3& A, const Mat3& B);
