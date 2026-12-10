#pragma once
#include <glm/glm.hpp>
#include <memory>
struct Ray {
	Ray() = default;
	Ray(const glm::vec3& origin, const glm::vec3& direction) : m_origin{ origin }, m_direction{ direction } {}

	const glm::vec3& Origin() const { return m_origin; }
	const glm::vec3& Direction() const { return m_direction; }

	glm::vec3 At(float mult) const { return *this * mult; }
	glm::vec3 operator * (float mult) const { return m_origin + m_direction * mult; }

	glm::vec3 m_origin;
	glm::vec3 m_direction;
};
class Material;
struct HitRecord
{
	glm::vec3 intersection;
	glm::vec3 normal;
	float ray;
	std::shared_ptr<Material> material;
};