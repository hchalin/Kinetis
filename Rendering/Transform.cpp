#include "Transform.h"

#include <cmath>

namespace kinetis {
    Matrix4x4 identityMatrix() {
        Matrix4x4 result{};
        result.columns[0][0] = 1.0F;
        result.columns[1][1] = 1.0F;
        result.columns[2][2] = 1.0F;
        result.columns[3][3] = 1.0F;
        return result;
    }

    Matrix4x4 makeModelMatrix(Vector3 position, Quaternion orientation) {
        const auto norm = orientation.w * orientation.w + orientation.x * orientation.x +
                          orientation.y * orientation.y + orientation.z * orientation.z;
        if (norm <= 0.0F) {
            orientation = {1.0F, 0.0F, 0.0F, 0.0F};
        } else {
            const auto inverseLength = 1.0F / std::sqrt(norm);
            orientation.w *= inverseLength;
            orientation.x *= inverseLength;
            orientation.y *= inverseLength;
            orientation.z *= inverseLength;
        }

        const auto w = orientation.w;
        const auto x = orientation.x;
        const auto y = orientation.y;
        const auto z = orientation.z;

        auto result = identityMatrix();
        result.columns[0][0] = 1.0F - 2.0F * (y * y + z * z);
        result.columns[0][1] = 2.0F * (x * y + w * z);
        result.columns[0][2] = 2.0F * (x * z - w * y);
        result.columns[1][0] = 2.0F * (x * y - w * z);
        result.columns[1][1] = 1.0F - 2.0F * (x * x + z * z);
        result.columns[1][2] = 2.0F * (y * z + w * x);
        result.columns[2][0] = 2.0F * (x * z + w * y);
        result.columns[2][1] = 2.0F * (y * z - w * x);
        result.columns[2][2] = 1.0F - 2.0F * (x * x + y * y);
        result.columns[3][0] = position.x;
        result.columns[3][1] = position.y;
        result.columns[3][2] = position.z;
        return result;
    }
}
