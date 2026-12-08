#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Random.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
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
                color += Trace(ray);
            }

            color /= (float)numSamples;
            framebuffer.SetPixel(x, y, color);
        }
    }
}

glm::vec3 Scene::Trace(const Ray& ray)
{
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

    return (hit) ? record.color : GetSkyColor(ray);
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

