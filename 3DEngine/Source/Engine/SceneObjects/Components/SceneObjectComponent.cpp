#include "SceneObjectComponent.h"

SceneObjectComponent::SceneObjectComponent()
{
}

SceneObjectComponent::~SceneObjectComponent()
{
}

std::unique_ptr<SceneObjectComponent> SceneObjectComponent::CloneAsUniquePtr(void) const
{
	return std::make_unique<SceneObjectComponent>(*this);
}

void SceneObjectComponent::Initialize(SceneObject* nParentObject)
{
	parentObject = nParentObject;
	Initialize();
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
