#include "SceneViewport.h"

#include <GLFW\glfw3.h>
#include <glm\glm.hpp>

#include <Engine\Window\Common\WindowProvider.h>

SceneViewport::SceneViewport()
	: transform()
	, camera(transform)
	, inputHandler(transform)
	, changeWindowSizeCallback(DelegateHandle())
{
}

void SceneViewport::Initialize(WindowProvider& nWindow)
{
	windowUsed = &nWindow;

	ChangeSize(windowUsed->GetResolution());

	changeWindowSizeCallback = windowUsed->OnChangeWindowSize().AddCallback([this](glm::ivec2 nRes) {ChangeSize(nRes); });

	transform.SetPosition(glm::vec3(-2.0f, 7.5f, 10.0f));
	transform.SetEulerAngles(glm::vec3(-30.0f, 0.0f, 0.0f));

	inputHandler.Initialize();
}

void SceneViewport::Clean() 
{
	inputHandler.Clean();

	windowUsed->OnChangeWindowSize().RemoveCallback(changeWindowSizeCallback);
}

void SceneViewport::Update()
{
	inputHandler.Update();
}

void SceneViewport::ChangeSize(const glm::ivec2& nResolution)
{
	resolution = nResolution;
	camera.SetResolution(resolution);

	glViewport(0, 0, resolution.x, resolution.y); //CODE REVIEW : Voir pour bouger cette fonction, elle est spécifique à OpenGL
}
