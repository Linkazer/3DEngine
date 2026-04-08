#pragma once

#include <glm\glm.hpp>
#include <vector>

#include <Rendering\Common\RenderContext.h>
#include <Rendering\OpenGL\Gizmo\Gizmos.h>
#include <Rendering\Common\Gizmo\GizmoVertexData.h>
#include <Rendering\Common\Shaders\Shader.h>

class WindowProvider;
class SceneViewport;

class OpenGLGizmo
{
public :
	OpenGLGizmo();

	void Initialize(Gizmos::Context& nGizmosContext);

	void DrawGizmos(RenderContext& renderContext);

private :
	Gizmos::Context* gizmosContext;

	unsigned int VAO;
	unsigned int VBO;
	Shader gizmosShader;
};

