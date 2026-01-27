#ifndef SCENEOBJECTCOMPONENT_H
#define SCENEOBJECTCOMPONENT_H

#pragma once
#include <memory>

class SceneObjectComponent
{
public :
	SceneObjectComponent();
	virtual ~SceneObjectComponent();

	virtual std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const;

	virtual void Initialize();
	virtual void Destroy();

	virtual void Update();
	virtual void FixedUpdate();
};

#endif // !SCENEOBJECTCOMPONENT_H
