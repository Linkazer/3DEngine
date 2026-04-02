#include "InterfaceWindow.h"

#include<UserInterface\ImGui\imgui.h>

void InterfaceWindow::Render(InterfaceContext& context)
{
	ImGui::Begin(GetWindowName().c_str());

	OnRender(context);

	ImGui::End();
}