#version 420 core
#define MAX_MATERIAL_DIFFUSE 8

layout (location = 0) out vec4 FragColor;

struct Material {
    sampler2D diffuse[MAX_MATERIAL_DIFFUSE];
}; 

in vec3 FragPos;
in vec2 TexCoords;

uniform Material material;
uniform vec3 color;

void main()
{
    FragColor = vec4(texture(material.diffuse[0], TexCoords).rgb, 1.0f);
}
