#ifndef SCENEHOLDER_H
#define SCENEHOLDER_H

#include <vector>
#include <memory>

#pragma once
class SceneObject;

/// <summary>
/// 
/// </summary>
class SceneHolder
{
public :
	SceneHolder();
	~SceneHolder();

	/// <summary>
	/// Handle the Update loop for the loaded scene.
	/// </summary>
	void Update();
	/// <summary>
	/// Handle the FixedUpdate loop for the loaded scene.
	/// </summary>
	void FixedUpdate();

	/// <summary>
	/// Add a new SceneObject in the scene.
	/// </summary>
	/// <param name="objectToAdd">The SceneObject to add.</param>
	void AddObjectInScene(SceneObject& objectToAdd); //REVIEW : Voir si on envoi juste de la donnée et on crée l'objet dans la scène
	/// <summary>
	/// Remove a SceneObject from the scene.
	/// </summary>
	/// <param name="objectToRemove">The SceneObhect to remove.</param>
	void RemoveObjectInScene(SceneObject& objectToRemove);

	void TEST_RemoveAllObjects();

	/// <summary>
	/// Get all the SceneObjects currently in the scene.
	/// </summary>
	/// <returns>All the SceneObjects currently in the scene</returns>
	inline std::vector<SceneObject*> GetAllObjectsInScene() { return objectsInScene; } //REVIEW : Voir pour envoyer une référence ?

private :
	std::vector<SceneObject*>  objectsInScene;
};

#endif // !SCENEHOLDER_H
