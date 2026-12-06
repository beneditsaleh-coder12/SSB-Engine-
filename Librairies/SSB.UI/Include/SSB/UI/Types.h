#pragma once

#include <cstdint>
#include <array>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace SSB::UI {

struct Vec2 {
    union { float X; float x; };
    union { float Y; float y; };
    constexpr Vec2() noexcept:X(0.0f),Y(0.0f){}
    constexpr Vec2(float xValue,float yValue) noexcept:X(xValue),Y(yValue){}
};
struct Rect { float X = 0.0f, Y = 0.0f, W = 0.0f, H = 0.0f; };
struct Color { float R = 1.0f, G = 1.0f, B = 1.0f, A = 1.0f; };

enum class DrawKind : std::uint8_t { Fill, Stroke, Text, Line, Circle, CircleFill, TriangleFill, Image };
struct DrawCommand {
    DrawKind Kind = DrawKind::Fill;
    Rect Bounds{};
    Color Tint{};
    float Thickness = 1.0f;
    std::string Text{};
    Vec2 PointA{}, PointB{}, PointC{};
    std::uintptr_t Texture = 0;
    Vec2 UV0{0.0f, 0.0f}, UV1{1.0f, 1.0f};
    int Segments = 24;
    Rect ClipBounds{};
    bool HasClip = false;
};

class DrawList {
public:
    void Clear() { m_Commands.clear(); }
    void FillRect(Rect bounds, Color tint);
    void StrokeRect(Rect bounds, Color tint, float thickness = 1.0f);
    void Text(Vec2 position, std::string value, Color tint, float pixelHeight = 14.0f);
    void Image(std::uintptr_t texture, Rect bounds, Vec2 uv0, Vec2 uv1, Color tint = {});
    void AddLine(Vec2 from, Vec2 to, Color tint, float thickness = 1.0f);
    void AddLine(Vec2 from, Vec2 to, std::uint32_t tint, float thickness = 1.0f);
    void AddCircle(Vec2 center, float radius, Color tint, int segments = 24, float thickness = 1.0f);
    void AddCircle(Vec2 center, float radius, std::uint32_t tint, int segments = 24, float thickness = 1.0f);
    void AddCircleFilled(Vec2 center, float radius, Color tint, int segments = 24);
    void AddCircleFilled(Vec2 center, float radius, std::uint32_t tint, int segments = 24);
    void AddTriangleFilled(Vec2 a, Vec2 b, Vec2 c, Color tint);
    void AddTriangleFilled(Vec2 a, Vec2 b, Vec2 c, std::uint32_t tint);
    void AddRectFilled(Vec2 minimum, Vec2 maximum, Color tint);
    void AddRectFilled(Vec2 minimum, Vec2 maximum, std::uint32_t tint);
    void AddText(Vec2 position,std::uint32_t tint,const char* text,float pixelHeight=14.0f);
    void PushClipRect(Vec2 minimum, Vec2 maximum, bool intersect = true);
    void PopClipRect();
    [[nodiscard]] const std::vector<DrawCommand>& Commands() const noexcept { return m_Commands; }
private:
    std::vector<DrawCommand> m_Commands;
    std::vector<Rect> m_ClipStack;
};

struct InputFrame {
    Vec2 Pointer{};
    Vec2 PointerDelta{};
    bool PointerPressed = false;
    bool PointerDown = false;
    bool PointerReleased = false;
    bool WindowFocused = true;
    bool RightPointerDown = false;
    bool RightPointerPressed = false;
    bool RightPointerReleased = false;
    float Wheel = 0.0f;
    float DeltaTime = 1.0f / 60.0f;
    std::array<bool, 512> KeysDown{};
    std::array<bool, 512> KeysPressed{};
    bool BackspacePressed = false;
    bool EnterPressed = false;
    std::string TextInput{};
};

class SWidget;
class SWidgetTree;

struct Theme {
    Color Window{0.105f, 0.115f, 0.14f, 1.0f};
    Color Header{0.14f, 0.155f, 0.19f, 1.0f};
    Color Control{0.18f, 0.20f, 0.24f, 1.0f};
    Color Hover{0.24f, 0.37f, 0.53f, 1.0f};
    Color Accent{0.12f, 0.43f, 0.82f, 1.0f};
    Color Border{0.29f, 0.32f, 0.37f, 1.0f};
    Color Text{0.88f, 0.90f, 0.94f, 1.0f};
    Color Muted{0.57f, 0.61f, 0.67f, 1.0f};
};

class Context {
public:
    Context();
    ~Context();
    Context(const Context&) = delete;
    Context& operator=(const Context&) = delete;

