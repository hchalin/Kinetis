#include "Camera.h"
# include <numbers>

#include <stdexcept>

namespace kinetis {
    // TODO:: Clean up all the methods here that use a void static cast
    Camera::Camera(Vector3 position, Vector3 target, Vector3 worldUp,
                   float fieldOfViewRadians, float aspectRatio,
                   float nearPlane, float farPlane)
        : _position(position),
          _target(target),
          _worldUp(worldUp),
          _fieldOfViewRadians(fieldOfViewRadians),
          _aspectRatio(aspectRatio),
          _nearPlane(nearPlane),
          _farPlane(farPlane) {
        static_cast<void>(viewMatrix());
        static_cast<void>(projectionMatrix());
    }

    void Camera::setPosition(Vector3 position) {
        if (position == _target) {
            throw std::invalid_argument(
           "Camera position cannot equal target"
       );
        }
        _position = position;
    }

    void Camera::setLookAt(Vector3 target, Vector3 worldUp) {
        _target = target;
        _worldUp = worldUp;
    }

    void Camera::setFieldOfView(float fieldOfViewRadians) {
        verifyFieldOfView(fieldOfViewRadians);
        _fieldOfViewRadians = fieldOfViewRadians;
    }

    void Camera::setAspectRatio(float aspectRatio) {
        static_cast<void>(makePerspectiveMatrix(
            _fieldOfViewRadians, aspectRatio, _nearPlane, _farPlane));
        _aspectRatio = aspectRatio;
    }

    void Camera::setClipPlanes(float nearPlane, float farPlane) {
        static_cast<void>(makePerspectiveMatrix(
            _fieldOfViewRadians, _aspectRatio, nearPlane, farPlane));
        _nearPlane = nearPlane;
        _farPlane = farPlane;
    }

    Matrix4x4 Camera::viewMatrix() const {
        return makeLookAtMatrix(_position, _target, _worldUp);
    }

    Matrix4x4 Camera::projectionMatrix() const {
        return makePerspectiveMatrix(
            _fieldOfViewRadians, _aspectRatio, _nearPlane, _farPlane);
    }

    Matrix4x4 Camera::viewProjectionMatrix() const {
        return multiply(projectionMatrix(), viewMatrix());
    }


    // Helpers
    bool Camera::verifyFieldOfView(float field_of_view_radians) {
        // Field of view cannot be less than 0, and cannot greater than PI
        return field_of_view_radians > 0.0f &&
        field_of_view_radians < std::numbers::pi_v<float>;
    }

}
