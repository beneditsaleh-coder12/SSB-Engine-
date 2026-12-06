#pragma once

#include <SSB/Physics/PhysicsAPI.h>
#include <SSB/Physics/Collision/Collider.h>

#include <functional>
#include <vector>


namespace SSB::Physics
{
    enum class TriggerEvent
    {
        Enter,
        Stay,
        Exit
    };

    class SSB_PHYSICS_API Trigger
    {
    public:
        using Callback = std::function<void(Collider&, TriggerEvent)>;

        void SetCallback(Callback callback);
        void Update(const std::vector<Collider*>& overlapping);
        void Clear();


    private:
        std::vector<Collider*> m_previous{};
        Callback m_callback{};
    };
}


