#pragma once
#include <string>

namespace Sandbox::Core::Event
{
	enum class EventType 
	{
		None = 0,
		WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
		AppTick, AppUpdate, AppRender,
		KeyPressed, KeyReleased, KeyTyped,
		MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
	};

	enum EventCategory 
	{
		None = 0,
		EventCategoryWindow = 1 << 0,
		EventCategoryApplication = 1 << 1,
		EventCategoryKeyboard = 1 << 2,
		EventCategoryMouse = 1 << 3,
	};

	class Event 
	{
	public:
		virtual ~Event() = default;

		virtual EventType eventType() const = 0;
		virtual std::string toString() const = 0;
		virtual int categoryFlags() const = 0;

		bool isInCategory(EventCategory category) const {
			return categoryFlags() & category;
		}

		bool isHandled() const { return m_isHandled; }
		void setHandled(bool handled) { m_isHandled = handled; }

	protected:
		bool m_isHandled = false;
	};
}
