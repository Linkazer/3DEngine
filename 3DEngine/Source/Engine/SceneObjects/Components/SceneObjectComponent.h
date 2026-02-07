#ifndef SCENEOBJECTCOMPONENT_H
#define SCENEOBJECTCOMPONENT_H

#include <memory>

#pragma once
class SceneObject;

/// <summary>
/// Base class containing the common logic for SceneObjectComponents.
/// </summary>
class SceneObjectComponent
{
public :
	SceneObjectComponent();
	virtual ~SceneObjectComponent();

	/// <summary>
	/// Clone the SceneObjectComponents as a unique_ptr.
	/// </summary>
	/// <returns></returns>
	virtual std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const;

	void Initialize(SceneObject* nParentObject);

	/// <summary>
	/// Initialize the SceneObjectComponents. Called when it is added to a SceneObject or when the SceneObject is added to the scene.
	/// </summary>
	virtual void Initialize();
	/// <summary>
	/// Destroy the SceneObjectComponents. Called when it is removed from a SceneObject or when the SceneObject is removed from the scene.
	/// </summary>
	virtual void Destroy();

	/// <summary>
	/// Handle the Update loop logic of the SceneObjectComponents.
	/// </summary>
	virtual void Update();
	/// <summary>
	/// Handle the FixedUpdate loop logic of the SceneObjectComponents.
	/// </summary>
	virtual void FixedUpdate();

	SceneObject* GetParentObject() const { return parentObject; }

private :
	SceneObject* parentObject;
};

#endif // !SCENEOBJECTCOMPONENT_H
