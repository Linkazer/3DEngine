#include "SOC_Camera.h"

#include <glm/gtc/matrix_transform.hpp>

#include <Engine\Scene\SceneObjects\SceneObject.h>
#include <Engine\Scene\SceneObjects\Transform.h>

SOC_Camera::SOC_Camera(SceneObject& nParentObject)
	: SceneObjectComponent(nParentObject)
	, camera(Camera(parentObject->GetTransform()))
{
}

glm::mat4 SOC_Camera::GetViewMatrix() const
{
	return camera.GetViewMatrix();
}

glm::mat4 SOC_Camera::GetProjectionMatrix() const
{
	return camera.GetProjectionMatrix();
}
