#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Collision/AABB.h>

#include <SSB/Physics/Collision/Collider.h>

#include <vector>

namespace SSB::Physics
{
    struct ColliderPair
    {
        Collider* A{};
        Collider* B{};
    };

    struct BroadphaseEntry
    {
        Collider* Shape{};
        AABB Bounds{};
    };

    class SSB_PHYSICS_API Broadphase
    {

    public:
        void Add(Collider& collider, const AABB& bounds);
        void Remove(Collider& collider);
        void Clear();

        [[nodiscard]] std::vector<ColliderPair> ComputePairs() const;

    private:
        std::vector<BroadphaseEntry> m_entries{};
    };
}
