#include <SSB/Physics/Constraints/DistanceJoint.h>

namespace SSB::Physics
{
    DistanceJoint::DistanceJoint(
        Rigidbody& a,
        Rigidbody& b,
        float distance)
        : m_a{ &a },
        m_b{ &b },
        m_distance{ distance > 0.0f ? distance : 0.0f }
    {

    }

    void DistanceJoint::SetDistance(float distance) noexcept
    {
        m_distance = distance > 0.0f ? distance : 0.0f;
    }

    float DistanceJoint::GetDistance() const noexcept
    {
        return m_distance;
    }

    void DistanceJoint::Solve() noexcept
    {
        if (!m_a || !m_b)
            return;

        const Vector3 delta = m_b -> GetPosition() - m_a->GetPosition();
        const float length = delta.Length();

       if (length <= 0.0001f)
           return;

       const float inverseA = m_a->GetInverseMass();
       const float inverseB = m_b->GetInverseMass();
       const float totalInverseMass = inverseA + inverseB;

      if (totalInverseMass <= 0.0f)
        return;

       const Vector3 correction = delta.Normalized() * (length - m_distance);

       m_a->SetPosition(m_a->GetPosition() + correction * (inverseA / totalInverseMass));

       m_b->SetPosition(m_b->GetPosition() - correction * (inverseB / totalInverseMass));
    }
}

