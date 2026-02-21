#include "SOC_Camera.h"

#include <glm/gtc/matrix_transform.hpp>

#include "Engine\SceneObjects\Transform.h"

SOC_Camera::SOC_Camera(SceneObject& nParentObject)
	: SceneObjectComponent(nParentObject)
	, transform(nullptr)
{
}

void SOC_Camera::Initialize()
{
	
}

void SOC_Camera::OnDestroy()
{
	
}

glm::mat4 SOC_Camera::GetViewMatrix() const
{
	glm::mat4 view;
	view = glm::lookAt(transform->GetPosition(), transform->GetPosition() + transform->GetForwardVector(), transform->GetUpVector());

	return view;
}

glm::mat4 SOC_Camera::GetProjectionMatrix() const
{
	glm::mat4 projection;
	if (isPerspective)
	{
		projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 100.0f); //REVIEW : See where we can retrieve the window dimension.
	}
	else
	{
		projection = glm::ortho(0.0f, 1280.0f, 0.0f, 720.0f, 0.1f, 100.0f); //REVIEW : See where we can retrieve the window dimension.
	}

	return projection;
}

void SOC_Camera::SetTransform(Transform* nTransform)
{
	transform = nTransform;
}
