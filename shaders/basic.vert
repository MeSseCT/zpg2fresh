#version 330 core
layout(location=0) in vec3 vp;
layout(location=1) in vec3 inColor;   
layout(location=2) in vec3 vn;       

out vec3 vColor;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform int  uColorFromNormal;        

void main() {
    vec3 col = (uColorFromNormal != 0) ? (vn * 0.5 + 0.5) : inColor;
    vColor = col;

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(vp, 1.0);

    
}
