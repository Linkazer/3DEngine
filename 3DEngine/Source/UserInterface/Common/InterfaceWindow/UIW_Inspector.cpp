#include "UIW_Inspector.h"

#include<glm\glm.hpp>

#include<UserInterface\ImGui\imgui.h>

#include <Engine\Scene\SceneHolder.h>
#include <Engine\Scene\SceneObjects\SceneObject.h>
#include <Engine\Scene\SceneObjects\Transform.h>

//TEST
#include <Engine\Scene\SceneObjects\Components\SOC_LightEmitter.h>
#include <Engine\Scene\SceneObjects\Components\SOC_Renderer.h>
#include <UserInterface\Common\InterfaceWindow\ComponentInspectorElement\SOCIE_LightEmitter.h>
#include <UserInterface\Common\InterfaceWindow\ComponentInspectorElement\SOCIE_Renderer.h>

UIW_Inspector::UIW_Inspector()
{
    interfaceWindows[typeid(SOC_LightEmitter)] = std::make_unique<SOCIE_LightEmitter>();
    interfaceWindows[typeid(SOC_Renderer)] = std::make_unique<SOCIE_Renderer>();
}

std::string UIW_Inspector::GetWindowName()
{
    return "Inspector";
}

void UIW_Inspector::OnRender(InterfaceContext& context)
{
    if (context.selectedObject == nullptr)
    {
        ImGui::Text("No Selected Objects");
    }
    else
    {
        if (selectedTransform != &context.selectedObject->GetTransform())
        {
            strcpy_s(objectNameBuffer, context.selectedObject->GetName().c_str());

            selectedTransform = &context.selectedObject->GetTransform();
            xPos = selectedTransform->GetPosition().x;
            yPos = selectedTransform->GetPosition().y;
            zPos = selectedTransform->GetPosition().z;

            xRot = selectedTransform->GetEulerAngles().x;
            yRot = selectedTransform->GetEulerAngles().y;
            zRot = selectedTransform->GetEulerAngles().z;

            xScl = selectedTransform->GetScale().x;
            yScl = selectedTransform->GetScale().y;
            zScl = selectedTransform->GetScale().z;
        }

        // Object Name
        if (ImGui::InputText("##Name", objectNameBuffer, IM_ARRAYSIZE(objectNameBuffer)))
        {
            context.selectedObject->SetName(std::string(objectNameBuffer));
        }

        ImGui::Separator();

        // Delete Object
        if (ImGui::Button("Delete Object"))
        {
            context.sceneHolder->RemoveObjectFromScene(context.selectedObject);
            context.selectedObject = nullptr;
            return;
        }

        ImGui::Separator();

        // Transform
        // Position
        DisplayVector3("Position", &xPos, &yPos, &zPos);

        // Rotation
        DisplayVector3("Rotation", &xRot, &yRot, &zRot);

        // Scale
        DisplayVector3("Scale", &xScl, &yScl, &zScl);

        // Set Transform
        selectedTransform->SetPosition(glm::vec3(xPos, yPos, zPos));
        selectedTransform->SetEulerAngles(glm::vec3(xRot, yRot, zRot));
        selectedTransform->SetScale(glm::vec3(xScl, yScl, zScl));

        // Components
        int componentCount = 0;
        for (auto& component : context.selectedObject->GetAllComponents())
        {
            if (component != nullptr && component.get() != nullptr && interfaceWindows.contains(typeid(*component.get())))
            {
                componentCount++;
                ImGui::PushID(componentCount);

                interfaceWindows[typeid(*component.get())]->Render(context, *component.get());

                ImGui::PopID();
            }
        }

        // Adding Component
        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        ImGui::Separator();

        std::type_index current = typeid(void);
        std::string preview = "Add Component";

        if (interfaceWindows.contains(current))
        {
            preview = interfaceWindows[current]->GetComponentName();
        }

        if (ImGui::BeginCombo("Component", preview.c_str()))
        {
            for (auto& [type, element] : interfaceWindows)
            {
                if (ImGui::Selectable(type.name(), current == type))
                {
                    current = type;
                }

                if (current == type)
                {
                    // CODE REVIEW : Temporaire. Voir pour un système qui permettrait de faire le lien entre le type_index et le composant
                    if (current == typeid(SOC_LightEmitter))
                    {
                        context.selectedObject->AddComponentOfType<SOC_LightEmitter>();
                    }
                    else if (current == typeid(SOC_Renderer))
                    {
                        context.selectedObject->AddComponentOfType<SOC_Renderer>();
                    }
                }
            }

            ImGui::EndCombo();
        }
    }
}

void UIW_Inspector::DisplayVector3(std::string name, float* x, float* y, float* z)
{
    ImGui::Text(name.c_str());

    ImGui::Columns(3, nullptr, false); // 3 colonnes sans lignes

    const char* axes[3] = { "X", "Y", "Z" };
    float* values[3] = { x, y, z };

    for (int i = 0; i < 3; i++)
    {
        ImGui::Text("%s", axes[i]);
        ImGui::SetNextItemWidth(-1); // -1 prend toute la largeur de la colonne
        ImGui::InputFloat(("##" + std::string(axes[i]) + name).c_str(), values[i]);
        ImGui::NextColumn();
    }

    ImGui::Columns(1);
}
