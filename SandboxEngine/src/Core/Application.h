#pragma once

namespace Sandbox::Core
{
	class Application
	{
	public:
		Application() = default;
		virtual ~Application() = default;

		virtual void run() = 0;

	protected:
		virtual void close() = 0;

		virtual void init() = 0;
		virtual void update(float deltaTime) = 0;
		virtual void render() = 0;
	};
}
