#include "UserInterfaceSystem.h"

#include <UserInterface\ImGui\imgui.h>
#include <UserInterface\ImGui\imgui_impl_glfw.h>
#include <UserInterface\ImGui\imgui_impl_opengl3.h>

#include <Engine\Engine.h>

#include <UserInterface\Common\UIW_SceneHierarchy.h>
#include <UserInterface\Common\InterfaceWindow\UIW_Inspector.h>

#include <Engine\Window\Common\WindowProvider.h>
#include <Engine\Window\GLFW\GLFWWindowProvider.h>

void UserInterfaceSystem::Initialize(WindowProvider& window, Engine& engine)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(static_cast<GLFWWindowProvider&>(window).GetWindow(), true);
	ImGui_ImplOpenGL3_Init();

	//CODE REVIEW : Voir pour le faire fonctionner plus tard
	//ImGuiID dockspace_id = ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());

	context.sceneHolder = &engine.GetSceneHolder(); //CODE REVIEW : Voir où on pourrait renseigner la scène en cas de changement et tout.

	AddWindow<UIW_SceneHierarchy>();
	AddWindow<UIW_Inspector>();
}

void UserInterfaceSystem::Clean()
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}

void UserInterfaceSystem::PreRender()
{
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
}

void UserInterfaceSystem::Render()
{
	for (const std::unique_ptr<InterfaceWindow>& iw : interfaceWindows)
	{
		iw->Render(context);
	}

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
/*
void UserInterfaceSystem::AddWindow(InterfaceWindow& windowToAdd)
{
	auto it = std::find_if(interfaceWindows.begin(), interfaceWindows.end(), 
		[&windowToAdd](const std::unique_ptr<InterfaceWindow>& ptr)
		{
			return ptr.get() == &windowToAdd;
		});

	if (it == interfaceWindows.end())
	{
		interfaceWindows.push_back(std::make_unique<InterfaceWindow>(windowToAdd));
	}
}

void UserInterfaceSystem::RemoveWindow(InterfaceWindow& windowToRemove)
{
	auto it = std::remove_if(interfaceWindows.begin(), interfaceWindows.end(),
		[&windowToRemove](const std::unique_ptr<InterfaceWindow>& ptr)
		{
			return ptr.get() == &windowToRemove;
		});

	if (it != interfaceWindows.end())
	{
		interfaceWindows.erase(it, interfaceWindows.end());
	}
}*/