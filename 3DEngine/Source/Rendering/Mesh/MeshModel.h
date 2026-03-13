#pragma once

#include <vector>

#include "Rendering\Data\VertexData.h"

/// <summary>
/// Contains the data of a Model.
/// </summary>
class MeshModel
{
public :
	MeshModel();
	virtual ~MeshModel() = default;

	virtual void LoadMesh();

	std::vector<unsigned int> GetIndices() const { return indices; }

protected :
	std::vector<VertexData> vertices;
	std::vector<unsigned int> indices;
};
