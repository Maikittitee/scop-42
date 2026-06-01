#include "StateRenderer.hpp"
#include <cstring>

StateRenderer::StateRenderer()
{
    glGenBuffers(1, &_sceneUBO);
    glBindBuffer(GL_UNIFORM_BUFFER, _sceneUBO);
    glBufferData(GL_UNIFORM_BUFFER, 2 * 16 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, _sceneUBO); // Scene at binding=0
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

StateRenderer::~StateRenderer()
{
    glDeleteBuffers(1, &_sceneUBO);
}

void StateRenderer::setCamera(Camera* cam)
{
    _camera = cam;
}

void StateRenderer::registerObject(IDrawable* obj)
{
    _objects.push_back(obj);
}

void StateRenderer::draw()
{
    updateSceneUBO();
    for (IDrawable* obj : _objects)
        obj->draw();
}

void StateRenderer::updateSceneUBO()
{
    if (!_camera) return;

    Mat4 view = _camera->getView();
    Mat4 proj = _camera->getProj();

    float data[32];
    std::memcpy(data,      view.m, 64);
    std::memcpy(data + 16, proj.m, 64);

    glBindBuffer(GL_UNIFORM_BUFFER, _sceneUBO);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(data), data);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
