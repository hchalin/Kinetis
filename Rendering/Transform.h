#pragma once

namespace kinetis {
    struct Vector3 {
        float x;
        float y;
        float z;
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

    Matrix4x4 identityMatrix();
    Matrix4x4 multiply(const Matrix4x4 &lhs, const Matrix4x4 &rhs);
    Matrix4x4 makeModelMatrix(Vector3 position, Quaternion orientation, Vector3 scale = {1.0F, 1.0F, 1.0F});
}
