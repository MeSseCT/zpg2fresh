#version 330 core
in vec3 vWorldPos;
in vec3 vWorldNorm;
in vec2 vUV;
out vec4 fragColor;

uniform vec3 objectColor;
uniform vec3 viewPosition;

uniform vec3 ambientColor;
uniform sampler2D textureUnitID;
uniform int useTexture;
uniform float uvScale; // tiling factor for textures (>=1 => tiles)

struct Material {
    float ra; // ambient
    float rd; // diffuse
    float rs; // specular scale
    float h;  // specular exponent
};

struct DirectionalLight {
    vec3 direction; // normalized light ray direction (from light to scene)
    vec3 color;     // intensity/color
};

struct PointLight {
    vec3 position;
    vec3 color;
    vec3 attenuation; // (kc, kl, kq)
};

struct SpotLight {
    int  enabled;
    vec3 position;
    vec3 direction;  // normalized
    vec2 cutoff;     // innerCos, outerCos
    vec3 color;
    vec3 attenuation; // (kc, kl, kq)
};

uniform Material material;
uniform DirectionalLight dirLight;

#define MAX_POINT 8
uniform int  numPoints;
uniform PointLight pointLights[MAX_POINT];
uniform SpotLight  spotLight;

// fallback material values for older uniform layout
uniform float mat_ra = 1.0;
uniform float mat_rd = 1.0;
uniform float mat_rs = 1.0;
uniform float mat_h  = 32.0;

const float SPEC_SCALE_POINTS = 0.15;
const float SPEC_SCALE_SPOT   = 0.6;

// combined diffuse+spec lighting with material coefficients and base color
vec3 blinnLit(vec3 N, vec3 L, vec3 V,
              vec3 lightCol, vec3 baseColor,
              float atten, float specScale)
{
    float NdotL = max(dot(N, L), 0.0);
    vec3  diffuse = lightCol * (NdotL * material.rd);

    vec3  H = normalize(L + V);
    float NdotH = max(dot(N, H), 0.0);
    float spec = (NdotL > 0.0) ? pow(NdotH, material.h) : 0.0;
    vec3  specular = lightCol * (spec * specScale * material.rs);

    return (diffuse * baseColor + specular) * atten;
}

void main()
{
    Material mat = material;
    // if the struct uniforms were not set, fall back to flat uniforms
    if (mat.ra == 0.0 && mat.rd == 0.0 && mat.rs == 0.0 && mat.h == 0.0) {
        mat.ra = mat_ra;
        mat.rd = mat_rd;
        mat.rs = mat_rs;
        mat.h  = mat_h;
    }

    vec3 N = normalize(vWorldNorm);
    vec3 V = normalize(viewPosition - vWorldPos);
    vec3 baseColor = objectColor;
    if (useTexture != 0) {
        vec2 tiledUV = fract(vUV * max(1.0, uvScale)); // manual tiling
        baseColor *= texture(textureUnitID, tiledUV).rgb;
    }

    // low ambient 
    vec3 color = (ambientColor * baseColor) * mat.ra;

    // directional
    {
        vec3 Ld = normalize(-dirLight.direction);
        color  += blinnLit(N, Ld, V, dirLight.color, baseColor, 1.0, 1.0);
    }

    // fireflies
    for (int i = 0; i < numPoints && i < MAX_POINT; ++i)
    {
        PointLight light = pointLights[i];
        vec3  Lvec = light.position - vWorldPos;
        float dist = length(Lvec);
        vec3  L    = (dist > 0.0) ? (Lvec / dist) : vec3(0.0);
        vec3  k    = light.attenuation;
        float att  = 1.0 / (k.x + k.y * dist + k.z * dist * dist);

        color += blinnLit(N, L, V, light.color, baseColor, att, SPEC_SCALE_POINTS);
    }

    if (spotLight.enabled != 0)
    {
        vec3  Lvec = spotLight.position - vWorldPos;
        float dist = length(Lvec);
        vec3  L    = (dist > 0.0) ? (Lvec / dist) : vec3(0.0);

        float angleCos = dot(normalize(-L), normalize(spotLight.direction));
        float inner = spotLight.cutoff.x, outer = spotLight.cutoff.y;
        float t = clamp((angleCos - outer) / max(1e-5, inner - outer), 0.0, 1.0);

        vec3  k   = spotLight.attenuation;
        float att = 1.0 / (k.x + k.y * dist + k.z * dist * dist);
        att *= t;

        color += blinnLit(N, L, V, spotLight.color, baseColor, att, SPEC_SCALE_SPOT);
    }

    fragColor = vec4(color, 1.0);
}
