#include "OpenGLRenderProvider.h"

#include <glad\glad.h>

#include <iostream>
#include <cassert>
#include <string>

#include <Rendering\OpenGL\Data\OpenGLMeshModel.h>
#include <Rendering\OpenGL\Data\OpenGLMeshData.h>
#include <Rendering\OpenGL\Renderer\OpenGLMeshRenderer.h>

#include <Rendering\Common\Light\LightEmitter.h>
#include <Rendering\Common\Data\LightData.h>

#include <Rendering\Common\Shaders\Shader.h>

#include <Engine\Window\Common\WindowProvider.h>

#include <UserInterface\Viewport\SceneViewport.h>

#include <Engine\Scene\SceneObjects\Transform.h>

bool OpenGLRenderProvider::Initialize(Gizmos::Context& gizmosContext)
{
	if (!gladLoadGLLoader((GLADloadproc)WindowProvider::GetProcAdress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return false;
	}

	testShader = std::make_unique<Shader>("Ressources/Shaders/BasicShader.vs", "Ressources/Shaders/BasicShader.fs");

	gizmoRenderer = std::make_unique<OpenGLGizmo>();
	gizmoRenderer->Initialize(gizmosContext);

	return true;
}

void OpenGLRenderProvider::Clean()
{
}

void OpenGLRenderProvider::Render(RenderContext& renderContext)
{
	glEnable(GL_DEPTH_TEST);

	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	testShader->Use();
	testShader->SetVec3("color", glm::vec3(1.0f, 1.0f, 1.0f));

	//View matrix (Camera)
	glm::mat4 viewMatrix = renderContext.viewport.GetCamera().GetViewMatrix();
	testShader->SetMat4("view", viewMatrix);

	//Projection matrix (Camera)
	glm::mat4 projectionMatrix = renderContext.viewport.GetCamera().GetProjectionMatrix();
	testShader->SetMat4("projection", projectionMatrix);

	//Vew Position
	glm::vec3 viewPosition = renderContext.viewport.GetTransform().GetPosition();
	testShader->SetVec3("viewPosition", viewPosition);

	// Lights
	int directionalCount = 0;
	int pointCount = 0;
	int spotCount = 0;

	//  Ambient
	testShader->SetVec3("ambientColor", glm::vec3(1.0f, 1.0f, 1.0f) * 0.1f); // CODE REVIEW : Voir où stocker la couleur de l'Ambient

	for (int i = 0; i < lightEmitterToRender.size(); i++)
	{
		LightData lightData = lightEmitterToRender[i]->GetLightData();

		std::string lightName;

		switch (lightData.type)
		{
		case LightType::Directional:
			lightName = "directionalLights[" + std::to_string(directionalCount) + "].";
			directionalCount++;
			break;
		case LightType::Point:
			lightName = "pointLights[" + std::to_string(pointCount) + "].";
			pointCount++;
			break;
		case LightType::Spot:
			lightName = "spotLights[" + std::to_string(spotCount) + "].";
			spotCount++;
			break;
		}

		testShader->SetVec3(lightName + "position", lightData.position);
		testShader->SetVec3(lightName + "direction", lightData.direction);
		testShader->SetVec3(lightName + "color", lightData.color);
		testShader->SetFloat(lightName + "linear", lightData.linear);
		testShader->SetFloat(lightName + "quadratic", lightData.quadratic);
		testShader->SetFloat(lightName + "cutoffAngle", glm::cos(lightData.cutoffAngle)); // CODE REVIEW : Voir pour faire les calculs de cos et radians autre part
		testShader->SetFloat(lightName + "outerCutoffAngle", glm::cos(lightData.outerCutoffAngle));
	}

	testShader->SetInt("directionalLightsAmount", directionalCount);
	testShader->SetInt("pointLightsAmount", pointCount);
	testShader->SetInt("spotLightsAmount", spotCount);

	// Renderers
	for (int i = 0; i < renderersToRender.size(); i++)
	{
		//Model Matrix (Transform)
		glm::mat4 modelMatrix = renderersToRender[i]->GetTransform().GetModelMatrix();
		testShader->SetMat4("model", modelMatrix);

		//Mesh render
		for (OpenGLMeshData meshData : renderersToRender[i]->GetMeshes())
		{
			OpenGLMaterial& material = *renderersToRender[i]->GetMaterials()[meshData.materialId];

			//Material setup
			int textureIndex = 0;

			if (material.GetAlbedoTexture())
			{
				SetUpRendererMaterial(material.GetAlbedoTexture()->glId, textureIndex, "material.diffuse[0]");
				textureIndex++;
			}

			if (material.GetSpecularMap())
			{
				SetUpRendererMaterial(material.GetSpecularMap()->glId, textureIndex, "material.specular[0]");
				textureIndex++;
			}

			if (material.GetNormalMap())
			{
				SetUpRendererMaterial(material.GetNormalMap()->glId, textureIndex, "material.normal[0]");
				textureIndex++;
			}

			testShader->SetFloat("material.shininess", material.GetShininess());

			glBindVertexArray(meshData.VAO);
			glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(meshData.indices.size()), GL_UNSIGNED_INT, 0);

			glBindVertexArray(0);
			glActiveTexture(GL_TEXTURE0);
		}
	}

	gizmoRenderer->DrawGizmos(renderContext);
}

void OpenGLRenderProvider::SetUpRendererMaterial(unsigned int glId, int textureIndex, std::string shaderParameter)
{
	glActiveTexture(GL_TEXTURE0 + textureIndex);
	testShader->SetInt(shaderParameter, textureIndex);

	glBindTexture(GL_TEXTURE_2D, glId);
}

std::unique_ptr<MeshRenderer> OpenGLRenderProvider::CreateRenderer(Transform& linkedTransform)
{
	return std::make_unique<OpenGLMeshRenderer>(linkedTransform);
}

void OpenGLRenderProvider::AddApiRendererToRender(OpenGLMeshRenderer& rendererToAdd)
{
	if (std::find(begin(renderersToRender), end(renderersToRender), &rendererToAdd) == end(renderersToRender))
	{
		renderersToRender.push_back(&rendererToAdd);
	}
}

void OpenGLRenderProvider::RemoveApiRendererToRender(OpenGLMeshRenderer& rendererToRemove)
{
	renderersToRender.erase(
		std::remove(renderersToRender.begin(), renderersToRender.end(), &rendererToRemove),
		renderersToRender.end()
	);
}

void OpenGLRenderProvider::AddLightEmitterToRender(LightEmitter& emitterToAdd)
{
	if (std::find(begin(lightEmitterToRender), end(lightEmitterToRender), &emitterToAdd) == end(lightEmitterToRender))
	{
		lightEmitterToRender.push_back(&emitterToAdd);
	}
}

void OpenGLRenderProvider::RemoveLightEmitterToRender(LightEmitter& emitterToRemove)
{
	lightEmitterToRender.erase(
		std::remove(lightEmitterToRender.begin(), lightEmitterToRender.end(), &emitterToRemove),
		lightEmitterToRender.end()
	);
}
