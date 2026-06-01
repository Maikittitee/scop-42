#include "Camera.hpp"
#include <cmath>
#include <algorithm>

static const float kPi = 3.14159265f;

Camera::Camera(Vec3 eye, Vec3 target, float fovDeg, float aspect, float near, float far)
    : _eye(eye), _target(target), _up{0, 1, 0},
      _fov(fovDeg * kPi / 180.0f), _aspect(aspect), _near(near), _far(far)
{}

void Camera::orbit(float dx, float dy)
{
    Vec3  offset = _eye - _target;
    float radius = offset.length();
    if (radius < 1e-4f) return;

    float theta = std::atan2(offset.x, offset.z);
    float phi   = std::acos(std::max(-1.0f, std::min(1.0f, offset.y / radius)));

    theta += dx * 0.005f;
    phi   -= dy * 0.005f;
    phi    = std::max(0.01f, std::min(kPi - 0.01f, phi));

    _eye = _target + Vec3(
        radius * std::sin(phi) * std::sin(theta),
        radius * std::cos(phi),
        radius * std::sin(phi) * std::cos(theta)
    );
}

void Camera::pan(float dx, float dy)
{
    Vec3  forward = (_target - _eye).normalized();
    Vec3  right   = forward.cross(_up).normalized();
    Vec3  up      = right.cross(forward);

    // Scale sensitivity by distance so panning feels consistent at any zoom
    float dist = (_target - _eye).length();
    float sens = dist * 0.001f;

    Vec3 delta = right * (-dx * sens) + up * (dy * sens);
    _eye    = _eye    + delta;
    _target = _target + delta;
}

void Camera::zoom(float delta)
{
    Vec3  dir     = (_target - _eye).normalized();
    float dist    = (_target - _eye).length();
    float newDist = dist - delta;
    if (newDist < 0.1f) newDist = 0.1f;
    _eye = _target - dir * newDist;
}

void Camera::setAspect(float aspect)
{
    _aspect = aspect;
}

Mat4 Camera::getView() const
{
    return Mat4::lookAt(_eye, _target, _up);
}

Mat4 Camera::getProj() const
{
    return Mat4::perspective(_fov, _aspect, _near, _far);
}
