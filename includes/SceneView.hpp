#pragma once
#include <SDL.h>
#include "Camera.hpp"

class SceneView {
public:
    // Eye starts 3 units back, looking at origin
    SceneView(int width, int height);

    void handleEvent(const SDL_Event& e);

    Camera&       getCamera()       { return _camera; }
    const Camera& getCamera() const { return _camera; }

private:
    Camera _camera;
    bool   _orbiting = false;
    bool   _panning  = false;
    int    _lastX    = 0;
    int    _lastY    = 0;
};
