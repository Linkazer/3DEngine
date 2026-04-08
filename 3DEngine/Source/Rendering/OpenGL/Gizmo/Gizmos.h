#pragma once

#include <vector>

#include <Singleton.h>
#include <Rendering\Common\Gizmo\GizmoVertexData.h>

class Gizmos : public Singleton<Gizmos>
{
public :
	struct Context
	{
		std::vector<GizmoVertexData> lineVertices;
	};

	Gizmos();
	~Gizmos() = default;

	static void DrawLine(glm::vec3 pos1, glm::vec3 pos2, glm::vec4 color);
	static void DrawCircle(glm::vec3 centerPos, float radius, glm::vec4 color, glm::vec3 forwardDirection = glm::vec3(0.0f, 0.0f, 1.0f));
	static void DrawRectangle(glm::vec3 centerPos, float height, float width, float depth, glm::vec4 color, glm::vec3 forwardDirection = glm::vec3(0.0f, 0.0f, 1.0f));
	static void DrawSphere(glm::vec3 centerPos, float radius, glm::vec4 color, int precision = 4);
	static void DrawCone(glm::vec3 startPos, float downRadius, float upRadius, float height, glm::vec4 color, glm::vec3 forwardDirection = glm::vec3(0.0f, 0.0f, 1.0f));

	inline Context& GetContext() { return context; }

private :
	Context context;
};

