#pragma once

#include <glm\glm.hpp>

class Transform;

/// <summary>
/// Manage Camera's data used for the rendering.
/// </summary>
class Camera
{
public :
	Camera(const Transform& nTransform);
	~Camera() = default;

	glm::mat4 GetViewMatrix() const;

	glm::mat4 GetProjectionMatrix() const;

	void SetResolution(glm::vec2 nResolution);

private :
	bool isPerspective = true;
	const Transform& transform;

	glm::vec2 resolution;
};

