#include "OpenGLMeshRenderer.h"

#include <Engine\AssetManagement\AssetManager\OpenGL\OpenGLAssetManager.h>

OpenGLMeshRenderer::OpenGLMeshRenderer(Transform& nTransform)
    : MeshRenderer(nTransform)
    , mesh(nullptr)
{
}

void OpenGLMeshRenderer::SetModel(std::string meshPath)
{
    mesh = OpenGLAssetManager::GetOrLoadMesh(meshPath);
}

void OpenGLMeshRenderer::SetMaterial(std::string id)
{

}

std::vector<OpenGLMeshData> OpenGLMeshRenderer::GetMeshes() const
{
    if (mesh != nullptr)
    {
        return mesh->GetMeshes();
    }

    return std::vector<OpenGLMeshData>();
}

const std::vector<OpenGLMaterial*> OpenGLMeshRenderer::GetMaterials() const
{
    if (mesh != nullptr)
    {
        return mesh->GetMaterials();
    }

    return std::vector<OpenGLMaterial*>();
}
