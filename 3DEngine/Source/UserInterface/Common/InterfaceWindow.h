#pragma once

#include <string>

#include <UserInterface\Common\InterfaceContext.h>

class InterfaceWindow
{
public :
	InterfaceWindow() = default;
	virtual ~InterfaceWindow() = default;

	virtual void Render(InterfaceContext& context);

protected :
	virtual std::string GetWindowName() = 0;
	virtual void OnRender(InterfaceContext& context) = 0;
};
