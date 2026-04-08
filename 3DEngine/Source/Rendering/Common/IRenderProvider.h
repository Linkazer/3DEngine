#pragma once

#include <memory>

#include <Rendering\Common\RenderContext.h>
#include <Rendering\OpenGL\Gizmo\Gizmos.h>

class WindowProvider;
class SceneViewport;
class MeshRenderer;
class MeshModel;
class LightEmitter;
class Transform;

/// <summary>
/// Manage the communication between the RenderSystem and a RenderProvider, using a specific API.
/// </summary>
class IRenderProvider
{
public :
	IRenderProvider() = default;
	virtual ~IRenderProvider() = default;

	virtual bool Initialize(Gizmos::Context& gizmosContext) = 0;
	virtual void Clean() = 0;

	virtual void Render(RenderContext& renderContext) = 0;

	/// <summary>
	/// Create a MeshRenderer depending of the API used by the Provider.
	/// </summary>
	/// <param name="linkedTransform">The Transform the MeshRenderer must use.</param>
	/// <returns></returns>
	virtual std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform) = 0;

	virtual void AddRendererToRender(MeshRenderer& rendererToAdd) = 0;
	virtual void RemoveRendererToRender(MeshRenderer& rendererToRemove) = 0;

	virtual void AddLightEmitterToRender(LightEmitter& emitterToAdd) = 0;
	virtual void RemoveLightEmitterToRender(LightEmitter& emitterToRemove) = 0;
};

/// <summary>
/// Interface used to implement a RenderProvider, specifying the different type of data it uses.
/// </summary>
/// <typeparam name="RendererType">The type of MeshRenderer used by the API.</typeparam>
template <typename RendererType>
	requires std::derived_from<RendererType, MeshRenderer>
class IRenderProviderImplementation : public IRenderProvider
{
public :
	IRenderProviderImplementation() = default;
	virtual ~IRenderProviderImplementation() override = default;

	void AddRendererToRender(MeshRenderer& rendererToAdd) override;
	void RemoveRendererToRender(MeshRenderer& rendererToRemove) override;

	virtual void AddApiRendererToRender(RendererType& rendererToAdd) = 0;
	virtual void RemoveApiRendererToRender(RendererType& rendererToRemove) = 0;
};

template<typename RendererType>
	requires std::derived_from<RendererType, MeshRenderer>
inline void IRenderProviderImplementation<RendererType>::AddRendererToRender(MeshRenderer& rendererToAdd)
{
	auto* rnd = dynamic_cast<RendererType*>(&rendererToAdd);
	if (rnd != nullptr)
	{
		AddApiRendererToRender(*rnd);
	}
}

template<typename RendererType>
	requires std::derived_from<RendererType, MeshRenderer>
inline void IRenderProviderImplementation<RendererType>::RemoveRendererToRender(MeshRenderer& rendererToRemove)
{
	auto* rnd = dynamic_cast<RendererType*>(&rendererToRemove);
	if (rnd != nullptr)
	{
		RemoveApiRendererToRender(*rnd);
	}
}
