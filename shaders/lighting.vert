#version 330 core

// vao: 0 = position, 2 = normal, 3 = uv
layout(location = 0) in vec3 aPos;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec2 aUV;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

uniform mat4 customTransform; // y identity with m44 = 20
uniform float w;              // 
uniform int   useHomTest;     // 0 = classic path, 1 = experimental path

out vec3 vWorldPos;
out vec3 vWorldNorm;
out vec2 vUV;

void main()
{
    vec4 worldPos = modelMatrix * vec4(aPos, 1.0);

    if (useHomTest != 0) {
        worldPos = modelMatrix * customTransform * vec4(aPos, 1.0);
    }

    // convert from homogeneous world coordinates to 3D world position
    vWorldPos = (worldPos.w != 0.0) ? (worldPos.xyz / worldPos.w) : worldPos.xyz;

    // correct normal transform from modelMatrix (no customTransform on normals)
    mat3 Nmat = mat3(transpose(inverse(modelMatrix)));
    vWorldNorm = normalize(Nmat * aNormal);
    vUV = aUV;

    if (useHomTest != 0) {
        vec4 clipPos = projectionMatrix * viewMatrix * worldPos;
        float scale  = (clipPos.w != 0.0) ? (w / clipPos.w) : 1.0;
        gl_Position  = clipPos * scale;
    } else {
        gl_Position = projectionMatrix * viewMatrix * worldPos;
    }
}
