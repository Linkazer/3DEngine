#ifndef ENGINESCENE_H
#define ENGINESCENE_H

#include <vector>
#include <memory>

#pragma once
class SceneObject;

class EngineScene
{
public :
	EngineScene();
	~EngineScene();

	void Update();
	void FixedUpdate();

	void AddObjectInScene(SceneObject& objectToAdd); //REVIEW : Voir si on envoi juste de la donnée et on crée l'objet dans la scène
	void RemoveObjectInScene(SceneObject& objectToRemove);

	void TEST_RemoveAllObjects();

	inline std::vector<SceneObject*> GetAllObjectsInScene() { return objectsInScene; } //REVIEW : Voir pour envoyer une référence ?

private :
	std::vector<SceneObject*>  objectsInScene;
};

#endif // !ENGINESCENE_H
