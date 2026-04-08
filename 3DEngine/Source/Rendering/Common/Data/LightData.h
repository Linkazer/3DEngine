#pragma once
#include <glm\glm.hpp>

enum class LightType
{
	Directional = 0,
	Point = 1,
	Spot = 2,
	Count = 3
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
	//Test
	float radius;

	//Spot
	float cutoffAngle;
	float outerCutoffAngle;
};