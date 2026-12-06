#include <SSB/UI/Types.h>
#include <SSB/UI/Widgets.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>

namespace SSB::UI {

namespace {
Rect Intersect(Rect a,Rect b) {
    const float x=std::max(a.X,b.X),y=std::max(a.Y,b.Y);
    const float right=std::min(a.X+a.W,b.X+b.W),bottom=std::min(a.Y+a.H,b.Y+b.H);
    return {x,y,std::max(0.0f,right-x),std::max(0.0f,bottom-y)};
}
bool Contains(Rect rect,Vec2 point){return point.X>=rect.X&&point.Y>=rect.Y&&point.X<=rect.X+rect.W&&point.Y<=rect.Y+rect.H;}
Color Unpack(std::uint32_t value){return {static_cast<float>(value&0xff)/255.0f,static_cast<float>((value>>8)&0xff)/255.0f,static_cast<float>((value>>16)&0xff)/255.0f,static_cast<float>((value>>24)&0xff)/255.0f};}
void ApplyClip(DrawCommand& command,const std::vector<Rect>& clips){if(!clips.empty()){command.ClipBounds=clips.back();command.HasClip=true;}}
float EstimateTextWidth(const std::string& text,float size){
    float width=0.0f,line=0.0f;
    for(unsigned char c:text){if((c&0xC0)==0x80)continue;if(c=='\n'){width=std::max(width,line);line=0.0f;}else line+=size*(c==' '?0.34f:0.58f);}
    return std::max(width,line);
}
std::string DisplayLabel(const std::string& label){const std::size_t hidden=label.find("##");return hidden==std::string::npos?label:label.substr(0,hidden);}
std::string WrapText(const std::string& value,float maxWidth,float size){
    if(maxWidth<=1.0f)return value;
    std::vector<std::string> lines;std::string line,word;bool pendingSpace=false;
    const auto emitWord=[&](){
        if(word.empty())return;
        const std::string separator=line.empty()?std::string{}:(pendingSpace?" ":"");
        if(!line.empty()&&EstimateTextWidth(line+separator+word,size)>maxWidth){lines.push_back(std::move(line));line.clear();}
        else line+=separator;
        pendingSpace=false;
        while(EstimateTextWidth(word,size)>maxWidth){
            std::size_t split=0;float measured=0.0f;
            for(std::size_t i=0;i<word.size();){
                const unsigned char c=static_cast<unsigned char>(word[i]);const std::size_t bytes=c<0x80?1:(c<0xE0?2:(c<0xF0?3:4));
                const std::size_t end=std::min(word.size(),i+bytes);const std::string candidate=word.substr(0,end);
                const float candidateWidth=EstimateTextWidth(candidate,size);
                if(candidateWidth>maxWidth&&split>0)break;
                split=end;measured=candidateWidth;i=end;if(candidateWidth>maxWidth)break;
            }
            (void)measured;if(split==0)break;
            lines.push_back(word.substr(0,split));word.erase(0,split);
        }
        line+=word;word.clear();
    };
    for(char c:value){
        if(c=='\n'){emitWord();lines.push_back(std::move(line));line.clear();pendingSpace=false;}
        else if(c==' '||c=='\t'){emitWord();pendingSpace=!line.empty();}
        else word.push_back(c);
    }
    emitWord();lines.push_back(std::move(line));
    std::string wrapped;
    for(std::size_t i=0;i<lines.size();++i){if(i)wrapped.push_back('\n');wrapped+=lines[i];}
    return wrapped;
}
struct HSV { float H=0.0f,S=0.0f,V=0.0f; };
HSV ToHSV(float r,float g,float b){
    const float maximum=std::max({r,g,b}),minimum=std::min({r,g,b}),delta=maximum-minimum;HSV hsv;hsv.V=maximum;
    hsv.S=maximum>0.0f?delta/maximum:0.0f;
    if(delta<=0.00001f)return hsv;
    if(maximum==r)hsv.H=std::fmod((g-b)/delta,6.0f);
    else if(maximum==g)hsv.H=(b-r)/delta+2.0f;
    else hsv.H=(r-g)/delta+4.0f;
    hsv.H=std::fmod(hsv.H/6.0f+1.0f,1.0f);return hsv;
}
Color FromHSV(float hue,float saturation,float value,float alpha=1.0f){
    const float h=std::fmod(hue+1.0f,1.0f)*6.0f;const int sector=static_cast<int>(std::floor(h));const float f=h-sector;
    const float p=value*(1.0f-saturation),q=value*(1.0f-saturation*f),t=value*(1.0f-saturation*(1.0f-f));
    switch(sector%6){case 0:return {value,t,p,alpha};case 1:return {q,value,p,alpha};case 2:return {p,value,t,alpha};case 3:return {p,q,value,alpha};case 4:return {t,p,value,alpha};default:return {value,p,q,alpha};}
}
std::size_t CountLines(const std::string& value){return 1u+static_cast<std::size_t>(std::count(value.begin(),value.end(),'\n'));}
}

Context::Context() : m_WidgetTree(std::make_shared<SWidgetTree>()) {}
Context::~Context() = default;

void DrawList::FillRect(Rect bounds, Color tint) {
    if(!m_ClipStack.empty())bounds=Intersect(bounds,m_ClipStack.back());
    if(bounds.W<=0||bounds.H<=0)return;
    DrawCommand command{DrawKind::Fill, bounds, tint, 1.0f, {}};ApplyClip(command,m_ClipStack);m_Commands.push_back(std::move(command));
}

void DrawList::StrokeRect(Rect bounds, Color tint, float thickness) {
    DrawCommand command{DrawKind::Stroke, bounds, tint, std::max(1.0f, thickness), {}};ApplyClip(command,m_ClipStack);m_Commands.push_back(std::move(command));
}

void DrawList::Text(Vec2 position, std::string value, Color tint, float pixelHeight) {
    DrawCommand command{DrawKind::Text, {position.X, position.Y, EstimateTextWidth(value,pixelHeight), pixelHeight*1.5f}, tint,
        std::max(8.0f, pixelHeight), std::move(value)};ApplyClip(command,m_ClipStack);m_Commands.push_back(std::move(command));
}

void DrawList::Image(std::uintptr_t texture,Rect bounds,Vec2 uv0,Vec2 uv1,Color tint){
    if(!texture||bounds.W<=0||bounds.H<=0)return;
    DrawCommand command{DrawKind::Image,bounds,tint,1.0f,{}};command.Texture=texture;command.UV0=uv0;command.UV1=uv1;ApplyClip(command,m_ClipStack);m_Commands.push_back(std::move(command));
}
void DrawList::AddLine(Vec2 a,Vec2 b,Color tint,float thickness){DrawCommand c{DrawKind::Line,{},tint,std::max(1.0f,thickness),{}};c.PointA=a;c.PointB=b;ApplyClip(c,m_ClipStack);m_Commands.push_back(std::move(c));}
void DrawList::AddLine(Vec2 a,Vec2 b,std::uint32_t tint,float thickness){AddLine(a,b,Unpack(tint),thickness);}
void DrawList::AddCircle(Vec2 center,float radius,Color tint,int segments,float thickness){DrawCommand c{DrawKind::Circle,{center.X-radius,center.Y-radius,radius*2,radius*2},tint,std::max(1.0f,thickness),{}};c.PointA=center;c.Segments=std::max(8,segments);ApplyClip(c,m_ClipStack);m_Commands.push_back(std::move(c));}
void DrawList::AddCircle(Vec2 center,float radius,std::uint32_t tint,int segments,float thickness){AddCircle(center,radius,Unpack(tint),segments,thickness);}
void DrawList::AddCircleFilled(Vec2 center,float radius,Color tint,int segments){DrawCommand c{DrawKind::CircleFill,{center.X-radius,center.Y-radius,radius*2,radius*2},tint,1.0f,{}};c.PointA=center;c.Segments=std::max(8,segments);ApplyClip(c,m_ClipStack);m_Commands.push_back(std::move(c));}
void DrawList::AddCircleFilled(Vec2 center,float radius,std::uint32_t tint,int segments){AddCircleFilled(center,radius,Unpack(tint),segments);}
void DrawList::AddTriangleFilled(Vec2 a,Vec2 b,Vec2 c,Color tint){DrawCommand command{DrawKind::TriangleFill,{},tint,1.0f,{}};command.PointA=a;command.PointB=b;command.PointC=c;ApplyClip(command,m_ClipStack);m_Commands.push_back(std::move(command));}
void DrawList::AddTriangleFilled(Vec2 a,Vec2 b,Vec2 c,std::uint32_t tint){AddTriangleFilled(a,b,c,Unpack(tint));}
void DrawList::AddRectFilled(Vec2 minimum,Vec2 maximum,Color tint){FillRect({minimum.X,minimum.Y,maximum.X-minimum.X,maximum.Y-minimum.Y},tint);}
void DrawList::AddRectFilled(Vec2 minimum,Vec2 maximum,std::uint32_t tint){AddRectFilled(minimum,maximum,Unpack(tint));}
void DrawList::AddText(Vec2 position,std::uint32_t tint,const char* text,float pixelHeight){if(text)Text(position,text,Unpack(tint),pixelHeight);}
void DrawList::PushClipRect(Vec2 minimum,Vec2 maximum,bool intersect){Rect r{minimum.X,minimum.Y,maximum.X-minimum.X,maximum.Y-minimum.Y};if(intersect&&!m_ClipStack.empty())r=Intersect(r,m_ClipStack.back());m_ClipStack.push_back(r);}
void DrawList::PopClipRect(){if(!m_ClipStack.empty())m_ClipStack.pop_back();}

void Context::BeginFrame(float width, float height, InputFrame input) {
    m_Width = std::max(width, 1.0f);
    m_Height = std::max(height, 1.0f);
    m_Input = std::move(input);
    m_DrawList.Clear();
    m_WindowOpen = false;
    m_WidgetsEnabled=true;
    if (!m_WidgetTree) return;
    m_WidgetTree->DispatchEvent({EventType::PointerMove, m_Input.Pointer, {}});
    if (m_Input.PointerPressed)
        m_WidgetTree->DispatchEvent({EventType::PointerDown, m_Input.Pointer, {}});
    if (m_Input.PointerReleased)
        m_WidgetTree->DispatchEvent({EventType::PointerUp, m_Input.Pointer, {}});
    if (!m_Input.TextInput.empty())
        m_WidgetTree->DispatchEvent({EventType::TextInput, m_Input.Pointer, m_Input.TextInput});
    if (m_Input.BackspacePressed)
        m_WidgetTree->DispatchEvent({EventType::Backspace, m_Input.Pointer, {}});
    if (m_Input.EnterPressed)
        m_WidgetTree->DispatchEvent({EventType::Enter, m_Input.Pointer, {}});
}

void Context::EndFrame() {
    if (m_WidgetTree)
        m_WidgetTree->Paint({0.0f, 0.0f, m_Width, m_Height}, m_DrawList, m_Theme);
}

void Context::SetWidgetRoot(std::shared_ptr<SWidget> root) {
    if (!m_WidgetTree) m_WidgetTree = std::make_shared<SWidgetTree>();
    m_WidgetTree->SetRoot(std::move(root));
}

std::shared_ptr<SWidget> Context::GetWidgetRoot() const noexcept {
    return m_WidgetTree ? m_WidgetTree->GetRoot() : nullptr;
}

void Context::BeginWindow(std::string title, Rect bounds, bool titleBar) {
    if (m_WindowOpen) EndWindow();
    m_CurrentWindow = std::move(title);
    m_WindowBounds=bounds;
    m_WindowHovered=Hit(bounds);
    m_WindowFocused=m_Input.WindowFocused&&m_WindowHovered;
    m_WindowOpen = true;
    m_ChildClipDepth=0;
    m_DrawList.FillRect(bounds, m_Theme.Window);
    m_DrawList.StrokeRect(bounds, m_Theme.Border, 1.0f);
    const float horizontalPadding=titleBar?24.0f:8.0f;
    if(titleBar){m_DrawList.FillRect({bounds.X, bounds.Y, bounds.W, 44.0f}, m_Theme.Header);m_DrawList.FillRect({bounds.X, bounds.Y + 42.0f, bounds.W, 2.0f}, m_Theme.Accent);m_DrawList.Text({bounds.X + 22.0f, bounds.Y + 15.0f}, m_CurrentWindow, m_Theme.Text, 17.0f);}
    m_ContentTop=bounds.Y+(titleBar?62.0f:4.0f);
    m_ContentBottom=std::max(m_ContentTop,bounds.Y+bounds.H-(titleBar?8.0f:3.0f));
    auto& scroll=m_ScrollStates[m_CurrentWindow];
    m_CurrentScrollMaxY=scroll.Maximum;
    if(m_ScrollWithMouse&&m_WindowInputEnabled&&m_Input.Wheel!=0.0f&&
       Hit({bounds.X,m_ContentTop,bounds.W,m_ContentBottom-m_ContentTop}))
        scroll.Offset=std::clamp(scroll.Offset-m_Input.Wheel*48.0f,0.0f,scroll.Maximum);
    if(m_ShowScrollbar&&scroll.Maximum>0.5f){
        const Rect track{bounds.X+bounds.W-7.0f,m_ContentTop,7.0f,std::max(0.0f,m_ContentBottom-m_ContentTop)};
        const float thumbHeight=std::clamp(track.H*track.H/(track.H+scroll.Maximum),22.0f,track.H);
        const float travel=std::max(0.0f,track.H-thumbHeight);
        const float thumbY=track.Y+(travel*scroll.Offset/scroll.Maximum);
        const Rect thumb{track.X,thumbY,track.W,thumbHeight};
        if(m_Input.PointerReleased||!m_Input.PointerDown)scroll.Dragging=false;
        if(scroll.Dragging&&m_Input.PointerDown&&travel>0.0f)
            scroll.Offset=std::clamp(scroll.DragStartOffset+(m_Input.Pointer.Y-scroll.DragStartY)*scroll.Maximum/travel,0.0f,scroll.Maximum);
        else if(m_Input.PointerPressed&&Hit(track)){
            if(Hit(thumb)){scroll.Dragging=true;scroll.DragStartY=m_Input.Pointer.Y;scroll.DragStartOffset=scroll.Offset;}
            else scroll.Offset=std::clamp(scroll.Offset+(m_Input.Pointer.Y<thumbY?-track.H:track.H),0.0f,scroll.Maximum);
        }
    }
    m_CurrentScrollY=scroll.Offset;
    m_ContentLeft=bounds.X+horizontalPadding;
    m_CursorX = m_ContentLeft;
    m_CursorY = m_ContentTop-m_CurrentScrollY;
    m_ContentWidth = std::max(bounds.W - horizontalPadding*2.0f-(m_ShowScrollbar?10.0f:0.0f),1.0f);
    m_BaseContentWidth=m_ContentWidth;
    m_Indent=0.0f;m_LastItem={};m_LastRow={};m_NextItemWidth=0.0f;
    m_DrawList.PushClipRect({bounds.X+5.0f,m_ContentTop},{bounds.X+bounds.W-5.0f-(m_ShowScrollbar?9.0f:0.0f),m_ContentBottom});
    ++m_WindowClipDepth;
}

void Context::EndWindow() {
    if(!m_WindowOpen)return;
    while(m_ChildClipDepth>0){m_DrawList.PopClipRect();--m_ChildClipDepth;}
    const float viewportHeight=std::max(0.0f,m_ContentBottom-m_ContentTop);
    auto& scroll=m_ScrollStates[m_CurrentWindow];
    scroll.Maximum=std::max(0.0f,m_CursorY+m_CurrentScrollY+5.0f-m_ContentBottom);
    if(m_ScrollRequestPending){
        const float viewportHeight=std::max(0.0f,m_ContentBottom-m_ContentTop);
        const float desired=std::max(0.0f,m_ScrollRequestOffset+m_CurrentScrollY-(m_ContentTop+viewportHeight*m_ScrollRequestRatio));
        scroll.Offset=std::clamp(desired,0.0f,scroll.Maximum);m_ScrollRequestPending=false;
    }else scroll.Offset=std::clamp(m_CurrentScrollY,0.0f,scroll.Maximum);
    m_CurrentScrollY=scroll.Offset;m_CurrentScrollMaxY=scroll.Maximum;
    if(m_WindowClipDepth>0){m_DrawList.PopClipRect();--m_WindowClipDepth;}
    if(m_ShowScrollbar&&scroll.Maximum>0.5f&&viewportHeight>0.0f){
        const Rect track{m_WindowBounds.X+m_WindowBounds.W-7.0f,m_ContentTop,4.0f,viewportHeight};
        const float thumbHeight=std::clamp(track.H*track.H/(track.H+scroll.Maximum),22.0f,track.H);
        const float travel=std::max(0.0f,track.H-thumbHeight);
        const float thumbY=track.Y+(scroll.Maximum>0.0f?travel*scroll.Offset/scroll.Maximum:0.0f);
        m_DrawList.FillRect(track,Color{0.06f,0.07f,0.085f,0.85f});
        m_DrawList.FillRect({track.X,thumbY,track.W,thumbHeight},Color{0.34f,0.39f,0.48f,1.0f});
    }
    m_WindowOpen = false;
}

bool Context::BeginPanel(std::string title,Rect bounds,bool* open,bool titleBar,bool inputEnabled,bool scrollWithMouse,bool showScrollbar){
    if(open&&!*open)return false;
    m_WindowInputEnabled=inputEnabled;m_WidgetsEnabled=true;
    m_ScrollWithMouse=scrollWithMouse;m_ShowScrollbar=showScrollbar;
    BeginWindow(std::move(title),bounds,titleBar);
    if(!titleBar)return true;
    const Rect close{bounds.X+bounds.W-34,bounds.Y+8,24,24};
    const bool hovered=Hit(close);m_LastItem=close;m_LastItemHovered=hovered;
    m_DrawList.Text({close.X+7,close.Y+5},"x",hovered?m_Theme.Text:m_Theme.Muted,13);
    if(open&&hovered&&m_Input.PointerPressed){*open=false;EndWindow();return false;}
    m_LastItem={};m_LastRow={};
    return true;
}

void Context::BeginChild(std::string title,float height,bool border){
    if(!m_WindowOpen)return;
    Rect bounds=NextRow(std::max(1.0f,height));
    m_LayoutStack.push_back({m_CursorX,m_CursorY,m_ContentWidth,m_BaseContentWidth,m_Indent,m_WindowBounds,m_LastItem,m_LastRow,m_ContentLeft,m_ContentTop,m_ContentBottom});
    if(border)m_DrawList.StrokeRect(bounds,m_Theme.Border,1.0f);
    m_DrawList.PushClipRect({bounds.X+1.0f,bounds.Y+1.0f},{bounds.X+bounds.W-1.0f,bounds.Y+bounds.H-1.0f});
    ++m_ChildClipDepth;
    m_WindowBounds=bounds;m_ContentLeft=bounds.X+8;m_ContentTop=bounds.Y+8;m_ContentBottom=bounds.Y+bounds.H-8;m_CursorX=m_ContentLeft;m_CursorY=m_ContentTop;m_ContentWidth=std::max(1.0f,bounds.W-16);m_BaseContentWidth=m_ContentWidth;m_Indent=0;
    if(!title.empty())Text(title);
}

void Context::EndChild(){
    if(m_LayoutStack.empty())return;
    const float childBottom=m_WindowBounds.Y+m_WindowBounds.H;
    const LayoutState state=m_LayoutStack.back();m_LayoutStack.pop_back();
    if(m_ChildClipDepth>0){m_DrawList.PopClipRect();--m_ChildClipDepth;}
    m_CursorX=state.CursorX;m_CursorY=std::max(state.CursorY,childBottom+9.0f);m_ContentWidth=state.ContentWidth;m_BaseContentWidth=state.BaseContentWidth;m_Indent=state.Indent;m_WindowBounds=state.Bounds;m_LastItem=state.LastItem;m_LastRow=state.LastRow;m_ContentLeft=state.ContentLeft;m_ContentTop=state.ContentTop;m_ContentBottom=state.ContentBottom;
}

void Context::Text(std::string value, bool muted) {
    if (!m_WindowOpen) return;
    value=WrapText(value,m_ContentWidth,14.0f);
    const std::size_t lines=CountLines(value);
    const float size=m_NextItemWidth>0?m_NextItemWidth:std::min(EstimateTextWidth(value,14.0f),m_ContentWidth);m_NextItemWidth=0;
    m_LastItem={m_CursorX,m_CursorY,std::min(size,m_ContentWidth),std::max(22.0f,static_cast<float>(lines)*20.0f)};m_LastItemHovered=Hit(m_LastItem);
    m_DrawList.Text({m_CursorX, m_CursorY+2}, std::move(value), muted ? m_Theme.Muted : m_Theme.Text, 14.0f);
    m_LastRow=m_LastItem;m_CursorY += std::max(25.0f,static_cast<float>(lines)*20.0f+3.0f);
}

void Context::TextColored(Color color,std::string value,float height){if(!m_WindowOpen)return;value=WrapText(value,m_ContentWidth,height);const std::size_t lines=CountLines(value);const float width=m_NextItemWidth>0?m_NextItemWidth:std::min(EstimateTextWidth(value,height),m_ContentWidth);m_NextItemWidth=0;m_LastItem={m_CursorX,m_CursorY,std::min(width,m_ContentWidth),std::max(height+5,static_cast<float>(lines)*height*1.3f)};m_LastItemHovered=Hit(m_LastItem);m_DrawList.Text({m_CursorX,m_CursorY+2},std::move(value),color,height);m_LastRow=m_LastItem;m_CursorY+=std::max(height+8,static_cast<float>(lines)*height*1.3f+4.0f);}

bool Context::Hit(Rect rect) const noexcept {
    if(!m_WindowInputEnabled||!m_WidgetsEnabled)return false;
    return m_Input.Pointer.X >= rect.X && m_Input.Pointer.Y >= rect.Y &&
        m_Input.Pointer.X <= rect.X + rect.W && m_Input.Pointer.Y <= rect.Y + rect.H;
}

Rect Context::NextRow(float height) {
    const float width=m_NextItemWidth>0?std::min(m_NextItemWidth,std::max(m_ContentWidth,1.0f)):m_ContentWidth;
    m_NextItemWidth=0;
    Rect rect{m_CursorX+m_Indent, m_CursorY, std::max(width-m_Indent,1.0f), height};
    m_LastItem=rect;m_LastItemHovered=Hit(rect);m_LastRow=rect;
    m_CursorX=m_ContentLeft;
    m_ContentWidth=m_BaseContentWidth;
    m_CursorY += height + 9.0f;
    return rect;
}

bool Context::Button(std::string label, float height) {
    if (!m_WindowOpen) return false;
    const std::string shown=DisplayLabel(label);
    if(m_NextItemWidth<=0.0f)m_NextItemWidth=std::min(m_ContentWidth,std::max(64.0f,EstimateTextWidth(shown,14.0f)+26.0f));
    const Rect r = NextRow(height);
    const bool hovered = Hit(r);
    m_LastItemHovered=hovered;
    const Color buttonFill=!m_WidgetsEnabled?Color{0.115f,0.125f,0.145f,1.0f}:(hovered?m_Theme.Hover:m_Theme.Control);
    m_DrawList.FillRect(r, buttonFill);
    m_DrawList.StrokeRect(r, m_WidgetsEnabled&&hovered ? m_Theme.Accent : m_Theme.Border, 1.0f);
    m_DrawList.Text({r.X + 12.0f, r.Y + std::max((r.H - 15.0f) * 0.5f, 2.0f)},
        shown, m_WidgetsEnabled?m_Theme.Text:m_Theme.Muted, 14.0f);
    return hovered && m_Input.PointerPressed;
}

bool Context::InputText(std::string label, std::string& value, std::string placeholder) {
    if (!m_WindowOpen) return false;
    const std::string shownLabel=DisplayLabel(label);
    if(!shownLabel.empty()){m_DrawList.Text({m_CursorX, m_CursorY}, shownLabel, m_Theme.Muted, 12.0f);m_CursorY += 19.0f;}
    const Rect r = NextRow(36.0f);
    const bool hovered = Hit(r);
    if (hovered && m_Input.PointerPressed) { m_FocusedInput = m_CurrentWindow + ":" + label; m_ActiveNumericId.clear(); }
    const bool focused = m_FocusedInput == m_CurrentWindow + ":" + label;
    m_DrawList.FillRect(r, m_Theme.Control);
    m_DrawList.StrokeRect(r, focused&&m_WidgetsEnabled ? m_Theme.Accent : m_Theme.Border, focused&&m_WidgetsEnabled ? 2.0f : 1.0f);
    if (focused&&m_WidgetsEnabled) {
        const std::size_t maxLength = 255;
        if (m_Input.BackspacePressed && !value.empty()) value.pop_back();
        if (value.size() < maxLength) value += m_Input.TextInput;
    }
    const std::string shown = value.empty() ? placeholder : value;
    m_DrawList.Text({r.X + 10.0f, r.Y + 10.0f}, shown, value.empty()||!m_WidgetsEnabled ? m_Theme.Muted : m_Theme.Text, 13.0f);
    return focused && m_WidgetsEnabled && m_Input.EnterPressed;
}

bool Context::InputText(std::string label,char* value,std::size_t capacity){
    if(!value||capacity==0)return false;std::string text(value);const bool changed=InputText(std::move(label),text,{});const std::size_t size=std::min(capacity-1,text.size());std::memcpy(value,text.data(),size);value[size]='\0';return changed;
}

bool Context::SmallButton(std::string label){return Button(std::move(label),28.0f);}

bool Context::Selectable(std::string label,bool selected){
    if(!m_WindowOpen)return false;const std::string shown=DisplayLabel(label);Rect r=NextRow(27.0f);const bool hovered=Hit(r);m_LastItemHovered=hovered;m_DrawList.FillRect(r,selected?m_Theme.Accent:(hovered&&m_WidgetsEnabled?m_Theme.Hover:Color{0,0,0,0}));m_DrawList.Text({r.X+8,r.Y+6},shown,m_WidgetsEnabled?m_Theme.Text:m_Theme.Muted,13);const float naturalWidth=std::min(r.W,EstimateTextWidth(shown,13.0f)+16.0f);m_LastItem={r.X,r.Y,naturalWidth,r.H};m_LastRow=m_LastItem;return hovered&&m_Input.PointerPressed;
}

bool Context::Checkbox(std::string label,bool& value){
    if(!m_WindowOpen)return false;const std::string shown=DisplayLabel(label);Rect row=NextRow(27.0f);const float itemWidth=std::min(row.W,25.0f+EstimateTextWidth(shown,13.0f));const Rect r{row.X,row.Y,itemWidth,row.H};const bool hovered=Hit(r);m_LastItem=r;m_LastRow=r;m_LastItemHovered=hovered;Rect box{r.X,r.Y+4,18,18};m_DrawList.FillRect(box,m_WidgetsEnabled?m_Theme.Control:Color{0.10f,0.11f,0.13f,1.0f});m_DrawList.StrokeRect(box,m_WidgetsEnabled&&hovered?m_Theme.Accent:m_Theme.Border,1);if(value)m_DrawList.FillRect({box.X+4,box.Y+4,10,10},m_WidgetsEnabled?m_Theme.Accent:m_Theme.Muted);m_DrawList.Text({r.X+27,r.Y+6},shown,m_WidgetsEnabled?m_Theme.Text:m_Theme.Muted,13);if(hovered&&m_Input.PointerPressed){value=!value;return true;}return false;
}

bool Context::HandleNumericField(const std::string& id,float& value,float speed,float minimum,float maximum,Rect bounds){
    const bool hovered=Hit(bounds);bool changed=false;
    if(hovered&&m_Input.PointerPressed){m_ActiveNumericId=id;m_FocusedInput.clear();m_NumericPressPosition=m_Input.Pointer;m_NumericStartValue=value;m_ActiveDragId.clear();m_NumericBuffer.clear();}
    if(m_ActiveNumericId==id){
        if(m_Input.PointerDown&&std::abs(m_Input.Pointer.X-m_NumericPressPosition.X)>4.0f){m_ActiveDragId=id;m_ActiveNumericId.clear();}
        else if(m_WidgetsEnabled){
            if(m_Input.BackspacePressed&&!m_NumericBuffer.empty())m_NumericBuffer.pop_back();
            for(char c:m_Input.TextInput)if((c>='0'&&c<='9')||c=='-'||c=='+'||c=='.'||c=='e'||c=='E')m_NumericBuffer.push_back(c);
            if(m_Input.KeysPressed[27]){value=m_NumericStartValue;m_ActiveNumericId.clear();m_NumericBuffer.clear();}
            else{
                char* end=nullptr;const float parsed=std::strtof(m_NumericBuffer.c_str(),&end);
                if(end&&end!=m_NumericBuffer.c_str()&&*end=='\0'&&std::isfinite(parsed)){
                    const float next=maximum>minimum?std::clamp(parsed,minimum,maximum):parsed;
                    changed|=next!=value;value=next;
                }
                if(m_Input.EnterPressed){m_ActiveNumericId.clear();m_NumericBuffer.clear();}
            }
        }
    }
    if(m_Input.PointerReleased&&m_ActiveDragId==id)m_ActiveDragId.clear();
    if(m_WidgetsEnabled&&m_Input.PointerDown&&m_ActiveDragId==id){const float before=value;value+=m_Input.PointerDelta.X*speed;if(maximum>minimum)value=std::clamp(value,minimum,maximum);changed|=value!=before;}
    return changed;
}

bool Context::DragFloat(std::string label,float& value,float speed,float minimum,float maximum){
    if(!m_WindowOpen)return false;const std::string shown=DisplayLabel(label);Rect r=NextRow(28.0f);const float controlX=shown.empty()?r.X:r.X+r.W*.48f;Rect control{controlX,r.Y,std::max(1.0f,r.X+r.W-controlX),r.H};const std::string id=m_CurrentWindow+":"+label;const bool hovered=Hit(control);m_LastItemHovered=hovered;
    const bool changed=HandleNumericField(id,value,speed,minimum,maximum,control);
    if(!shown.empty())m_DrawList.Text({r.X,r.Y+7},shown,m_WidgetsEnabled?m_Theme.Text:m_Theme.Muted,13);
    m_DrawList.FillRect(control,m_WidgetsEnabled&&(hovered||m_ActiveDragId==id||m_ActiveNumericId==id)?m_Theme.Hover:Color{0.12f,0.13f,0.15f,1.0f});
    char text[48]{};if(m_ActiveNumericId==id)std::snprintf(text,sizeof(text),"%s",m_NumericBuffer.c_str());else std::snprintf(text,sizeof(text),"%.3f",static_cast<double>(value));
    m_DrawList.Text({control.X+7,control.Y+7},text,m_WidgetsEnabled?m_Theme.Text:m_Theme.Muted,12);return changed;
}

bool Context::DragInt(std::string label,int& value,float speed,int minimum,int maximum){float current=static_cast<float>(value);const bool changed=DragFloat(std::move(label),current,speed,static_cast<float>(minimum),static_cast<float>(maximum));if(changed)value=static_cast<int>(std::lround(current));return changed;}

bool Context::DragFloat3(std::string label,float values[3],float speed,float minimum,float maximum){
    if(!m_WindowOpen||!values)return false;const std::string shown=DisplayLabel(label);Rect r=NextRow(28.0f);if(!shown.empty())m_DrawList.Text({r.X,r.Y+7},shown,m_WidgetsEnabled?m_Theme.Text:m_Theme.Muted,13);
    const float start=shown.empty()?r.X:r.X+r.W*.35f,valueWidth=std::max(1.0f,r.X+r.W-start),each=valueWidth/3.0f;bool changed=false;
    for(int i=0;i<3;++i){Rect control{start+each*i,r.Y,std::max(1.0f,each-3),r.H};const std::string id=m_CurrentWindow+":"+label+":"+static_cast<char>('X'+i);const bool hovered=Hit(control);m_LastItemHovered|=hovered;changed|=HandleNumericField(id,values[i],speed,minimum,maximum,control);m_DrawList.FillRect(control,m_WidgetsEnabled&&(hovered||m_ActiveNumericId==id||m_ActiveDragId==id)?m_Theme.Hover:Color{0.12f,0.13f,0.15f,1.0f});char text[32]{};if(m_ActiveNumericId==id)std::snprintf(text,sizeof(text),"%s",m_NumericBuffer.c_str());else std::snprintf(text,sizeof(text),"%.3f",static_cast<double>(values[i]));m_DrawList.Text({control.X+4,control.Y+7},text,m_WidgetsEnabled?m_Theme.Text:m_Theme.Muted,11);}
    return changed;
}

bool Context::ColorEdit(std::string label,float* rgba,int components){
    if(!m_WindowOpen||!rgba||components<3)return false;
    const std::string shown=DisplayLabel(label),id=m_CurrentWindow+":"+label;Rect row=NextRow(34.0f);if(!shown.empty())m_DrawList.Text({row.X,row.Y+9},shown,m_Theme.Text,13);
    const float left=shown.empty()?row.X:row.X+row.W*.42f;Rect swatch{left,row.Y+3.0f,std::max(40.0f,row.X+row.W-left),27.0f};const bool hovered=Hit(swatch);m_LastItemHovered=hovered;
    const Color color{std::clamp(rgba[0],0.0f,1.0f),std::clamp(rgba[1],0.0f,1.0f),std::clamp(rgba[2],0.0f,1.0f),components>3?std::clamp(rgba[3],0.0f,1.0f):1.0f};
    m_DrawList.FillRect(swatch,color);m_DrawList.StrokeRect(swatch,hovered?m_Theme.Text:m_Theme.Border,1.0f);
    char hex[16]{};std::snprintf(hex,sizeof(hex),"#%02X%02X%02X",static_cast<unsigned>(std::lround(color.R*255.0f)),static_cast<unsigned>(std::lround(color.G*255.0f)),static_cast<unsigned>(std::lround(color.B*255.0f)));
    m_DrawList.Text({swatch.X+7.0f,swatch.Y+7.0f},hex,(color.R*0.3f+color.G*0.59f+color.B*0.11f)<0.48f?m_Theme.Text:Color{0.05f,0.05f,0.05f,1.0f},12);
    if(hovered&&m_Input.PointerPressed)m_OpenColorPickerId=m_OpenColorPickerId==id?std::string{}:id;
    if(m_OpenColorPickerId!=id)return false;

    bool changed=false;Rect palette=NextRow(142.0f);m_DrawList.FillRect(palette,Color{0.085f,0.095f,0.115f,1.0f});m_DrawList.StrokeRect(palette,m_Theme.Border,1.0f);
    HSV hsv=ToHSV(color.R,color.G,color.B);const float pad=7.0f,hueW=18.0f,gap=7.0f;Rect plane{palette.X+pad,palette.Y+pad,std::max(30.0f,palette.W-hueW-gap-2.0f*pad),palette.H-2.0f*pad};Rect hue{plane.X+plane.W+gap,plane.Y,hueW,plane.H};
    constexpr int columns=28,rows=15;const float cellW=plane.W/columns,cellH=plane.H/rows;
    for(int y=0;y<rows;++y)for(int x=0;x<columns;++x)m_DrawList.FillRect({plane.X+x*cellW,plane.Y+y*cellH,cellW+0.5f,cellH+0.5f},FromHSV(hsv.H,(x+0.5f)/columns,1.0f-(y+0.5f)/rows));
    if(Hit(plane)&&m_Input.PointerPressed){hsv.S=std::clamp((m_Input.Pointer.X-plane.X)/std::max(plane.W,1.0f),0.0f,1.0f);hsv.V=1.0f-std::clamp((m_Input.Pointer.Y-plane.Y)/std::max(plane.H,1.0f),0.0f,1.0f);const Color selected=FromHSV(hsv.H,hsv.S,hsv.V,color.A);rgba[0]=selected.R;rgba[1]=selected.G;rgba[2]=selected.B;changed=true;}
    for(int i=0;i<36;++i)m_DrawList.FillRect({hue.X,hue.Y+hue.H*i/36.0f,hue.W,hue.H/36.0f+0.5f},FromHSV(i/36.0f,1.0f,1.0f));
    if(Hit(hue)&&m_Input.PointerPressed){hsv.H=std::clamp((m_Input.Pointer.Y-hue.Y)/std::max(hue.H,1.0f),0.0f,0.999f);const Color selected=FromHSV(hsv.H,hsv.S,hsv.V,color.A);rgba[0]=selected.R;rgba[1]=selected.G;rgba[2]=selected.B;changed=true;}
    m_DrawList.StrokeRect(plane,m_Theme.Text,1.0f);m_DrawList.StrokeRect(hue,m_Theme.Text,1.0f);
    Rect values=NextRow(30.0f);const int fields=components>3?4:3;const float fieldW=values.W/fields;const char channels[]={'R','G','B','A'};
    for(int i=0;i<fields;++i){Rect field{values.X+i*fieldW,values.Y,std::max(1.0f,fieldW-4.0f),values.H};changed|=HandleNumericField(id+":"+channels[i],rgba[i],0.01f,0.0f,1.0f,field);m_DrawList.FillRect(field,m_ActiveNumericId==id+":"+channels[i]?m_Theme.Hover:m_Theme.Control);char text[24]{};if(m_ActiveNumericId==id+":"+channels[i])std::snprintf(text,sizeof(text),"%c %s",channels[i],m_NumericBuffer.c_str());else std::snprintf(text,sizeof(text),"%c %.3f",channels[i],static_cast<double>(rgba[i]));m_DrawList.Text({field.X+4.0f,field.Y+8.0f},text,m_Theme.Text,11.0f);}
    if(components>3){Rect alpha=NextRow(19.0f);for(int i=0;i<20;++i){const float v=static_cast<float>(i)/19.0f;m_DrawList.FillRect({alpha.X+alpha.W*i/20.0f,alpha.Y,alpha.W/20.0f+0.5f,alpha.H},{color.R,color.G,color.B,v});}m_DrawList.StrokeRect(alpha,m_Theme.Border,1.0f);if(Hit(alpha)&&m_Input.PointerPressed){rgba[3]=std::clamp((m_Input.Pointer.X-alpha.X)/std::max(alpha.W,1.0f),0.0f,1.0f);changed=true;}}
    return changed;
}

bool Context::Combo(std::string label,int& selected,const char* const items[],int count){
    if(!m_WindowOpen||!items||count<=0)return false;const std::string shown=DisplayLabel(label),id=m_CurrentWindow+":"+label;Rect row=NextRow(32.0f);if(!shown.empty())m_DrawList.Text({row.X,row.Y+9},shown,m_Theme.Text,13);
    Rect control{shown.empty()?row.X:row.X+row.W*.44f,row.Y,shown.empty()?row.W:row.W*.56f,row.H};const bool hovered=Hit(control);m_LastItemHovered=hovered;selected=std::clamp(selected,0,count-1);
    if(hovered&&m_Input.PointerPressed)m_OpenComboId=m_OpenComboId==id?std::string{}:id;
    m_DrawList.FillRect(control,hovered||m_OpenComboId==id?m_Theme.Hover:m_Theme.Control);m_DrawList.StrokeRect(control,m_OpenComboId==id?m_Theme.Accent:m_Theme.Border,1.0f);
    m_DrawList.Text({control.X+7.0f,control.Y+9.0f},items[selected]?items[selected]:"",m_Theme.Text,12.0f);m_DrawList.Text({control.X+control.W-20.0f,control.Y+8.0f},"v",m_Theme.Text,13.0f);
    if(m_OpenComboId!=id)return false;
    const int visibleCount=std::min(count,11);std::array<Rect,11> options{};bool changed=false;
    for(int i=0;i<visibleCount;++i)options[static_cast<std::size_t>(i)]=NextRow(25.0f);
    const Rect popup{options[0].X,options[0].Y,options[0].W,options[static_cast<std::size_t>(visibleCount-1)].Y+options[static_cast<std::size_t>(visibleCount-1)].H-options[0].Y};
    m_DrawList.FillRect(popup,Color{0.07f,0.08f,0.10f,1.0f});m_DrawList.StrokeRect(popup,m_Theme.Border,1.0f);
    for(int i=0;i<visibleCount;++i){Rect option=options[static_cast<std::size_t>(i)];const bool itemHover=Hit(option);const bool isSelected=i==selected;if(isSelected||itemHover)m_DrawList.FillRect(option,isSelected?m_Theme.Accent:m_Theme.Hover);m_DrawList.Text({option.X+8.0f,option.Y+6.0f},items[i]?items[i]:"",m_Theme.Text,12.0f);if(itemHover&&m_Input.PointerPressed){selected=i;m_OpenComboId.clear();changed=true;}}
    const bool inside=Contains(control,m_Input.Pointer)||Contains(popup,m_Input.Pointer);
    if(m_Input.PointerPressed&&!inside)m_OpenComboId.clear();
    return changed;
}

void Context::Image(std::uintptr_t texture,Vec2 size,Vec2 uv0,Vec2 uv1){if(!m_WindowOpen)return;if(size.X<=0)size.X=m_ContentWidth;if(size.Y<=0)size.Y=180;Rect r=NextRow(size.Y);r.W=std::min(r.W,size.X);m_LastItem=r;m_LastItemHovered=Hit(r);m_DrawList.Image(texture,r,uv0,uv1);}

void Context::BulletText(std::string value){if(!m_WindowOpen)return;Rect r=NextRow(23);m_DrawList.FillRect({r.X+2,r.Y+9,5,5},m_Theme.Accent);m_DrawList.Text({r.X+15,r.Y+5},std::move(value),m_Theme.Text,13);}
void Context::Dummy(Vec2 size){if(!m_WindowOpen)return;m_NextItemWidth=size.X>0?size.X:0;(void)NextRow(size.Y>0?size.Y:1.0f);}
void Context::SameLine(float spacing){SameLine(0.0f,spacing);}
void Context::SameLine(float offsetFromStart,float spacing){if(!m_WindowOpen||m_LastItem.W<=0)return;if(spacing<0)spacing=8.0f;const float targetX=offsetFromStart>0.0f?m_ContentLeft+offsetFromStart:m_LastItem.X+m_LastItem.W+spacing;m_CursorY=m_LastItem.Y;m_CursorX=std::max(m_ContentLeft,targetX);m_ContentWidth=std::max(1.0f,m_ContentLeft+m_BaseContentWidth-m_CursorX);m_Indent=0.0f;}
void Context::Indent(float amount){m_Indent+=amount>0?amount:16.0f;}
void Context::Unindent(float amount){m_Indent=std::max(0.0f,m_Indent-(amount>0?amount:16.0f));}
void Context::SetNextItemWidth(float width){m_NextItemWidth=std::max(1.0f,width);}
void Context::SetCursorPosX(float x){m_CursorX=m_WindowBounds.X+x;}
float Context::GetCursorPosX()const noexcept{return m_CursorX-m_WindowBounds.X;}
void Context::SetCursorScreenPos(Vec2 p){m_CursorX=p.X;m_CursorY=p.Y;m_ContentWidth=std::max(1.0f,m_ContentLeft+m_BaseContentWidth-m_CursorX);}
Vec2 Context::GetContentRegionAvail()const noexcept{return {m_ContentWidth,std::max(0.0f,m_ContentBottom-m_CursorY)};}

void Context::Separator() {
    if (!m_WindowOpen) return;
    const Rect r = NextRow(1.0f);
    m_DrawList.FillRect(r, m_Theme.Border);
}

void Context::Spacing(float height) { if (m_WindowOpen) m_CursorY += std::max(height, 0.0f); }

void Context::SetScrollHereY(float ratio) noexcept {
    if(!m_WindowOpen)return;
    m_ScrollRequestOffset=m_LastItem.Y+m_LastItem.H;
    m_ScrollRequestRatio=std::clamp(ratio,0.0f,1.0f);
    m_ScrollRequestPending=true;
}

}
