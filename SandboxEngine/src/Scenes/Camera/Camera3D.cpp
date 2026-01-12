#include "Camera3D.h"

namespace Sandbox::Scene
{
	Camera3D::Camera3D(float fovY, float aspectRatio, float nearPlane, float farPlane)
	{
		updateProjection(fovY, aspectRatio, nearPlane, farPlane);
	}

	void Camera3D::updateProjection(float fovY, float aspectRatio, float nearPlane, float farPlane)
	{
		m_projectionMatrix = glm::perspective(fovY, aspectRatio, nearPlane, farPlane);
	}

	const glm::mat4& Camera3D::projectionMatrix() const
	{
		return m_projectionMatrix;
	}

	const glm::mat4 Camera3D::viewMatrix() const
	{
		return transformMatrix();
	}
}
