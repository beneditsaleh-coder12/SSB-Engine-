#pragma once
#include "Types.h"
#include "Event.h"
#include <memory>
#include <utility>

namespace SSB::UI {
class SWidget {
public:
    virtual ~SWidget() = default;
    SWidget(const SWidget&) = delete;
    SWidget& operator=(const SWidget&) = delete;
    void AddChild(std::shared_ptr<SWidget> child) { if(child)m_Children.push_back(std::move(child)); }
    void ClearChildren() { m_Children.clear(); }
    [[nodiscard]] const std::vector<std::shared_ptr<SWidget>>& Children() const noexcept { return m_Children; }
    [[nodiscard]] Rect GetGeometry() const noexcept { return m_Geometry; }
    void SetVisible(bool value) noexcept { m_Visible=value; }
    void SetEnabled(bool value) noexcept { m_Enabled=value; }
    [[nodiscard]] bool IsVisible() const noexcept { return m_Visible; }
    void Arrange(Rect geometry);
    void Paint(DrawList& drawList,const Theme& theme) const;
    bool DispatchEvent(const Event& event);
    [[nodiscard]] virtual Vec2 DesiredSize() const;
protected:
    SWidget()=default;
    virtual void OnArrange();
    virtual void OnPaint(DrawList&,const Theme&) const;
    virtual bool OnEvent(const Event&);
    [[nodiscard]] bool Contains(Vec2) const noexcept;
    Rect m_Geometry{};
    std::vector<std::shared_ptr<SWidget>> m_Children;
    bool m_Visible=true,m_Enabled=true,m_Hovered=false,m_Pressed=false;
};

class SWidgetTree {
public:
    void SetRoot(std::shared_ptr<SWidget> root) { m_Root=std::move(root); }
    [[nodiscard]] std::shared_ptr<SWidget> GetRoot() const noexcept { return m_Root; }
    void DispatchEvent(const Event& event);
    void Paint(Rect bounds,DrawList& drawList,const Theme& theme) const;
private:
    std::shared_ptr<SWidget> m_Root;
};
}
