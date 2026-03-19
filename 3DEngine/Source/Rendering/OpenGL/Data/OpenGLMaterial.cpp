#include "OpenGLMaterial.h"

#include <Engine\AssetManagement\AssetManager\OpenGL\OpenGLAssetManager.h>

void OpenGLMaterial::LoadMaterial(const MaterialLoadedData& loadedData)
{
    if (loadedData.texturePaths.size() > 0)
    {
        albedoTexture = OpenGLAssetManager::GetOrLoadTexture(loadedData.texturePaths[0]);
    }
}

void OpenGLMaterial::SetAlbedoTexture(OpenGLTexture* nAlbedoTexture)
{
    albedoTexture = nAlbedoTexture;
}

const OpenGLTexture& OpenGLMaterial::GetTexture() const
{
    return *albedoTexture;
}
