#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H

#include <memory>
#include <vector>

#pragma once
class Transform;
class SceneObjectComponent;

class SceneObject
{
public :
	SceneObject();
	virtual ~SceneObject();

	inline Transform& GetTransform() { return *(transform.get()); }

	void Initialize();
	void Destroy();

	void Update();
	void FixedUpdate();

	void AddComponent(SceneObjectComponent& componentToAdd);
	void RemoveComponent(SceneObjectComponent* componentToAdd);

private :
	std::unique_ptr<Transform> transform;
	std::vector<std::unique_ptr<SceneObjectComponent>> components;
};


#endif // !SCENEOBJECT_H
