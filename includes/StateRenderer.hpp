#pragma once

#include <vector>
#include <OpenGL/gl3.h>
#include "IDrawable.hpp"
#include "Camera.hpp"

class StateRenderer {
public:
    StateRenderer();
    ~StateRenderer();

    StateRenderer(const StateRenderer&) = delete;
    StateRenderer& operator=(const StateRenderer&) = delete;

    void setCamera(Camera* cam);
    void registerObject(IDrawable* obj);
    void draw();

private:
    std::vector<IDrawable*> _objects;
    Camera*                 _camera   = nullptr;
    GLuint                  _sceneUBO = 0;  // binding=0 : view + proj

    void updateSceneUBO();
};
