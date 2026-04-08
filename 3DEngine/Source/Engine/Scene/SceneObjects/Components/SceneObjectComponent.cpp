#include "SceneObjectComponent.h"

#include <cassert>

SceneObjectComponent::SceneObjectComponent(SceneObject& nParentObject)
	: parentObject(&nParentObject)
{
}

void SceneObjectComponent::Initialize(SceneObject& nParentObject)
{
	parentObject = &nParentObject;
	Initialize();
}

void SceneObjectComponent::Initialize()
{
}

void SceneObjectComponent::OnDestroy()
{
}

void SceneObjectComponent::Update()
{
}

void SceneObjectComponent::LateUpdate()
{
}

void SceneObjectComponent::DrawGizmo()
{
	OnDrawGizmo();
}

void SceneObjectComponent::OnDrawGizmo()
{
}

SceneObject& SceneObjectComponent::GetParentObject() const
{
	assert(parentObject != nullptr);
	return *parentObject;
}
