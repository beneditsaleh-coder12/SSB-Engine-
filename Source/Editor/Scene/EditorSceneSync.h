#pragma once

#include "EditorScene.h"

#include "../../Runtime/Scene/Include/SSB/Scene/Scene.h"

#include <unordered_map>

namespace SSB::Editor
{
    using RuntimeEntityMap = std::unordered_map<EntityID, SSB::EntityID>;

    bool SynchronizeEditorScene(
        const EditorScene& editorScene,
        SSB::Scene& runtimeScene,
        RuntimeEntityMap& entityMap
    );
}
