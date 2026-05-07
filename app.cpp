#include "app.h"

#include <cmath>
#include <iostream>
#include <thread>
#include <vector>
#include <windows.h>

#include "camera.h"
#include "cameraController.h"
#include "config.h"

#include "chrono"
#include "helpers/data/matrix4x4.h"
#include "helpers/data/vec3.h"

static cameraController controller;
static camera cam;

void app::load()
{
    cam.setFovXInDegrees(90.0f);
    cam.update();
    controller.initialize(&cam);
}

struct vertex {
    vec3 position;
};

struct vec4 {
    float x, y, z, w;
};

struct PixelResult {
    uint32_t color;
    float alpha;
};

vertex v0{{-0.5f, -0.5f, 5.0f}};
vertex v1{{ 0.5f, -0.5f, 5.0f}};
vertex v2{{ 0.0f,  0.5f, 5.0f}};

bool app::keyW = false;
bool app::keyS = false;
bool app::keyA = false;
bool app::keyD = false;
bool app::keySpace = false;
bool app::keyCtrl = false;
bool app::keyShift = false;

float app::mouseDeltaX = 0.0f;
float app::mouseDeltaY = 0.0f;
bool app::mouseGrabbed = false;

void app::onKeyDown(int key) {
    if (key == 'W') keyW = true;
    if (key == 'S') keyS = true;
    if (key == 'A') keyA = true;
    if (key == 'D') keyD = true;
    if (key == VK_SPACE) keySpace = true;
    if (key == VK_CONTROL) keyCtrl = true;
    if (key == VK_SHIFT) keyShift = true;
}

void app::onKeyUp(int key) {
    if (key == 'W') keyW = false;
    if (key == 'S') keyS = false;
    if (key == 'A') keyA = false;
    if (key == 'D') keyD = false;
    if (key == VK_SPACE) keySpace = false;
    if (key == VK_CONTROL) keyCtrl = false;
    if (key == VK_SHIFT) keyShift = false;
}

void app::onMouseMove(float dx, float dy) {
    mouseDeltaX = dx;
    mouseDeltaY = dy;
}

void app::onMouseGrab(bool grabbed) {
    mouseGrabbed = grabbed;
}

float runningTime;
void app::update(){
    v0.position.z = 5 + std::sin(runningTime+=0.016f);

    controller.updateInput(
        0.016f,
        keyW, keyS, keyA, keyD,
        keySpace, keyCtrl, keyShift,
        mouseDeltaX, mouseDeltaY,
        mouseGrabbed
    );
    mouseDeltaX = 0.0f;
    mouseDeltaY = 0.0f;
}

uint32_t app::random(uint32_t seed) {
    return ((seed ^ 61 ^ seed >> 16) * 9 ^ ((seed ^ 61 ^ seed >> 16) * 9) >> 4) * 0x27d4eb2d ^ (((seed ^ 61 ^ seed >> 16) * 9 ^ ((seed ^ 61 ^ seed >> 16) * 9) >> 4) * 0x27d4eb2d) >> 15;
}

static vec4 mul(const matrix4x4& m, const vec4& v){
    return {
        m.m[0][0]*v.x + m.m[0][1]*v.y + m.m[0][2]*v.z + m.m[0][3]*v.w,
        m.m[1][0]*v.x + m.m[1][1]*v.y + m.m[1][2]*v.z + m.m[1][3]*v.w,
        m.m[2][0]*v.x + m.m[2][1]*v.y + m.m[2][2]*v.z + m.m[2][3]*v.w,
        m.m[3][0]*v.x + m.m[3][1]*v.y + m.m[3][2]*v.z + m.m[3][3]*v.w
    };
}

static void ndcToScreen(const vec4& ndc, int& sx, int& sy){
    float x = (ndc.x * 0.5f + 0.5f) * config::WIDTH;
    float y = (1.0f - (ndc.y * 0.5f + 0.5f)) * config::HEIGHT;
    sx = (int)x;
    sy = (int)y;
}

static float edgeFunc(float x0, float y0, float x1, float y1, float x, float y){
    return (x - x0)*(y1 - y0) - (y - y0)*(x1 - x0);
}

PixelResult drawTrianglePixel(
    int px, int py,
    const vertex& v0, const vertex& v1, const vertex& v2,
    const camera& cam)
{
    const matrix4x4 vp = cam.getViewProjectionMatrix();

    // Transform to clip space
    vec4 p0 = mul(vp, {v0.position.x, v0.position.y, v0.position.z, 1.0f});
    vec4 p1 = mul(vp, {v1.position.x, v1.position.y, v1.position.z, 1.0f});
    vec4 p2 = mul(vp, {v2.position.x, v2.position.y, v2.position.z, 1.0f});

    // Perspective divide
    p0.x /= p0.w; p0.y /= p0.w;
    p1.x /= p1.w; p1.y /= p1.w;
    p2.x /= p2.w; p2.y /= p2.w;

    // Convert to screen
    int x0,y0,x1,y1,x2,y2;
    ndcToScreen(p0, x0, y0);
    ndcToScreen(p1, x1, y1);
    ndcToScreen(p2, x2, y2);

    // AABB TEST (cheap)
    int minX = std::min({x0,x1,x2});
    int maxX = std::max({x0,x1,x2});
    int minY = std::min({y0,y1,y2});
    int maxY = std::max({y0,y1,y2});

    if (px < minX || px > maxX || py < minY || py > maxY) return {0, 0.0f};

    // Barycentric test (expensive)
    float fx = px + 0.5f;
    float fy = py + 0.5f;

    float area = edgeFunc((float)x0,(float)y0,(float)x1,(float)y1,(float)x2,(float)y2);
    if (area == 0.0f) return {0, 0.0f};

    float w0 = edgeFunc((float)x1,(float)y1,(float)x2,(float)y2, fx, fy);
    float w1 = edgeFunc((float)x2,(float)y2,(float)x0,(float)y0, fx, fy);
    float w2 = edgeFunc((float)x0,(float)y0,(float)x1,(float)y1, fx, fy);

    if (w0 >= 0 && w1 >= 0 && w2 >= 0) return {0x00FFFF, 1.0f};

    return {0, 0.0f};
}

uint32_t app::solvePixel(int x, int y)
{
    PixelResult tri = drawTrianglePixel(x, y, v0, v1, v2, cam);

    if (tri.alpha > 0.0f)
        return tri.color;

    float w = (float)config::WIDTH;
    float h = (float)config::HEIGHT;

    float u = (float)x / w;
    float v = (float)y / h;

    const uint32_t seed = static_cast<uint32_t>(u * 65535.0f) ^ static_cast<uint32_t>(v * 65535.0f) << 16;

    return random(seed);
}


void app::render(uint32_t* framebuffer)
{
    const int width  = config::WIDTH;
    const int height = config::HEIGHT;

    unsigned int threadCount = std::thread::hardware_concurrency();
    if (threadCount == 0) threadCount = 1;
    threadCount = std::min(threadCount, static_cast<unsigned int>(height));

    const int rowsPerThread = height / threadCount;

    std::vector<std::thread> threads;
    threads.reserve(threadCount);

    for (unsigned int t = 0; t < threadCount; t++) {
        int startY = t * rowsPerThread;
        int endY   = (t == threadCount - 1) ? height : startY + rowsPerThread;

        threads.emplace_back([=] {
            for (int y = startY; y < endY; y++) {
                uint32_t* row = framebuffer + y * width;
                for (int x = 0; x < width; x++) {
                    row[x] = solvePixel(x, y);
                }
            }
        });
    }

    for (auto& th : threads) th.join();
}
