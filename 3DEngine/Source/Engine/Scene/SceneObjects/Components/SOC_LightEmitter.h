#pragma once
#include <glm\glm.hpp>

#include <Engine\Scene\SceneObjects\Components\SceneObjectComponent.h>

#include <Rendering\Common\Light\LightEmitter.h>

class SOC_LightEmitter : public SceneObjectComponent
{
public:
	SOC_LightEmitter(SceneObject& nParentObject);
	virtual ~SOC_LightEmitter() override = default;

	LightData GetLightData() const;

	using SceneObjectComponent::Initialize; //Note : Nécessaire pour éviter de cacher les surcharges de la classe mère.
	virtual void Initialize() override;
	virtual void OnDestroy() override;

	void OnDrawGizmo() override;

	void SetLightType(LightType typeToSet);
	void SetColor(glm::vec3 colorToSet);
	glm::vec3 GetColor();
	void SetDistance(float nLinear, float nQuadratic);
	void SetSpotAngle(float nCutoffAngle, float nOuterCutoffAngle);

protected:
	LightEmitter emitter;
};
