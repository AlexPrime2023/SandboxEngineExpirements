#pragma once

namespace Sandbox::Graphics 
{
    class GraphicsAPI 
    {
    public:
        virtual ~GraphicsAPI() = default;

        virtual void makeContextCurrent(void* nativeWindow) = 0;

        static std::shared_ptr<GraphicsAPI> create();
    };
}