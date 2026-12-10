#include "Material.h"
#include "Random.h"

bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
    // set direction from normal + random unit sphere
    glm::vec3 direction = hit.normal + Random::OnUnitSphere();
    // prevent a zero-length scattering direction.
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = hit.normal;
    }

    // set scattered ray (bounce ray)
    scattered.origin = hit.point;
    scattered.direction = glm::normalize(direction);

    attenuation = m_albedo;

    return true;
}

bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
    // calculate the perfect reflection vector
    glm::vec3 reflected = glm::reflect(glm::normalize(incident.direction), hit.normal);

    // set scattered ray from reflected ray + random point on sphere * fuzz (fuzz = 0 no randomness, fuzz = 1 random reflected)
    // a mirror has a fuzz value of 0 and a diffused metal surface a higher value
    glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

    // prevent a zero-length scattering direction
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = reflected;
    }

    scattered.origin = hit.point;
    scattered.direction = glm::normalize(direction);

    attenuation = m_albedo;

    // check that reflected ray is going away from surface normal (dot product > 0)
    return glm::dot(scattered.direction, hit.normal) > 0;
}

static float Reflectance(float cosine, float refractionRatio)
{
    float r0 = (1.0f - refractionRatio) / (1.0f + refractionRatio);
    r0 = r0 * r0;

    return r0 + (1.0f - r0) * glm::pow((1.0f - cosine), 5.0f);
}

bool Dielectric::Scatter(const Ray& incident, const HitRecord& hit,
    glm::vec3& attenuation, Ray& scattered) const
{
    glm::vec3 direction = glm::normalize(incident.direction);

    // determine whether the ray is entering or exiting
    bool frontFace = glm::dot(direction, hit.normal) < 0.0f;

    // flip the normal if hitting back face
    glm::vec3 normal = frontFace ? hit.normal : -hit.normal;

    float refractionRatio = frontFace ?
        1.0f / m_refractiveIndex : m_refractiveIndex;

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

    scattered.origin = hit.point;
    scattered.direction = scatterDirection;

    attenuation = m_albedo;

    return true;
}