#include "SSB/Scene/SceneEntity.h"

namespace SSB
{
    SceneEntity::SceneEntity(EntityID id, std::string name)
        : ID{ id },
        Name{ std::move(name) }
    {
    }
}
