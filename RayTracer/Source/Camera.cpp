#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    ray.origin = m_eye;

    ray.direction = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y) - m_eye;
    return ray;
}

void Camera::CalculateViewport()
{
    float height = 2.0;
    float width = height * m_aspectRatio;

    m_horizontal = m_right * width;

    m_vertical = m_up * height;

    m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}