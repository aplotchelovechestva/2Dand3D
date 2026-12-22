#include "frustum.h"
#include <cmath>

Frustum::Frustum(const Camera& camera) {
    Vec3 f = camera.forward(), r = camera.right(), u = camera.up();
    float v = camera.slope(), h = v * camera.aspect;

    auto plane = [](Vec3 n, Vec3 p) {
        return Plane{n, -dot(n, p)};
    };

    planes[0] = plane(f, camera.pos + f * camera.nearZ);
    planes[1] = plane(f * -1, camera.pos + f * camera.farZ);
    planes[2] = plane(f * h + r, camera.pos);
    planes[3] = plane(f * h - r, camera.pos);
    planes[4] = plane(f * v + u, camera.pos);
    planes[5] = plane(f * v - u, camera.pos);
}

State Frustum::test(const Box& box) const {
    State result = Inside;
    for (const Plane& plane : planes) {
        Vec3 n = plane.normal;
        float s = dot(n, box.center) + plane.d;
        float radius = box.half * (std::abs(n.x) + std::abs(n.y) + std::abs(n.z));
        if (s + radius < -0.0001f)
            return Outside;
        if (s - radius < 0.0001f)
            result = Partial;
    }
    return result;
}
