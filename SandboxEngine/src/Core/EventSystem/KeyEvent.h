#pragma once
#include "Event.h"
#include "KeyCodes.h"

namespace Sandbox::Core::Event
{
	class KeyEvent : public Event
	{
	public:
		KeyCode GetKeyCode() const { return m_KeyCode; }

		int categoryFlags() const override
		{
			return EventCategory::EventCategoryKeyboard;
		}

	protected:
		KeyEvent(const KeyCode keycode)
			: m_KeyCode(keycode) {}

		KeyCode m_KeyCode;
	};

	class KeyPressedEvent : public KeyEvent
	{
	public:
		KeyPressedEvent(const KeyCode keycode, bool isRepeat = false)
			: KeyEvent(keycode), m_IsRepeat(isRepeat) {}

		bool IsRepeat() const { return m_IsRepeat; }

		EventType eventType() const override {
			return EventType::KeyPressed;
		}

		std::string toString() const override {
			return "KeyPressedEvent: " + std::to_string(m_KeyCode) + " (repeat = " + std::to_string(m_IsRepeat) + ")";
		}

	private:
		bool m_IsRepeat;
	};

	class KeyReleasedEvent : public KeyEvent
	{
	public:
		KeyReleasedEvent(const KeyCode keycode)
			: KeyEvent(keycode) {}

		EventType eventType() const override {
			return EventType::KeyReleased;
		}

		std::string toString() const override
		{
			return "KeyReleasedEvent: " + std::to_string(m_KeyCode);
		}
	};

	class KeyTypedEvent : public KeyEvent
	{
	public:
		KeyTypedEvent(const KeyCode keycode)
			: KeyEvent(keycode) {}

		EventType eventType() const override {
			return EventType::KeyTyped;
		}

		std::string toString() const override
		{
			return "KeyTypedEvent: " + std::to_string(m_KeyCode);
		}
	};
}
