#pragma once
#include <glm/glm.hpp>


class Camera
{
public:
	Camera(float aspectRatio = 1.0f) :
		m_aspectRatio{ aspectRatio }
	{
		CalculateViewport();
	}

	struct Ray GetRay(const glm::vec2& uv) const;

private:
	void CalculateViewport();

private:
	glm::vec3 m_eye{ 0.0f, 0.0f, 0.0f };
	float m_aspectRatio{ 1.0f };

	glm::vec3 m_forward{ 0.0f, 0.0f, -1.0f };
	glm::vec3 m_up{ 0.0f, 1.0f, 0.0f };
	glm::vec3 m_right{ 1.0f, 0.0f, 0.0f };

	glm::vec3 m_lowerLeft{ 0.0f };
	glm::vec3 m_horizontal{ 0.0f };
	glm::vec3 m_vertical{ 0.0f };
};