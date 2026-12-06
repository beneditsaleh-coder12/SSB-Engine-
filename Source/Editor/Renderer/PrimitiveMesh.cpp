#include "PrimitiveMesh.h"

#include <cmath>
#include <cstdint>

namespace SSB::Editor

{
    namespace
    {
        constexpr float PI = 3.14159265358979323846f;

        MeshVertex MakeVertex(
            float x, float y, float z,
            float nx, float ny, float nz,
            float u = 0.0f, float v = 0.0f)
        {
            MeshVertex vertex{};

            vertex.Position[0] = x;
            vertex.Position[1] = y;
            vertex.Position[2] = z;

            vertex.Normal[0] = nx;
            vertex.Normal[1] = ny;
            vertex.Normal[2] = nz;
            vertex.UV[0] = u;
            vertex.UV[1] = v;

            return vertex;

        }

        void AddTriangle(
            Mesh& mesh,
            std::uint32_t a,
            std::uint32_t b,
            std::uint32_t c)
        {
            mesh.Indices.push_back(a);
            mesh.Indices.push_back(b);
            mesh.Indices.push_back(c);
        }
    }

    Mesh PrimitiveMesh::CreateCube(float size)
    {
        Mesh mesh;

        if (size <= 0.0f)
            return mesh;


        const float h = size * 0.5f;

        const float positions[24][3] =
        {
            { -h,-h, h },{ h,-h, h },{ h, h, h },{ -h, h, h },
            { h,-h,-h },{ -h,-h,-h },{ -h, h,-h },{ h, h,-h },
            { -h,-h,-h },{ -h,-h, h },{ -h, h, h },{ -h, h,-h },
            { h,-h, h },{ h,-h,-h },{ h, h,-h },{ h, h, h },
            { -h, h, h },{ h, h, h },{ h, h,-h },{ -h, h,-h },
            { -h,-h,-h },{ h,-h,-h },{ h,-h, h },{ -h,-h, h }
        };

        const float normals[6][3] =
        {
            { 0, 0, 1 },{ 0, 0,-1 },
            { -1, 0, 0 },{ 1, 0, 0 },
            { 0, 1, 0 },{ 0,-1, 0 }
        };

        for (int face = 0; face < 6; ++face)

        {
            for (int i = 0; i < 4; ++i)
            {
                const int index = face * 4 + i;

                mesh.Vertices.push_back(
                    MakeVertex(
                        positions[index][0],
                        positions[index][1],
                        positions[index][2],
                        normals[face][0],
                        normals[face][1],
                        normals[face][2],
                        (i == 1 || i == 2) ? 1.0f : 0.0f,
                        (i >= 2) ? 1.0f : 0.0f
                    )
                );
            }

            const std::uint32_t base =
                static_cast<std::uint32_t>(face * 4);

            AddTriangle(mesh, base, base + 1, base + 2);
            AddTriangle(mesh, base, base + 2, base + 3);
        }

        return mesh;
    }

    Mesh PrimitiveMesh::CreatePlane(float size)
    {
        Mesh mesh;

        if (size <= 0.0f)
            return mesh;

        const float h = size * 0.5f;

        mesh.Vertices =
        {

            MakeVertex(-h, 0, -h, 0, 1, 0, 0, 0),
            MakeVertex(h, 0, -h, 0, 1, 0, 1, 0),
            MakeVertex(h, 0, h, 0, 1, 0, 1, 1),
            MakeVertex(-h, 0, h, 0, 1, 0, 0, 1)
        };

        mesh.Indices = { 0, 2, 1, 0, 3, 2 };

        return mesh;
    }

    Mesh PrimitiveMesh::CreateSphere(
        float radius,
        unsigned int sectors,
        unsigned int stacks)
    {
        Mesh mesh;

        if (radius <= 0.0f || sectors < 3 || stacks < 2)
            return mesh;


        for (unsigned int i = 0; i <= stacks; ++i)
        {
            const float stackAngle =
                PI * 0.5f -
                PI * static_cast<float>(i) /
                static_cast<float>(stacks);

            const float xy = std::cos(stackAngle);
            const float z = std::sin(stackAngle);

            for (unsigned int j = 0; j <= sectors; ++j)
            {
                const float angle =
                    2.0f * PI * static_cast<float>(j) /
                    static_cast<float>(sectors);

                const float x = xy * std::cos(angle);
                const float y = xy * std::sin(angle);


                mesh.Vertices.push_back(
                    MakeVertex(
                        radius * x,
                        radius * y,
                        radius * z,
                        x, y, z,
                        static_cast<float>(j) / static_cast<float>(sectors),
                        static_cast<float>(i) / static_cast<float>(stacks)
                    )
                );
            }
        }

        for (unsigned int i = 0; i < stacks; ++i)
        {
            const unsigned int first = i * (sectors + 1);
            const unsigned int second = first + sectors + 1;

            for (unsigned int j = 0; j < sectors; ++j)

            {
                const std::uint32_t a = first + j;
                const std::uint32_t b = second + j;

                if (i != 0)
                    AddTriangle(mesh, a, b, a + 1);

                if (i != stacks - 1)
                    AddTriangle(mesh, a + 1, b, b + 1);
            }
        }

        return mesh;
    }

