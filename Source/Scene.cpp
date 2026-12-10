#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Random.h"
#include "Material.h"

#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples, int numRays)
{
    numSamples = glm::max<size_t>(1, numSamples);

    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };
            for (size_t i = 0; i < numSamples; i++)
            {
                glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

                float u = (x + offset.x) / framebuffer.GetWidth();
                float v = 1 - ((y + offset.y) / framebuffer.GetHeight());
                glm::vec2 uv{ u, v };

                Ray ray = camera.GetRay(uv);

                // trace ray
                color += Trace(ray, numRays);
            }

            color /= (float)numSamples;
            framebuffer.SetPixel(x, y, color);
        }
        std::cout << "y: " << y << std::endl;
    }
}

glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
    // out of bounces: no more light
    if (depth <= 0) return glm::vec3{ 0 };

    HitRecord record;
    bool hit = false;
    float closest = std::numeric_limits<float>::infinity();
    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closest, record))
        {
            closest = record.ray;
            hit = true;
        }
    }

    // missed everything: the sky lights the ray
    if (!hit) return GetSkyColor(ray);

    glm::vec3 attenuation;
    Ray scattered;
    if (record.material->Scatter(ray, record, attenuation, scattered))
    {
        // keep the part of the bounced light this surface reflects
        return attenuation * Trace(scattered, depth - 1);
    }

    // absorbed (or a light): no bounce
    return record.material->GetEmission();
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    glm::vec3 direction = glm::normalize(ray.m_direction);
    float t = (direction.y + 1.0f) * 0.5f;

    return glm::mix(m_skyBottom, m_skyTop, t);
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

