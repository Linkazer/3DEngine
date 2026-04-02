#include "SOCIE_LightEmitter.h"

#include <glm\glm.hpp>
#include <UserInterface\ImGui\imgui.h>

#include <Rendering\Common\Data\LightData.h>


void SOCIE_LightEmitter::OnRender(InterfaceContext& context, SOC_LightEmitter& component)
{
    LightData lightData = component.GetLightData();

	// Light Type
    int lightTypeIndex = static_cast<int>(lightData.type);
    if (ImGui::BeginCombo("Light Type", lightTypeNames[lightTypeIndex].c_str()))
    {
        for (int i = 0; i < static_cast<int>(LightType::Count); i++)
        {
            if (ImGui::Selectable(lightTypeNames[i].c_str(), lightTypeIndex == i))
            {
                lightTypeIndex = i;
            }

            if (lightTypeIndex == i)
            {
                component.SetLightType(static_cast<LightType>(lightTypeIndex));
            }
        }

        ImGui::EndCombo();
    }
	
	// Color
	float colors[] = { component.GetColor().r, component.GetColor().g, component.GetColor().b };

	ImGui::ColorEdit3("Color", colors);

	component.SetColor(glm::vec3(colors[0], colors[1], colors[2]));

    // Distance
    if (lightTypeIndex > 0)
    {
        float linear = lightData.linear;
        float quadratic = lightData.quadratic;
        ImGui::Text("Distance");

        ImGui::Columns(2, nullptr, false); // 3 colonnes sans lignes

        const char* variable[2] = { "Linear", "Quadratic" };
        float* values[2] = { &linear , &quadratic };

        for (int i = 0; i < 2; i++)
        {
            ImGui::Text("%s", variable[i]);
            ImGui::SetNextItemWidth(-1); // -1 prend toute la largeur de la colonne
            ImGui::InputFloat(("##Distance" + std::string(variable[i])).c_str(), values[i]);
            ImGui::NextColumn();
        }

        component.SetDistance(linear, quadratic);

        ImGui::Columns(1);
    }

    // Spot Angle
    if (lightTypeIndex > 1)
    {
        float cutoff = glm::degrees(glm::acos(lightData.cutoffAngle));
        float outerCutoff = glm::degrees(glm::acos(lightData.outerCutoffAngle));

        ImGui::Text("Spot Angle");

        ImGui::Columns(2, nullptr, false); // 3 colonnes sans lignes

        const char* variable[2] = { "Cutoff Angle", "Outer Angle" };
        float* values[2] = { &cutoff , &outerCutoff };

        for (int i = 0; i < 2; i++)
        {
            ImGui::Text("%s", variable[i]);
            ImGui::SetNextItemWidth(-1); // -1 prend toute la largeur de la colonne
            ImGui::InputFloat(("##Angle" + std::string(variable[i])).c_str(), values[i]);
            ImGui::NextColumn();
        }

        component.SetSpotAngle(cutoff, outerCutoff);

        ImGui::Columns(1);
    }
}

std::string SOCIE_LightEmitter::GetComponentName()
{
	return "Light Emitter";
}