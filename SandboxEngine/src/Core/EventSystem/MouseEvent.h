#pragma once
#include "Event.h"
#include "MouseCodes.h"

namespace Sandbox::Core::Event
{
	class MouseMovedEvent : public Event
	{
	public:
		MouseMovedEvent(const float& x, const float& y)
			: m_mouseX(x), m_mouseY(y)
		{}

		float X() const {
			return m_mouseX;
		}

		float Y() const {
			return m_mouseY;
		}

		EventType eventType() const override {
			return EventType::MouseMoved;
		}

		std::string toString() const override {
			return "MouseMovedEvent: " + std::to_string(m_mouseX) + ", " + std::to_string(m_mouseY);
		}

		int categoryFlags() const override
		{
			return EventCategory::EventCategoryMouse;
		}

	private:
		float m_mouseX;
		float m_mouseY;
	};

	class MouseScrolledEvent : public Event
	{
	public:
		MouseScrolledEvent(const float& xOffset, const float& yOffset)
			: m_xOffset(xOffset), m_yOffset(yOffset) {}

		float offsetX() const { return m_xOffset; }
		float offsetY() const { return m_yOffset; }

		std::string toString() const override {
			return "MouseScrolledEvent: " + std::to_string(m_xOffset) + ", " + std::to_string(m_yOffset);
		}

		EventType eventType() const {
			return EventType::MouseScrolled;
		}

		int categoryFlags() const override
		{
			return EventCategory::EventCategoryMouse;
		}

	private:
		float m_xOffset;
		float m_yOffset;
	};

	class MouseButtonEvent : public Event
	{
	public:
		MouseButtonEvent(const MouseCode button) :
			m_button(button) {}

		MouseCode GetMouseButton() const {
			return m_button;
		}

		int categoryFlags() const override
		{
			return EventCategory::EventCategoryMouse;
		}

	private:
		MouseCode m_button;
	};

	class MouseButtonPressedEvent : public MouseButtonEvent
	{
	public:
		MouseButtonPressedEvent(const MouseCode button)
			: MouseButtonEvent(button) {}

		EventType eventType() const override {
			return EventType::MouseButtonPressed;
		}

		std::string toString() const override {
			return "MouseButtonPressedEvent";
		}
	};

	class MouseButtonReleasedEvent : public MouseButtonEvent
	{
	public:
		MouseButtonReleasedEvent(const MouseCode button)
			: MouseButtonEvent(button) {}

		EventType eventType() const {
			return EventType::MouseButtonReleased;
		}

		std::string toString() const override {
			return "MouseButtonReleasedEvent";
		}
	};
}
