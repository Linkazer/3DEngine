#include "OpenGLMeshRenderer.h"

OpenGLMeshRenderer::OpenGLMeshRenderer(Transform& nTransform)
    : MeshRenderer(nTransform)
    , mesh(nullptr)
{
}

void OpenGLMeshRenderer::SetModel(MeshModel* meshToSet)
{
	mesh = dynamic_cast<OpenGLMeshModel*>(meshToSet); //CODE REVIEW : Voir si on peut se passer du cast
}

std::vector<OpenGLMeshData> OpenGLMeshRenderer::GetMeshes() const
{
    if (mesh != nullptr)
    {
        return mesh->GetMeshes();
    }

    return std::vector<OpenGLMeshData>();
}
