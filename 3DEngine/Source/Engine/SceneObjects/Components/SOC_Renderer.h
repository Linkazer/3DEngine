#pragma once

#include <memory>

#include "Engine\SceneObjects\Components\SceneObjectComponent.h"
#include "Rendering\Mesh\MeshRenderer.h"

class MeshModel;

class SOC_Renderer : public SceneObjectComponent
{
public :
	SOC_Renderer(SceneObject& nParentObject, std::unique_ptr<MeshRenderer> nMeshRenderer);
	virtual ~SOC_Renderer() = default;

	using SceneObjectComponent::Initialize; //Note : Nécessaire pour éviter de cacher les surcharges de la classe mère.
	virtual void Initialize() override;
	virtual void OnDestroy() override;

	void SetModel(MeshModel* meshToSet);

protected :
	std::unique_ptr<MeshRenderer> meshRenderer;
};
