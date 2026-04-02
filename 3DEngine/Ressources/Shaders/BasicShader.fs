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
in mat3 TBN;

uniform Material material;

uniform int directionalLightsAmount;
uniform LightData directionalLights[MAX_LIGHT_DIRECTIONAL];
uniform int pointLightsAmount;
uniform LightData pointLights[MAX_LIGHT_POINT];
uniform int spotLightsAmount;
uniform LightData spotLights[MAX_LIGHT_SPOT];

uniform vec3 ambientColor;
uniform vec3 color;
uniform vec3 viewPosition;

vec4 CalculateAmbientLight();
vec4 CalculateDirectionLight(LightData light, vec3 normal, vec3 viewDir);
vec4 CalculatePointLight(LightData light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec4 CalculateSpotLight(LightData light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{
	vec4 result;

    vec3 norm = texture(material.normal[0], TexCoords).rgb;
    norm = norm * 2.0 - 1.0;
    norm = normalize(TBN * norm);

    vec3 viewDir = normalize(viewPosition - FragPos);

    result += CalculateAmbientLight();

	for(int i = 0; i < directionalLightsAmount; i++)
    {
        result += CalculateDirectionLight(directionalLights[i], norm, viewDir);
    }
    
	for(int i = 0; i < pointLightsAmount; i++)
    {
        result += CalculatePointLight(pointLights[i], norm, FragPos, viewDir);
    }

	for(int i = 0; i < spotLightsAmount; i++)
    {
        result += CalculateSpotLight(spotLights[i], norm, FragPos, viewDir);
    }

    FragColor = vec4(result.rgb, 1.0f);
}

vec4 CalculateAmbientLight()
{
     vec4 ambient = vec4(ambientColor, 1.0) * texture(material.diffuse[0], TexCoords);

     return ambient;
}

vec4 CalculateDirectionLight(LightData light, vec3 normal, vec3 viewDir)
{
    //Diffuse
    vec3 lightDir = normalize(light.direction);
    float diff = max(dot(normal, lightDir), 0.0);
    vec4 diffuse = vec4(light.color * diff, 1.0) * texture(material.diffuse[0], TexCoords);

    //Specular
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    vec4 specular = vec4(light.color * spec, 1.0) * texture(material.specular[0], TexCoords);

    return (diffuse + specular);
}

vec4 CalculatePointLight(LightData light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    //Diffuse
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec4 diffuse = vec4(light.color * diff, 1.0) * texture(material.diffuse[0], TexCoords);

    //Specular
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    vec4 specular = vec4(light.color * spec, 1.0) * texture(material.specular[0], TexCoords);

    //Attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (1.0 + light.linear * distance + light.quadratic * (distance * distance));    
    diffuse *= attenuation;
    specular *= attenuation;

    return (diffuse + specular);
}

vec4 CalculateSpotLight(LightData light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    //Diffuse
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec4 diffuse = vec4(light.color * diff, 1.0) * texture(material.diffuse[0], TexCoords);

    //Specular
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    vec4 specular = vec4(light.color * spec, 1.0) * texture(material.specular[0], TexCoords);

    //Attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (1.0 + light.linear * distance + light.quadratic * (distance * distance));
    diffuse *= attenuation;
    specular *= attenuation;

    //Spot edges
    float theta = dot(lightDir, normalize(-light.direction)); 
    float epsilon = light.cutoffAngle - light.outerCutoffAngle;
    float intensity = clamp((theta - light.outerCutoffAngle) / epsilon, 0.0, 1.0);
    diffuse *= intensity;
    specular *= intensity;

    return (diffuse + specular);
}