#pragma once

#include <vector>
#include <cstdint>


namespace SSB::Editor
{
    struct MeshVertex
    {
        float Position[3] = {};
        float Normal[3] = {};
        float Color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        float UV[2] = {};
    };

    struct Mesh
    {
        std::vector<MeshVertex> Vertices;
        std::vector<std::uint32_t> Indices;

        bool IsValid() const
        {
            if (Vertices.empty() ||
                Indices.empty() ||
                Indices.size() % 3 != 0)
            {
                return false;
            }

            for (const std::uint32_t index : Indices)
            {
                if (index >= Vertices.size())
                    return false;
            }

            return true;
        }


        void Clear()
        {
            Vertices.clear();
            Indices.clear();
        }

        std::size_t GetVertexCount() const
        {
            return Vertices.size();
        }

        std::size_t GetIndexCount() const
        {
            return Indices.size();
        }

        std::size_t GetTriangleCount() const
        {
            return Indices.size() / 3;
        }

    };
}
