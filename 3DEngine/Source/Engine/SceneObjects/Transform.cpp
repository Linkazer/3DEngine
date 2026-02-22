#include "Transform.h"

Transform::Transform()
{
	position = glm::vec3(0.0f, 0.0f, 0.0f);
	scale = glm::vec3(1.0f, 1.0f, 1.0f);
	rotation = glm::quat(0.0f, 0.0f, 0.0f, 0.0f);

	//CODE REVIEW : Check why this in wiki
	modelMatrix = glm::mat4(1.0f);
	modelMatrix = glm::translate(modelMatrix, position);
}

void Transform::SetPosition(const glm::vec3& newPosition)
{
	position = newPosition;
}

const glm::vec3& Transform::GetPosition() const
{
	return position;
}

void Transform::SetScale(const glm::vec3& newScale)
{
	scale = newScale;
}

const glm::vec3& Transform::GetScale() const
{
	return scale;
}

void Transform::SetEulerAngles(const glm::vec3& newEulerAngles)
{
	rotation = EulerToQuat(newEulerAngles);
}

glm::vec3 Transform::GetEulerAngles() const
{
	return glm::degrees(glm::eulerAngles(rotation));
}

void Transform::Rotate(const glm::vec3& rotationToApply, bool rotateLocal)
{
	if (rotateLocal)
	{
		rotation = glm::normalize(rotation * EulerToQuat(rotationToApply));
	}
	else
	{
		rotation = glm::normalize(EulerToQuat(rotationToApply) * rotation);
	}
}

void Transform::Rotate(float pitch, float yaw, float roll)
{
	glm::qua qPitch = glm::angleAxis(glm::radians(pitch), glm::vec3(1, 0, 0));
	glm::qua qYaw = glm::angleAxis(glm::radians(yaw), glm::vec3(0, 1, 0));
	glm::qua qRoll = glm::angleAxis(glm::radians(roll), glm::vec3(0, 0, 1));

	rotation = qRoll * qYaw * qPitch;
}


const glm::mat4& Transform::GetModelMatrix() const
{
	glm::mat4 matrixToReturn = glm::mat4(1.0f);

	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), position);
	glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
	glm::mat4 scalationMatrix = glm::scale(glm::mat4(1.0f), scale);

	matrixToReturn = translationMatrix * rotationMatrix * scalationMatrix;

	return matrixToReturn;
}

glm::vec3 Transform::GetForwardVector() const
{
	return rotation * glm::vec3(0.0f, 0.0f, -1.0f);
}

glm::vec3 Transform::GetRightVector() const
{
	return rotation * glm::vec3(1.0f, 0.0f, 0.0f);
}

glm::vec3 Transform::GetUpVector() const
{
	return rotation * glm::vec3(0.0f, 1.0f, 0.0f);
}

glm::quat Transform::EulerToQuat(const glm::vec3& euler)
{
	glm::quat qx = glm::angleAxis(glm::radians(euler.x), glm::vec3(1, 0, 0));
	glm::quat qy = glm::angleAxis(glm::radians(euler.y), glm::vec3(0, 1, 0));
	glm::quat qz = glm::angleAxis(glm::radians(euler.z), glm::vec3(0, 0, 1));

	return qz * qy * qx;
}
