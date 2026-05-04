#version 330 core
layout(location = 0) in vec3 aPos; 
out vec3 vDir;                     

uniform mat4 viewMatrix;       
uniform mat4 projectionMatrix; 


void main() {
    vDir = aPos; 
    mat4 viewRot = mat4(mat3(viewMatrix)); 
    vec4 pos = projectionMatrix * viewRot * vec4(aPos, 1.0); // rotate + project
    gl_Position = pos;


}
