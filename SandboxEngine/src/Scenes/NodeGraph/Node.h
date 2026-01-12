#pragma once

#include "../Transform.h"

namespace Sandbox::Scene
{
    class Node
    {
    public:
        Node() = default;
        virtual ~Node() = default;

        void setTransform(const Transform& transform);
        
        Transform& transform();
        const Transform& transform() const;

        void addChild(const std::shared_ptr<Node>& child);
        void removeChild(const std::shared_ptr<Node>& child);

        Node* parent() const;

        void setName(const std::string& name);
        const std::string& name() const;

    private:
        Transform m_localTransform;

        Node* m_parent = nullptr;
        std::string m_name;

        std::vector<std::shared_ptr<Node>> m_children;
    };
}
