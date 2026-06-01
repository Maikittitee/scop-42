#version 410 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

layout(std140) uniform Scene {
    mat4 view;
    mat4 proj;
};

layout(std140) uniform Object {
    mat4 model;
};

out vec3 vColor;

void main()
{
    gl_Position = proj * view * model * vec4(aPos, 1.0);
    vColor = aColor;
}
