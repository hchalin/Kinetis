#pragma once

namespace kinetis {
  struct Vector3 {
    float x;
    float y;
    float z;

    bool operator==(const Vector3 &other) const
    {
      return ((x == other.x) && (y == other.y) && (z == other.z));
    }
  };

  struct Quaternion {
    float w;
    float x;
    float y;
    float z;
  };

  struct alignas(16) Matrix4x4 {
    float columns[4][4]{};
  };

  struct Transform {
    Vector3 position{0.0F, 0.0F, 0.0F};
    Quaternion orientation{1.0F, 0.0F, 0.0F, 0.0F};
    Vector3 scale{1.0F, 1.0F, 1.0F};

    [[nodiscard]] Matrix4x4 modelMatrix() const;
  };

  Vector3 subtract(Vector3 lhs, Vector3 rhs);

  float dot(Vector3 lhs, Vector3 rhs);

  Vector3 cross(Vector3 lhs, Vector3 rhs);

  Vector3 normalize(Vector3 value);

  Matrix4x4 identityMatrix();

  Matrix4x4 multiply(const Matrix4x4 &lhs, const Matrix4x4 &rhs);

  Matrix4x4 makeLookAtMatrix(Vector3 position, Vector3 target, Vector3 worldUp);

  Matrix4x4 makePerspectiveMatrix(float fieldOfViewRadians,
                                  float aspectRatio,
                                  float nearPlane,
                                  float farPlane);

  Matrix4x4 makeModelMatrix(Vector3 position, Quaternion orientation, Vector3 scale = {1.0F, 1.0F, 1.0F});
}
