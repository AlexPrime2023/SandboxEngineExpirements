#pragma once

#include "Camera.h"

namespace Sandbox::Scene
{
	class Camera3D : public Camera
	{
	public:
		Camera3D() = default;
		Camera3D(float fovY, float aspectRatio, float nearPlane, float farPlane);
		~Camera3D() = default;

	public:
		void updateProjection(float fovY, float aspectRatio, float nearPlane, float farPlane);

		const glm::mat4& projectionMatrix() const override;
		const glm::mat4 viewMatrix() const override;
	};
}