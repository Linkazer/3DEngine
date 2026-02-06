#ifndef SOC_CAMERA_H
#define SOC_CAMERA_H

#include <glm\glm.hpp>

#include <Engine\SceneObjects\Components\SceneObjectComponent.h>

#pragma once
class Transform;

class SOC_Camera : public SceneObjectComponent
{
public :
	SOC_Camera();
	virtual ~SOC_Camera();

	std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const override;

	void Initialize() override;
	void Destroy() override;

	glm::mat4 GetViewMatrix();

	glm::mat4 GetProjectionMatrix();

	void SetTransform(Transform* nTransform);

private :
	bool isPerspective = true;

	Transform* transform;
};

#endif // !SOC_CAMERA_H
