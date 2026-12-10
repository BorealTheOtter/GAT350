#pragma once
#include "Object.h"

class Plane : public Object
{
public:
    Plane(const glm::vec3& position, const glm::vec3& normal, std::shared_ptr<Material> material) :
        Object{ position, material },
        m_normal{ normal }
    {}

    Plane() = default;

    bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
    glm::vec3 m_normal{ 0,1,0 };
};