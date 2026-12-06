#pragma once

#include "../Math/Vector2.h"

#include <vector>
#include<utility>
#include <cstddef>

namespace SSB::Physics
{
    class PolygonShape2D
    {
    public:
        PolygonShape2D() = default;

        explicit PolygonShape2D(std::vector<Vector2> vertices)
            : m_vertices{ std::move(vertices) }
        {

        }

        void SetVertices(std::vector<Vector2> vertices)
        {
            m_vertices = std::move(vertices);
        }

        [[nodiscard]] const std::vector<Vector2>& GetVertices() const
        {
            return m_vertices;
        }

        [[nodiscard]] std::size_t GetVertexCount() const
        {
            return m_vertices.size();
        }

        [[nodiscard]] bool IsValid() const

        {
            return m_vertices.size() >= 3;
        }

        void Clear()
        {
            m_vertices.clear();
        }

    private:
        std::vector<Vector2> m_vertices{};
    };
}
