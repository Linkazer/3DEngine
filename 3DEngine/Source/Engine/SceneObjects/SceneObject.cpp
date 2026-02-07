#include "SceneObject.h"

#include "Engine\SceneObjects\Transform.h"
#include "Engine\SceneObjects\Components\SceneObjectComponent.h"

SceneObject::SceneObject()
{
	transform = std::make_unique<Transform>();
}

SceneObject::~SceneObject()
{
}

void SceneObject::Initialize()
{
}

void SceneObject::Destroy()
{
}

void SceneObject::Update()
{
}

void SceneObject::FixedUpdate()
{
}

void SceneObject::AddComponent(SceneObjectComponent& componentToAdd)
{
	//REVIEW - Check if exist ? (On devrait pouvoir en avoir plusieurs du même type en même temps possible, et là on fait que le créer)
	components.push_back(componentToAdd.CloneAsUniquePtr());

	components[components.size() - 1]->Initialize(this);
}

void SceneObject::RemoveComponent(SceneObjectComponent* componentToRemove)
{
	std::vector<std::unique_ptr<SceneObjectComponent>>::iterator componentIterator = std::find_if(components.begin(), components.end(),
		[componentToRemove](const std::unique_ptr<SceneObjectComponent> & objPointer)
		{
			return objPointer.get() == componentToRemove;
		});

	componentIterator->get()->Destroy();

	components.erase(std::remove(components.begin(), components.end(), *componentIterator));
}