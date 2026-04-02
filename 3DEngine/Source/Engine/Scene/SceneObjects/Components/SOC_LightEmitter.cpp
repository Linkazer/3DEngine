#include "SOC_LightEmitter.h"

#include <Engine\Scene\SceneObjects\SceneObject.h>
#include <Engine\Scene\SceneObjects\Transform.h>

SOC_LightEmitter::SOC_LightEmitter(SceneObject& nParentObject)
	: SceneObjectComponent(nParentObject)
	, emitter(LightEmitter(nParentObject.GetTransform()))
{
}

void SOC_LightEmitter::Initialize()
{
	emitter.AddToRenderLoop();
}

void SOC_LightEmitter::OnDestroy()
{
	emitter.RemoveFromRenderLoop();
}

void SOC_LightEmitter::SetLightType(LightType typeToSet)
{
	emitter.SetLightType(typeToSet);
}

void SOC_LightEmitter::SetColor(glm::vec3 colorToSet)
{
	emitter.SetColor(colorToSet);
}

glm::vec3 SOC_LightEmitter::GetColor()
{
	return emitter.GetLightData().color;
}

void SOC_LightEmitter::SetDistance(float nLinear, float nQuadratic)
{
	emitter.SetDistance(nLinear, nQuadratic);
}

void SOC_LightEmitter::SetSpotAngle(float nCutoffAngle, float nOuterCutoffAngle)
{
	emitter.SetSpotAngle(nCutoffAngle, nOuterCutoffAngle);
}

LightData SOC_LightEmitter::GetLightData() const
{
	return emitter.GetLightData();
}
