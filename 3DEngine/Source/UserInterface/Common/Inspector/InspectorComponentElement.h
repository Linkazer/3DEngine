#pragma once
#include <concepts>
#include <string>

#include <UserInterface\ImGui\imgui.h>

#include <Engine\Scene\SceneObjects\SceneObject.h>
#include <Engine\Scene\SceneObjects\Components\SceneObjectComponent.h>
#include <UserInterface\Common\InterfaceContext.h>

class InspectorComponentElement
{
public :
	virtual ~InspectorComponentElement() = default;
	virtual void Render(InterfaceContext& context, SceneObjectComponent& component) = 0;
	virtual std::string GetComponentName() = 0;
};

template <typename ComponentType>
	requires std::derived_from<ComponentType, SceneObjectComponent>
class InspectorComponentElementImplementation : public InspectorComponentElement
{
public :
	virtual ~InspectorComponentElementImplementation() override = default;

	void Render(InterfaceContext& context, SceneObjectComponent& component) override
	{
		ImGui::Dummy(ImVec2(0.0f, 10.0f));
		ImGui::Text(GetComponentName().c_str());
		ImGui::SameLine();

		if (ImGui::Button(("Remove Component##" + GetComponentName()).c_str()))
		{
			context.selectedObject->RemoveComponent(&component);
			return;
		}

		ImGui::Separator();

		OnRender(context, static_cast<ComponentType&>(component));
	}

	virtual void OnRender(InterfaceContext& context, ComponentType& component) = 0;
};