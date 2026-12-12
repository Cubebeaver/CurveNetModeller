#version 330 core

layout (location = 0) in vec3 pos;
layout (location = 1) in vec4 col;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

out vec4 vCol;

void main() {
    vCol = col;

    gl_Position = Projection * View * Model * vec4(pos, 1.0f);
}