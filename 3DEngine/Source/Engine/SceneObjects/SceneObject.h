#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H

#include <memory>
#include <vector>

#pragma once
class Transform;
class SceneObjectComponent;

/// <summary>
/// Contains the data and logic of a empty SceneObject.
/// </summary>
class SceneObject
{
public :
	SceneObject();
	virtual ~SceneObject();

	/// <summary>
	/// Get the Transform of the SceneObject.
	/// </summary>
	/// <returns>The Transform of the SceneObject.</returns>
	inline Transform& GetTransform() { return *(transform.get()); }

	/// <summary>
	/// Initialize the SceneObject. Called when it is added to the scene.
	/// </summary>
	void Initialize();
	/// <summary>
	/// Destroy the SceneObject. Called when it is removed from the scene.
	/// </summary>
	void Destroy();

	/// <summary>
	/// Handle the Update loop logic of the SceneObject.
	/// </summary>
	void Update();
	/// <summary>
	/// Handle the FixedUpdate loop logic of the SceneObject.
	/// </summary>
	void FixedUpdate();

	/// <summary>
	/// Add a SceneObjectcomponent to the SceneObject.
	/// </summary>
	/// <param name="componentToAdd">The SceneObjectComponent to add.</param>
	void AddComponent(SceneObjectComponent& componentToAdd);
	/// <summary>
	/// Remove a SceneObjectComponent from the SceneObject.
	/// </summary>
	/// <param name="componentToAdd">The ScneObjectComponent to remove.</param>
	void RemoveComponent(SceneObjectComponent* componentToAdd);

private :
	/// <summary>
	/// Pointer to the Transform of the SceneObject.
	/// </summary>
	std::unique_ptr<Transform> transform;
	/// <summary>
	/// Pointers to all SceneObjectComponents of the ScneObject.
	/// </summary>
	std::vector<std::unique_ptr<SceneObjectComponent>> components;
};


#endif // !SCENEOBJECT_H
