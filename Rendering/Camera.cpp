#include "Camera.h"

namespace kinetis {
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
        static_cast<void>(makeLookAtMatrix(position, _target, _worldUp));
        _position = position;
    }

    void Camera::setLookAt(Vector3 target, Vector3 worldUp) {
        static_cast<void>(makeLookAtMatrix(_position, target, worldUp));
        _target = target;
        _worldUp = worldUp;
    }

    void Camera::setFieldOfView(float fieldOfViewRadians) {
        static_cast<void>(makePerspectiveMatrix(
            fieldOfViewRadians, _aspectRatio, _nearPlane, _farPlane));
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
}
