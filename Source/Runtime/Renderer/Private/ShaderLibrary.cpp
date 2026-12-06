#include "SSB/Renderer/ShaderLibrary.h" 

namespace SSB::Renderer
{
    bool ShaderLibrary::Add(
        const std::string& name,
        std::unique_ptr<Shader> shader)
    {
        if (name.empty() || !shader || Contains(name))
            return false;


        // Insertion propre avec sémantique de déplacement
        m_shaders[name] = std::move(shader);

        return true;
    }

    Shader* ShaderLibrary::Get(const std::string& name) const
    {
        auto it = m_shaders.find(name);
        if (it == m_shaders.end())
            return nullptr;

        return it->second.get();
    }

    bool ShaderLibrary::Contains(const std::string& name) const

    {
        return m_shaders.find(name) != m_shaders.end();
    }

    bool ShaderLibrary::Remove(const std::string& name)
    {
        return m_shaders.erase(name) > 0;
    }

    void ShaderLibrary::Clear()
    {
        m_shaders.clear();
    }

    std::size_t ShaderLibrary::GetSize() const noexcept
    {
        return m_shaders.size();
    }

}

