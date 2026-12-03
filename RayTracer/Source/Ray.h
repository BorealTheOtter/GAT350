#pragma once
#include <glm/glm.hpp>

struct Ray
{
	glm::vec3 origin;
	glm::vec3 direction;

	Ray() = default;
	Ray(const glm::vec3& o, const glm::vec3& d) { origin = o; direction = d;}

	glm::vec3 at(const float& t) { return origin + t*direction; }
	glm::vec3 operator * (const float& t) { return origin + t * direction;}
};