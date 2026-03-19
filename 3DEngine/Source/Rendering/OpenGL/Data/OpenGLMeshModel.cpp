#include "OpenGLMeshModel.h"

#include <glad/glad.h>
#include <glm\glm.hpp>

#include <Rendering\Common\Data\VertexData.h>
#include <Engine\AssetManagement\AssetManager\OpenGL\OpenGLAssetManager.h>

//TEST
#include <iostream>

OpenGLMeshModel::OpenGLMeshModel()
{
}

void OpenGLMeshModel::LoadMesh(const MeshModelLoadedData& meshesData)
{
	meshes.clear();

	for (int i = 0; i < meshesData.meshes.size(); i++)
	{
		meshes.push_back(ProcessMesh(meshesData.meshes.at(i)));
	}

	materials.clear();

	for(int i = 0; i < meshesData.materials.size(); i++)
	{
		materials.push_back(OpenGLAssetManager::GetOrLoadMaterial(meshesData.materials[i].id));
	}
}

const std::vector<OpenGLMeshData> OpenGLMeshModel::GetMeshes() const
{
	return meshes;
}

const std::vector<OpenGLMaterial*> OpenGLMeshModel::GetMaterials() const
{
	return materials;
}

OpenGLMeshData OpenGLMeshModel::ProcessMesh(const MeshLoadedData& meshData) const
{
	return OpenGLMeshData(meshData.vertices, meshData.indices, meshData.materialId);
}
