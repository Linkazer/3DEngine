#pragma once

#include <memory>

class Window;
class SceneViewport;
class MeshRenderer;
class MeshModel;
class Transform;

class IRenderAPI
{
public :
	IRenderAPI() = default;
	virtual ~IRenderAPI() = default;

	virtual bool Initialize() = 0;
	virtual void Clean() = 0;

	virtual void Render(Window& window, SceneViewport& viewportToRender) = 0;

	virtual std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform) = 0;
	virtual std::shared_ptr<MeshModel> CreateMeshModel() = 0;

	virtual void AddRendererToRender(MeshRenderer& rendererToAdd) = 0;
	virtual void RemoveRendererToRender(MeshRenderer& rendererToRemove) = 0;
};

template <typename RendererType>
	requires std::derived_from<RendererType, MeshRenderer>
class RenderAPI : public IRenderAPI
{
public :
	RenderAPI() = default;
	virtual ~RenderAPI() = default;

	void AddRendererToRender(MeshRenderer& rendererToAdd) override;
	void RemoveRendererToRender(MeshRenderer& rendererToRemove) override;

	virtual void AddApiRendererToRender(RendererType& rendererToAdd) = 0;
	virtual void RemoveApiRendererToRender(RendererType& rendererToRemove) = 0;
};

template<typename RendererType>
	requires std::derived_from<RendererType, MeshRenderer>
inline void RenderAPI<RendererType>::AddRendererToRender(MeshRenderer& rendererToAdd)
{
	auto* rnd = dynamic_cast<RendererType*>(&rendererToAdd);
	if (rnd != nullptr)
	{
		AddApiRendererToRender(*rnd);
	}
}

template<typename RendererType>
	requires std::derived_from<RendererType, MeshRenderer>
inline void RenderAPI<RendererType>::RemoveRendererToRender(MeshRenderer& rendererToRemove)
{
	auto* rnd = dynamic_cast<RendererType*>(&rendererToRemove);
	if (rnd != nullptr)
	{
		RemoveApiRendererToRender(*rnd);
	}
}
