#pragma once

#include <OpenGL/gl3.h>
#include "ShaderRenderer.hpp"

class TriangleRenderer : public ShaderRenderer {
public:
    TriangleRenderer();
    ~TriangleRenderer();

    TriangleRenderer(const TriangleRenderer&) = delete;
    TriangleRenderer& operator=(const TriangleRenderer&) = delete;

    void draw() override;

private:
    GLuint _vao = 0;
    GLuint _vbo = 0;
};
