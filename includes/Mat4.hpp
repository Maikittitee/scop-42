#pragma once
#include "Vec3.hpp"
#include <cmath>
#include <cstring>

// Column-major, matches OpenGL convention.
// Layout in memory: column0[0..3], column1[4..7], column2[8..11], column3[12..15]
struct Mat4 {
    float m[16];

    Mat4() { std::memset(m, 0, sizeof(m)); }

    static Mat4 identity() {
        Mat4 r;
        r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;
        return r;
    }

    // Right-handed lookAt (camera looks down -Z)
    static Mat4 lookAt(Vec3 eye, Vec3 center, Vec3 up) {
        Vec3 f = (center - eye).normalized();
        Vec3 r = f.cross(up).normalized();
        Vec3 u = r.cross(f);

        Mat4 res;
        res.m[0]  =  r.x;         res.m[4]  =  r.y;         res.m[8]  =  r.z;
        res.m[1]  =  u.x;         res.m[5]  =  u.y;         res.m[9]  =  u.z;
        res.m[2]  = -f.x;         res.m[6]  = -f.y;         res.m[10] = -f.z;
        res.m[12] = -r.dot(eye);
        res.m[13] = -u.dot(eye);
        res.m[14] =  f.dot(eye);
        res.m[15] =  1.0f;
        return res;
    }

    static Mat4 translate(float x, float y, float z) {
        Mat4 r = identity();
        r.m[12] = x;
        r.m[13] = y;
        r.m[14] = z;
        return r;
    }

    // Standard OpenGL perspective (clip z in [-1, 1])
    static Mat4 perspective(float fovRad, float aspect, float near, float far) {
        float f = 1.0f / std::tan(fovRad * 0.5f);
        Mat4 res;
        res.m[0]  =  f / aspect;
        res.m[5]  =  f;
        res.m[10] =  (far + near) / (near - far);
        res.m[11] = -1.0f;
        res.m[14] =  (2.0f * far * near) / (near - far);
        return res;
    }
};
