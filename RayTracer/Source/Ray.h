#pragma once
#include <glm/glm.hpp>
#include <memory>

struct Ray
{
	glm::vec3 origin;
	glm::vec3 direction;

	Ray() = default;
	Ray(const glm::vec3& o, const glm::vec3& d) { origin = o; direction = d;}

	glm::vec3 at(float t) const { return origin + t * direction; }
	glm::vec3 operator * (float t) const { return origin + t * direction; }
};

struct HitRecord
{
	glm::vec3 point;
	glm::vec3 normal;
	float t;

	std::shared_ptr<class Material> material;
};