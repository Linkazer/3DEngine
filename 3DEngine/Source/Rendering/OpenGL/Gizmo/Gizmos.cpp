#include "Gizmos.h"

#include <glm\glm.hpp>
#include <glm\ext\scalar_constants.hpp>

Gizmos::Gizmos()
	: context(Context())
{
}

void Gizmos::DrawLine(glm::vec3 pos1, glm::vec3 pos2, glm::vec4 color)
{
	GetInstance().context.lineVertices.push_back({ pos1, color });
	GetInstance().context.lineVertices.push_back({ pos2, color });
}

void Gizmos::DrawCircle(glm::vec3 centerPos, float radius, glm::vec4 color, glm::vec3 fowardDirection)
{
	fowardDirection = glm::normalize(fowardDirection);

	glm::vec3 worldForward = glm::vec3(0.0f, 0.0f, 1.0f);

	if (abs(glm::dot(fowardDirection, worldForward)) > 0.99f)
	{
		worldForward = glm::vec3(1, 0, 0);
	}

	glm::vec3 tangent = glm::normalize(glm::cross(fowardDirection, worldForward));
	glm::vec3 bitangent = glm::cross(fowardDirection, tangent);

	float step = 2.0f * glm::pi<float>() / 32;

	for (int i = 0; i < 32; i++)
	{
		float angle1 = i * step;
		float angle2 = (i + 1) * step;

		glm::vec3 p1 = centerPos + (cos(angle1) * tangent + sin(angle1) * bitangent) * radius;

		glm::vec3 p2 = centerPos + (cos(angle2) * tangent + sin(angle2) * bitangent) * radius;

		DrawLine(p1, p2, color);
	}
}

void Gizmos::DrawRectangle(glm::vec3 centerPos, float height, float width, float depth, glm::vec4 color, glm::vec3 forwardDirection)
{
	// TBN
	glm::vec3 worldForward = glm::vec3(0.0f, 0.0f, 1.0f);

	if (abs(glm::dot(forwardDirection, worldForward)) > 0.99f)
	{
		worldForward = glm::vec3(1.0f, 0.0f, 0.0f);
	}

	glm::vec3 tangent = glm::normalize(glm::cross(forwardDirection, worldForward));
	glm::vec3 bitangent = glm::cross(forwardDirection, tangent);

	glm::mat3 tbnMat = glm::mat3(tangent, bitangent, forwardDirection);

	glm::vec3 frontFace[4] = {
		centerPos + tbnMat * glm::vec3(width, height, -depth) / 2.0f,
		centerPos + tbnMat * glm::vec3(-width, height, -depth) / 2.0f,
		centerPos + tbnMat * glm::vec3(-width, -height, -depth) / 2.0f,
		centerPos + tbnMat * glm::vec3(width, -height, -depth) / 2.0f
	};

	glm::vec3 backFace[4] = {
	centerPos + tbnMat * glm::vec3(width, height, depth) / 2.0f,
	centerPos + tbnMat * glm::vec3(-width, height, depth) / 2.0f,
	centerPos + tbnMat * glm::vec3(-width, -height, depth) / 2.0f,
	centerPos + tbnMat * glm::vec3(width, -height, depth) / 2.0f
	};

	for (int i = 0; i < 4; i++)
	{
		DrawLine(frontFace[i], frontFace[(i + 1) % 4], color);
		DrawLine(backFace[i], backFace[(i + 1) % 4], color);
		DrawLine(frontFace[i], backFace[i], color);
	}
}

void Gizmos::DrawSphere(glm::vec3 centerPos, float radius, glm::vec4 color, int precision)
{
	DrawCircle(centerPos, radius, color);

	float step = 2.0f * glm::pi<float>() / precision;

	for (int i = 0; i < precision; i++)
	{
		DrawCircle(centerPos, radius, color, glm::vec3(cos(step * i), 0.0f, sin(step*i)));
		DrawCircle(centerPos, radius, color, glm::vec3(0.0f, sin(step * i), cos(step * i)));
	}
}

void Gizmos::DrawCone(glm::vec3 startPos, float downRadius, float upRadius, float height, glm::vec4 color, glm::vec3 forwardDirection)
{
	// TBN
	glm::vec3 worldForward = glm::vec3(0.0f, 0.0f, 1.0f);

	if (abs(glm::dot(forwardDirection, worldForward)) > 0.99f)
	{
		worldForward = glm::vec3(1.0f, 0.0f, 0.0f);
	}

	glm::vec3 tangent = glm::normalize(glm::cross(forwardDirection, worldForward));
	glm::vec3 bitangent = glm::cross(forwardDirection, tangent);

	glm::mat3 tbnMat = glm::mat3(tangent, bitangent, forwardDirection);

	glm::vec3 finishPos = startPos + tbnMat * glm::vec3(0.0f, 0.0f, height);

	DrawCircle(startPos, downRadius, color, forwardDirection);
	DrawCircle(finishPos, upRadius, color, forwardDirection);

	float step = 2.0f * glm::pi<float>() / 4.0f;

	for (int i = 0; i < 4; i++)
	{
		DrawLine(startPos + tbnMat * (glm::vec3(cos(step * i), sin(step * i), 0.0f) * downRadius), 
				finishPos + tbnMat * (glm::vec3(cos(step * i), sin(step * i), 0.0f) * upRadius),
				color);
	}
}

