#pragma once

namespace Sandbox::Core
{
    class Texture 
    {
    public:
        virtual ~Texture() = default;

        virtual void bind(unsigned int slot = 0) const = 0;
        virtual void release() const = 0;

        virtual unsigned int id() const = 0;
    };
}