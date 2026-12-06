#pragma once 

#include "SSB/Renderer/RendererAPI.h"
#include "SSB/Renderer/Shader.h" 

#include <memory>
#include <string>
#include <unordered_map> 

namespace SSB::Renderer
{
    class SSB_RENDERER_API ShaderLibrary
    {
    public:

        bool Add(
            const std::string& name,
            std::unique_ptr<Shader> shader
        );

        Shader* Get(const std::string& name) const;

        bool Contains(const std::string& name) const;

        bool Remove(const std::string& name);

        void Clear();

        [[nodiscard]]
        std::size_t GetSize() const noexcept;

    private:
        
        std::unordered_map<std::string, std::shared_ptr<Shader>> m_shaders;
    };
}

