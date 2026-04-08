#pragma once

#include <memory>

class SceneObject;

/// <summary>
/// Base class containing the common logic for SceneObjectComponents.
/// </summary>
class SceneObjectComponent
{
public :
	SceneObjectComponent(SceneObject& nParentObject);
	virtual ~SceneObjectComponent() = default;

	void Initialize(SceneObject& nParentObject);

	/// <summary>
	/// Initialize the SceneObjectComponents. Called when it is added to a SceneObject or when the SceneObject is added to the scene.
	/// </summary>
	virtual void Initialize();
	/// <summary>
	/// Destroy the SceneObjectComponents. Called when it is removed from a SceneObject or when the SceneObject is removed from the scene.
	/// </summary>
	virtual void OnDestroy();

	/// <summary>
	/// Handle the Update loop logic of the SceneObjectComponents.
	/// </summary>
	virtual void Update();
	/// <summary>
	/// Handle the FixedUpdate loop logic of the SceneObjectComponents.
	/// </summary>
	virtual void LateUpdate();

	void DrawGizmo();
	virtual void OnDrawGizmo();

	SceneObject& GetParentObject() const;

protected :
	SceneObject* parentObject;
};
