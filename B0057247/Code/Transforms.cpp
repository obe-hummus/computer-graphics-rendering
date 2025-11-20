#include "Transforms.hpp"

#include <cmath>

#include "MathUtils.hpp"

// --- Matrix * Matrix (4x4) ---
Mat4 mat4Multiply(const Mat4& A, const Mat4& B) {
  Mat4 R{};
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      R.m[i][j] = A.m[i][0] * B.m[0][j] + A.m[i][1] * B.m[1][j] + A.m[i][2] * B.m[2][j] +
                  A.m[i][3] * B.m[3][j];
    }
  }
  return R;
}

// --- Matrix * Vector (4x1 → vec3) ---
std::vector<double> mat4MultiplyVec(const Mat4& M, const std::vector<double>& v) {
  // Assume v = (x, y, z), w = 1
  std::vector<double> r(3, 0.0);
  double x = v[0], y = v[1], z = v[2];

  r[0] = M.m[0][0] * x + M.m[0][1] * y + M.m[0][2] * z + M.m[0][3];
  r[1] = M.m[1][0] * x + M.m[1][1] * y + M.m[1][2] * z + M.m[1][3];
  r[2] = M.m[2][0] * x + M.m[2][1] * y + M.m[2][2] * z + M.m[2][3];

  return r;
}

// --- Direction Transform (ignore translation) ---
std::vector<double> mat4MultiplyDir(const Mat4& M, const std::vector<double>& v) {
  std::vector<double> r(3, 0.0);
  double x = v[0], y = v[1], z = v[2];

  r[0] = M.m[0][0] * x + M.m[0][1] * y + M.m[0][2] * z;
  r[1] = M.m[1][0] * x + M.m[1][1] * y + M.m[1][2] * z;
  r[2] = M.m[2][0] * x + M.m[2][1] * y + M.m[2][2] * z;

  return r;
}

// --- 3x3 Matrix * Vector ---
std::vector<double> mat3MultiplyVec(const Mat3& M, const std::vector<double>& v) {
  std::vector<double> r(3, 0.0);
  for (int i = 0; i < 3; ++i) {
    r[i] = M.m[i][0] * v[0] + M.m[i][1] * v[1] + M.m[i][2] * v[2];
  }
  return r;
}

// --- 3x3 Transpose ---
Mat3 mat3Transpose(const Mat3& M) {
  Mat3 R{};
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) R.m[i][j] = M.m[j][i];
  return R;
}

// --- Make Translation Matrix ---
Mat4 makeTranslation(const std::vector<double>& T) {
  Mat4 M{};
  M.m = {std::array<double, 4>{1, 0, 0, T[0]}, std::array<double, 4>{0, 1, 0, T[1]},
         std::array<double, 4>{0, 0, 1, T[2]}, std::array<double, 4>{0, 0, 0, 1}};
  return M;
}

// --- Make Rotation XYZ (Blender style: X then Y then Z) ---
Mat4 makeRotationXYZ(const std::vector<double>& euler) {
  double cx = cos(euler[0]), sx = sin(euler[0]);
  double cy = cos(euler[1]), sy = sin(euler[1]);
  double cz = cos(euler[2]), sz = sin(euler[2]);

  // Rot X
  Mat4 Rx{};
  Rx.m = {std::array<double, 4>{1, 0, 0, 0}, std::array<double, 4>{0, cx, -sx, 0},
          std::array<double, 4>{0, sx, cx, 0}, std::array<double, 4>{0, 0, 0, 1}};

  // Rot Y
  Mat4 Ry{};
  Ry.m = {std::array<double, 4>{cy, 0, sy, 0}, std::array<double, 4>{0, 1, 0, 0},
          std::array<double, 4>{-sy, 0, cy, 0}, std::array<double, 4>{0, 0, 0, 1}};

  // Rot Z
  Mat4 Rz{};
  Rz.m = {std::array<double, 4>{cz, -sz, 0, 0}, std::array<double, 4>{sz, cz, 0, 0},
          std::array<double, 4>{0, 0, 1, 0}, std::array<double, 4>{0, 0, 0, 1}};

  // Final blender-style: R = Rz * Ry * Rx
  Mat4 R = mat4Multiply(mat4Multiply(Rz, Ry), Rx);

  // Blender camera points along -Z
  // R.m[0][2] *= -1.0;
  // R.m[1][2] *= -1.0;
  // R.m[2][2] *= -1.0;

  return R;
}

