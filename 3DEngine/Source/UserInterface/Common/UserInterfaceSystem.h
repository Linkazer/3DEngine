#pragma once

#include <memory>
#include <vector>

#include <UserInterface\Common\InterfaceWindow.h>
#include <Engine\Window\Common\WindowProvider.h>

#include <UserInterface\Common\InterfaceContext.h>

class Engine;

class UserInterfaceSystem
{
public :
	UserInterfaceSystem() = default;
	~UserInterfaceSystem() = default;

	void Initialize(WindowProvider& window, Engine& engine);
	void Clean();

	void PreRender();
	void Render();

	//void AddWindow(InterfaceWindow& windowToAdd);
	//void RemoveWindow(InterfaceWindow& windowToRemove);

	template<typename WindowType>
	void AddWindow();

private :
	//static UserInterfaceSystem* instance;
	std::vector<std::unique_ptr<InterfaceWindow>> interfaceWindows;

	InterfaceContext context;
};

template<typename WindowType>
inline void UserInterfaceSystem::AddWindow()
{
	interfaceWindows.push_back(std::make_unique<WindowType>());
}
