#pragma once

#include <cstdint>

namespace SSB::Editor
{
    class EditorFramebuffer
    {
    public:
        EditorFramebuffer() = default;
        ~EditorFramebuffer();

        EditorFramebuffer(const EditorFramebuffer&) = delete;
        EditorFramebuffer& operator=(const EditorFramebuffer&) = delete;

        bool Initialize(int width, int height);
        void Resize(int width, int height);

        void Bind() const;
        void Unbind() const;

        [[nodiscard]]
        std::uint32_t GetColorAttachment() const noexcept;

        [[nodiscard]]
        int GetWidth() const noexcept;

        [[nodiscard]]
        int GetHeight() const noexcept;

        [[nodiscard]]
        bool IsValid() const noexcept;

    private:
        void Destroy();

    private:
        std::uint32_t m_Framebuffer = 0;

        std::uint32_t m_ColorAttachment = 0;
        std::uint32_t m_DepthAttachment = 0;

        int m_Width = 0;
        int m_Height = 0;
    };
}
