#pragma once
#include "Object.h"

#include <glm/glm.hpp>
#include <vector>
#include <memory>

struct Ray;
class Framebuffer;
class Camera;

class Scene
{
public:
    Scene() = default;

    void Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples = 1, int numRays = 5);
    void AddObject(std::unique_ptr<Object> object);

    void SetSkyColor(const glm::vec3& skyTop, const glm::vec3& skyBottom)
    {
        m_skyTop = skyTop;
        m_skyBottom = skyBottom;
    }

private:
    glm::vec3 Trace(const Ray& ray, int depth);

private:
    glm::vec3 GetSkyColor(const Ray& ray) const;

private:
    std::vector<std::unique_ptr<Object>> m_objects;
    glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
    glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
};