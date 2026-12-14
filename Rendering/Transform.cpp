#include "Transform.h"

#include <cmath>
#include <stdexcept>

namespace kinetis {
    Vector3 subtract(Vector3 lhs, Vector3 rhs) {
        return {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
    }

    float dot(Vector3 lhs, Vector3 rhs) {
        return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
    }

    Vector3 cross(Vector3 lhs, Vector3 rhs) {
        return {
            lhs.y * rhs.z - lhs.z * rhs.y,
            lhs.z * rhs.x - lhs.x * rhs.z,
            lhs.x * rhs.y - lhs.y * rhs.x,
        };
    }

    Vector3 normalize(Vector3 value) {
        const auto length = std::sqrt(dot(value, value));
        if (!std::isfinite(length) || length <= 0.0F) {
            throw std::invalid_argument("Cannot normalize a zero-length or non-finite vector.");
        }
        return {value.x / length, value.y / length, value.z / length};
    }

    Matrix4x4 identityMatrix() {
        Matrix4x4 result{};
        result.columns[0][0] = 1.0F;
        result.columns[1][1] = 1.0F;
        result.columns[2][2] = 1.0F;
        result.columns[3][3] = 1.0F;
        return result;
    }

    Matrix4x4 multiply(const Matrix4x4 &lhs, const Matrix4x4 &rhs) {
        Matrix4x4 result{};
        for (int column = 0; column < 4; ++column) {
            for (int row = 0; row < 4; ++row) {
                for (int inner = 0; inner < 4; ++inner) {
                    result.columns[column][row] +=
                        lhs.columns[inner][row] * rhs.columns[column][inner];
                }
            }
        }
        return result;
    }

    Matrix4x4 makeLookAtMatrix(Vector3 position, Vector3 target, Vector3 worldUp) {
        const auto forward = normalize(subtract(target, position));
        const auto right = normalize(cross(forward, worldUp));
        const auto up = cross(right, forward);

        Matrix4x4 view{};
        view.columns[0][0] = right.x;
        view.columns[0][1] = up.x;
        view.columns[0][2] = -forward.x;
        view.columns[1][0] = right.y;
        view.columns[1][1] = up.y;
        view.columns[1][2] = -forward.y;
        view.columns[2][0] = right.z;
        view.columns[2][1] = up.z;
        view.columns[2][2] = -forward.z;
        view.columns[3][0] = -dot(right, position);
        view.columns[3][1] = -dot(up, position);
        view.columns[3][2] = dot(forward, position);
        view.columns[3][3] = 1.0F;
        return view;
    }

    Matrix4x4 makePerspectiveMatrix(float fieldOfViewRadians, float aspectRatio,
                                   float nearPlane, float farPlane) {
        if (!std::isfinite(fieldOfViewRadians) || !std::isfinite(aspectRatio) ||
            !std::isfinite(nearPlane) || !std::isfinite(farPlane) ||
            fieldOfViewRadians <= 0.0F || fieldOfViewRadians >= 3.14159265358979323846F ||
            aspectRatio <= 0.0F || nearPlane <= 0.0F || farPlane <= nearPlane) {
            throw std::invalid_argument("Invalid perspective projection parameters.");
        }

        const auto scale = 1.0F / std::tan(fieldOfViewRadians * 0.5F);
        Matrix4x4 projection{};
        projection.columns[0][0] = scale / aspectRatio;
        projection.columns[1][1] = scale;
        projection.columns[2][2] = farPlane / (nearPlane - farPlane);
        projection.columns[2][3] = -1.0F;
        projection.columns[3][2] = (nearPlane * farPlane) / (nearPlane - farPlane);
        return projection;
    }

    Matrix4x4 makeModelMatrix(Vector3 position, Quaternion orientation, Vector3 scale) {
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
        result.columns[0][0] = (1.0F - 2.0F * (y * y + z * z)) * scale.x;
        result.columns[0][1] = (2.0F * (x * y + w * z)) * scale.x;
        result.columns[0][2] = (2.0F * (x * z - w * y)) * scale.x;
        result.columns[1][0] = (2.0F * (x * y - w * z)) * scale.y;
        result.columns[1][1] = (1.0F - 2.0F * (x * x + z * z)) * scale.y;
        result.columns[1][2] = (2.0F * (y * z + w * x)) * scale.y;
        result.columns[2][0] = (2.0F * (x * z + w * y)) * scale.z;
        result.columns[2][1] = (2.0F * (y * z - w * x)) * scale.z;
        result.columns[2][2] = (1.0F - 2.0F * (x * x + y * y)) * scale.z;
        result.columns[3][0] = position.x;
        result.columns[3][1] = position.y;
        result.columns[3][2] = position.z;
        return result;
    }
}
