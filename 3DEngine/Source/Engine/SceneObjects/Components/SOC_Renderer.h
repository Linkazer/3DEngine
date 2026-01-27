#ifndef SOC_RENDERER_H
#define SOC_RENDERER_H

#include "Engine\SceneObjects\Components\SceneObjectComponent.h"

#pragma once
class SOC_Renderer : public SceneObjectComponent
{
public :
	SOC_Renderer();
	virtual ~SOC_Renderer();

	std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const override;

	void Initialize() override;
	void Destroy() override;

	//REVIEW : On va uniquement récupérer les données, et faire les rendus dans les RenderEngine avec les données récupérées. A voir si on aura besoin de différentes structures de rendu par RenderEngine
	void GetRenderData();
};

#endif // !SOC_RENDERER_H
