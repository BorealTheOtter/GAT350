#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    // TODO: Test for a ray-sphere intersection.
    float t;
    if (!Intersection::RaySphere(ray,m_position,m_radius,tMin, tMax, t)) {
        return false;
    }

    hit.point = ray.at(t);
    hit.normal = (hit.point - m_position) / m_radius;
    hit.material = m_material;
    hit.t = t;

    return true;
}