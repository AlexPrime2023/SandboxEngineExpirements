#version 450 core

in vec3 v_texCoords;

uniform samplerCube u_skybox;

out vec4 FragColor;

void main() {
    FragColor = texture(u_skybox, v_texCoords);
}
