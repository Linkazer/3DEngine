#include "OpenGL_SOC_Renderer.h"

#include "Rendering\API\OpenGL\OpenGL_MeshModel.h"

OpenGL_SOC_Renderer::OpenGL_SOC_Renderer()
{
}

OpenGL_SOC_Renderer::~OpenGL_SOC_Renderer()
{
}

std::unique_ptr<SceneObjectComponent> OpenGL_SOC_Renderer::CloneAsUniquePtr() const
{
    return std::make_unique<OpenGL_SOC_Renderer>(*this);
}

void OpenGL_SOC_Renderer::Initialize()
{
    SOC_Renderer::Initialize();
}

void OpenGL_SOC_Renderer::Destroy()
{
    SOC_Renderer::Destroy();
}

int OpenGL_SOC_Renderer::GetVAO() const
{
    return mesh->GetVAO();
}

std::vector<unsigned int> OpenGL_SOC_Renderer:: GetIndices() const
{
    return mesh->GetIndices();
}

void OpenGL_SOC_Renderer::SetModel(MeshModel& meshToSet)
{
    mesh = dynamic_cast<OpenGL_MeshModel*>(&meshToSet);
}
