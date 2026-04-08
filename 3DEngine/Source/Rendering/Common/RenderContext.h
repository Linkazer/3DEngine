#pragma once

#include <Engine\Window\Common\WindowProvider.h>
#include <Rendering\Common\Camera\Camera.h>

#include <UserInterface\Viewport\SceneViewport.h>

struct RenderContext
{
	WindowProvider& window;
	SceneViewport& viewport;
};