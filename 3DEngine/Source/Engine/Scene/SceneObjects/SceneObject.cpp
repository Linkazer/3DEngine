#include "SceneObject.h"

SceneObject::SceneObject(std::string nName)
	: transform(std::make_unique<Transform>())
	, name(nName)
	, components(std::vector<std::unique_ptr<SceneObjectComponent>>())
{
}

void SceneObject::SetName(std::string nName)
{
	name = nName;
}

void SceneObject::Initialize()
{
	for (const auto& component : components)
	{
		component->Initialize(*this);
	}
}

void SceneObject::Destroy()
{
	for (const auto& component : components)
	{
		component->OnDestroy();
	}
}

void SceneObject::Update()
{
	for (const auto& component : components)
	{
		component->Update();
	}
}

void SceneObject::LateUpdate()
{
	for (const auto& component : components)
	{
		component->LateUpdate();
	}
}

void SceneObject::RemoveComponent(const SceneObjectComponent* componentToRemove)
{
	auto it = std::remove_if(components.begin(), components.end(),
		[componentToRemove](const std::unique_ptr<SceneObjectComponent>& ptr)
		{
			return ptr.get() == componentToRemove;
		});

	if (it != components.end())
	{
		it->get()->OnDestroy();
		components.erase(it);
	}
}