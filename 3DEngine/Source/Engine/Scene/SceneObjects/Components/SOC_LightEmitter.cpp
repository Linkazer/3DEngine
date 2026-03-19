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

LightData SOC_LightEmitter::GetLightData() const
{
	return emitter.GetLightData();
}
