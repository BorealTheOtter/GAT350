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

		
		m_projection = glm::perspectiveRH(glm::radians(fov), aspectRatio, nearPlane, farPlane);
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
		ImGui::SliderFloat("FOV", &fov, 0.1f, 179.0f);
		ImGui::DragFloat("Near Plane", &nearPlane, 0.1f);
		ImGui::DragFloat("Far Plane", &farPlane, 0.1f);
	}
}