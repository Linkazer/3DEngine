#version 420 core
#define MAX_MATERIAL_DIFFUSE 8
#define MAX_MATERIAL_SPECULAR 4
#define MAX_MATERIAL_NORMAL 1
#define MAX_LIGHT_POINT 4
#define MAX_LIGHT_DIRECTIONAL 2
#define MAX_LIGHT_SPOT 4

layout (location = 0) out vec4 FragColor;

struct Material {
    sampler2D diffuse[MAX_MATERIAL_DIFFUSE];
    sampler2D specular[MAX_MATERIAL_SPECULAR];
    sampler2D normal[MAX_MATERIAL_NORMAL];
    float shininess;
}; 

struct LightData
{
	vec3 position;
	vec3 direction;
	vec3 color;

	float linear;
	float quadratic;

	float cutoffAngle;
	float outerCutoffAngle;
};

in vec3 FragPos;
in vec2 TexCoords;
in vec3 Normal;

uniform Material material;
uniform LightData directionalLights[MAX_LIGHT_DIRECTIONAL];
uniform LightData pointLights[MAX_LIGHT_POINT];
uniform LightData spotLights[MAX_LIGHT_SPOT];
uniform vec3 color;
uniform vec3 viewPosition;

vec4 CalculateDirectionLight(LightData light, vec3 normal, vec3 viewDir);

void main()
{
	vec4 result;

    vec3 norm = normalize(Normal);

    vec3 viewDir = normalize(viewPosition - FragPos);

	for(int i = 0; i < MAX_LIGHT_DIRECTIONAL; i++)
    {
        result += CalculateDirectionLight(directionalLights[i], norm, viewDir);
    }

    FragColor = vec4(result.rgb, 1.0f);
}

vec4 CalculateDirectionLight(LightData light, vec3 normal, vec3 viewDir)
{
    //Ambient
    vec4 ambient = vec4(light.color, 1.0) * 0.1f * texture(material.diffuse[0], TexCoords);

    //Diffuse
    vec3 lightDir = normalize(light.direction);
    float diff = max(dot(normal, lightDir), 0.0);
    vec4 diffuse = vec4(light.color * diff, 1.0) * texture(material.diffuse[0], TexCoords);

    //Specular
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    vec4 specular = vec4(light.color * spec, 1.0) * texture(material.specular[0], TexCoords);

    return (ambient + diffuse + specular);
}