    void BeginFrame(float width, float height, InputFrame input);
    void EndFrame();
    void BeginWindow(std::string title, Rect bounds, bool titleBar = true);
    void EndWindow();
    bool BeginPanel(std::string title, Rect bounds, bool* open = nullptr, bool titleBar = true,
        bool inputEnabled = true, bool scrollWithMouse = true, bool showScrollbar = true);
    void SetWidgetsEnabled(bool enabled) noexcept { m_WidgetsEnabled=enabled; }
    void BeginChild(std::string title, float height, bool border = false);
    void EndChild();
    void Text(std::string value, bool muted = false);
    void TextColored(Color color, std::string value, float height = 14.0f);
    bool Button(std::string label, float height = 38.0f);
    bool SmallButton(std::string label);
    bool Selectable(std::string label, bool selected = false);
    bool Checkbox(std::string label, bool& value);
    bool DragFloat(std::string label, float& value, float speed = 0.1f,
        float minimum = 0.0f, float maximum = 0.0f);
    bool DragInt(std::string label, int& value, float speed = 1.0f,
        int minimum = 0, int maximum = 0);
    bool DragFloat3(std::string label, float values[3], float speed = 0.1f,
        float minimum = 0.0f, float maximum = 0.0f);
    bool ColorEdit(std::string label, float* rgba, int components);
    bool Combo(std::string label, int& selected, const char* const items[], int count);
    bool InputText(std::string label, std::string& value, std::string placeholder = {});
    bool InputText(std::string label, char* value, std::size_t capacity);
    void Image(std::uintptr_t texture, Vec2 size, Vec2 uv0 = {0.0f, 0.0f}, Vec2 uv1 = {1.0f, 1.0f});
    void Separator();
    void BulletText(std::string value);
    void Spacing(float height = 10.0f);
    void Dummy(Vec2 size);
    void SameLine(float spacing = 8.0f);
    void SameLine(float offsetFromStart, float spacing);
    void Indent(float amount = 16.0f);
    void Unindent(float amount = 16.0f);
    void SetNextItemWidth(float width);
    void SetCursorPosX(float x);
    [[nodiscard]] float GetCursorPosX() const noexcept;
    [[nodiscard]] Vec2 GetCursorScreenPos() const noexcept { return {m_CursorX,m_CursorY}; }
    void SetCursorScreenPos(Vec2 position);
    [[nodiscard]] Vec2 GetItemRectMin() const noexcept { return {m_LastItem.X, m_LastItem.Y}; }
    [[nodiscard]] Vec2 GetItemRectMax() const noexcept { return {m_LastItem.X + m_LastItem.W, m_LastItem.Y + m_LastItem.H}; }
    [[nodiscard]] Vec2 GetContentRegionAvail() const noexcept;
    [[nodiscard]] float GetWindowWidth() const noexcept { return m_WindowBounds.W; }
    [[nodiscard]] const InputFrame& GetInput() const noexcept { return m_Input; }
    [[nodiscard]] float GetScrollY() const noexcept { return m_CurrentScrollY; }
    [[nodiscard]] float GetScrollMaxY() const noexcept { return m_CurrentScrollMaxY; }
    void SetScrollHereY(float ratio = 1.0f) noexcept;
    [[nodiscard]] bool IsLastItemHovered() const noexcept { return m_LastItemHovered; }
    [[nodiscard]] bool IsWindowHovered() const noexcept { return m_WindowHovered; }
    [[nodiscard]] bool IsWindowFocused() const noexcept { return m_WindowFocused; }
    [[nodiscard]] bool IsTextInputFocused() const noexcept { return !m_FocusedInput.empty() || !m_ActiveNumericId.empty(); }
    void SetWidgetRoot(std::shared_ptr<SWidget> root);
    [[nodiscard]] std::shared_ptr<SWidget> GetWidgetRoot() const noexcept;
    [[nodiscard]] const DrawList& GetDrawList() const noexcept { return m_DrawList; }
    [[nodiscard]] DrawList& GetDrawList() noexcept { return m_DrawList; }
    [[nodiscard]] float GetWidth() const noexcept { return m_Width; }
    [[nodiscard]] float GetHeight() const noexcept { return m_Height; }
    [[nodiscard]] Theme& GetTheme() noexcept { return m_Theme; }

private:
    [[nodiscard]] bool Hit(Rect rect) const noexcept;
    [[nodiscard]] Rect NextRow(float height);
    bool HandleNumericField(const std::string& id,float& value,float speed,float minimum,float maximum,Rect bounds);

    DrawList m_DrawList;
    InputFrame m_Input{};
    Theme m_Theme{};
    float m_Width = 1.0f, m_Height = 1.0f;
    float m_CursorX = 0.0f, m_CursorY = 0.0f, m_ContentWidth = 1.0f, m_BaseContentWidth=1.0f;
    float m_Indent = 0.0f, m_NextItemWidth = 0.0f;
    Rect m_LastItem{};
    Rect m_LastRow{};
    struct LayoutState { float CursorX, CursorY, ContentWidth, BaseContentWidth, Indent; Rect Bounds, LastItem, LastRow; float ContentLeft, ContentTop, ContentBottom; };
    std::vector<LayoutState> m_LayoutStack;
    Rect m_WindowBounds{};
    struct ScrollState { float Offset = 0.0f, Maximum = 0.0f, DragStartY = 0.0f, DragStartOffset = 0.0f; bool Dragging=false; };
    std::unordered_map<std::string, ScrollState> m_ScrollStates;
    float m_CurrentScrollY = 0.0f, m_CurrentScrollMaxY = 0.0f;
    float m_ScrollRequestOffset = 0.0f, m_ScrollRequestRatio = 1.0f;
    float m_ContentTop = 0.0f, m_ContentBottom = 0.0f, m_ContentLeft = 0.0f;
    bool m_ScrollWithMouse = true, m_ShowScrollbar = true;
    bool m_ScrollRequestPending = false;
    std::size_t m_WindowClipDepth = 0, m_ChildClipDepth = 0;
    bool m_LastItemHovered=false,m_WindowHovered=false,m_WindowFocused=true,m_WindowInputEnabled=true,m_WidgetsEnabled=true;
    std::string m_ActiveDragId;
    std::string m_FocusedInput;
    std::string m_ActiveNumericId,m_NumericBuffer,m_OpenComboId,m_OpenColorPickerId;
    Vec2 m_NumericPressPosition{};
    float m_NumericStartValue=0.0f;
    std::string m_CurrentWindow;
    bool m_WindowOpen = false;
    std::shared_ptr<SWidgetTree> m_WidgetTree;
};

}