// --- Make Scale Matrix ---
Mat4 makeScale(const std::vector<double>& S) {
  Mat4 M{};
  M.m = {std::array<double, 4>{S[0], 0, 0, 0}, std::array<double, 4>{0, S[1], 0, 0},
         std::array<double, 4>{0, 0, S[2], 0}, std::array<double, 4>{0, 0, 0, 1}};
  return M;
}
Mat4 makeTranslationInv(const std::vector<double>& T) {
  Mat4 M{};
  M.m = {std::array<double, 4>{1, 0, 0, -T[0]}, std::array<double, 4>{0, 1, 0, -T[1]},
         std::array<double, 4>{0, 0, 1, -T[2]}, std::array<double, 4>{0, 0, 0, 1}};
  return M;
}

Mat4 makeRotationXYZInv(const std::vector<double>& euler) {
  // inverse(R) = R^T; build R and transpose “by construction”
  double cx = cos(euler[0]), sx = sin(euler[0]);
  double cy = cos(euler[1]), sy = sin(euler[1]);
  double cz = cos(euler[2]), sz = sin(euler[2]);

  // R = Rz * Ry * Rx (as before)
  Mat4 Rx{}, Ry{}, Rz{};
  Rx.m = {std::array<double, 4>{1, 0, 0, 0}, std::array<double, 4>{0, cx, -sx, 0},
          std::array<double, 4>{0, sx, cx, 0}, std::array<double, 4>{0, 0, 0, 1}};
  Ry.m = {std::array<double, 4>{cy, 0, sy, 0}, std::array<double, 4>{0, 1, 0, 0},
          std::array<double, 4>{-sy, 0, cy, 0}, std::array<double, 4>{0, 0, 0, 1}};
  Rz.m = {std::array<double, 4>{cz, -sz, 0, 0}, std::array<double, 4>{sz, cz, 0, 0},
          std::array<double, 4>{0, 0, 1, 0}, std::array<double, 4>{0, 0, 0, 1}};

  Mat4 R = mat4Multiply(mat4Multiply(Rz, Ry), Rx);

  // transpose(R) (only upper-left 3x3 + keep last row/col affine)
  Mat4 Rt{};
  Rt.m = {std::array<double, 4>{R.m[0][0], R.m[1][0], R.m[2][0], 0},
          std::array<double, 4>{R.m[0][1], R.m[1][1], R.m[2][1], 0},
          std::array<double, 4>{R.m[0][2], R.m[1][2], R.m[2][2], 0},
          std::array<double, 4>{0, 0, 0, 1}};
  return Rt;
}

Mat4 makeScaleInv(const std::vector<double>& S) {
  Mat4 M{};
  double sx = (S[0] != 0.0) ? 1.0 / S[0] : 0.0;
  double sy = (S[1] != 0.0) ? 1.0 / S[1] : 0.0;
  double sz = (S[2] != 0.0) ? 1.0 / S[2] : 0.0;

  M.m = {std::array<double, 4>{sx, 0, 0, 0}, std::array<double, 4>{0, sy, 0, 0},
         std::array<double, 4>{0, 0, sz, 0}, std::array<double, 4>{0, 0, 0, 1}};
  return M;
}

Mat4 mat4InverseTRS(const std::vector<double>& translation, const std::vector<double>& euler,
                    const std::vector<double>& scaleVec) {
  // For M = T * R * S  (column-vector style application with our row-major storage)
  // inverse(M) = inverse(S) * inverse(R) * inverse(T)
  Mat4 Sinv = makeScaleInv(scaleVec);
  Mat4 Rinv = makeRotationXYZInv(euler);
  Mat4 Tinv = makeTranslationInv(translation);

  return mat4Multiply(mat4Multiply(Sinv, Rinv), Tinv);
  // return mat4Multiply(Tinv, mat4Multiply(Sinv, Rinv));
}

