#include "ShaderRenderer.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstring>

static const float kIdentity[16] = {
    1,0,0,0,
    0,1,0,0,
    0,0,1,0,
    0,0,0,1,
};

ShaderRenderer::~ShaderRenderer()
{
    if (_objectUBO) glDeleteBuffers(1, &_objectUBO);
    if (_program)   glDeleteProgram(_program);
}

void ShaderRenderer::setupBlockBindings()
{
    GLuint sceneIdx  = glGetUniformBlockIndex(_program, "Scene");
    GLuint objectIdx = glGetUniformBlockIndex(_program, "Object");
    if (sceneIdx  != GL_INVALID_INDEX) glUniformBlockBinding(_program, sceneIdx,  0);
    if (objectIdx != GL_INVALID_INDEX) glUniformBlockBinding(_program, objectIdx, 1);
}

void ShaderRenderer::initObjectUBO()
{
    glGenBuffers(1, &_objectUBO);
    glBindBuffer(GL_UNIFORM_BUFFER, _objectUBO);
    glBufferData(GL_UNIFORM_BUFFER, 16 * sizeof(float), kIdentity, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, _objectUBO);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void ShaderRenderer::bindObjectUBO()
{
    glBindBufferBase(GL_UNIFORM_BUFFER, 1, _objectUBO);
}

void ShaderRenderer::updateModel(const float m[16])
{
    glBindBuffer(GL_UNIFORM_BUFFER, _objectUBO);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, 16 * sizeof(float), m);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

std::string ShaderRenderer::loadFile(const std::string& path)
{
    std::ifstream f(path);
    if (!f.is_open())
        throw std::runtime_error("Cannot open shader: " + path);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

GLuint ShaderRenderer::compileShader(GLenum type, const std::string& path)
{
    std::string src  = loadFile(path);
    const char* csrc = src.c_str();

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &csrc, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(shader, 512, nullptr, log);
        glDeleteShader(shader);
        throw std::runtime_error(std::string("Shader compile (") + path + "): " + log);
    }
    return shader;
}
