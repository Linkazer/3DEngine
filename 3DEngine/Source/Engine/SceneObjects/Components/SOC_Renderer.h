#ifndef SOC_RENDERER_H
#define SOC_RENDERER_H

#include <memory>
#include <vector>

#include "Engine\SceneObjects\Components\SceneObjectComponent.h"

#pragma once
class RenderModel;

/// <summary>
/// SceneObjectComponent used to render a SceneObject.
/// </summary>
class SOC_Renderer : public SceneObjectComponent
{
public :
	SOC_Renderer();
	virtual ~SOC_Renderer();

	std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const override;

	virtual void Initialize() override;
	virtual void Destroy() override;

	virtual void SetModel();

	virtual unsigned int GetRenderBuffer();

	std::vector<unsigned int> GetIndices();

protected :
	std::shared_ptr<RenderModel> renderModel;
};

#endif // !SOC_RENDERER_H
