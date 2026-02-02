#version 330 core
in vec3 vPos;
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

uniform sampler2D uTex;
uniform vec3 uLightPos;
uniform vec3 uViewPos;

void main() {
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vPos);
    vec3 V = normalize(uViewPos - vPos);
    vec3 H = normalize(L + V);

    float diff = max(dot(N,L),0);
    float spec = pow(max(dot(N,H),0), 64.0);

    vec3 texColor = texture(uTex, vUV).rgb;

    vec3 color = texColor * (0.1 + 1.2*diff) + spec*0.4;
    FragColor = vec4(color,1);
}