#pragma once

#include <OpenGL/gl3.h>
#include <string>
#include "IDrawable.hpp"

class ShaderRenderer : public IDrawable {
public:
    virtual ~ShaderRenderer();

    ShaderRenderer(const ShaderRenderer&) = delete;
    ShaderRenderer& operator=(const ShaderRenderer&) = delete;

    virtual void draw() = 0;

protected:
    ShaderRenderer() = default;

    GLuint _program   = 0;
    GLuint _objectUBO = 0;  // binding=1 : model matrix

    // Call after linking _program — binds "Scene"→0 and "Object"→1
    void setupBlockBindings();

    // Call after setupBlockBindings — creates object UBO with identity model
    void initObjectUBO();

    // Rebind this object's UBO to binding=1 (call at start of draw())
    void bindObjectUBO();

    // Update the model matrix stored in the object UBO
    void updateModel(const float m[16]);

    static std::string loadFile(const std::string& path);
    static GLuint      compileShader(GLenum type, const std::string& path);
};
