#pragma once
#include "camera.h"

enum State { Outside, Partial, Inside };

class Frustum {
    struct Plane {
        Vec3 normal;
        float d;
    };
    Plane planes[6];
public:
    explicit Frustum(const Camera& camera);
    State test(const Box& box) const;
};
