#include <SSB/Physics/Collision/Collider.h>

#include <utility>

namespace SSB::Physics
{
    Collider::Collider(Rigidbody& body) noexcept
        : m_body{ &body }
    {
    }

    void Collider::SetBody(Rigidbody& body) noexcept
    {
        m_body = &body;
    }

    void Collider::DetachBody() noexcept
    {
        m_body = nullptr;
    }

    Rigidbody* Collider::GetBody() noexcept
    {
        return m_body;
    }

    const Rigidbody* Collider::GetBody() const noexcept
    {
        return m_body;
    }

    void Collider::SetShape(const ColliderShape& shape)
    {
        m_shape = shape;
    }


    void Collider::SetShape(ColliderShape&& shape)
    {
        m_shape = std::move(shape);
    }

    ColliderShape& Collider::GetShape() noexcept
    {
        return m_shape;
    }

    const ColliderShape& Collider::GetShape() const noexcept
    {
        return m_shape;
    }

    void Collider::SetOffset(const Vector3& offset) noexcept

    {
        m_offset = offset;
    }

    const Vector3& Collider::GetOffset() const noexcept
    {
        return m_offset;
    }

    Vector3 Collider::GetWorldPosition() const noexcept
    {
        if (m_body == nullptr)
        {
            return m_offset;
        }

        return m_body->GetPosition() + m_offset;
    }


    void Collider::SetMaterial(const PhysicsMaterial& material) noexcept
    {
        m_material = material;
    }

    PhysicsMaterial& Collider::GetMaterial() noexcept
    {
        return m_material;
    }

    const PhysicsMaterial& Collider::GetMaterial() const noexcept
    {
        return m_material;
    }

    void Collider::SetEnabled(bool enabled) noexcept

    {
        m_enabled = enabled;
    }

    bool Collider::IsEnabled() const noexcept
    {
        return m_enabled;
    }

    void Collider::SetTrigger(bool trigger) noexcept
    {
        m_isTrigger = trigger;
    }

    bool Collider::IsTrigger() const noexcept
    {
        return m_isTrigger;
    }
}
