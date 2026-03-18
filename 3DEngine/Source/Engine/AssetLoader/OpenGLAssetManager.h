#pragma once

#include <map>
#include <memory>
#include <string>

#include <Rendering\API\OpenGL\OpenGLMeshModel.h>
#include <Rendering\Data\OpenGLMaterial.h>
#include <Rendering\Data\OpenGLTexture.h>

#include <Engine\AssetLoader\MaterialLoadedData.h>

class OpenGLAssetManager
{
public :
	OpenGLAssetManager() = delete;

	static OpenGLMeshModel* GetOrLoadMesh(const std::string path);
	static OpenGLMaterial* GetOrLoadMaterial(const std::string id);
	static OpenGLTexture* GetOrLoadTexture(const std::string id);

private :
	inline static std::map<std::string, std::unique_ptr<OpenGLMeshModel>> loadedModels;
	inline static std::map<std::string, std::unique_ptr<OpenGLMaterial>> loadedMaterials;
	inline static std::map<std::string, std::unique_ptr<OpenGLTexture>> loadedTextures;

	static void LoadMaterial(const MaterialLoadedData& loadedData);
};
