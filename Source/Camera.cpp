#include "Camera.h"
#include "Ray.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
	// TODO: Set the ray origin.

	// TODO: Calculate the ray direction.

	Ray ray;

	ray.m_origin = m_eye;
	ray.m_direction = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y) - m_eye;

	return ray;
}

void Camera::CalculateViewport()
{
	// TODO: Calculate the viewport dimensions.

	// TODO: Calculate the horizontal viewport vector.

	// TODO: Calculate the vertical viewport vector.

	// TODO: Calculate the lower-left viewport position.
	float viewportHeight = 2.0f;
	float viewportWidth = viewportHeight * m_aspectRatio;

	m_horizontal = m_right * viewportWidth;
	m_vertical = m_up * viewportHeight;

	m_lowerLeft = m_eye + m_forward
		- (m_horizontal * 0.5f)
		- (m_vertical * 0.5f);
}