#pragma once

#include <string>
#include <unordered_map>
#include <typeindex>

#include <UserInterface\Common\InterfaceWindow.h>
#include <UserInterface\Common\Inspector\InspectorComponentElement.h>

class Transform;

class UIW_Inspector : public InterfaceWindow
{
public :
	UIW_Inspector();
	~UIW_Inspector() override = default;

protected :
	std::string GetWindowName() override;
	void OnRender(InterfaceContext& context) override;

private :
	void DisplayVector3(std::string name, float* x, float* y, float* z);

	Transform* selectedTransform = nullptr;

	char objectNameBuffer[256];

	float xPos = 0;
	float yPos = 0;
	float zPos = 0;

	float xRot = 0;
	float yRot = 0;
	float zRot = 0;

	float xScl = 0;
	float yScl = 0;
	float zScl = 0;

	//CODE REVIEW : A déplacer autre part
	std::unordered_map<std::type_index, std::unique_ptr<InspectorComponentElement>> interfaceWindows = std::unordered_map<std::type_index, std::unique_ptr<InspectorComponentElement>>();
	
};
