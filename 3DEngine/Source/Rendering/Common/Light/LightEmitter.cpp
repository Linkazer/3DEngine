#include "LightEmitter.h"

#include <Rendering\Common\RenderSystem.h>

LightEmitter::LightEmitter(Transform& nTransform)
	: transform(nTransform)
	, type(LightType::Directional)
	, color(glm::vec3(1.0f, 1.0f, 1.0f))
	, linear(0.09f)
	, quadratic(0.032f)
	, cutoffAngle(0.0f)
	, outerCutoffAngle(0.0f)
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
		cutoffAngle,
		outerCutoffAngle
	};
}

void LightEmitter::AddToRenderLoop()
{
	GetRenderSystem().GetAPI().AddLightEmitterToRender(*this);
}

void LightEmitter::RemoveFromRenderLoop()
{
	GetRenderSystem().GetAPI().RemoveLightEmitterToRender(*this);
}