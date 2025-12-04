#version 330 core

layout(location=0) in vec3 vp;
layout(location=3) in vec2 inUV;

out vec2 vUV;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main() {
    vUV = inUV;
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(vp, 1.0);
}

