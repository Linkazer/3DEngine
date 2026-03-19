#pragma once
#include <glm\glm.hpp>

#include <Engine\Scene\SceneObjects\Components\SceneObjectComponent.h>

#include <Rendering\Common\Light\LightEmitter.h>

class SOC_LightEmitter : public SceneObjectComponent
{
public:
	SOC_LightEmitter(SceneObject& nParentObject);
	virtual ~SOC_LightEmitter() override = default;

	using SceneObjectComponent::Initialize; //Note : Nécessaire pour éviter de cacher les surcharges de la classe mère.
	virtual void Initialize() override;
	virtual void OnDestroy() override;

	LightData GetLightData() const;

protected:
	LightEmitter emitter;
};
