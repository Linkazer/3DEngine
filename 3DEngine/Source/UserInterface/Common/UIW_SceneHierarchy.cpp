#include "UIW_SceneHierarchy.h"

#include <string>

#include<UserInterface\ImGui\imgui.h>

#include <Engine\Scene\SceneHolder.h>
#include <Engine\Scene\SceneObjects\SceneObject.h>

std::string UIW_SceneHierarchy::GetWindowName()
{
	return "Scene Hierarchy";
}

void UIW_SceneHierarchy::OnRender(InterfaceContext& context)
{
	int objectCount = 0;

	if (ImGui::Button("Add Empty Object"))
	{
		AddEmptyObjectInScene(context);
	}

	for (const std::unique_ptr<SceneObject>& sceneObj : context.sceneHolder->GetAllObjectsInScene())
	{
		objectCount++;

		ImGui::PushID(objectCount);

		if (ImGui::Button(sceneObj->GetName().c_str()))
		{
			SelectObject(context, *sceneObj.get());
		}

		ImGui::PopID();
	}
}

void UIW_SceneHierarchy::SelectObject(InterfaceContext& context, SceneObject& objectToSelect)
{
	context.selectedObject = &objectToSelect;
}

void UIW_SceneHierarchy::AddEmptyObjectInScene(InterfaceContext& context)
{
	SelectObject(context, context.sceneHolder->CreateObjectInScene());
}
