#include "TriangleRenderer.hpp"
#include <stdexcept>

// clang-format off
static const float kVertices[] = {
    // position (xyz)      // color (rgb)
    -0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,
     0.0f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,
};
// clang-format on

TriangleRenderer::TriangleRenderer()
{
    GLuint vert = compileShader(GL_VERTEX_SHADER,   "shaders/triangle.vert");
    GLuint geom = compileShader(GL_GEOMETRY_SHADER, "shaders/triangle.geom");
    GLuint frag = compileShader(GL_FRAGMENT_SHADER, "shaders/triangle.frag");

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
        throw std::runtime_error(std::string("Shader link: ") + log);
    }

    setupBlockBindings(); // Scene→binding=0, Object→binding=1
    initObjectUBO();      // object UBO with identity model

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

TriangleRenderer::~TriangleRenderer()
{
    glDeleteBuffers(1, &_vbo);
    glDeleteVertexArrays(1, &_vao);
}

void TriangleRenderer::draw()
{
    bindObjectUBO(); // rebind this object's model to binding=1
    glUseProgram(_program);
    glBindVertexArray(_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}
