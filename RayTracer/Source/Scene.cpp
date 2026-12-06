#include "Scene.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // Convert pixel coordinates to UV coordinates.
            glm::vec2 uv{ (x + 0.5f) / framebuffer.GetWidth(), 1 - ((y + 0.5f) / framebuffer.GetHeight()) };
            // Generate a ray using the camera.
            Ray r = camera.GetRay(uv);

            HitRecord h;
            bool intersection = false;
            float closestT = 1000.0f;

            for (const auto& o : m_objects) {
                if (o->Hit(r, 0.0f, closestT, h)) {
                    closestT = h.t;
                    intersection = true;
                    continue;
                }

            }

            glm::vec3 color{ 0,0,0 };

            // TODO: Calculate the color returned by the ray.
            if (intersection) {
                color = h.color;
            }
            else {
                color = GetSkyColor(r);
            }
            // Set the framebuffer pixel to the color.
            framebuffer.SetPixel(x, y, color);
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
    float t = (normalized.y + 1) * 0.5;
    // Return the interpolated color.
    return glm::mix(m_skyBottom, m_skyTop, t);
}
