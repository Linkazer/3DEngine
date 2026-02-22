#pragma once

#include <glm\glm.hpp>

#include <Engine\SceneObjects\Components\SceneObjectComponent.h>
#include "Engine\Camera\Camera.h"

class Transform;

class SOC_Camera : public SceneObjectComponent
{
public :
	SOC_Camera(SceneObject& nParentObject);
	virtual ~SOC_Camera() = default;

	glm::mat4 GetViewMatrix() const;

	glm::mat4 GetProjectionMatrix() const;

private :
	Camera camera;
};
