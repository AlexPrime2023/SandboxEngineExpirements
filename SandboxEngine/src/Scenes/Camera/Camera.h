#pragma once

#include "Scenes/Transform.h"

namespace Sandbox::Scene
{
	class Camera : public Transform
	{
	public:
		Camera() = default;
		~Camera() = default;

		virtual const glm::mat4& projectionMatrix() const = 0;
		virtual const glm::mat4 viewMatrix() const = 0;

	protected:
		glm::mat4 m_projectionMatrix;
	};
}