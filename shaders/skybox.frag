#version 330 core
in vec3 vDir;
out vec4 fragColor;

uniform samplerCube skybox;
uniform vec3 skyTint; // day/night tinting

void main(){
    vec3 col = texture(skybox, normalize(vDir)).rgb;
    fragColor = vec4(col * skyTint, 1.0);
}
