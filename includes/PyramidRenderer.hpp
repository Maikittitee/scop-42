#pragma once

#include <OpenGL/gl3.h>
#include "ShaderRenderer.hpp"

class PyramidRenderer : public ShaderRenderer {
public:
    PyramidRenderer();
    ~PyramidRenderer();

    PyramidRenderer(const PyramidRenderer&) = delete;
    PyramidRenderer& operator=(const PyramidRenderer&) = delete;

    void draw() override;

private:
    GLuint _vao = 0;
    GLuint _vbo = 0;
};
