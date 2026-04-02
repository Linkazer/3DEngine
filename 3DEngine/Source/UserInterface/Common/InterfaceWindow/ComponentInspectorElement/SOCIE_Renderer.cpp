#include "SOCIE_Renderer.h"

#include <UserInterface\ImGui\imgui.h>

std::string SOCIE_Renderer::GetComponentName()
{
    return "Mesh Renderer";
}

void SOCIE_Renderer::OnRender(InterfaceContext& context, SOC_Renderer& component)
{
    ImGui::Text("Nothing to see here for now.");
}
