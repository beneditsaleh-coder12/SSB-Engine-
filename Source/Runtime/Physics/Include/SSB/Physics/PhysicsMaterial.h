#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <algorithm>
#include <cmath>

namespace SSB::Physics
{
    class SSB_PHYSICS_API PhysicsMaterial
    {
    public:
        PhysicsMaterial() = default;

        PhysicsMaterial(
            float staticFriction,
            float dynamicFriction,
            float restitution,
            float density
        )
            : m_staticFriction{ staticFriction },
            m_dynamicFriction{ dynamicFriction },

            m_restitution{ restitution },
            m_density{ density }
        {
        }

        void SetFriction(float staticFriction, float dynamicFriction) noexcept
        {
            m_staticFriction = std::isfinite(staticFriction)
                ? std::max(staticFriction, 0.0f) : 0.6f;
            m_dynamicFriction = std::isfinite(dynamicFriction)
                ? std::max(dynamicFriction, 0.0f) : 0.4f;
        }

        void SetRestitution(float restitution) noexcept
        {
            m_restitution = std::isfinite(restitution)
                ? std::clamp(restitution, 0.0f, 1.0f) : 0.0f;
        }

        void SetDensity(float density) noexcept

        {
            m_density = std::isfinite(density)
                ? std::max(density, 0.0f) : 1.0f;
        }

        [[nodiscard]] float GetStaticFriction() const noexcept
        {
            return m_staticFriction;
        }

        [[nodiscard]] float GetDynamicFriction() const noexcept
        {
            return m_dynamicFriction;
        }

        [[nodiscard]] float GetRestitution() const noexcept
        {
            return m_restitution;
        }


        [[nodiscard]] float GetDensity() const noexcept
        {
            return m_density;
        }

    private:
        float m_staticFriction{ 0.6f };
        float m_dynamicFriction{ 0.4f };
        float m_restitution{ 0.0f };
        float m_density{ 1.0f };
    };
}
