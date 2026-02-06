#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include <memory>

#pragma once
class RenderAPI;
class GLFWwindow;

class RenderSystem
{
public :
	RenderSystem();
	~RenderSystem();

	bool Initialize();
	void Clean();

	void Render(GLFWwindow& window);

private :
	std::unique_ptr<RenderAPI> renderAPI;
};

#endif // !RENDERSYSTEM_H
