#ifndef RENDERMODEL
#define RENDERMODEL

#include <vector>

#pragma once
class VertexData;

class RenderModel
{
public :
	RenderModel();
	virtual ~RenderModel();

	void LoadFromFile(); //CODE REVIEW : Sera utilisé pour charger le modèle. Soit on le charge ici, soit on le charge dans le manager et on envoit les données ici

	/// <summary>
	/// Initialize the data of the Model. Specific to the API.
	/// </summary>
	virtual void Initialize();

	virtual int GetRenderBuffer();

	inline std::vector<unsigned int> GetIndices() { return indices; }

protected :
	std::vector<VertexData> vertices;
	std::vector<unsigned int> indices;
};

#endif // !RENDERMODEL
