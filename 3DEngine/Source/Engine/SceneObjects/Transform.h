#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm\glm.hpp>
#include <glm\gtc\quaternion.hpp>

#pragma once
class Transform
{
public :
	Transform();
	~Transform();

	void SetPosition(glm::vec3 newPosition);
	glm::vec3 GetPosition() const;


	void SetScale(glm::vec3 newScale);
	glm::vec3 GetScale() const;

	glm::mat4 GetModelMatrix();

private :
	glm::vec3 position;
	glm::quat rotation;
	glm::vec3 scale;

	glm::mat4 modelMatrix;
};

#endif // !TRANSFORM_H
