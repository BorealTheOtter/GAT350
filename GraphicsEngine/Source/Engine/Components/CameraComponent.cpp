#include "pch.h"
#include "CameraComponent.h"
#include "Framework/Actor.h"
#include "Core/Factory.h"
#include "Engine.h"

namespace sr
{
	FACTORY_REGISTER(CameraComponent)

	void CameraComponent::Start()
	{
		if (aspectRatio == -1.0f) {
			aspectRatio = (float)Engine::Get().GetRenderer().GetWidth() / (float)Engine::Get().GetRenderer().GetHeight();
		}
	}

	void CameraComponent::Update(float dt)
	{
		m_view = glm::lookAtRH(GetOwner()->GetTransform().pos, GetOwner()->GetTransform().pos + GetOwner()->GetTransform().Forward(), glm::vec3{0,1,0});
		float halfHeight = m_size / 2.0f;
		float halfWidth = halfHeight * aspectRatio;

		switch (m_projectionType)
		{
		case ProjectionType::Perspective:
			m_projection = glm::perspectiveRH_ZO(glm::radians(fov), aspectRatio, nearPlane, farPlane);
			break;
		case ProjectionType::Orthographic:
			m_projection = glm::orthoRH_ZO(-halfWidth,halfWidth,-halfHeight,halfHeight,nearPlane,farPlane);
			break;
		default:
			//TODO: Delete System32
			break;
		}
		
	}

	void CameraComponent::Draw(const Renderer& renderer)
	{
	
	}

	void CameraComponent::Read(const json::value_t & value)
	{
		RendererComponent::Read(value);
		JSON_READ(value, fov);
		JSON_READ(value, nearPlane);
		JSON_READ(value, farPlane);
		JSON_READ(value, aspectRatio);
	}
	void CameraComponent::UpdateGui()
	{
		ImGui::Combo("Projection", (int*)&m_projectionType, "Perspective\0Orthographic\0");

		if(m_projectionType == ProjectionType::Perspective) ImGui::SliderFloat("FOV", &fov, 0.1f, 179.0f);
		else ImGui::DragFloat("Size", &m_size, 0.1f);
		
		ImGui::DragFloat("Near Plane", &nearPlane, 0.1f);
		ImGui::DragFloat("Far Plane", &farPlane, 0.1f);
	}
}