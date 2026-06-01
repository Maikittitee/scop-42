#include "PyramidRenderer.hpp"
#include "Mat4.hpp"
#include <stdexcept>

// clang-format off
// 6 triangular faces × 3 vertices × 6 floats (xyz + rgb)
static const float kVertices[] = {
    // Front face — yellow
    -0.5f,-0.5f, 0.5f,  1.0f,1.0f,0.0f,
     0.5f,-0.5f, 0.5f,  1.0f,1.0f,0.0f,
     0.0f, 0.5f, 0.0f,  1.0f,1.0f,0.0f,

    // Right face — cyan
     0.5f,-0.5f, 0.5f,  0.0f,1.0f,1.0f,
     0.5f,-0.5f,-0.5f,  0.0f,1.0f,1.0f,
     0.0f, 0.5f, 0.0f,  0.0f,1.0f,1.0f,

    // Back face — magenta
     0.5f,-0.5f,-0.5f,  1.0f,0.0f,1.0f,
    -0.5f,-0.5f,-0.5f,  1.0f,0.0f,1.0f,
     0.0f, 0.5f, 0.0f,  1.0f,0.0f,1.0f,

    // Left face — orange
    -0.5f,-0.5f,-0.5f,  1.0f,0.5f,0.0f,
    -0.5f,-0.5f, 0.5f,  1.0f,0.5f,0.0f,
     0.0f, 0.5f, 0.0f,  1.0f,0.5f,0.0f,

    // Base triangle 1 — gray
    -0.5f,-0.5f, 0.5f,  0.5f,0.5f,0.5f,
     0.5f,-0.5f, 0.5f,  0.5f,0.5f,0.5f,
     0.5f,-0.5f,-0.5f,  0.5f,0.5f,0.5f,

    // Base triangle 2 — gray
    -0.5f,-0.5f, 0.5f,  0.5f,0.5f,0.5f,
     0.5f,-0.5f,-0.5f,  0.5f,0.5f,0.5f,
    -0.5f,-0.5f,-0.5f,  0.5f,0.5f,0.5f,
};
// clang-format on

PyramidRenderer::PyramidRenderer()
{
    GLuint vert = compileShader(GL_VERTEX_SHADER,   "shaders/pyramid.vert");
    GLuint geom = compileShader(GL_GEOMETRY_SHADER, "shaders/pyramid.geom");
    GLuint frag = compileShader(GL_FRAGMENT_SHADER, "shaders/pyramid.frag");

    _program = glCreateProgram();
    glAttachShader(_program, vert);
    glAttachShader(_program, geom);
    glAttachShader(_program, frag);
    glLinkProgram(_program);
    glDeleteShader(vert);
    glDeleteShader(geom);
    glDeleteShader(frag);

    GLint ok;
    glGetProgramiv(_program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetProgramInfoLog(_program, 512, nullptr, log);
        glDeleteProgram(_program);
        _program = 0;
        throw std::runtime_error(std::string("Shader link (pyramid): ") + log);
    }

    setupBlockBindings();
    initObjectUBO();

    // Offset pyramid to the right of the triangle
    Mat4 model = Mat4::translate(1.5f, 0.0f, 0.0f);
    updateModel(model.m);

    glGenVertexArrays(1, &_vao);
    glGenBuffers(1, &_vbo);

    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kVertices), kVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

PyramidRenderer::~PyramidRenderer()
{
    glDeleteBuffers(1, &_vbo);
    glDeleteVertexArrays(1, &_vao);
}

void PyramidRenderer::draw()
{
    bindObjectUBO();
    glUseProgram(_program);
    glBindVertexArray(_vao);
    glDrawArrays(GL_TRIANGLES, 0, 18);
    glBindVertexArray(0);
}
