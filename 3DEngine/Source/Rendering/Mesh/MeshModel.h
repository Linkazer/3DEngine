#pragma once

#include <vector>

#include "Rendering\Data\VertexData.h"
#include <Rendering\Mesh\MeshData.h>

/// <summary>
/// Contains the data of a Model.
/// </summary>
class MeshModel
{
public :
	MeshModel();
	virtual ~MeshModel() = default;

	virtual void LoadMesh(const std::vector<MeshData>& meshesData);
};
