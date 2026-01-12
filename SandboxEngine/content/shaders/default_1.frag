#version 450 core

in mat3 v_tbn;
in vec2 v_texCoord;
in vec3 v_fragPosition;

out vec4 FragColor;


// Textures
uniform sampler2D u_diffuseTexture;
uniform sampler2D u_aoTexture;
uniform sampler2D u_emissiveTexture;
uniform sampler2D u_normalMap;
uniform sampler2D u_metalRoughness;

uniform samplerCube u_irradianceMap;
uniform samplerCube u_reflectanceMap;
//

uniform vec3 u_cameraPosition;
uniform float u_emissiveIntensity;
uniform vec3 u_lightDirection;
uniform vec3 u_lightColor;

const float PI = 3.14159265359;

// Helper function: Fresnel effect (Schlick Approximation)
vec3 FresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(1.0 - clamp(cosTheta, 0.0, 1.0), 5.0);
}

float GGX_PartialGeometry(float cosThetaN, float alpha)
{
    float cosTheta_sqr = clamp(cosThetaN*cosThetaN, 0.0, 1.0);
    float tan2 = ( 1.0 - cosTheta_sqr ) / cosTheta_sqr;
    float GP = 2.0 / ( 1.0 + sqrt( 1.0 + alpha * alpha * tan2 ) );
    return GP;
}

float GGX_Distribution(float cosThetaNH, float alpha)
{
    float alpha2 = alpha * alpha;
    float NH_sqr = clamp(cosThetaNH * cosThetaNH, 0.0, 1.0);
    float den = NH_sqr * alpha2 + (1.0 - NH_sqr);
    return alpha2 / ( PI * den * den );
}

vec3 CookTorrance_GGX(vec3 n, vec3 l, vec3 v, vec3 albedo, vec3 F0, float roughness) {
    n = normalize(n);
    v = normalize(v);
    l = normalize(l);
    vec3 h = normalize(v+l);
    //precompute dots
    float NL = dot(n, l);
    if (NL <= 0.0) 
        return vec3(0.0);
    float NV = dot(n, v);
    if (NV <= 0.0) 
        return vec3(0.0);
    float NH = dot(n, h);
    float HV = dot(h, v);
    
    //precompute roughness square
    float roug_sqr = roughness *  roughness;
    
    //calc coefficients
    float G = GGX_PartialGeometry(NV, roug_sqr) * GGX_PartialGeometry(NL, roug_sqr);
    float D = GGX_Distribution(NH, roug_sqr);
    vec3 F = FresnelSchlick(HV, F0);

    //mix
    vec3 specK = G * D * F * 0.25 / (NV + 0.001);    
    vec3 diffK = clamp(1.0 - F, 0.0, 1.0);
    return max(vec3(0.0), albedo * diffK * NL / PI + specK);
}

vec3 calculateDiffuseIBL(vec3 normal, vec3 albedo) {
    vec3 irradiance = texture(u_irradianceMap, normal).rgb;
    return irradiance * albedo;
}

vec3 calculateSpecularIBL(vec3 normal, vec3 viewDir, float roughness, vec3 F0) {
    vec3 R = reflect(-viewDir, normal);
    float mipLevel = roughness * float(textureQueryLevels(u_reflectanceMap) - 1);
    vec3 prefilteredColor = textureLod(u_reflectanceMap, R, mipLevel).rgb;
    return prefilteredColor * F0;
}

vec4 SRGBtoLinear(vec4 srgb) {
    vec3 linOut = pow(srgb.xyz, vec3(2.2));
    return vec4(linOut, srgb.w);
}

vec4 RGBMToLinear(in vec4 value) {
    float maxRange = 6.0;
    return vec4(value.xyz * value.w * maxRange, 1.0);
}

vec3 linearToSRGB(vec3 color) {
    return pow(color, vec3(1.0 / 2.2));
}

void main() {
    // 1. Extract the normal from the normal map
    vec3 normal = texture(u_normalMap, v_texCoord).rgb;
    normal = normalize(normal * 2.0 - 1.0);
    normal = normalize(v_tbn * normal);

    vec3 V = normalize(u_cameraPosition - v_fragPosition);
    vec3 L = normalize(u_lightDirection - v_fragPosition);
    vec3 H = normalize(V + L);

    vec3 albedo = pow(texture(u_diffuseTexture, v_texCoord).rgb, vec3(2.2));
    float ao = texture(u_aoTexture, v_texCoord).r;
    vec3 emission = pow(texture(u_emissiveTexture, v_texCoord).rgb, vec3(2.2));

    vec4 metalRough = texture(u_metalRoughness, v_texCoord);
    float roughness = clamp(metalRough.g, 0.01, 1.0);
    float metallic = clamp(metalRough.b, 0.0, 1.0);

    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    vec3 specular  = CookTorrance_GGX(normal, L, normalize(v_fragPosition), albedo, F0, roughness);

    vec3 diffuseIBL = calculateDiffuseIBL(normal, albedo);
    diffuseIBL = pow(diffuseIBL, vec3(2.2));

    vec3 specularIBL = calculateSpecularIBL(normal, V, roughness, F0);
    specularIBL = pow(specularIBL, vec3(2.2));

    vec3 result = (diffuseIBL + specularIBL + specular) * ao + emission;
    result = pow(result, vec3(1.0 / 2.2));

    FragColor = vec4(result, 1.0);
}
