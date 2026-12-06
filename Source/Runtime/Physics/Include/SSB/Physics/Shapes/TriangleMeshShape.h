#pragma once

#include "../Math/Vector3.h"

#include <vector>
#include <cstdint>
#include <utility>

namespace SSB::Physics
{
    struct Triangle
    {
        std::uint32_t A{};
        std::uint32_t B{};
        std::uint32_t C{};
    };

    class TriangleMeshShape
    {
    public:
        TriangleMeshShape() = default;

        TriangleMeshShape(
            std::vector<Vector3> vertices,
            std::vector<Triangle> triangles)
            : m_vertices{ std::move(vertices) },
            m_triangles{ std::move(triangles) }
        {
        }

        void SetGeometry(
            std::vector<Vector3> vertices,
            std::vector<Triangle> triangles)
        {
            m_vertices = std::move(vertices);
            m_triangles = std::move(triangles);
        }

        [[nodiscard]] const std::vector<Vector3>& GetVertices() const
        {
            return m_vertices;
        }

        [[nodiscard]] const std::vector<Triangle>& GetTriangles() const
        {
            return m_triangles;
        }

        [[nodiscard]] bool IsValid() const
        {
            if (m_vertices.size() < 3 || m_triangles.empty())
                return false;

            for (const Triangle& triangle : m_triangles)
            {

                if (triangle.A >= m_vertices.size() ||
                    triangle.B >= m_vertices.size() ||
                    triangle.C >= m_vertices.size())
                {
                    return false;
                }
            }

            return true;
        }

    private:
        std::vector<Vector3> m_vertices{};
        std::vector<Triangle> m_triangles{};
    };
}
