#pragma once
#include <glm\glm.hpp>

enum class LightType
{
	Directional,
	Point,
	Spot
};

struct LightData
{
	LightType type;

	glm::vec3 position;
	glm::vec3 direction;

	glm::vec3 color;

	//Attenuation
	float linear;
	float quadratic;

	//Spot
	float cutoffAngle;
	float outerCutoffAngle;
};