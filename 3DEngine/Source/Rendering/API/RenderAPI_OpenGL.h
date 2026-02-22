#pragma once

#include "Rendering\RenderAPI.h"
#include "Rendering\API\OpenGL\Mesh\OpenGLMeshRenderer.h"

#include "Rendering\Shaders\Shader.h"

#include <vector>
#include <memory>

class Window;
class SceneViewport;
class SOC_Renderer;
class MeshRenderer;
class MeshModel;

class RenderAPI_OpenGL : public RenderAPI<OpenGLMeshRenderer>
{
public :
	RenderAPI_OpenGL() = default;
	~RenderAPI_OpenGL() override = default;

	bool Initialize() override;
	void Clean() override;

	void Render(Window& window, SceneViewport& viewportToRender) override;

	std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform) override;
	std::shared_ptr<MeshModel> CreateMeshModel() override;

	void AddApiRendererToRender(OpenGLMeshRenderer& rendererToAdd) override;
	void RemoveApiRendererToRender(OpenGLMeshRenderer& rendererToRemove) override;

private :
	std::vector<OpenGLMeshRenderer*> renderersToRender;

	//Test
	std::unique_ptr<Shader> testShader;
};
