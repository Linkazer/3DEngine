#pragma once

#include <Rendering\Common\IRenderProvider.h>

#include <Engine\AssetManagement\AssetManager\OpenGL\OpenGLAssetManager.h>

#include <Rendering\Common\Shaders\Shader.h>
#include <Rendering\OpenGL\Renderer\OpenGLMeshRenderer.h>

#include <vector>
#include <memory>

class WindowProvider;
class SceneViewport;
class MeshRenderer;
class LightEmitter;
class MeshModel;

/// <summary>
/// RenderProvider using the OpenGL API. Manage all operations specifics to OpenGL.
/// </summary>
class OpenGLRenderProvider : public IRenderProviderImplementation<OpenGLMeshRenderer>
{
public :
	OpenGLRenderProvider() = default;
	~OpenGLRenderProvider() override = default;

	bool Initialize() override;
	void Clean() override;

	void Render(const WindowProvider& window, const SceneViewport& viewportToRender) override;

	// Returns an OpenGLMeshRenderer as a MeshRenderer.
	std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform) override; // CODE REVIEW : Voir pour le Mettre dans l'Asset Manager

	void AddApiRendererToRender(OpenGLMeshRenderer& rendererToAdd) override;
	void RemoveApiRendererToRender(OpenGLMeshRenderer& rendererToRemove) override;

	void AddLightEmitterToRender(LightEmitter& emitterToAdd) override;
	void RemoveLightEmitterToRender(LightEmitter& emitterToRemove) override;

private :
	std::vector<OpenGLMeshRenderer*> renderersToRender;
	std::vector<LightEmitter*> lightEmitterToRender;

	//Test
	std::unique_ptr<Shader> testShader;

	void SetUpRendererMaterial(unsigned int glId, int textureIndex, std::string shaderParameter);
};
