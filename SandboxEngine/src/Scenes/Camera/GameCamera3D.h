#pragma once

#include "Camera.h"

namespace Sandbox::Scene
{
	class GameCamera3D : public Camera
	{
	public:
		GameCamera3D() = default;
		GameCamera3D(float fovY, float aspectRatio, float nearPlane, float farPlane);
		~GameCamera3D() = default;

	public:
		void moveForward(float delta);
		void moveBackward(float delta);
		void moveLeft(float delta);
		void moveRight(float delta);
		void rotate(float yaw, float pitch);

	public:
		void updateProjection(float fovY, float aspectRatio, float nearPlane, float farPlane);

		const glm::mat4& projectionMatrix() const override;
		const glm::mat4 viewMatrix() const override;

	private:
		void updateVectors();

	private:
		glm::vec3 m_front = { 0.0f, 0.0f, -1.0f };
		glm::vec3 m_up = { 0.0f, 1.0f, 0.0f };
		glm::vec3 m_right = { 1.0f, 0.0f, 0.0f };

		float m_yaw = -90.0f;
		float m_pitch = 0.0f;
	};
}