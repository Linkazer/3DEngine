#pragma once

#include <concepts>

#include <memory>
#include <vector>

#include "Engine\SceneObjects\Components\SceneObjectComponent.h"
#include "Engine\SceneObjects\Transform.h"

/// <summary>
/// Contains the data and logic of a empty SceneObject.
/// </summary>
class SceneObject
{
public :
	SceneObject();
	~SceneObject() = default;

	/// <summary>
	/// Get the Transform of the SceneObject.
	/// </summary>
	/// <returns>The Transform of the SceneObject.</returns>
	inline Transform& GetTransform() const { return *transform; }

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
	void LateUpdate();

	/// <summary>
	/// Add a new component to the GameObject.
	/// </summary>
	/// <typeparam name="ComponentType">The type of component to add.</typeparam>
	/// <typeparam name="...Args">The type of arguments needed to create this type of component.</typeparam>
	/// <param name="...args">The values of the argument needed to create this type of component</param>
	/// <returns>A reference to the created component.</returns>
	template<typename ComponentType, typename... Args>
		requires std::derived_from<ComponentType, SceneObjectComponent>
	ComponentType& AddComponentOfType(Args&&... args);

	template<typename ComponentType>
		requires std::derived_from<ComponentType, SceneObjectComponent>
	ComponentType& AddComponentOfType(std::unique_ptr<ComponentType> componentToMove);

	//CODE REVIEW - Amélioration : Probablement ajouter une fonction pour copier un composant (simple move ?) pour si on veut déplacer un composant d'un objet à l'autre.

	/// <summary>
	/// Remove a SceneObjectComponent from the SceneObject.
	/// </summary>
	/// <param name="componentToAdd">The ScneObjectComponent to remove.</param>
	void RemoveComponent(SceneObjectComponent* componentToRemove);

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


template<typename ComponentType, typename ...Args>
	requires std::derived_from<ComponentType, SceneObjectComponent>
ComponentType& SceneObject::AddComponentOfType(Args&&... args)
{
	auto component = std::make_unique<ComponentType>(std::forward<Args>(args)...); //NOTE LENDEMAIN : Dans le cas où on a un unique_ptr dans ComponentType, on est niqué
	ComponentType& ref = *component;
	components.emplace_back(std::move(component));

	ref.Initialize(*this);
	return ref;
}

//CODE REVIEW : Quand on passera par les Manager de mesh, il faudra modifier la fonction (c'est le Manager qui aura l'ownership)
/*template<typename ComponentType>
	requires std::derived_from<ComponentType, SceneObjectComponent>
ComponentType& SceneObject::AddComponentOfType(std::unique_ptr<ComponentType> componentToMove)
{
	ComponentType& ref = *componentToMove;
	components.emplace_back(std::move(componentToMove));

	ref.Initialize(*this);
	return ref;
}*/
