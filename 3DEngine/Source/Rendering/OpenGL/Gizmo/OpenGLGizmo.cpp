#include "OpenGLGizmo.h"

#include <memory>

#include <glad/glad.h>

#include <Engine\Window\Common\WindowProvider.h>

#include <UserInterface\Viewport\SceneViewport.h>

OpenGLGizmo::OpenGLGizmo()
	: gizmosShader("Ressources/Shaders/GizmoShader.vs", "Ressources/Shaders/GizmoShader.fs")
{
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
}

void OpenGLGizmo::Initialize(Gizmos::Context& nGizmosContext)
{
	gizmosContext = &nGizmosContext;
}

void OpenGLGizmo::DrawGizmos(RenderContext& renderContext)
{
	if (gizmosContext->lineVertices.size() > 0)
	{
		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, gizmosContext->lineVertices.size() * sizeof(GizmoVertexData), &gizmosContext->lineVertices[0], GL_DYNAMIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GizmoVertexData), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(GizmoVertexData), (void*)offsetof(GizmoVertexData, color));

		gizmosShader.Use();

		glm::mat4 viewMatrix = renderContext.viewport.GetCamera().GetViewMatrix();
		gizmosShader.SetMat4("view", viewMatrix);

		glm::mat4 projectionMatrix = renderContext.viewport.GetCamera().GetProjectionMatrix();
		gizmosShader.SetMat4("projection", projectionMatrix);

		glLineWidth(3.0f);
		glDrawArrays(GL_LINES, 0, gizmosContext->lineVertices.size());

		glBindVertexArray(0);

		gizmosContext->lineVertices.clear(); // CODE REVIEW : Voir où on pourrait mettre le reset du context plutôt que de le mettre dans un gizmos d'API
	}
}
