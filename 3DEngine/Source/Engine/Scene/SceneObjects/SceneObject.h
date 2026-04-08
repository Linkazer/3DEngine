#pragma once

#include <concepts>

#include <memory>
#include <vector>
#include <string>
#include <typeindex>

#include <Engine\Scene\SceneObjects\Transform.h>
#include <Engine\Scene\SceneObjects\Components\SceneObjectComponent.h>

/// <summary>
/// Contains the data and logic of a empty SceneObject.
/// </summary>
class SceneObject
{
public :
	SceneObject(std::string nName);
	~SceneObject() = default;

	inline std::string GetName() const { return name; }
	void SetName(std::string nName);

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

	void DrawGizmos();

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

	/// <summary>
	/// Remove a SceneObjectComponent from the SceneObject.
	/// </summary>
	/// <param name="componentToAdd">The ScneObjectComponent to remove.</param>
	void RemoveComponent(const SceneObjectComponent* componentToRemove);

	inline const std::vector<std::unique_ptr<SceneObjectComponent>>& GetAllComponents() { return components; }

private :
	std::string name;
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
	auto component = std::make_unique<ComponentType>(*this, std::forward<Args>(args)...);
	ComponentType& ref = *component;
	components.emplace_back(std::move(component));

	ref.Initialize(*this);
	return ref;
}
