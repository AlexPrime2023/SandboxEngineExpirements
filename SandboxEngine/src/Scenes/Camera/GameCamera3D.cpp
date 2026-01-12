#include "GameCamera3D.h"

namespace Sandbox::Scene
{
	GameCamera3D::GameCamera3D(float fovY, float aspectRatio, float nearPlane, float farPlane)
	{
		updateProjection(fovY, aspectRatio, nearPlane, farPlane);
		updateVectors();
	}

	void GameCamera3D::moveForward(float delta)
	{
		m_position += m_front * delta;
	}

	void GameCamera3D::moveBackward(float delta)
	{
		m_position -= m_front * delta;
	}

	void GameCamera3D::moveLeft(float delta)
	{
		m_position -= m_right * delta;
	}

	void GameCamera3D::moveRight(float delta)
	{
		m_position += m_right * delta;
	}

	void GameCamera3D::rotate(float yaw, float pitch)
	{
		m_yaw += yaw;
		m_pitch += pitch;

		if (m_pitch > 89.0f)
			m_pitch = 89.0f;
		if (m_pitch < -89.0f)
			m_pitch = -89.0f;

		updateVectors();
	}

	void GameCamera3D::updateProjection(float fovY, float aspectRatio, float nearPlane, float farPlane)
	{
		m_projectionMatrix = glm::perspective(fovY, aspectRatio, nearPlane, farPlane);
	}

	const glm::mat4& GameCamera3D::projectionMatrix() const
	{
		return m_projectionMatrix;
	}

	const glm::mat4 GameCamera3D::viewMatrix() const
	{
		return glm::lookAt(m_position, m_position + m_front, m_up);
	}

	void GameCamera3D::updateVectors()
	{
		glm::vec3 front;
		front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
		front.y = sin(glm::radians(m_pitch));
		front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
		m_front = glm::normalize(front);

		m_right = glm::normalize(glm::cross(m_front, glm::vec3(0.0f, 1.0f, 0.0f)));
		m_up = glm::normalize(glm::cross(m_right, m_front));
	}
}
