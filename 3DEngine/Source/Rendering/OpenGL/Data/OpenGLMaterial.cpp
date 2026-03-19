#include "OpenGLMaterial.h"

#include <Engine\AssetManagement\AssetManager\OpenGL\OpenGLAssetManager.h>

void OpenGLMaterial::LoadMaterial(const MaterialLoadedData& loadedData)
{
    SetAlbedoTexture(OpenGLAssetManager::GetOrLoadTexture(loadedData.albedoTexturePath));
    SetSpecularMap(OpenGLAssetManager::GetOrLoadTexture(loadedData.specularMapPath));
    SetNormalMap(OpenGLAssetManager::GetOrLoadTexture(loadedData.normalMapPath));

    SetShininess(loadedData.shininess);
}

void OpenGLMaterial::SetAlbedoTexture(OpenGLTexture* nAlbedoTexture)
{
    albedoTexture = nAlbedoTexture;
}

const OpenGLTexture* OpenGLMaterial::GetAlbedoTexture() const
{
    return albedoTexture;
}

void OpenGLMaterial::SetSpecularMap(OpenGLTexture* nSpecularMap)
{
    specularMap = nSpecularMap;
}

const OpenGLTexture* OpenGLMaterial::GetSpecularMap() const
{
    return specularMap;
}

void OpenGLMaterial::SetNormalMap(OpenGLTexture* nNormalMap)
{
    normalMap = nNormalMap;
}

const OpenGLTexture* OpenGLMaterial::GetNormalMap() const
{
    return normalMap;
}

void OpenGLMaterial::SetShininess(float nShininess)
{
    shininess = nShininess;
}

float OpenGLMaterial::GetShininess() const
{
    return shininess;
}
