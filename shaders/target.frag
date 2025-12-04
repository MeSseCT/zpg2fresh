#version 330 core

in vec2 vUV;
out vec4 fragColor;

uniform vec3 objectColor;
uniform sampler2D textureUnitID;
uniform int useTexture;
uniform float uvScale;

void main() {
    vec3 base = objectColor;
    if (useTexture != 0) {
        vec2 tiledUV = vUV * max(1.0, uvScale);
        base *= texture(textureUnitID, tiledUV).rgb;
    }
    fragColor = vec4(base, 1.0);
}

