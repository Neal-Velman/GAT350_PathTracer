#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float point;
    if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, point)) return false;

    // set hit parameters
    hit.ray = point;
    hit.intersection = ray.At(point);
    hit.normal = (hit.intersection - m_position) / m_radius;
    hit.material = m_material;

    return true;
}
