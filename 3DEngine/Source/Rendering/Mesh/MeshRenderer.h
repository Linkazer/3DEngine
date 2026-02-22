#pragma once

#include "Engine\SceneObjects\Transform.h"

class MeshModel;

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
