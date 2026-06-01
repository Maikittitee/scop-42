#include "SceneView.hpp"

SceneView::SceneView(int width, int height)
    : _camera(
        Vec3{0, 0, 3},           // eye
        Vec3{0, 0, 0},           // target
        45.0f,                   // fov degrees
        (float)width / height,   // aspect
        0.1f,                    // near
        100.0f                   // far
    )
{}

void SceneView::handleEvent(const SDL_Event& e)
{
    if (e.type == SDL_MOUSEBUTTONDOWN) {
        _lastX = e.button.x;
        _lastY = e.button.y;
        if (e.button.button == SDL_BUTTON_LEFT)  _orbiting = true;
        if (e.button.button == SDL_BUTTON_RIGHT) _panning  = true;
    }
    else if (e.type == SDL_MOUSEBUTTONUP) {
        if (e.button.button == SDL_BUTTON_LEFT)  _orbiting = false;
        if (e.button.button == SDL_BUTTON_RIGHT) _panning  = false;
    }
    else if (e.type == SDL_MOUSEMOTION) {
        int dx = e.motion.x - _lastX;
        int dy = e.motion.y - _lastY;
        _lastX = e.motion.x;
        _lastY = e.motion.y;

        if (_orbiting) _camera.orbit((float)dx, (float)dy);
        if (_panning)  _camera.pan((float)dx, (float)dy);
    }
    else if (e.type == SDL_MOUSEWHEEL) {
        _camera.zoom((float)e.wheel.y * 0.3f);
    }
}
