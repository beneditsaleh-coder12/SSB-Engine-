#include <SSB/Physics/Collision/Trigger.h>

#include <algorithm>

namespace SSB::Physics
{
    void Trigger::SetCallback(Callback callback)
    {
        m_callback = std::move(callback);
    }

    void Trigger::Update(const std::vector<Collider*>& overlapping)
    {
        if (!m_callback)
        {
            m_previous = overlapping;
            return;
        }

        for (Collider* collider : overlapping)
        {
            if (!collider)
                continue;

            const bool existed = std::find(
                m_previous.begin(), m_previous.end(), collider
            ) != m_previous.end();

            m_callback(*collider,
                existed ? TriggerEvent::Stay : TriggerEvent::Enter);
        }

        for (Collider* collider : m_previous)
        {
            if (!collider)
                continue;

            const bool stillOverlapping =

                std::find(
                    overlapping.begin(), overlapping.end(), collider
                ) != overlapping.end();

            if (!stillOverlapping)
                m_callback(*collider, TriggerEvent::Exit);
        }

        m_previous = overlapping;
    }

    void Trigger::Clear()
    {
        m_previous.clear();
    }
}
