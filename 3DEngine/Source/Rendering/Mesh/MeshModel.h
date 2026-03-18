#pragma once

#include <vector>

#include "Rendering\Data\VertexData.h"
#include <Rendering\Mesh\MeshData.h>

#include <Engine\AssetLoader\MeshModelLoadedData.h>

/// <summary>
/// Contains the data of a Model.
/// </summary>
class MeshModel
{
public :
	MeshModel() = default;
	virtual ~MeshModel() = default;

	virtual void LoadMesh(const MeshModelLoadedData& meshesData);
};
