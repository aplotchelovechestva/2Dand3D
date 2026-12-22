#include "scene.h"
#include <random>
#include <algorithm>

std::vector<Box> makeScene() {
    std::vector<Box> cubes;
    std::mt19937 random(365);
    auto offset = [&]() { return (int(random() % 601) - 300) / 100.f; };

    for (int x = -60; x <= 60; x += 8)
        for (int y = -60; y <= 60; y += 8)
            for (int z = -60; z <= 60; z += 8) {
                Vec3 p = {x + offset(), y + offset(), z + offset()};
                float h = 0.55f + (random() % 111) / 100.f;
                float limit = world - h;
                p.x = std::clamp(p.x, -limit, limit);
                p.y = std::clamp(p.y, -limit, limit);
                p.z = std::clamp(p.z, -limit, limit);
                cubes.push_back({p, h});
            }
    return cubes;
}
