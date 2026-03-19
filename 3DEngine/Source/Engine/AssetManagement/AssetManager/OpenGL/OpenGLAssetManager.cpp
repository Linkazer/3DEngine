#include "OpenGLAssetManager.h"

#include <Engine\AssetManagement\AssetLoader\Common\AssetLoaderSystem.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\MeshModelLoadedData.h>

OpenGLMeshModel* OpenGLAssetManager::GetOrLoadMesh(const std::string path)
{
	if (!loadedModels.count(path))
	{
		OpenGLMeshModel nModel;
		MeshModelLoadedData loadedModel = AssetLoaderSystem::GetInstance().LoadMesh(path);

		for (int i = 0; i < loadedModel.materials.size(); i++)
		{
			LoadMaterial(loadedModel.materials[i]);
		}

		nModel.LoadMesh(loadedModel);

		loadedModels.emplace(path, std::make_unique<OpenGLMeshModel>(nModel));
	}

	return loadedModels.at(path).get();
}

OpenGLMaterial* OpenGLAssetManager::GetOrLoadMaterial(const std::string id)
{
	if (!loadedMaterials.count(id))
	{
		return nullptr;
	}

	return loadedMaterials.at(id).get();
}

OpenGLTexture* OpenGLAssetManager::GetOrLoadTexture(const std::string id)
{
	if (!loadedTextures.count(id))
	{
		OpenGLTexture texture;
		texture.LoadTexture(AssetLoaderSystem::GetInstance().LoadTexture(id));

		loadedTextures.emplace(id, std::make_unique<OpenGLTexture>(texture));
	}

	return loadedTextures.at(id).get();
}

void OpenGLAssetManager::LoadMaterial(const MaterialLoadedData& loadedData)
{
	if (!loadedMaterials.count(loadedData.id))
	{
		OpenGLMaterial material;
		material.LoadMaterial(loadedData);

		loadedMaterials.emplace(loadedData.id, std::make_unique<OpenGLMaterial>(material));
	}
}