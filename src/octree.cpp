#include "octree.h"
#include <cmath>
#include <algorithm>

void Node::split(const std::vector<Box>& cubes, int depth) {
    if (ids.size() <= 8 || depth == 5)
        return;

    float h = bounds.half / 2;
    for (int i = 0; i < 8; ++i) {
        Vec3 offset = {i & 1 ? h : -h, i & 2 ? h : -h, i & 4 ? h : -h};
        children.emplace_back(Box{bounds.center + offset, h});
    }

    std::vector<int> remaining;
    for (int id : ids) {
        const Box& cube = cubes[id];
        Vec3 d = cube.center - bounds.center;
        if (std::abs(d.x) < cube.half || std::abs(d.y) < cube.half || std::abs(d.z) < cube.half) {
            remaining.push_back(id);
        } else {
            int index = (d.x > 0) + 2 * (d.y > 0) + 4 * (d.z > 0);
            children[index].ids.push_back(id);
        }
    }
    ids.swap(remaining);
    for (Node& child : children)
        child.split(cubes, depth + 1);
}

Node buildTree(const std::vector<Box>& cubes) {
    Node root({{0, 0, 0}, world});
    for (int i = 0; i < int(cubes.size()); ++i)
        root.ids.push_back(i);
    root.split(cubes, 0);
    return root;
}

void Node::collect(Result& result) const {
    result.ids.insert(result.ids.end(), ids.begin(), ids.end());
    for (const Node& child : children)
        child.collect(result);
}

void Node::visit(const std::vector<Box>& cubes, const Frustum& view, Result& result) const {
    ++result.nodeTests;
    State state = view.test(bounds);
    if (state == Outside)
        return;
    if (state == Inside) {
        collect(result);
        return;
    }

    for (int id : ids) {
        ++result.boxTests;
        if (view.test(cubes[id]) != Outside)
            result.ids.push_back(id);
    }
    for (const Node& child : children)
        child.visit(cubes, view, result);
}

Result selectCubes(const std::vector<Box>& cubes, const Node& tree, const Camera& camera, int mode) {
    Result result;
    result.ids.reserve(cubes.size());
    Frustum view(camera);
    if (mode == 3) {
        tree.visit(cubes, view, result);
        std::sort(result.ids.begin(), result.ids.end());
    } else {
        for (int i = 0; i < int(cubes.size()); ++i) {
            if (mode == 2) {
                ++result.boxTests;
                if (view.test(cubes[i]) == Outside)
                    continue;
            }
            result.ids.push_back(i);
        }
    }
    return result;
}
