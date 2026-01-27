#include "Transform.h"

Transform::Transform()
{
	position = glm::vec3(0.0f, 0.0f, 0.0f);
	scale = glm::vec3(1.0f, 1.0f, 1.0f);

	//Check why this in wiki
	modelMatrix = glm::mat4(1.0f);
	modelMatrix = glm::translate(modelMatrix, position);

	rotation = glm::vec3(0.0f, 0.0f, 0.0f);
}

Transform::~Transform()
{
}

void Transform::SetPosition(glm::vec3 newPosition)
{
	position = newPosition;
}

glm::vec3 Transform::GetPosition() const
{
	return position;
}

void Transform::SetScale(glm::vec3 newScale)
{
	scale = newScale;
}

glm::vec3 Transform::GetScale() const
{
	return scale;
}

glm::mat4 Transform::GetModelMatrix()
{
	modelMatrix = glm::mat4(1.0f);

	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), position);
	glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
	glm::mat4 scalationMatrix = glm::scale(glm::mat4(1.0f), scale);

	modelMatrix = translationMatrix * rotationMatrix * scalationMatrix;

	return modelMatrix;
}
