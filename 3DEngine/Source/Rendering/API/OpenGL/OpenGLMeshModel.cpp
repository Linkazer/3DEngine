#include "OpenGLMeshModel.h"

#include <glad/glad.h>

#include "Rendering\Data\VertexData.h"

//TEST
#include <iostream>
#include <glm\glm.hpp>
#include <Engine\AssetLoader\OpenGLAssetManager.h>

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
	//CODE REVIEW : à mettre dans le Mesh
	OpenGLMeshData nMesh = OpenGLMeshData(&meshData.vertices, &meshData.indices, meshData.materialId);

	//Generate Buffers
	glGenVertexArrays(1, &nMesh.VAO);
	glGenBuffers(1, &nMesh.VBO);
	glGenBuffers(1, &nMesh.EBO);

	//Link VAO
	glBindVertexArray(nMesh.VAO);

	//Link and setup VBO
	glBindBuffer(GL_ARRAY_BUFFER, nMesh.VBO);
	glBufferData(GL_ARRAY_BUFFER, nMesh.vertices.size() * sizeof(VertexData), &nMesh.vertices[0], GL_STATIC_DRAW);

	//Link and setup EBO
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, nMesh.EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, nMesh.indices.size() * sizeof(unsigned int), &nMesh.indices[0], GL_STATIC_DRAW);

	//Vertex shader data setup
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)offsetof(VertexData, normal));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)offsetof(VertexData, uv));
	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)offsetof(VertexData, tangent));
	glEnableVertexAttribArray(4);
	glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)offsetof(VertexData, bitangent));

	glBindVertexArray(0);

	return nMesh;
}
