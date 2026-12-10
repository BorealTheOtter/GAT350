#include "Scene.h"
#include "Random.h"
#include <string>
#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t sampleCount)
{
    // Make sure there is at least one sample.
    sampleCount = (sampleCount > 0) ? sampleCount : 1;

    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        std::cout << y << std::endl;
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // Accumulate the color contributions for this pixel.
            glm::vec3 color{ 0.0f, 0.0f, 0.0f };

            for (size_t i = 0; i < sampleCount; i++)
            {
                // Get a random location within the pixel for this sample.
                glm::vec2 offset{ Random::GetFloat(), Random::GetFloat()};

                // Convert pixel coordinates to normalized UV coordinates.
                float u = (x + offset.x) / framebuffer.GetWidth();
                float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());
                glm::vec2 uv{ u, v };

                // Generate a ray from the camera through the viewport.
                Ray ray = camera.GetRay(uv);

                // Trace the ray and add its color to the pixel's accumulated color.
                color += Trace(ray, 5);
            }

            // Average the accumulated sample colors.
            glm::vec3 pixelColor = glm::vec3(color.r / sampleCount, color.g/sampleCount, color.b / sampleCount);

            // Set the framebuffer pixel.
            framebuffer.SetPixel(x, y, pixelColor);
        }
    }
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    // Normalize the ray direction.
    glm::vec3 normalized = glm::normalize(ray.direction);
    // Remap the vertical direction to a range of 0 to 1.
    float t = (normalized.y + 1) * 0.5f;
    // Return the interpolated color.
    return glm::mix(m_skyBottom, m_skyTop, t);
}

glm::vec3 Scene::Trace(const Ray& r, size_t depth)
{
    if (depth == 0) return { 0.0f, 0.0f, 0.0f };

    // find the closest object intersected by this ray
    HitRecord record;
    bool hit = false;
    float closest = std::numeric_limits<float>::infinity();

    for (auto& object : m_objects)
    {
        if (object->Hit(r, 0.01f, closest, record))
        {
            closest = record.t;
            hit = true;
        }
    }

    // get color from ray
    if (hit)
    {
        glm::vec3 attenuation;
        Ray scatter;

        if (record.material->Scatter(r, record, attenuation, scatter))
            return attenuation * Trace(scatter, depth - 1);

        return record.material->GetEmission();
    }

    return GetSkyColor(r);
}
