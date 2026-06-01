#pragma once
#include "Vec3.hpp"
#include "Mat4.hpp"

class Camera {
public:
    Camera(Vec3 eye, Vec3 target, float fovDeg, float aspect, float near, float far);

    // Camera controls — call these from SceneView
    void orbit(float dx, float dy);   // rotate around target
    void pan(float dx, float dy);     // strafe camera + target
    void zoom(float delta);           // move eye toward/away from target

    void setAspect(float aspect);

    Mat4 getView() const;
    Mat4 getProj() const;

private:
    Vec3  _eye;
    Vec3  _target;
    Vec3  _up;
    float _fov;
    float _aspect;
    float _near;
    float _far;
};
