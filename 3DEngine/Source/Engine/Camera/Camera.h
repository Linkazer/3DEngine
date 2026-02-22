#pragma once

#include <glm\glm.hpp>

class Transform;

class Camera
{
public :
	Camera(Transform& nTransform);
	~Camera() = default;

	glm::mat4 GetViewMatrix() const;

	glm::mat4 GetProjectionMatrix() const;

	void SetResolution(glm::vec2 nResolution);

private :
	bool isPerspective = true;
	Transform& transform;

	glm::vec2 resolution;
};

