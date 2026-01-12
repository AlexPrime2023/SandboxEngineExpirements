#pragma once

namespace Sandbox::Graphics::Buffer
{
    enum class ShaderDataType 
    {
        Float, Float2, Float3, Float4,
        Mat3, Mat4,
        Int, Int2, Int3, Int4,
        Bool
    };

    struct BufferElement
    {
        std::string name;
        ShaderDataType type;
        uint32_t size;
        uint32_t offset;
        bool normalized;

        BufferElement(ShaderDataType type, const std::string& name, bool normalized = false);

        uint32_t componentCount() const;
        static uint32_t sizeByType(ShaderDataType type);
    };

    class VertexBufferLayout
    {
    public:
        VertexBufferLayout();

        void addElement(const BufferElement& element);

        inline const std::vector<BufferElement>& elements() { return m_elements; };
        inline uint32_t stride() { return m_stride; };

    private:
        std::vector<BufferElement> m_elements;
        uint32_t m_stride;
    };
}