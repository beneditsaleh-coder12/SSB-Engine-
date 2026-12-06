#pragma once

#include "Mesh.h"

namespace SSB::Editor
{
    class PrimitiveMesh
    {
    public:
        static Mesh CreateCube(float size = 1.0f);
        static Mesh CreatePlane(float size = 10.0f);

        static Mesh CreateSphere(
            float radius = 0.5f,
            unsigned int sectors = 32,
            unsigned int stacks = 16
        );

        static Mesh CreateCylinder(
            float radius = 0.5f,
            float height = 1.0f,
            unsigned int sectors = 32
        );

        static Mesh CreateCone(
            float radius = 0.5f,
            float height = 1.0f,
            unsigned int sectors = 32
        );

        static Mesh CreateCapsule(
            float radius = 0.5f,
            float height = 2.0f,
            unsigned int sectors = 32,
            unsigned int hemisphereStacks = 8
        );
    };
}

