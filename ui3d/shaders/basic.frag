#version 330 core
in vec3 vNormal;
in vec2 vUV;
uniform sampler2D uAlbedo;
uniform vec3 uLightDir;
uniform vec3 uEmissive;
uniform float uUseTexture;
uniform vec3 uFlatColor;
out vec4 fragColor;
void main() {
    vec3 n = normalize(vNormal);
    float ndl = max(dot(n, normalize(uLightDir)), 0.15);
    vec3 albedo = (uUseTexture > 0.5) ? texture(uAlbedo, vUV).rgb : uFlatColor;
    vec3 color = albedo * ndl + uEmissive;
    fragColor = vec4(color, 1.0);
}
