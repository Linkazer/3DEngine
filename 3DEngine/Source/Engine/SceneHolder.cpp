#include "SceneHolder.h"

#include "Engine\SceneObjects\SceneObject.h"

#include <iostream>

SceneHolder::SceneHolder()
{
}

SceneHolder::~SceneHolder()
{
}

void SceneHolder::Update()
{
	for (SceneObject* sceneObj : objectsInScene)
	{
		sceneObj->Update();
	}
}

void SceneHolder::FixedUpdate()
{
	for (SceneObject* sceneObj : objectsInScene)
	{
		sceneObj->FixedUpdate();
	}
}

void SceneHolder::AddObjectInScene(SceneObject& objectToAdd)
{
	objectToAdd.Initialize();

	objectsInScene.push_back(&objectToAdd);

	std::cout << "Add : " << objectsInScene.size() << std::endl;
}

void SceneHolder::RemoveObjectInScene(SceneObject& objectToRemove)
{
	auto it = std::find(begin(objectsInScene), end(objectsInScene), &objectToRemove);
	if (it != end(objectsInScene))
	{
		objectsInScene.erase(it);

		std::cout << "Remove : " << objectsInScene.size() << std::endl;
	}
}

void SceneHolder::TEST_RemoveAllObjects()
{
	while (objectsInScene.size() > 0)
	{
		RemoveObjectInScene(*(objectsInScene[0]));
	}
}
