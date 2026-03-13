#pragma once

#include <vector>
#include <memory>

#include "Engine\SceneObjects\SceneObject.h"

/// <summary>
/// Manage the loaded scene and all object instantiated inside.
/// </summary>
class SceneHolder
{
public :
	SceneHolder();
	~SceneHolder() = default;

	/// <summary>
	/// Handle the Update loop for the loaded scene.
	/// </summary>
	void Update();
	/// <summary>
	/// Handle the FixedUpdate loop for the loaded scene.
	/// </summary>
	void LateUpdate();

	/// <summary>
	/// Add a new SceneObject in the scene.
	/// </summary>
	/// <param name="objectToAdd">The SceneObject to add.</param>
	SceneObject& CreateObjectInScene();
	/// <summary>
	/// Remove a SceneObject from the scene.
	/// </summary>
	/// <param name="objectToRemove">The SceneObhect to remove.</param>
	void RemoveObjectFromScene(SceneObject& objectToRemove);
	void RemoveObjectFromScene(SceneObject* objectToRemove);

	void TEST_RemoveAllObjects();

	/// <summary>
	/// Get all the SceneObjects currently in the scene.
	/// </summary>
	/// <returns>All the SceneObjects currently in the scene</returns>
	inline const std::vector<std::unique_ptr<SceneObject>>& GetAllObjectsInScene() const { return objectsInScene; }

private :
	std::vector<std::unique_ptr<SceneObject>>  objectsInScene; //CODE REVIEW : Remove uniquePtr ?
};
