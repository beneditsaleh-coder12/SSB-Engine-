#include <SSB/Physics/Collision/Broadphase.h>

namespace SSB::Physics
{
    void Broadphase::Add(Collider& collider, const AABB& bounds)
    {
        Remove(collider);
        m_entries.push_back({ &collider, bounds });
    }

    void Broadphase::Remove(Collider& collider)
    {
        std::erase_if(m_entries, [&collider]

        (const BroadphaseEntry& entry)
            {
                return entry.Shape == &collider;
            });
    }

    void Broadphase::Clear()
    {
        m_entries.clear();
    }

    std::vector<ColliderPair> Broadphase::ComputePairs() const
    {
        std::vector<ColliderPair> pairs{};

        for (std::size_t i = 0; i < m_entries.size(); ++i)
        {
            for (std::size_t j = i + 1; j < m_entries.size(); ++j)

            {
                const auto& a = m_entries[i];
                const auto& b = m_entries[j];

                if (!a.Shape || !b.Shape ||
                    !a.Shape->IsEnabled() || !b.Shape->IsEnabled())
                    continue;

                if (a.Shape->GetBody() == b.Shape->GetBody())
                    continue;

                if (a.Bounds.Overlaps(b.Bounds))
                    pairs.push_back({ a.Shape, b.Shape });
            }
        }

        return pairs;
    }

}

