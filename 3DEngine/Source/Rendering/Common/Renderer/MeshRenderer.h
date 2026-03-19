#pragma once
#include <string>

#include <Engine\Scene\SceneObjects\Transform.h>

class MeshModel;

/// <summary>
/// Manage the data used by the RenderSystem to render a MeshModel according to a Transform.
/// </summary>
class MeshRenderer
{
public :
	MeshRenderer(Transform& nTransform);
	virtual ~MeshRenderer() = default;

	void AddToRenderLoop();
	void RemoveFromRenderLoop();

	virtual void SetModel(std::string meshPath) = 0;
	virtual void SetMaterial(std::string id) = 0;

	const Transform& GetTransform() const { return transform; }

private :
	Transform& transform;
};
