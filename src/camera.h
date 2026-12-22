#pragma once
#include "scene.h"

struct Camera {
    Vec3 pos = {-46, 35, 49};
    float yaw = 36, pitch = -27;
    float aspect = 992.f / 760;
    float fov = 60, nearZ = 0.15f, farZ = 64;

    Vec3 forward() const;
    Vec3 right() const;
    Vec3 up() const;
    float slope() const;
    void turn(float dx, float dy);
};
