#include "OpenGL_MeshModel.h"

#include <glad/glad.h>

#include "Rendering\Data\VertexData.h"

//TEST
#include <iostream>

OpenGL_MeshModel::OpenGL_MeshModel()
{
}

OpenGL_MeshModel::~OpenGL_MeshModel()
{
}

void OpenGL_MeshModel::LoadMesh()
{
	MeshModel::LoadMesh();

	//Generate Buffers
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	//Link VAO
	glBindVertexArray(VAO);

	//Link and setup VBO
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(VertexData), &vertices[0], GL_STATIC_DRAW);

	//Link and setup EBO
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

	//Vertex shader data setup
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)offsetof(VertexData, normal));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertexData), (void*)offsetof(VertexData, uv));

	glBindVertexArray(0);
}

unsigned int OpenGL_MeshModel::GetVAO() const
{
	std::cout << "Test VAO Model" << std::endl;
	return VAO;
}