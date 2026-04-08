#include "LightEmitter.h"

#include <Rendering\Common\RenderSystem.h>

LightEmitter::LightEmitter(Transform& nTransform)
	: transform(nTransform)
	, type(LightType::Directional)
	, color(glm::vec3(1.0f, 1.0f, 1.0f))
	, linear(0.09f)
	, quadratic(0.032f)
	, cutoffAngle(10.0f)
	, outerCutoffAngle(10.0f)
{
}

LightData LightEmitter::GetLightData() const
{
	return LightData
	{
		type,
		transform.GetPosition(),
		transform.GetForwardVector(),
		color,
		linear,
		quadratic,
		0,
		cutoffAngle,
		outerCutoffAngle
	};
}

void LightEmitter::AddToRenderLoop()
{
	RenderSystem::GetInstance().GetAPI().AddLightEmitterToRender(*this);
}

void LightEmitter::RemoveFromRenderLoop()
{
	RenderSystem::GetInstance().GetAPI().RemoveLightEmitterToRender(*this);
}


void LightEmitter::SetLightType(LightType typeToSet)
{
	type = typeToSet;
}

void LightEmitter::SetColor(glm::vec3 colorToSet)
{
	color = colorToSet;
}

void LightEmitter::SetDistance(float nLinear, float nQuadratic)
{
	linear = nLinear;
	quadratic = nQuadratic;
}

void LightEmitter::SetSpotAngle(float nCutoffAngle, float nOuterCutoffAngle)
{
	cutoffAngle = glm::radians(nCutoffAngle);
	if (nOuterCutoffAngle > nCutoffAngle)
	{
		outerCutoffAngle = glm::radians(nOuterCutoffAngle);
	}
	else
	{
		outerCutoffAngle = cutoffAngle;
	}
}