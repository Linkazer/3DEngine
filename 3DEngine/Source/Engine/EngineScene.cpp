#include "EngineScene.h"

#include "Engine\SceneObjects\SceneObject.h"

#include <iostream>

EngineScene::EngineScene()
{
}

EngineScene::~EngineScene()
{
}

void EngineScene::Update()
{
	for (SceneObject* sceneObj : objectsInScene)
	{
		sceneObj->Update();
	}
}

void EngineScene::FixedUpdate()
{
	for (SceneObject* sceneObj : objectsInScene)
	{
		sceneObj->FixedUpdate();
	}
}

void EngineScene::AddObjectInScene(SceneObject& objectToAdd)
{
	objectToAdd.Initialize();

	objectsInScene.push_back(&objectToAdd);

	std::cout << "Add : " << objectsInScene.size() << std::endl;
}

void EngineScene::RemoveObjectInScene(SceneObject& objectToRemove)
{
	auto it = std::find(begin(objectsInScene), end(objectsInScene), &objectToRemove);
	if (it != end(objectsInScene))
	{
		objectsInScene.erase(it);

		std::cout << "Remove : " << objectsInScene.size() << std::endl;
	}
}

void EngineScene::TEST_RemoveAllObjects()
{
	while (objectsInScene.size() > 0)
	{
		RemoveObjectInScene(*(objectsInScene[0]));
	}
}
