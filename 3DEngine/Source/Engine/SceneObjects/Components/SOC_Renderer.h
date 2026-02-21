#pragma once

#include "Engine\SceneObjects\Components\SceneObjectComponent.h"

class MeshModel;

class SOC_Renderer : public SceneObjectComponent
{
public :
	SOC_Renderer(SceneObject& nParentObject);
	virtual ~SOC_Renderer() = default;

	using SceneObjectComponent::Initialize; //Note : Nécessaire pour éviter de cacher les surcharges de la classe mère.
	virtual void Initialize() override;
	virtual void OnDestroy() override;

	virtual void SetModel(MeshModel& meshToSet) = 0;
};
