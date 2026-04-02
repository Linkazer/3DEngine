#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

/// <summary>
/// Handle the transformation space data and logic of a SceneObject.
/// </summary>
class Transform
{
public :
	Transform();
	~Transform() = default;

	/// <summary>
	/// Set the position of the SceneObject in the world.
	/// </summary>
	/// <param name="newPosition">The position to set.</param>
	void SetPosition(const glm::vec3& newPosition);
	/// <summary>
	/// Get the position of the SceneObject in the world.
	/// </summary>
	/// <returns>The position of the SceneObject in the world.</returns>
	const glm::vec3& GetPosition() const;

	/// <summary>
	/// Set the scale of the SceneObject.
	/// </summary>
	/// <param name="newScale">The new scale of the SceneObject.</param>
	void SetScale(const glm::vec3& newScale);
	/// <summary>
	/// Get the scale of the SceneObject.
	/// </summary>
	/// <returns>The scale of the SceneObject.</returns>
	const glm::vec3& GetScale() const;

	/// <summary>
	/// Set the rotation of the SceneObject by its euler angles.
	/// </summary>
	/// <param name="newEulerAngles">The euler angles wanted.</param>
	void SetEulerAngles(const glm::vec3& newEulerAngles);
	/// <summary>
	/// Get the euler angles of the SceneObject.
	/// </summary>
	/// <returns>The euler angles of the SceneObject.</returns>
	glm::vec3 GetEulerAngles() const;

	void Rotate(const glm::vec3& rotationToApply, bool rotateLocal = true);
	void Rotate(float pitch, float yaw, float roll);

	/// <summary>
	/// Get the Model matrix corresponding to the position, rotation and scale of the Transform.
	/// </summary>
	/// <returns>The Model matrix of the SceneObject.</returns>
	const glm::mat4& GetModelMatrix() const;

	glm::vec3 GetForwardVector() const;
	glm::vec3 GetRightVector() const;
	glm::vec3 GetUpVector() const;

private :
	glm::vec3 position;
	glm::vec3 eulerRotation;
	glm::quat quaternionRotation; //CODE REVIEW : Mit de côté. Ajouter les modes de rotations plus tard
	glm::vec3 scale;

	glm::mat4 modelMatrix;

	glm::quat EulerToQuat(const glm::vec3& euler);
};
