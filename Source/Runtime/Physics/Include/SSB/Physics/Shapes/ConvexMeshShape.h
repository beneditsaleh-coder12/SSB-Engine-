#pragma once

#include "../Math/Vector3.h"

#include <vector>
#include <utility>
#include <cstddef>

namespace SSB::Physics
{
    class ConvexMeshShape
    {
    public:
        ConvexMeshShape() = default;

        explicit

            ConvexMeshShape(std::vector<Vector3> vertices)
            : m_vertices{ std::move(vertices) }
        {
        }

        void SetVertices(std::vector<Vector3> vertices)
        {
            m_vertices = std::move(vertices);
        }

        [[nodiscard]] const std::vector<Vector3>& GetVertices() const
        {
            return m_vertices;
        }

        [[nodiscard]] std::size_t GetVertexCount() const
        {

            return m_vertices.size();
        }

        [[nodiscard]] bool IsValid() const
        {
            return m_vertices.size() >= 4;
        }

        void Clear()
        {
            m_vertices.clear();
        }

    private:
        std::vector<Vector3> m_vertices{};
    };
}
