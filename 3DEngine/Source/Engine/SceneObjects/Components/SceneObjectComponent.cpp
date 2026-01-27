#include "SceneObjectComponent.h"

SceneObjectComponent::SceneObjectComponent()
{
}

SceneObjectComponent::~SceneObjectComponent()
{
}

std::unique_ptr<SceneObjectComponent> SceneObjectComponent::CloneAsUniquePtr(void) const
{
	std::unique_ptr<SceneObjectComponent> result = std::make_unique <SceneObjectComponent>();
	*result = *this;
	return result;
}

void SceneObjectComponent::Initialize()
{
}

void SceneObjectComponent::Destroy()
{
}

void SceneObjectComponent::Update()
{
}

void SceneObjectComponent::FixedUpdate()
{
}
