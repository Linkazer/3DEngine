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
		sceneObj->DrawGizmos(); //CODE REVEIEW : Voir où on pourrait mettre ça, sachant que lors du rendu, on a pas la liste des objets ou des composants, uniquement des Renderer
	}
}

SceneObject& SceneHolder::CreateObjectInScene()
{
	auto createdObject = std::make_unique<SceneObject>("New Empty Object");
	SceneObject& ref = *createdObject;
	objectsInScene.push_back(std::move(createdObject));
	return ref;
}

void SceneHolder::RemoveObjectFromScene(const SceneObject* objectToRemove)
{
	auto it = std::find_if(objectsInScene.begin(), objectsInScene.end(),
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
