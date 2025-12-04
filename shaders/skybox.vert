#version 330 core
layout(location = 0) in vec3 aPos;
out vec3 vDir;

uniform mat4 viewMatrix;       // camera view 
uniform mat4 projectionMatrix; // camera projection


void main() {
    vDir = aPos;
    mat4 viewRot = mat4(mat3(viewMatrix)); // drop translation
    vec4 pos = projectionMatrix * viewRot * vec4(aPos, 1.0);
    gl_Position = pos;


}
