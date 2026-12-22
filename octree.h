#pragma once
#include "frustum.h"

struct Result {
    std::vector<int> ids;
    int nodeTests = 0;
    int boxTests = 0;
};

struct Node {
    Box bounds;
    std::vector<int> ids;
    std::vector<Node> children;

    explicit Node(Box box) : bounds(box) {}
    void split(const std::vector<Box>& cubes, int depth);
    void collect(Result& result) const;
    void visit(const std::vector<Box>& cubes, const Frustum& view, Result& result) const;
};

Node buildTree(const std::vector<Box>& cubes);
Result selectCubes(const std::vector<Box>& cubes, const Node& tree, const Camera& camera, int mode);
