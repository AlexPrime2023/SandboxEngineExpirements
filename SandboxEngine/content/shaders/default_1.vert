#version 450 core

layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_normal;
layout(location = 2) in vec2 a_texCoord;
layout (location = 3) in vec3 a_tangent;

out vec2 v_texCoord;
out mat3 v_tbn;
out vec3 v_fragPosition;

uniform mat4 u_view;
uniform mat4 u_projection;
uniform mat4 u_model;

void main() {
	v_texCoord = a_texCoord;

	vec4 worldPos = u_model * vec4(a_position, 1.0);
	v_fragPosition = worldPos.xyz;

	vec3 normal = normalize(mat3(transpose(inverse(u_model))) * a_normal);
    vec3 tangent = normalize(mat3(transpose(inverse(u_model))) * a_tangent);
    vec3 bitangent = cross(normal, tangent);

	v_tbn = mat3(tangent, bitangent, normal);

    gl_Position = u_projection * u_view * worldPos;
}
