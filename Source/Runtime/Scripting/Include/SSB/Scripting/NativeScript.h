#pragma once

namespace SSB { class SceneEntity; }
class Engine;

namespace SSB::Scripting
{
    class NativeScript
    {
    public:
        virtual ~NativeScript() = default;
        virtual void OnCreate(Engine&, SceneEntity&) {}
        virtual void OnUpdate(Engine&, SceneEntity&, float) {}
        virtual void OnDestroy(Engine&, SceneEntity&) {}
    };
}
