#pragma once

#include <glm\glm.hpp>

#include <Engine\SceneObjects\Components\SceneObjectComponent.h>

class Transform;

class SOC_Camera : public SceneObjectComponent
{
public :
	SOC_Camera(SceneObject& nParentObject);
	virtual ~SOC_Camera() = default;

	void Initialize() override;
	void OnDestroy() override;

	glm::mat4 GetViewMatrix() const;

	glm::mat4 GetProjectionMatrix() const;

	void SetTransform(Transform* nTransform);

private :
	bool isPerspective = true;

	Transform* transform; //CODE REVIEW : Utiliser une référence
};
