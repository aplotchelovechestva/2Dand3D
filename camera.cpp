#include "camera.h"
#include <algorithm>
#include <cmath>

constexpr float rad = 3.14159265f / 180;

Vec3 Camera::forward() const {
    float a = yaw * rad, b = pitch * rad;
    return {std::sin(a) * std::cos(b), std::sin(b), -std::cos(a) * std::cos(b)};
}

Vec3 Camera::right() const {
    float a = yaw * rad;
    return {std::cos(a), 0, std::sin(a)};
}

Vec3 Camera::up() const {
    float a = yaw * rad, b = pitch * rad;
    return {-std::sin(a) * std::sin(b), std::cos(b), std::cos(a) * std::sin(b)};
}

float Camera::slope() const {
    return std::tan(fov * 0.5f * rad);
}

void Camera::turn(float dx, float dy) {
    yaw = std::fmod(yaw + dx, 360.f);
    pitch = std::clamp(pitch + dy, -89.f, 89.f);
}
