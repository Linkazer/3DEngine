#include "SceneViewport.h"

#include <GLFW\glfw3.h>
#include <glm\glm.hpp>

#include "Engine\Window\WindowProvider.h"

//TEST

#include <iostream>
#include <algorithm>

SceneViewport::SceneViewport()
	: viewportTransform()
	, viewportCamera(viewportTransform)
	, inputHandler(viewportTransform)
{
}

void SceneViewport::Initialize(WindowProvider& nWindow)
{
	windowUsed = &nWindow;

	ChangeSize(windowUsed->GetResolution());

	changeWindowSizeCallback = windowUsed->OnChangeWindowSize().AddCallback([this](glm::ivec2 nRes) {ChangeSize(nRes); });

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

void SceneViewport::ChangeSize(glm::ivec2 nResolution)
{
	resolution = nResolution;
	viewportCamera.SetResolution(resolution);

	glViewport(0, 0, resolution.x, resolution.y); //CODE REVIEW : Voir pour bouger cette fonction, elle est spécifique à OpenGL
}
