#pragma once

#include "Engine\SceneObjects\Transform.h"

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

	virtual void SetModel(MeshModel* meshToSet) = 0;

	const Transform& GetTransform() const { return transform; }

private :
	Transform& transform;
};
