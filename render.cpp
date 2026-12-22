#include "render.h"
#include <string>

using std::string;
using std::to_string;

const Vec3 white = {0.92f, 0.96f, 1};
const Vec3 grey = {0.61f, 0.7f, 0.8f};
const Vec3 mint = {0.26f, 0.94f, 0.81f};
const Vec3 orange = {1, 0.64f, 0.3f};
const Vec3 palette[] = {mint, {0.34f, 0.69f, 1}, white, orange, {0.66f, 0.58f, 1}};

int viewWidth(int width, int height) {
    return width >= 760 && height >= 700 ? width - 288 : width;
}

void color(Vec3 c) {
    glColor3f(c.x, c.y, c.z);
}

void drawBox(const Box& box, Vec3 base) {
    const int faces[6][4] = {
        {0, 1, 3, 2}, {4, 5, 7, 6}, {0, 2, 6, 4},
        {1, 3, 7, 5}, {0, 1, 5, 4}, {2, 3, 7, 6}
    };
    const float light[] = {0.67f, 0.82f, 0.54f, 0.65f, 0.39f, 1};
    Vec3 p = box.center;
    float h = box.half;
    for (int i = 0; i < 6; ++i) {
        color(base * light[i]);
        for (int k : faces[i])
            glVertex3f(p.x + (k & 1 ? h : -h), p.y + (k & 2 ? h : -h), p.z + (k & 4 ? h : -h));
    }
}

void drawCells(const Node& node, int level) {
    if (level == 0 || node.children.empty())
        drawBox(node.bounds, {1, 0.82f, 0.55f});
    else
        for (const Node& child : node.children)
            drawCells(child, level - 1);
}

void text(int x, int y, const string& value, Vec3 c, bool large = false) {
    color(c);
    glRasterPos2i(x, y);
    for (char ch : value)
        glutBitmapCharacter(large ? GLUT_BITMAP_HELVETICA_18 : GLUT_BITMAP_HELVETICA_12, ch);
}

void mapPoint(Vec3 p) {
    glVertex2f(144 + p.x * 1.8f, 346 + p.z * 1.8f);
}

void drawMap(const std::vector<Box>& cubes, const Result& result, const Camera& camera) {
    glEnable(GL_SCISSOR_TEST);
    int area[4];
    glGetIntegerv(GL_VIEWPORT, area);
    glScissor(area[0] + 24, area[1] + area[3] - 466, 240, 240);
    color({0.09f, 0.15f, 0.22f});
    glRecti(24, 226, 264, 466);
    color({0.16f, 0.23f, 0.31f});
    glBegin(GL_LINES);
    for (float a = -world; a <= world; a += 32) {
        mapPoint({a, 0, -world});
        mapPoint({a, 0, world});
        mapPoint({-world, 0, a});
        mapPoint({world, 0, a});
    }
    glEnd();
    glBegin(GL_POINTS);
    color({0.27f, 0.35f, 0.44f});
    for (const Box& cube : cubes)
        mapPoint(cube.center);
    glEnd();
    glPointSize(2);
    glBegin(GL_POINTS);
    color(mint);
    for (int id : result.ids)
        mapPoint(cubes[id].center);
    glEnd();
    Vec3 farCenter = camera.pos + camera.forward() * camera.farZ;
    Vec3 side = camera.right() * (camera.farZ * camera.slope() * camera.aspect);
    Vec3 top = camera.up() * (camera.farZ * camera.slope());
    color(orange);
    for (int sign : {-1, 1}) {
        glBegin(GL_LINE_LOOP);
        mapPoint(camera.pos);
        mapPoint(farCenter + top * sign - side);
        mapPoint(farCenter + top * sign + side);
        glEnd();
    }
    glPointSize(7);
    glBegin(GL_POINTS);
    mapPoint(camera.pos);
    glEnd();
    glPointSize(1);
    glDisable(GL_SCISSOR_TEST);
}

void panel(const std::vector<Box>& cubes, const Result& result, const Camera& camera,
           int mode, int level, int width, int height) {
    int w = viewWidth(width, height);
    bool small = w == width;
    int x = small ? 0 : w;
    glViewport(x, 0, width - x, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width - x, height, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    const string names[] = {"", "All objects", "Linear scan", "Octree"};
    color({0.045f, 0.075f, 0.12f});
    glRecti(0, 0, width - x, small ? 42 : height);
    if (small) {
        text(12, 26, names[mode] + "    Sent: " + to_string(result.ids.size()) + "    Boxes: " +
             to_string(result.boxTests) + "    Nodes: " + to_string(result.nodeTests), mint);
        return;
    }
    text(24, 35, "FRUSTUM CULLING", grey);
    text(24, 66, names[mode], mint, true);
    int skipped = int(cubes.size() - result.ids.size());
    text(160, 65, to_string(skipped) + " skipped", grey);
    text(24, 102, "Sent to OpenGL", white);
    text(160, 103, to_string(result.ids.size()) + " / " + to_string(cubes.size()), white, true);
    color({0.15f, 0.23f, 0.3f});
    glRecti(24, 118, 264, 124);
    color(mint);
    glRecti(24, 118, 24 + int(240 * result.ids.size() / cubes.size()), 124);
    text(24, 152, "Cube tests", grey);
    text(163, 152, "Node tests", grey);
    text(24, 177, to_string(result.boxTests), white, true);
    text(163, 177, to_string(result.nodeTests), white, true);
    text(24, 214, "TOP VIEW    XZ", grey);
    text(205, 214, "Camera", orange);
    drawMap(cubes, result, camera);
    text(24, 491, "Sent", mint);
    text(85, 491, "Skipped", grey);
    text(174, 491, "View limits", orange);
    const string labels[] = {"All objects", "Linear scan", "Octree"};
    for (int i = 1; i <= 3; ++i)
        text(24, 507 + 22 * i, to_string(i) + "       " + labels[i - 1], mode == i ? mint : grey);
    text(24, 605, "WASD    Move       Q / E    Down / up", white);
    text(24, 628, "Drag or arrows    Look around", white);
    text(24, 651, "B    Tree level     " + (level ? to_string(level) : "off"), white);
    text(24, 674, "R    Reset          Esc    Exit", white);
}

void render(const std::vector<Box>& cubes, const Node& tree, const Camera& camera,
            const Result& result, int mode, int level, int width, int height) {
    const float fog[] = {0.065f, 0.115f, 0.2f, 1};
    glClearColor(fog[0], fog[1], fog[2], 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glViewport(0, 0, viewWidth(width, height), height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(camera.fov, camera.aspect, camera.nearZ, camera.farZ);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    Vec3 p = camera.pos, t = p + camera.forward(), u = camera.up();
    gluLookAt(p.x, p.y, p.z, t.x, t.y, t.z, u.x, u.y, u.z);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogfv(GL_FOG_COLOR, fog);
    glFogf(GL_FOG_START, 10);
    glFogf(GL_FOG_END, camera.farZ + 3);
    glBegin(GL_QUADS);
    for (int id : result.ids)
        drawBox(cubes[id], palette[(id * 17 + id / 7) % 5]);
    glEnd();
    if (level) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glBegin(GL_QUADS);
        drawCells(tree, level);
        glEnd();
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);
    panel(cubes, result, camera, mode, level, width, height);
}
