#pragma once

#include <vector>

#include <Rendering\Common\Data\VertexData.h>
#include <Rendering\Common\Data\MeshData.h>

#include <Engine\AssetManagement\AssetLoader\Common\Data\MeshModelLoadedData.h>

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
