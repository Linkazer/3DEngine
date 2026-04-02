#pragma once
class SceneObject;
class SceneHolder;

struct InterfaceContext
{
	SceneObject* selectedObject = nullptr;
	SceneHolder* sceneHolder = nullptr;
};