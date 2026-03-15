#include "OpenGLAssetManager.h"

#include <Engine\AssetLoader\AssetLoaderSystem.h>

OpenGLMeshModel* OpenGLAssetManager::GetOrLoad(const std::string path)
{
	if (!loadedModels.count(path))
	{
		OpenGLMeshModel nModel;
		nModel.LoadMesh(AssetLoaderSystem::GetInstance().LoadMesh(path));

		loadedModels.emplace(path, std::make_unique< OpenGLMeshModel>(nModel));
	}

	return loadedModels.at(path).get();
}