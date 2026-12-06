#pragma once

#include "Types.h"
#include <array>
#include <cstdint>

namespace SSB::UI {

class OpenGLRenderer {
public:
    OpenGLRenderer() = default;
    ~OpenGLRenderer();
    OpenGLRenderer(const OpenGLRenderer&) = delete;
    OpenGLRenderer& operator=(const OpenGLRenderer&) = delete;

    bool Initialize(const char* fontPath = nullptr);
    void Shutdown() noexcept;
    void Render(const DrawList& drawList, int width, int height) const;
    [[nodiscard]] bool IsInitialized() const noexcept { return m_Program != 0; }

private:
    std::uint32_t m_Program = 0;
    std::uint32_t m_VAO = 0;
    std::uint32_t m_VBO = 0;
    std::uint32_t m_FontTexture = 0;
    struct Glyph { float X0,Y0,X1,Y1,S0,T0,S1,T1,XOffset,YOffset,XAdvance; };
    std::array<Glyph,224> m_Glyphs{};
    bool m_HasFont=false;
};

}
