#pragma once

#include <SSB/UI/Types.h>
#include <cstdarg>
#include <cstdint>
#include <string>
#include <string_view>

namespace SSB::UI::Immediate {

using Float2 = Vec2;
struct Float4 { float x = 0.0f, y = 0.0f, z = 0.0f, w = 1.0f; constexpr Float4() = default; constexpr Float4(float xValue,float yValue,float zValue,float wValue=1.0f):x(xValue),y(yValue),z(zValue),w(wValue){} };
using TextureId = std::uintptr_t;

enum WindowFlags : std::uint32_t {
    WindowNone = 0,
    WindowNoTitleBar = 1u << 0,
    WindowNoResize = 1u << 1,
    WindowNoMove = 1u << 2,
    WindowNoCollapse = 1u << 3,
    WindowNoScrollbar = 1u << 4,
    WindowNoScrollWithMouse = 1u << 5,
    WindowNoSavedSettings = 1u << 6,
    WindowNoDocking = 1u << 7
};
constexpr WindowFlags operator|(WindowFlags a,WindowFlags b)noexcept{return static_cast<WindowFlags>(static_cast<std::uint32_t>(a)|static_cast<std::uint32_t>(b));}

enum class Condition : std::uint8_t { Always, FirstUseEver };
enum class MouseButton : std::uint8_t { Left=0, Right=1, Middle=2 };
enum class Key : std::uint16_t { A='a',D='d',E='e',Q='q',R='r',S='s',W='w' };

struct IO {
    Float2 MousePos{},MouseDelta{};
    bool MouseDown[5]{};
    float MouseWheel=0.0f,DeltaTime=1.0f/60.0f;
    bool WantTextInput=false;
};
struct Viewport { std::uint32_t ID=1; Float2 Pos{},WorkPos{},Size{},WorkSize{}; };
struct Style { Theme Colors{}; Float2 ItemSpacing{8.0f,6.0f}; Float2 WindowPadding{10.0f,10.0f}; float FontSize=14.0f; };
struct Font { Float2 CalcTextSizeA(float size,float maxWidth,float wrapWidth,const char* text)const noexcept; };
struct Payload { const void* Data=nullptr; std::size_t DataSize=0; };

void SetContext(Context* context) noexcept;
[[nodiscard]] Context* GetContext() noexcept;
void NewFrame(float deltaTime);
void Render();
void StyleColorsDark();
[[nodiscard]] Style& GetStyle() noexcept;
[[nodiscard]] IO& GetIO() noexcept;
[[nodiscard]] Viewport* GetMainViewport() noexcept;
[[nodiscard]] Font* GetFont() noexcept;

void SetNextWindowPos(Float2 position,Condition condition=Condition::Always,Float2 pivot={});
void SetNextWindowSize(Float2 size,Condition condition=Condition::Always);
void SetNextWindowViewport(std::uint32_t viewport);
bool Begin(const char* title,bool* open=nullptr,WindowFlags flags=WindowNone);
void End();
bool BeginChild(const char* title,Float2 size={},bool border=false,WindowFlags flags=WindowNone);
void EndChild();
void DockSpaceOverViewport(Viewport* viewport=nullptr);
void RegisterDockWindow(const char* title, bool* open);
void ActivateWindow(const char* title);
void ClearOverlayInputBlock();
void SetOverlayInputBlock(Rect bounds,const char* ownerTitle);
void ResetLayout();
[[nodiscard]] std::string SerializeLayout();
[[nodiscard]] bool DeserializeLayout(std::string_view data);
[[nodiscard]] std::uint64_t GetWindowOrder(std::string_view title) noexcept;

void Text(const char* format,...);
void TextUnformatted(const char* text);
void TextWrapped(const char* format,...);
void TextDisabled(const char* format,...);
void TextColored(Float4 color,const char* format,...);
void BulletText(const char* format,...);
void Separator();
void Spacing();
void Dummy(Float2 size);
bool Button(const char* label,Float2 size={});
bool SmallButton(const char* label);
bool Selectable(const char* label,bool selected=false);
bool Checkbox(const char* label,bool* value);
bool InputText(const char* label,char* buffer,std::size_t capacity);
bool DragFloat(const char* label,float* value,float speed=0.1f,float minimum=0.0f,float maximum=0.0f,const char* format="%.3f");
bool DragInt(const char* label,int* value,float speed=1.0f,int minimum=0,int maximum=0,const char* format="%d");
bool DragFloat3(const char* label,float values[3],float speed=0.1f,float minimum=0.0f,float maximum=0.0f,const char* format="%.3f");
bool ColorEdit3(const char* label,float color[3]);
bool ColorEdit4(const char* label,float color[4]);
bool Combo(const char* label,int* selected,const char* const items[],int count);
bool BeginCombo(const char* label,const char* preview);
void EndCombo();
void Image(TextureId texture,Float2 size,Float2 uv0={0.0f,0.0f},Float2 uv1={1.0f,1.0f});

bool BeginMainMenuBar();
void EndMainMenuBar();
bool BeginMenu(const char* label);
void EndMenu();
bool MenuItem(const char* label,const char* shortcut=nullptr,bool selected=false,bool enabled=true);
void OpenPopup(const char* id);
bool BeginPopup(const char* id);
void EndPopup();
bool BeginTabBar(const char* id);
void EndTabBar();
bool BeginTabItem(const char* label,bool* open=nullptr);
void EndTabItem();

void BeginDisabled(bool disabled=true);
void EndDisabled();
void PushID(int id);
void PushID(const char* id);
void PopID();
bool BeginDragDropSource();
void SetDragDropPayload(const char* type,const void* data,std::size_t size);
void EndDragDropSource();
bool BeginDragDropTarget();
const Payload* AcceptDragDropPayload(const char* type);
void EndDragDropTarget();

void SameLine(float offsetFromStart=0.0f,float spacing=-1.0f);
void SetNextItemWidth(float width);
void SetCursorPosX(float x);
float GetCursorPosX();
void SetCursorScreenPos(Float2 position);
Float2 GetCursorScreenPos();
void Indent(float amount=0.0f);
void Unindent(float amount=0.0f);
void SetWindowFontScale(float scale);
void SetItemDefaultFocus();
bool IsItemHovered();
bool IsWindowFocused();
bool IsWindowHovered();
bool IsMouseClicked(MouseButton button);
bool IsMouseDown(MouseButton button);
bool IsMouseDragging(MouseButton button,float threshold=-1.0f);
bool IsKeyDown(Key key);
bool IsKeyPressed(Key key);
Float2 GetContentRegionAvail();
Float2 GetItemRectMin();
Float2 GetItemRectMax();
float GetWindowWidth();
float GetScrollY();
float GetScrollMaxY();
void SetScrollHereY(float centerYRatio=1.0f);
DrawList* GetWindowDrawList();
Float2 CalcTextSize(const char* text);

}

#define SSB_ARRAYSIZE(array) (sizeof(array) / sizeof((array)[0]))
#define SSB_COLOR32(r,g,b,a) ((static_cast<std::uint32_t>(a)<<24)|(static_cast<std::uint32_t>(b)<<16)|(static_cast<std::uint32_t>(g)<<8)|static_cast<std::uint32_t>(r))