    Mesh PrimitiveMesh::CreateCylinder(
        float radius,
        float height,
        unsigned int sectors)
    {

        Mesh mesh;

        if (radius <= 0.0f || height <= 0.0f || sectors < 3)
            return mesh;

        const float halfHeight = height * 0.5f;

        for (unsigned int i = 0; i <= sectors; ++i)
        {
            const float angle =
                2.0f * PI * static_cast<float>(i) /
                static_cast<float>(sectors);

            const float x = std::cos(angle);
            const float z = std::sin(angle);

            mesh.Vertices.push_back(
                MakeVertex(radius * x, -halfHeight, radius * z, x, 0, z,
                    static_cast<float>(i) / static_cast<float>(sectors), 0.0f)
            );


            mesh.Vertices.push_back(
                MakeVertex(radius * x, halfHeight, radius * z, x, 0, z,
                    static_cast<float>(i) / static_cast<float>(sectors), 1.0f)
            );
        }

        for (unsigned int i = 0; i < sectors; ++i)
        {
            const std::uint32_t a = i * 2;
            const std::uint32_t b = a + 1;
            const std::uint32_t c = a + 2;
            const std::uint32_t d = a + 3;

            AddTriangle(mesh, a, b, c);
            AddTriangle(mesh, c, b, d);
        }

        const std::uint32_t bottomCenter =
            static_cast<std::uint32_t>(mesh.Vertices.size());

        mesh.Vertices.push_back(
            MakeVertex(0, -halfHeight, 0, 0, -1, 0)
        );

        const std::uint32_t topCenter =
            static_cast<std::uint32_t>(mesh.Vertices.size());

        mesh.Vertices.push_back(
            MakeVertex(0, halfHeight, 0, 0, 1, 0)
        );

        const std::uint32_t bottomStart = bottomCenter - (sectors + 1) * 2;
        const std::uint32_t topStart = bottomStart + 1;

        for (unsigned int i = 0; i < sectors; ++i)

        {
            AddTriangle(mesh, bottomCenter, bottomStart + (i + 1) * 2,
                bottomStart + i * 2);

            AddTriangle(mesh, topCenter, topStart + i * 2,
                topStart + (i + 1) * 2);
        }

        return mesh;
    }

    Mesh PrimitiveMesh::CreateCone(
        float radius,
        float height,
        unsigned int sectors)
    {
        Mesh mesh;

        if (radius <= 0.0f || height <= 0.0f ||

            sectors < 3)
            return mesh;

        const float halfHeight = height * 0.5f;
        const float slope = radius / height;

        for (unsigned int i = 0; i <= sectors; ++i)
        {
            const float angle =
                2.0f * PI * static_cast<float>(i) /
                static_cast<float>(sectors);

            const float x = std::cos(angle);
            const float z = std::sin(angle);

            mesh.Vertices.push_back(
                MakeVertex(
                    radius * x, -halfHeight, radius * z,
                    x, slope, z,
                    static_cast<float>(i) / static_cast<float>(sectors), 0.0f
                )
            );


            mesh.Vertices.push_back(
                MakeVertex(0, halfHeight, 0, x, slope, z,
                    (static_cast<float>(i) + 0.5f) / static_cast<float>(sectors), 1.0f)
            );
        }

        for (unsigned int i = 0; i < sectors; ++i)
        {
            const std::uint32_t a = i * 2;
            AddTriangle(mesh, a, a + 1, a + 2);
        }

        const std::uint32_t center =
            static_cast<std::uint32_t>(mesh.Vertices.size());

        mesh.Vertices.push_back(
            MakeVertex(0, -halfHeight, 0, 0, -1, 0)
        );


        const std::uint32_t ringStart = 0;

        for (unsigned int i = 0; i < sectors; ++i)
        {
            AddTriangle(
                mesh,
                center,
                ringStart + (i + 1) * 2,
                ringStart + i * 2
            );
        }

        return mesh;
    }

    Mesh PrimitiveMesh::CreateCapsule(
        float radius,
        float height,
        unsigned int sectors,
        unsigned int hemisphereStacks)

    {
        Mesh mesh;

        if (radius <= 0.0f ||
            height < radius * 2.0f ||
            sectors < 3 ||
            hemisphereStacks < 1)
        {
            return mesh;
        }

        const float cylinderHalf =
            (height - radius * 2.0f) * 0.5f;

        const unsigned int totalStacks =
            hemisphereStacks * 2 + 1;

        for (unsigned int i = 0; i <= totalStacks; ++i)
        {
            float phi;

            float centerY;

            if (i <= hemisphereStacks)
            {
                phi = -PI * 0.5f +
                    (PI * 0.5f) *
                    static_cast<float>(i) /
                    static_cast<float>(hemisphereStacks);

                centerY = -cylinderHalf;
            }
            else
            {
                phi =
                    (PI * 0.5f) *
                    static_cast<float>(i - hemisphereStacks) /
                    static_cast<float>(hemisphereStacks);

                centerY = cylinderHalf;
            }

            const float ringRadius = radius * std::cos(phi);
            const float y = centerY + radius * std::sin(phi);

            for (unsigned int j = 0; j <= sectors; ++j)
            {
                const float angle =
                    2.0f * PI * static_cast<float>(j) /
                    static_cast<float>(sectors);

                const float nx = std::cos(phi) * std::cos(angle);
                const float ny = std::sin(phi);
                const float nz = std::cos(phi) * std::sin(angle);

                mesh.Vertices.push_back(
                    MakeVertex(
                        ringRadius * std::cos(angle),
                        y,
                        ringRadius * std::sin(angle),
                        nx, ny, nz,
                        static_cast<float>(j) / static_cast<float>(sectors),
                        static_cast<float>(i) / static_cast<float>(totalStacks)
                    )
                );
            }
        }

        for (unsigned int i = 0; i < totalStacks; ++i)
        {
            for (unsigned int j = 0; j < sectors; ++j)
            {
                const std::uint32_t a = i * (sectors + 1) + j;
                const std::uint32_t b = a + sectors + 1;


                AddTriangle(mesh, a, b, a + 1);
                AddTriangle(mesh, a + 1, b, b + 1);
            }
        }

        return mesh;
    }
}

