#pragma once

#include <Engine\Scene\SceneObjects\Transform.h>
#include <Rendering\Common\Data\LightData.h>

class LightEmitter
{
public :
	LightEmitter(Transform& nTransform);
	~LightEmitter() = default;

	LightData GetLightData() const;

	void AddToRenderLoop();
	void RemoveFromRenderLoop();

private:
	Transform& transform;

	LightType type;

	glm::vec3 color;

	//Attenuation
	float linear;
	float quadratic;

	//Spot
	float cutoffAngle;
	float outerCutoffAngle;
};

