#include "SOC_LightEmitter.h"

#include <Engine\Scene\SceneObjects\SceneObject.h>
#include <Engine\Scene\SceneObjects\Transform.h>

//CODE REVIEW : TEST
#include <Rendering\OpenGL\Gizmo\Gizmos.h>

SOC_LightEmitter::SOC_LightEmitter(SceneObject& nParentObject)
	: SceneObjectComponent(nParentObject)
	, emitter(LightEmitter(nParentObject.GetTransform()))
{
}

void SOC_LightEmitter::Initialize()
{
	emitter.AddToRenderLoop();
}

void SOC_LightEmitter::OnDestroy()
{
	emitter.RemoveFromRenderLoop();
}

void SOC_LightEmitter::OnDrawGizmo()
{
	glm::vec3 basePos = parentObject->GetTransform().GetPosition();
	//Gizmos::DrawSphere(basePos, 0.1f, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), 8);

	LightData lData = emitter.GetLightData();

	float threshold = 0.05f;

	float a = lData.quadratic;
	float b = lData.linear;
	float c = 1.0f - (1.0f / threshold);

	float discriminant = b * b - 4.0f * a * c;

	float radius = 0.0f;

	if (discriminant > 0.0f)
	{
		radius = (-b + sqrt(discriminant)) / (2.0f * a);
	}

	switch (lData.type)
	{
		case LightType::Directional:
			Gizmos::DrawCone(basePos - (parentObject->GetTransform().GetForwardVector() * 0.25f), 
							0.0f, 
							0.1f, 
							0.25f, 
							glm::vec4(lData.color.r, lData.color.g, lData.color.b, 1.0f),
							parentObject->GetTransform().GetForwardVector());
			Gizmos::DrawCone(basePos - (parentObject->GetTransform().GetForwardVector() * 0.125f),
							0.0f,
							0.1f,
							0.25f,
							glm::vec4(lData.color.r, lData.color.g, lData.color.b, 1.0f),
							parentObject->GetTransform().GetForwardVector());
			Gizmos::DrawCone(basePos,
							0.0f,
							0.1f,
							0.25f,
							glm::vec4(lData.color.r, lData.color.g, lData.color.b, 1.0f),
							parentObject->GetTransform().GetForwardVector());
			break;
		case LightType::Point:

			Gizmos::DrawSphere(basePos, radius, glm::vec4(lData.color.r, lData.color.g, lData.color.b, 1.0f));
			break;
		case LightType::Spot:
			Gizmos::DrawCone(basePos, 
							0.0f,
							radius * tan(lData.cutoffAngle),
							radius,
							glm::vec4(lData.color.r, lData.color.g, lData.color.b, 1.0f), 
							parentObject->GetTransform().GetForwardVector());
			Gizmos::DrawCone(basePos,
							0.0f,
							radius * tan(lData.outerCutoffAngle),
							radius,
							glm::vec4(lData.color.r, lData.color.g, lData.color.b, 1.0f),
							parentObject->GetTransform().GetForwardVector());
			break;
	}
}

void SOC_LightEmitter::SetLightType(LightType typeToSet)
{
	emitter.SetLightType(typeToSet);
}

void SOC_LightEmitter::SetColor(glm::vec3 colorToSet)
{
	emitter.SetColor(colorToSet);
}

glm::vec3 SOC_LightEmitter::GetColor()
{
	return emitter.GetLightData().color;
}

void SOC_LightEmitter::SetDistance(float nLinear, float nQuadratic)
{
	emitter.SetDistance(nLinear, nQuadratic);
}

void SOC_LightEmitter::SetSpotAngle(float nCutoffAngle, float nOuterCutoffAngle)
{
	emitter.SetSpotAngle(nCutoffAngle, nOuterCutoffAngle);
}

LightData SOC_LightEmitter::GetLightData() const
{
	return emitter.GetLightData();
}
