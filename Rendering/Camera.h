#pragma once

#include "Transform.h"

namespace kinetis {
    // CPU-side camera; field of view is in radians and projection uses Metal's 0..1 depth range.
    class Camera final {
    public:
        Camera(Vector3 position = {3.8F, -5.0F, 3.0F},
               Vector3 target = {0.0F, 0.0F, 0.0F},
               Vector3 worldUp = {0.0F, 0.0F, 1.0F},
               float fieldOfViewRadians = 1.0471975512F,
               float aspectRatio = 1.0F,
               float nearPlane = 0.1F,
               float farPlane = 100.0F);

        void setPosition(Vector3 position);
        void setLookAt(Vector3 target, Vector3 worldUp);

        bool verifyFieldOfView(float field_of_view_radians);

        void setFieldOfView(float fieldOfViewRadians);
        void setAspectRatio(float aspectRatio);
        void setClipPlanes(float nearPlane, float farPlane);

        Matrix4x4 viewMatrix() const;
        Matrix4x4 projectionMatrix() const;
        Matrix4x4 viewProjectionMatrix() const;

    private:
        Vector3 _position;
        Vector3 _target;
        Vector3 _worldUp;
        float _fieldOfViewRadians;
        float _aspectRatio;
        float _nearPlane;
        float _farPlane;
    };
}
