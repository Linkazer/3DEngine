#include "OpenGL_SOC_Renderer.h"

#include "Rendering\API\OpenGL\OpenGL_MeshModel.h"

OpenGL_SOC_Renderer::OpenGL_SOC_Renderer(SceneObject& nParentObject)
    : SOC_Renderer(nParentObject)
{
}

void OpenGL_SOC_Renderer::Initialize()
{
    SOC_Renderer::Initialize();
}

void OpenGL_SOC_Renderer::OnDestroy()
{
    SOC_Renderer::OnDestroy();
}

int OpenGL_SOC_Renderer::GetVAO() const
{
    if (mesh != nullptr)
    {
        return mesh->GetVAO();
    }

    return 0;
}

std::vector<unsigned int> OpenGL_SOC_Renderer::GetIndices() const
{
    if (mesh != nullptr)
    {
        return mesh->GetIndices();
    }

    return std::vector<unsigned int>();
}

void OpenGL_SOC_Renderer::SetModel(MeshModel& meshToSet)
{
    mesh = dynamic_cast<OpenGL_MeshModel*>(&meshToSet);
}