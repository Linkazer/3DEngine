#include "OpenGLMeshRenderer.h"

OpenGLMeshRenderer::OpenGLMeshRenderer(Transform& nTransform)
    : MeshRenderer(nTransform)
    , mesh(nullptr)
{
}

void OpenGLMeshRenderer::SetModel(MeshModel* meshToSet)
{
	mesh = dynamic_cast<OpenGL_MeshModel*>(meshToSet); //CODE REVIEW : Voir si on peut se passer du cast
}

int OpenGLMeshRenderer::GetVAO() const
{
    if (mesh != nullptr)
    {
        return mesh->GetVAO();
    }

    return 0;
}

std::vector<unsigned int> OpenGLMeshRenderer::GetIndices() const
{
    if (mesh != nullptr)
    {
        return mesh->GetIndices();
    }

    return std::vector<unsigned int>();
}