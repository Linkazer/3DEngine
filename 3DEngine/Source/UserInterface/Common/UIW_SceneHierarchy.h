#pragma once

#include <UserInterface\Common\InterfaceWindow.h>
#include <UserInterface\Common\InterfaceContext.h>

class SceneObject;

class UIW_SceneHierarchy : public InterfaceWindow
{
protected :
	std::string GetWindowName() override;
	void OnRender(InterfaceContext& context) override;

private :
	void SelectObject(InterfaceContext& context, SceneObject& objectToSelect);
	void AddEmptyObjectInScene(InterfaceContext& context);
};