Mat3 mat3FromMat4RS(const Mat4& M) {
  // upper-left 3x3
  Mat3 R{};
  R.m[0][0] = M.m[0][0];
  R.m[0][1] = M.m[0][1];
  R.m[0][2] = M.m[0][2];
  R.m[1][0] = M.m[1][0];
  R.m[1][1] = M.m[1][1];
  R.m[1][2] = M.m[1][2];
  R.m[2][0] = M.m[2][0];
  R.m[2][1] = M.m[2][1];
  R.m[2][2] = M.m[2][2];
  return R;
}

Mat3 mat3Multiply(const Mat3& A, const Mat3& B) {
  Mat3 R{};
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j)
      R.m[i][j] = A.m[i][0] * B.m[0][j] + A.m[i][1] * B.m[1][j] + A.m[i][2] * B.m[2][j];
  return R;
}

Transform::Transform(const std::vector<double>& translation, const std::vector<double>& euler,
                     const std::vector<double>& scaleVec) {
  // Build M = T * R * S
  Mat4 T = makeTranslation(translation);
  Mat4 R = makeRotationXYZ(euler);
  Mat4 S = makeScale(scaleVec);

  M = mat4Multiply(mat4Multiply(T, R), S);

  // Build inverse using TRS inverse
  M_inv = mat4InverseTRS(translation, euler, scaleVec);

  // Inverse(RS) upper-left 3x3 is S^{-1} * R^T; its transpose → R * S^{-T} = R * S^{-1} (diag)
  // Build R3 and S_inv3 explicitly for clarity:
  Mat3 R3{};
  R3.m[0][0] = R.m[0][0];
  R3.m[0][1] = R.m[0][1];
  R3.m[0][2] = R.m[0][2];
  R3.m[1][0] = R.m[1][0];
  R3.m[1][1] = R.m[1][1];
  R3.m[1][2] = R.m[1][2];
  R3.m[2][0] = R.m[2][0];
  R3.m[2][1] = R.m[2][1];
  R3.m[2][2] = R.m[2][2];

  Mat3 S_inv3{};
  double sx = (scaleVec[0] != 0.0) ? 1.0 / scaleVec[0] : 0.0;
  double sy = (scaleVec[1] != 0.0) ? 1.0 / scaleVec[1] : 0.0;
  double sz = (scaleVec[2] != 0.0) ? 1.0 / scaleVec[2] : 0.0;
  S_inv3.m = {std::array<double, 3>{sx, 0, 0}, std::array<double, 3>{0, sy, 0},
              std::array<double, 3>{0, 0, sz}};

  N = mat3Multiply(R3, S_inv3);

  Mat3 S3{};
  S3.m = {{{{scaleVec[0], 0, 0}}, {{0, scaleVec[1], 0}}, {{0, 0, scaleVec[2]}}}};

  Mat3 R3_T = mat3Transpose(R3);
  N_inv = mat3Multiply(S3, R3_T);
}

std::vector<double> transformPoint(const Transform& tr, const std::vector<double>& p,
                                   bool toLocal) {
  return toLocal ? mat4MultiplyVec(tr.M_inv, p) : mat4MultiplyVec(tr.M, p);
}

std::vector<double> transformDirection(const Transform& tr, const std::vector<double>& d,
                                       bool toLocal) {
  return toLocal ? mat4MultiplyDir(tr.M_inv, d) : mat4MultiplyDir(tr.M, d);
}

std::vector<double> transformNormal(const Transform& tr, const std::vector<double>& n) {
  // Apply N then normalize
  auto nw = mat3MultiplyVec(tr.N, n);
  return MathUtils::normalize(nw);
}

std::vector<double> transformNormalInverse(const Transform& tr, const std::vector<double>& n) {
  auto nl = mat3MultiplyVec(tr.N_inv, n);
  return MathUtils::normalize(nl);
}
