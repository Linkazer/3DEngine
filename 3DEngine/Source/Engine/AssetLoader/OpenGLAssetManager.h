#pragma once

#include <map>
#include <memory>
#include <string>

#include <Engine\AssetLoader\IAssetManager.h>
#include <Rendering\API\OpenGL\OpenGLMeshModel.h>

class OpenGLAssetManager : public IAssetManager<OpenGLMeshModel>
{
public :
	OpenGLAssetManager() = default;
	~OpenGLAssetManager() override = default;

	OpenGLMeshModel* GetOrLoad(const std::string path) override;

private :
	std::map<std::string, std::unique_ptr<OpenGLMeshModel>> loadedModels;
};

