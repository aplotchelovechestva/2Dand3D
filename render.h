#pragma once
#include "octree.h"

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <GL/glut.h>
#endif

int viewWidth(int width, int height);
void render(const std::vector<Box>& cubes, const Node& tree, const Camera& camera,
            const Result& result, int mode, int level, int width, int height);
