#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Bodies/Rigidbody.h>
#include <SSB/Physics/PhysicsMaterial.h>

#include <SSB/Physics/Shapes/BoxShape.h>
#include <SSB/Physics/Shapes/SphereShape.h>
#include <SSB/Physics/Shapes/CapsuleShape.h>
#include <SSB/Physics/Shapes/CylinderShape.h>
#include <SSB/Physics/Shapes/PlaneShape.h>
#include <SSB/Physics/Shapes/ConvexMeshShape.h>
#include <SSB/Physics/Shapes/TriangleMeshShape.h>

#include <SSB/Physics/Shapes/BoxShape2D.h>
#include <SSB/Physics/Shapes/CircleShape2D.h>
#include <SSB/Physics/Shapes/CapsuleShape2D.h>
#include <SSB/Physics/Shapes/PolygonShape2D.h>

#include <variant>

namespace SSB::Physics
{
    using ColliderShape = std::variant<
        BoxShape,
        SphereShape,
        CapsuleShape,
        CylinderShape,
        PlaneShape,

        ConvexMeshShape,
        TriangleMeshShape,
        BoxShape2D,
        CircleShape2D,
        CapsuleShape2D,
        PolygonShape2D
    >;

    class SSB_PHYSICS_API Collider
    {
    public:
        Collider() = default;

        explicit Collider(Rigidbody& body) noexcept;

        void SetBody(Rigidbody& body) noexcept;
        void DetachBody() noexcept;

        [[nodiscard]] Rigidbody* GetBody()

            noexcept;
        [[nodiscard]] const Rigidbody* GetBody() const noexcept;

        void SetShape(const ColliderShape& shape);
        void SetShape(ColliderShape&& shape);

        [[nodiscard]] ColliderShape& GetShape() noexcept;
        [[nodiscard]] const ColliderShape& GetShape() const noexcept;

        void SetOffset(const Vector3& offset) noexcept;
        [[nodiscard]] const Vector3& GetOffset() const noexcept;

        [[nodiscard]] Vector3 GetWorldPosition() const noexcept;


        void SetMaterial(const PhysicsMaterial& material) noexcept;
        [[nodiscard]] PhysicsMaterial& GetMaterial() noexcept;
        [[nodiscard]] const PhysicsMaterial& GetMaterial() const noexcept;

        void SetEnabled(bool enabled) noexcept;
        [[nodiscard]] bool IsEnabled() const noexcept;
        void SetTrigger(bool trigger) noexcept;
        [[nodiscard]] bool IsTrigger() const noexcept;

    private:
        Rigidbody* m_body{ nullptr };

        ColliderShape m_shape{ BoxShape{} };

        Vector3 m_offset{};

        PhysicsMaterial m_material{};


        bool m_enabled{ true };
        bool m_isTrigger{ false };
    };
}
