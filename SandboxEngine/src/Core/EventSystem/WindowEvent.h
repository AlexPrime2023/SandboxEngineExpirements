#pragma once
#include "Event.h"

namespace Sandbox::Core::Event
{
	class WindowResizeEvent : public Event
	{
	public:
		WindowResizeEvent(const int width, const int height)
			: m_width(width), m_height(height) {}

		int getWidth() const {
			return m_width;
		}

		int getHeight() const {
			return m_height;
		}

		EventType eventType() const override
		{
			return EventType::WindowResize;
		}

		std::string toString() const override
		{
			return "WindowResizeEvent: " + std::to_string(m_width) + ", " + std::to_string(m_height);
		}

		int categoryFlags() const override
		{
			return EventCategory::EventCategoryWindow;
		}

	private:
		int m_width;
		int m_height;
	};

	class WindowCloseEvent : public Event
	{
		EventType eventType() const override
		{
			return EventType::WindowClose;
		}

		std::string toString() const override
		{
			return "WindowCloseEvent";
		}

		int categoryFlags() const override
		{
			return EventCategory::EventCategoryWindow;
		}
	};
}