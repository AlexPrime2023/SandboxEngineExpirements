#pragma once

namespace Sandbox::Core
{
    class CubemapTexture 
    {
    public:
        virtual ~CubemapTexture() = default;

        virtual void create(int faceSize, uint32_t format, uint32_t type) = 0;

        virtual void bind(unsigned int slot = 0) const = 0;
        virtual void release() const = 0;

        virtual unsigned int id() const = 0;
    };
}