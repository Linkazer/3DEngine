#ifndef SOC_RENDERER_OPENGL
#define SOC_RENDERER_OPENGL

#include <memory>

#include "Engine\SceneObjects\Components\SOC_Renderer.h"

#pragma once
class RenderModel_OpenGL;
class SceneObjectComponent;

class SOC_Renderer_OpenGL : public SOC_Renderer
{
public :
	SOC_Renderer_OpenGL();
	virtual ~SOC_Renderer_OpenGL();

	std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const override;

	void Initialize() override;
	void Destroy() override;

	void SetModel() override;

	unsigned int GetRenderBuffer() override;

private :
	std::shared_ptr<RenderModel_OpenGL> apiRenderModel;
};

#endif // !SOC_RENDERER_OPENGL
