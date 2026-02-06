#include "Transform.h"

Transform::Transform()
{
	position = glm::vec3(0.0f, 0.0f, 0.0f);
	scale = glm::vec3(1.0f, 1.0f, 1.0f);
	eulerAngles = glm::vec3(0.0f, 0.0f, 0.0f);

	//CODE REVIEW : Check why this in wiki
	modelMatrix = glm::mat4(1.0f);
	modelMatrix = glm::translate(modelMatrix, position);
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

void Transform::SetEulerAngles(glm::vec3 newEulerAngles)
{
	eulerAngles = newEulerAngles;
}

glm::vec3 Transform::GetEulerAngles() const
{
	return eulerAngles;
}

glm::mat4 Transform::GetModelMatrix()
{
	modelMatrix = glm::mat4(1.0f);

	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), position);
	glm::mat4 rotationMatrix = glm::mat4_cast(glm::quat(eulerAngles * 3.14159f / 180.f)); //CODE REVIEW : Détailler pourquoi ce calcul
	glm::mat4 scalationMatrix = glm::scale(glm::mat4(1.0f), scale);

	modelMatrix = translationMatrix * rotationMatrix * scalationMatrix;

	return modelMatrix;
}

glm::vec3 Transform::GetForwardVector() const
{
	return glm::quat(eulerAngles * 3.14159f / 180.f) * glm::vec3(0.0f, 0.0f, -1.0f);
}

glm::vec3 Transform::GetRightVector() const
{
	return glm::quat(eulerAngles * 3.14159f / 180.f) * glm::vec3(1.0f, 0.0f, 0.0f);
}

glm::vec3 Transform::GetUpVector() const
{
	return glm::quat(eulerAngles * 3.14159f / 180.f) * glm::vec3(0.0f, 1.0f, 0.0f);
}
