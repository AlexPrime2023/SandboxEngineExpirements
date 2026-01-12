#include "Transform.h"

namespace Sandbox::Scene
{
	Transform::Transform()
		: m_position(0.0f)
	    , m_rotation(0.0f) 
		, m_scale(1.0f)
	{}

	void Transform::setPosition(const glm::vec3& position)
	{
		m_position = position;
	}

	void Transform::setRotation(const glm::vec3& rotation)
	{
		m_rotation = rotation;
	}

	void Transform::setScale(const glm::vec3& scale)
	{
		m_scale = scale;
	}

	const glm::vec3& Transform::position() const
	{
		return m_position;
	}

	const glm::vec3& Transform::rotation() const
	{
		return m_rotation;
	}

	const glm::vec3& Transform::scale() const
	{
		return m_scale;
	}

	glm::mat4 Transform::transformMatrix() const
	{
		glm::mat4 transformMatrix = glm::mat4(1.f);

		transformMatrix = glm::scale(transformMatrix, m_scale);
		transformMatrix = glm::eulerAngleXYZ(m_rotation.x, m_rotation.y, m_rotation.z);
		transformMatrix = glm::translate(transformMatrix, m_position);

		return transformMatrix;
	}
}
