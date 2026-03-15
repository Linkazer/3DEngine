#pragma once

#include "Rendering\IRenderProvider.h"
#include "Rendering\API\OpenGL\Mesh\OpenGLMeshRenderer.h"

#include "Rendering\Shaders\Shader.h"

#include <Engine\AssetLoader\OpenGLAssetManager.h>

#include <vector>
#include <memory>

class WindowProvider;
class SceneViewport;
class MeshRenderer;
class MeshModel;

/// <summary>
/// RenderProvider using the OpenGL API. Manage all operations specifics to OpenGL.
/// </summary>
class OpenGLRenderProvider : public IRenderProviderImplementation<OpenGLMeshRenderer>
{
public :
	OpenGLRenderProvider();
	~OpenGLRenderProvider() override = default;

	bool Initialize() override;
	void Clean() override;

	void Render(WindowProvider& window, SceneViewport& viewportToRender) override;

	// Returns an OpenGLMeshRenderer as a MeshRenderer.
	std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform) override;
	// Returns an OpenGLMeshModel as a MeshModel.
	MeshModel* CreateMeshModel() override;

	void AddApiRendererToRender(OpenGLMeshRenderer& rendererToAdd) override;
	void RemoveApiRendererToRender(OpenGLMeshRenderer& rendererToRemove) override;

private :
	std::vector<OpenGLMeshRenderer*> renderersToRender;

	OpenGLAssetManager assetManager;

	//Test
	std::unique_ptr<Shader> testShader;
};
