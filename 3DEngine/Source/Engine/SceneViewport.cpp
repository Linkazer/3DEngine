#include "SceneViewport.h"

#include <GLFW\glfw3.h>

#include "Engine\SceneObjects\Transform.h"
#include "Engine\SceneObjects\Components\SOC_Camera.h"

SceneViewport::SceneViewport()
{
	viewportHeight = 0;
	viewportWidth = 0;

	viewportTransform = std::make_unique<Transform>();
	viewportCamera = std::make_unique<SOC_Camera>();
}

SceneViewport::~SceneViewport()
{
}

void SceneViewport::Initialize(int width, int height)
{
	ChangeSize(width, height);

	viewportCamera->Initialize();
	viewportCamera->SetTransform(viewportTransform.get());
}

void SceneViewport::Clean() 
{
	//Clean Camera
	//Clean transform
}

void SceneViewport::Update()
{
	//Update Loop for inputs, movement or elses
}

void SceneViewport::Render()
{
	//Render loop
}

void SceneViewport::ChangeSize(int nWidth, int nHeight)
{
	viewportWidth = nWidth;
	viewportHeight = nHeight;

	glViewport(0, 0, viewportWidth, viewportHeight);
}
