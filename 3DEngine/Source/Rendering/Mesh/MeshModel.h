#ifndef MESHMODEL_H
#define MESHMODEL_H

#include <vector>

#pragma once
class VertexData;

class MeshModel
{
public :
	MeshModel();
	virtual ~MeshModel();

	virtual void LoadMesh();

protected :
	std::vector<VertexData> vertices;
	std::vector<unsigned int> indices;
};

#endif // !MESHMODEL_H
