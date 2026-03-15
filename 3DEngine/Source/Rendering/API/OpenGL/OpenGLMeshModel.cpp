#include "OpenGLMeshModel.h"

#include <glad/glad.h>

#include "Rendering\Data\VertexData.h"

//TEST
#include <iostream>

OpenGLMeshModel::OpenGLMeshModel()
{
}

void OpenGLMeshModel::LoadMesh(const std::vector<MeshData>& meshesData)
{
	meshes.clear();

	for (int i = 0; i < meshesData.size(); i++)
	{
		meshes.push_back(ProcessMesh(meshesData.at(i)));
	}
}

const std::vector<OpenGLMeshData> OpenGLMeshModel::GetMeshes() const
{
	return meshes;
}

OpenGLMeshData OpenGLMeshModel::ProcessMesh(const MeshData& meshData) const
{
	OpenGLMeshData nMesh = OpenGLMeshData(&meshData.vertices, &meshData.indices);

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

	glBindVertexArray(0);

	return nMesh;
}
