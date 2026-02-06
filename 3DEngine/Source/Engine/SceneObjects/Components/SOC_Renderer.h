#ifndef SOC_RENDERER_H
#define SOC_RENDERER_H

#include "Engine\SceneObjects\Components\SceneObjectComponent.h"

#pragma once
class MeshModel;

class SOC_Renderer : public SceneObjectComponent
{
public :
	SOC_Renderer();
	virtual ~SOC_Renderer();

	virtual std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const override = 0;

	virtual void Initialize() override;
	virtual void Destroy() override;

	virtual void SetModel(MeshModel& meshToSet) = 0;
};

#endif // !SOC_RENDERER_H
