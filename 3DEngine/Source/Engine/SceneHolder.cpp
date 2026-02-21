#include "SceneHolder.h"

#include <iostream>

SceneHolder::SceneHolder()
	: objectsInScene(std::vector<std::unique_ptr<SceneObject>>())
{
}

void SceneHolder::Update()
{
	for (const auto& sceneObj : objectsInScene)
	{
		sceneObj->Update();
	}
}

void SceneHolder::LateUpdate()
{
	for (const auto& sceneObj : objectsInScene)
	{
		sceneObj->LateUpdate();
	}
}

SceneObject& SceneHolder::CreateObjectInScene()
{
	auto createdObject = std::make_unique<SceneObject>();
	SceneObject& ref = *createdObject;
	objectsInScene.push_back(std::move(createdObject));
	return ref;
}

void SceneHolder::RemoveObjectFromScene(SceneObject& objectToRemove)
{
	RemoveObjectFromScene(&objectToRemove);
}

void SceneHolder::RemoveObjectFromScene(SceneObject* objectToRemove)
{
	auto it = std::remove_if(objectsInScene.begin(), objectsInScene.end(),
		[objectToRemove](const std::unique_ptr<SceneObject>& ptr)
		{
			return ptr.get() == objectToRemove;
		});

	if (it != objectsInScene.end())
	{
		it->get()->Destroy();
		objectsInScene.erase(it);
	}
}

void SceneHolder::TEST_RemoveAllObjects()
{
	while (objectsInScene.size() > 0)
	{
		RemoveObjectFromScene(*(objectsInScene[0]));
	}
}
