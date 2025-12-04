#version 330 core
in vec3 vWorldPos;
in vec3 vWorldNorm;
in vec2 vUV;
out vec4 fragColor;

uniform vec3 lightPosition;
uniform vec3 viewPosition;
uniform vec3 objectColor;
uniform vec3 ambientColor;
uniform sampler2D textureUnitID;
uniform int useTexture;
uniform float uEmissive;  // self-emission strength

void main(){
    vec3 N = normalize(vWorldNorm);
    vec3 L = normalize(lightPosition - vWorldPos);
    vec3 V = normalize(viewPosition - vWorldPos);
    vec3 R = reflect(-L, N);

    float diff = max(dot(N, L), 0.0);
    float spec = pow(max(dot(R, V), 0.0), 32.0);

    vec3 col = (objectColor == vec3(0.0)) ? vec3(0.385,0.647,0.812) : objectColor;
    if (useTexture != 0) {
        vec2 tiledUV = fract(vUV); // matches ground tiling without relying on GL_REPEAT
        col *= texture(textureUnitID, tiledUV).rgb;
    }

    vec3 ambBase = (ambientColor == vec3(0.0)) ? vec3(0.1) : ambientColor;
    vec3 amb = ambBase * col;

    vec3 emissive = uEmissive * col;

    fragColor = vec4(amb + diff * col + spec * vec3(1.0) + emissive, 1.0);
}
