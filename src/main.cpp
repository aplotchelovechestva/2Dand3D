#include "render.h"
#include <algorithm>
#include <cstdlib>
#include <cctype>

Camera camera;
std::vector<Box> cubes = makeScene();
Node tree = buildTree(cubes);
int width = 1280, height = 760;
int mode = 3, level = 0;
bool keys[256] = {};
bool arrows[256] = {};
int lastTime, mouseX, mouseY;

void resize(int w, int h) {
    width = std::max(1, w);
    height = std::max(1, h);
    camera.aspect = float(viewWidth(width, height)) / height;
}

void display() {
    Result result = selectCubes(cubes, tree, camera, mode);
    render(cubes, tree, camera, result, mode, level, width, height);
    glutSwapBuffers();
}

void press(unsigned char key, int, int) {
    key = std::tolower(key);
    if (key == 27)
        std::exit(0);
    if (keys[key])
        return;
    keys[key] = true;
    if (key >= '1' && key <= '3')
        mode = key - '0';
    if (key == 'b')
        level = (level + 1) % 4;
    if (key == 'r') {
        camera = Camera{};
        resize(width, height);
        level = 0;
    }
    glutPostRedisplay();
}

void release(unsigned char key, int, int) {
    keys[std::tolower(key)] = false;
}

void mouse(int, int, int x, int y) {
    mouseX = x;
    mouseY = y;
}

void drag(int x, int y) {
    camera.turn((x - mouseX) * 0.25f, (mouseY - y) * 0.25f);
    mouseX = x;
    mouseY = y;
    glutPostRedisplay();
}

void update(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = std::min((now - lastTime) / 1000.f, 0.05f);
    lastTime = now;
    float dx = arrows[GLUT_KEY_RIGHT] - arrows[GLUT_KEY_LEFT];
    float dy = arrows[GLUT_KEY_UP] - arrows[GLUT_KEY_DOWN];
    camera.turn(80 * dt * dx, 80 * dt * dy);
    Vec3 move = camera.forward() * (keys['w'] - keys['s']) + camera.right() * (keys['d'] - keys['a']);
    move.y += keys['e'] - keys['q'];
    camera.pos = camera.pos + move * (22 * dt);
    if (dx || dy || dot(move, move) > 0)
        glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(width, height);
    glutCreateWindow("Octree | Frustum culling");
    glutIgnoreKeyRepeat(1);
    glutDisplayFunc(display);
    glutReshapeFunc(resize);
    glutKeyboardFunc(press);
    glutKeyboardUpFunc(release);
    glutSpecialFunc([](int k, int, int) { if (k >= 0 && k < 256) arrows[k] = true; });
    glutSpecialUpFunc([](int k, int, int) { if (k >= 0 && k < 256) arrows[k] = false; });
    glutMouseFunc(mouse);
    glutMotionFunc(drag);
    lastTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
