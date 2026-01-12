#include "Node.h"

namespace Sandbox::Scene
{
	void Node::setTransform(const Transform& transform)
	{
		m_localTransform = transform;
	}

	Transform& Node::transform()
	{
		return m_localTransform;
	}

	const Transform& Node::transform() const
	{
		return m_localTransform;
	}

	void Node::addChild(const std::shared_ptr<Node>& child)
	{
		child->m_parent = this;
		m_children.push_back(child);
	}

	void Node::removeChild(const std::shared_ptr<Node>& child)
	{
		m_children.erase(std::remove(m_children.begin(), m_children.end(), child), m_children.end());
		child->m_parent = nullptr;
	}

	Node* Node::parent() const
	{
		return m_parent;
	}

	void Node::setName(const std::string& name)
	{
		m_name = name;
	}

	const std::string& Node::name() const
	{
		return m_name;
	}
}
