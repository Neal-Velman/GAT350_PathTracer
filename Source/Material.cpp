#include "Material.h"
#include "Random.h"
bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit,
    glm::vec3& attenuation, Ray& scattered) const
{
    // set direction from normal + random unit sphere
    glm::vec3 direction = hit.normal + Random::OnUnitSphere();
    // prevent a zero-length scattering direction.
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = hit.normal;
    }

    // set scattered ray (bounce ray)
    scattered.m_origin = hit.intersection;
    scattered.m_direction = glm::normalize(direction);

    attenuation = m_albedo;

    return true;
}

bool Metal::Scatter(const Ray& incident, const HitRecord& hit,
    glm::vec3& attenuation, Ray& scattered) const
{
    // calculate the perfect reflection vector
    glm::vec3 reflected = glm::reflect(glm::normalize(incident.m_direction), hit.normal);

    // set scattered ray from reflected ray + random point on sphere * fuzz
    // (fuzz = 0 no randomness, fuzz = 1 random reflected)
    // a mirror has a fuzz value of 0 and a diffused metal surface a higher value
    glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

    // prevent a zero-length scattering direction
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = reflected;
    }

    scattered.m_origin = hit.intersection;
    scattered.m_direction = glm::normalize(direction);

    attenuation = m_albedo;

    // check that reflected ray is going away from surface normal (dot product > 0)
    return glm::dot(scattered.m_direction, hit.normal) > 0;
}

bool Dielectric::Scatter(const Ray& incident, const HitRecord& hit,
    glm::vec3& attenuation, Ray& scattered) const
{
    glm::vec3 direction = glm::normalize(incident.m_direction);
    // determine whether the ray is entering or exiting
    // (< 0 means the vectors point in opposite directions)
    bool frontFace = glm::dot(direction, hit.normal) < 0.0f;
    // flip the normal if hitting back face
    glm::vec3 normal = frontFace ? hit.normal : -hit.normal;
    float refractionRatio = frontFace ? 1.0f / m_refractiveIndex : m_refractiveIndex;

    // calculate the cosine and sine of the incident angle
    float cosTheta = glm::clamp(glm::dot(-direction, normal), 0.0f, 1.0f);
    float sinTheta = glm::sqrt(1.0f - cosTheta * cosTheta);

    // determine whether refraction is possible
    bool cannotRefract = refractionRatio * sinTheta > 1.0f;

    glm::vec3 scatterDirection;
    // reflect or refract based on the material properties
    if (cannotRefract || Reflectance(cosTheta, refractionRatio) > Random::GetFloat())
    {
        scatterDirection = glm::reflect(direction, normal);
    }
    else
    {
        scatterDirection = glm::refract(direction, normal, refractionRatio);
    }

    scattered.m_origin = hit.intersection;
    scattered.m_direction = scatterDirection;
    attenuation = m_albedo;
    return true;
}