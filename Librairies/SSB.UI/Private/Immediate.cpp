#include <SSB/UI/Immediate.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace SSB::UI::Immediate {
namespace {
Context* g_Context=nullptr;
Style g_Style{};
IO g_IO{};
Viewport g_Viewport{};
Font g_Font{};
Float2 g_NextPos{};
Float2 g_NextSize{};
Float2 g_NextPivot{};
bool g_HasNextPos=false,g_HasNextSize=false;
Condition g_NextPosCondition=Condition::Always,g_NextSizeCondition=Condition::Always;
std::string g_MenuOpen,g_PopupOpen,g_ComboOpen,g_TabBar;
std::unordered_map<std::string,std::string> g_ActiveTabs;
struct TabBarLayout { Float2 Origin{},ContentEnd{};float NextX=0.0f,ContentY=0.0f;bool HasActiveContent=false; };
TabBarLayout g_TabBarLayout{};
std::vector<std::string> g_IdStack;
std::string g_PayloadType;
std::vector<std::byte> g_PayloadData;
Payload g_Payload{};
bool g_DragSource=false,g_DragTarget=false;
int g_DisabledDepth=0;
std::vector<bool> g_DisabledStack;
float g_FontScale=1.0f;
bool g_Dockspace=false;
struct WindowState {
    Rect Bounds{};
    Float2 DragOffset{};
    Float2 ResizeOrigin{};
    Rect ResizeBounds{};
    std::uint64_t ZOrder=0;
    bool Initialized=false,HasSavedBounds=false,Floating=false,Dragging=false,Resizing=false;
    bool ResizeLeft=false,ResizeRight=false,ResizeTop=false,ResizeBottom=false;
};
std::unordered_map<std::string,WindowState> g_WindowStates;
std::string g_ActiveWindow;
std::uint64_t g_NextWindowOrder=1;
Rect g_OverlayInputBlock{};
std::string g_OverlayInputOwner;
bool g_HasOverlayInputBlock=false;
float g_LeftDockRatio=0.205f,g_RightDockRatio=0.785f;
float g_LeftStackRatio=0.56f,g_CenterStackRatio=0.70f;
struct DockNode {
    int Parent=-1,ChildA=-1,ChildB=-1;
    bool SplitX=false;
    float Ratio=0.5f;
    Rect Bounds{};
    std::vector<std::string> Windows;
    std::string Active;
    [[nodiscard]] bool IsLeaf() const noexcept { return ChildA<0&&ChildB<0; }
};
struct DockWindow { bool* Open=nullptr; int Node=-2; };
std::vector<DockNode> g_DockNodes;
int g_DockRoot=-1,g_ActiveSplitterNode=-1;
bool g_DockLayoutInitialized=false;
std::unordered_map<std::string,DockWindow> g_DockWindows;
std::string g_DockTabCandidate,g_DraggedDockWindow;
Float2 g_DockTabStart{};

std::string Format(const char* format,std::va_list args){if(!format)return {};std::array<char,4096> buffer{};std::vsnprintf(buffer.data(),buffer.size(),format,args);return buffer.data();}
Color ToColor(Float4 c){return {c.x,c.y,c.z,c.w};}
Color ToColor(std::uint32_t value){return {static_cast<float>(value&0xff)/255.0f,static_cast<float>((value>>8)&0xff)/255.0f,static_cast<float>((value>>16)&0xff)/255.0f,static_cast<float>((value>>24)&0xff)/255.0f};}
bool Has(WindowFlags flags,WindowFlags flag){return (static_cast<std::uint32_t>(flags)&static_cast<std::uint32_t>(flag))!=0;}
Rect DefaultBounds(const char* title){
    const float w=g_Context?g_Context->GetWidth():1280.0f,h=g_Context?g_Context->GetHeight():720.0f;
    const float top=84.0f,bottom=std::max(top+120.0f,h-26.0f);
    const float leftW=w*g_LeftDockRatio,rightX=w*g_RightDockRatio,centerX=leftW,centerW=std::max(120.0f,rightX-centerX),workH=bottom-top;
    const float leftSplit=top+workH*g_LeftStackRatio,centerSplit=top+workH*g_CenterStackRatio;
    const std::string name=title?title:"";
    if(name=="Toolbar")return {w*.30f,38.0f,w*.40f,42.0f};
    if(name=="Viewport")return {centerX,top,centerW,std::max(100.0f,centerSplit-top-3.0f)};
    if(name=="Hierarchy")return {0,top,std::max(140.0f,leftW-3.0f),std::max(100.0f,leftSplit-top-3.0f)};
    if(name=="Content Browser")return {0,leftSplit+3.0f,std::max(140.0f,leftW-3.0f),std::max(100.0f,bottom-leftSplit-3.0f)};
    if(name=="Inspector")return {rightX,top,w-rightX,workH};
    if(name=="Console")return {centerX,centerSplit+3.0f,centerW,std::max(80.0f,bottom-centerSplit-3.0f)};
    if(name=="Game")return {centerX,top,centerW,std::max(100.0f,centerSplit-top-3.0f)};
    const float width=std::min(w*.54f,900.0f),height=std::min(workH*.74f,620.0f);
    return {(w-width)*.5f,top+(workH-height)*.5f,width,height};
}
std::string CurrentID(const char* label){std::string id;for(const auto& part:g_IdStack){id+=part;id+='/';}if(label)id+=label;return id;}
bool Contains(Rect rect,Float2 point){return point.x>=rect.X&&point.y>=rect.Y&&point.x<=rect.X+rect.W&&point.y<=rect.Y+rect.H;}

int NewDockLeaf(){g_DockNodes.emplace_back();return static_cast<int>(g_DockNodes.size()-1);}
int NewDockSplit(bool splitX,float ratio,int a,int b){
    DockNode node;node.SplitX=splitX;node.Ratio=ratio;node.ChildA=a;node.ChildB=b;
    g_DockNodes.push_back(std::move(node));const int id=static_cast<int>(g_DockNodes.size()-1);
    g_DockNodes[static_cast<std::size_t>(a)].Parent=id;g_DockNodes[static_cast<std::size_t>(b)].Parent=id;return id;
}
void PutWindowInNode(const std::string& name,int node){
    const auto found=g_DockWindows.find(name);if(found==g_DockWindows.end()||node<0)return;
    auto& leaf=g_DockNodes[static_cast<std::size_t>(node)];
    if(std::find(leaf.Windows.begin(),leaf.Windows.end(),name)==leaf.Windows.end())leaf.Windows.push_back(name);
    found->second.Node=node;
    if(leaf.Active.empty()&&found->second.Open&&*found->second.Open)leaf.Active=name;
    auto& state=g_WindowStates[name];state.Floating=false;state.Initialized=true;
}
void EnsureActive(int node){
    if(node<0||node>=static_cast<int>(g_DockNodes.size()))return;
    auto& leaf=g_DockNodes[static_cast<std::size_t>(node)];if(!leaf.IsLeaf())return;
    for(const auto& name:leaf.Windows){const auto it=g_DockWindows.find(name);if(it!=g_DockWindows.end()&&it->second.Open&&*it->second.Open&&name==leaf.Active)return;}
    leaf.Active.clear();
    for(const auto& name:leaf.Windows){const auto it=g_DockWindows.find(name);if(it!=g_DockWindows.end()&&it->second.Open&&*it->second.Open){leaf.Active=name;return;}}
}
void EnsureDefaultDockLayout(){
    if(g_DockLayoutInitialized)return;
    g_DockNodes.clear();
    const int hierarchy=NewDockLeaf(),content=NewDockLeaf(),viewport=NewDockLeaf(),console=NewDockLeaf(),inspector=NewDockLeaf();
    const int left=NewDockSplit(false,g_LeftStackRatio,hierarchy,content);
    const int center=NewDockSplit(false,g_CenterStackRatio,viewport,console);
    const int centerAndInspector=NewDockSplit(true,(g_RightDockRatio-g_LeftDockRatio)/(1.0f-g_LeftDockRatio),center,inspector);
    g_DockRoot=NewDockSplit(true,g_LeftDockRatio,left,centerAndInspector);
    for(auto& [name,window]:g_DockWindows)window.Node=-1;
    PutWindowInNode("Hierarchy",hierarchy);PutWindowInNode("Content Browser",content);
    PutWindowInNode("Viewport",viewport);PutWindowInNode("Game",viewport);
    PutWindowInNode("Console",console);PutWindowInNode("Inspector",inspector);
    g_DockLayoutInitialized=true;
}
void LayoutDockNode(int id,Rect bounds){
    if(id<0||id>=static_cast<int>(g_DockNodes.size()))return;
    auto& node=g_DockNodes[static_cast<std::size_t>(id)];node.Bounds=bounds;if(node.IsLeaf())return;
    constexpr float splitter=6.0f;
    if(node.SplitX){const float available=std::max(0.0f,bounds.W-splitter);const float first=available*std::clamp(node.Ratio,0.12f,0.88f);
        LayoutDockNode(node.ChildA,{bounds.X,bounds.Y,first,bounds.H});LayoutDockNode(node.ChildB,{bounds.X+first+splitter,bounds.Y,std::max(0.0f,available-first),bounds.H});
    }else{const float available=std::max(0.0f,bounds.H-splitter);const float first=available*std::clamp(node.Ratio,0.12f,0.88f);
        LayoutDockNode(node.ChildA,{bounds.X,bounds.Y,bounds.W,first});LayoutDockNode(node.ChildB,{bounds.X,bounds.Y+first+splitter,bounds.W,std::max(0.0f,available-first)});
    }
}
Rect DockContentBounds(int node){if(node<0||node>=static_cast<int>(g_DockNodes.size()))return {};const Rect r=g_DockNodes[static_cast<std::size_t>(node)].Bounds;return {r.X,r.Y+29.0f,r.W,std::max(0.0f,r.H-29.0f)};}
Rect DockHeaderBounds(int node){if(node<0||node>=static_cast<int>(g_DockNodes.size()))return {};const Rect r=g_DockNodes[static_cast<std::size_t>(node)].Bounds;return {r.X,r.Y,r.W,std::min(29.0f,r.H)};}
int DockNodeAt(Float2 pointer){for(int i=0;i<static_cast<int>(g_DockNodes.size());++i){const auto& node=g_DockNodes[static_cast<std::size_t>(i)];if(node.IsLeaf()&&Contains(node.Bounds,pointer))return i;}return -1;}
std::array<Rect,5> DockDropButtons(int node){
    if(node<0||node>=static_cast<int>(g_DockNodes.size()))return {};
    const Rect area=g_DockNodes[static_cast<std::size_t>(node)].Bounds;const float cx=area.X+area.W*.5f,cy=area.Y+area.H*.5f;
    return {{{cx-25.0f,cy-20.0f,50.0f,40.0f},{cx-82.0f,cy-20.0f,50.0f,40.0f},
        {cx+32.0f,cy-20.0f,50.0f,40.0f},{cx-25.0f,cy-66.0f,50.0f,40.0f},
        {cx-25.0f,cy+26.0f,50.0f,40.0f}}};
}
void RemoveWindowFromNode(const std::string& name){
    const auto found=g_DockWindows.find(name);if(found==g_DockWindows.end())return;const int node=found->second.Node;
    if(node<0||node>=static_cast<int>(g_DockNodes.size()))return;
    auto& leaf=g_DockNodes[static_cast<std::size_t>(node)];leaf.Windows.erase(std::remove(leaf.Windows.begin(),leaf.Windows.end(),name),leaf.Windows.end());if(leaf.Active==name)leaf.Active.clear();EnsureActive(node);found->second.Node=-1;
}
void AttachToLeaf(const std::string& name,int destination,int direction){
    const auto found=g_DockWindows.find(name);if(found==g_DockWindows.end()||destination<0||destination>=static_cast<int>(g_DockNodes.size()))return;
    if(found->second.Node==destination&&direction!=0)return;
    RemoveWindowFromNode(name);
    auto& state=g_WindowStates[name];state.Floating=false;state.Initialized=true;
    if(direction==0){PutWindowInNode(name,destination);g_DockNodes[static_cast<std::size_t>(destination)].Active=name;return;}
    if(!g_DockNodes[static_cast<std::size_t>(destination)].IsLeaf())return;
    const int parent=g_DockNodes[static_cast<std::size_t>(destination)].Parent;
    auto oldWindows=std::move(g_DockNodes[static_cast<std::size_t>(destination)].Windows);
    const std::string oldActive=g_DockNodes[static_cast<std::size_t>(destination)].Active;
    const int panelLeaf=NewDockLeaf(),oldLeaf=NewDockLeaf();
    const bool splitX=direction==1||direction==2;const bool panelFirst=direction==1||direction==3;
    const int first=panelFirst?panelLeaf:oldLeaf,second=panelFirst?oldLeaf:panelLeaf;
    g_DockNodes[static_cast<std::size_t>(first)].Parent=destination;g_DockNodes[static_cast<std::size_t>(second)].Parent=destination;
    for(const auto& old:oldWindows){g_DockNodes[static_cast<std::size_t>(oldLeaf)].Windows.push_back(old);g_DockWindows[old].Node=oldLeaf;}
    g_DockNodes[static_cast<std::size_t>(oldLeaf)].Active=oldActive;
    auto& split=g_DockNodes[static_cast<std::size_t>(destination)];split.ChildA=first;split.ChildB=second;split.SplitX=splitX;split.Ratio=0.5f;split.Windows.clear();split.Active.clear();split.Parent=parent;
    PutWindowInNode(name,panelLeaf);g_DockNodes[static_cast<std::size_t>(panelLeaf)].Active=name;
}
void FinishDockDrag(Float2 pointer){
    if(g_DraggedDockWindow.empty())return;
    const int destination=DockNodeAt(pointer);
    if(destination>=0){int direction=0;const auto targets=DockDropButtons(destination);for(int i=1;i<static_cast<int>(targets.size());++i)if(Contains(targets[static_cast<std::size_t>(i)],pointer)){direction=i;break;}AttachToLeaf(g_DraggedDockWindow,destination,direction);}
    g_DraggedDockWindow.clear();
}

void UpdateWindowInteraction(const char* title,Rect& bounds,WindowFlags flags,WindowState& state){
    if(!g_Context)return;
    if(g_ActiveSplitterNode>=0)return;
    const auto& input=g_Context->GetInput();
    const Float2 pointer{input.Pointer.X,input.Pointer.Y};
    if(g_HasOverlayInputBlock&&g_OverlayInputOwner!=(title?title:"")&&Contains(g_OverlayInputBlock,pointer))return;
    const float edge=7.0f;
    if(state.Dragging&&g_ActiveWindow==title){
        if(input.PointerDown){bounds.X=pointer.x-state.DragOffset.x;bounds.Y=pointer.y-state.DragOffset.y;state.Floating=true;}
        if(input.PointerReleased||!input.PointerDown){FinishDockDrag(pointer);state.Dragging=false;g_ActiveWindow.clear();}
    }else if(state.Resizing&&g_ActiveWindow==title){
        if(input.PointerDown){
            const float right=state.ResizeBounds.X+state.ResizeBounds.W;
            const float bottom=state.ResizeBounds.Y+state.ResizeBounds.H;
            if(state.ResizeLeft){bounds.X=std::min(pointer.x,right-180.0f);bounds.W=right-bounds.X;}
            if(state.ResizeRight)bounds.W=std::max(180.0f,pointer.x-state.ResizeBounds.X);
            if(state.ResizeTop){bounds.Y=std::min(pointer.y,bottom-120.0f);bounds.H=bottom-bounds.Y;}
            if(state.ResizeBottom)bounds.H=std::max(120.0f,pointer.y-state.ResizeBounds.Y);
            state.Floating=true;
        }
        if(input.PointerReleased||!input.PointerDown){state.Resizing=false;g_ActiveWindow.clear();}
    }
    if(!input.PointerPressed)return;
    if(Contains(bounds,pointer))state.ZOrder=g_NextWindowOrder++;
    const bool mayMove=!Has(flags,WindowNoMove)&&!Has(flags,WindowNoTitleBar);
    const bool mayResize=!Has(flags,WindowNoResize);
    if(mayResize&&Contains(bounds,pointer)){
        const bool left=std::abs(pointer.x-bounds.X)<=edge;
        const bool right=std::abs(pointer.x-(bounds.X+bounds.W))<=edge;
        const bool top=std::abs(pointer.y-bounds.Y)<=edge;
        const bool bottom=std::abs(pointer.y-(bounds.Y+bounds.H))<=edge;
        if(left||right||top||bottom){
            state.Resizing=true;state.ResizeLeft=left;state.ResizeRight=right;
            state.ResizeTop=top;state.ResizeBottom=bottom;
            state.ResizeOrigin=pointer;state.ResizeBounds=bounds;state.Floating=true;
            g_ActiveWindow=title;state.ZOrder=g_NextWindowOrder++;
            return;
        }
    }
    if(mayMove&&pointer.y>=bounds.Y&&pointer.y<=bounds.Y+44.0f&&
       pointer.x>=bounds.X&&pointer.x<=bounds.X+bounds.W-38.0f){
        state.Dragging=true;state.DragOffset={pointer.x-bounds.X,pointer.y-bounds.Y};
        g_ActiveWindow=title;g_DraggedDockWindow=title;state.ZOrder=g_NextWindowOrder++;
    }
    if(state.Floating){
        const float width=g_Context->GetWidth(),height=g_Context->GetHeight();
        bounds.W=std::clamp(bounds.W,180.0f,std::max(180.0f,width-24.0f));
        bounds.H=std::clamp(bounds.H,120.0f,std::max(120.0f,height-52.0f));
        bounds.X=std::clamp(bounds.X,80.0f-bounds.W,width-80.0f);
        bounds.Y=std::clamp(bounds.Y,38.0f,height-44.0f);
    }
}
}

void SetContext(Context* context) noexcept{g_Context=context;}
Context* GetContext() noexcept{return g_Context;}
void NewFrame(float deltaTime){if(!g_Context)return;g_DisabledDepth=0;g_DisabledStack.clear();g_Context->SetWidgetsEnabled(true);const auto& input=g_Context->GetInput();g_IO.MousePos={input.Pointer.X,input.Pointer.Y};g_IO.MouseDelta={input.PointerDelta.X,input.PointerDelta.Y};g_IO.MouseDown[0]=input.PointerDown;g_IO.MouseDown[1]=input.RightPointerDown;g_IO.MouseWheel=input.Wheel;g_IO.DeltaTime=std::max(deltaTime,0.00001f);g_IO.WantTextInput=g_Context->IsTextInputFocused();g_Viewport.Pos={0,0};g_Viewport.WorkPos={0,38};g_Viewport.Size={g_Context->GetWidth(),g_Context->GetHeight()};g_Viewport.WorkSize={g_Context->GetWidth(),std::max(0.0f,g_Context->GetHeight()-38)};}
void Render(){
    if(!g_Context||!g_Dockspace)return;
    auto& draw=g_Context->GetDrawList();
    const Float2 pointer=g_IO.MousePos;
    if(g_DraggedDockWindow.empty())return;
    const int hoveredNode=DockNodeAt(pointer);
    if(hoveredNode<0){draw.Text({pointer.x+18.0f,pointer.y+18.0f},"Drop on a panel to dock",Color{0.90f,0.95f,1.0f,1.0f},15.0f);return;}
    const Rect area=g_DockNodes[static_cast<std::size_t>(hoveredNode)].Bounds;
    draw.FillRect(area,Color{0.10f,0.38f,0.68f,0.20f});
    draw.StrokeRect(area,Color{0.28f,0.68f,1.0f,0.95f},3.0f);
    const auto targets=DockDropButtons(hoveredNode);
    const char* labels[]={"Tab","<",">","^","v"};
    for(std::size_t i=0;i<targets.size();++i){
        const bool selected=Contains(targets[i],pointer);
        draw.FillRect(targets[i],selected?Color{0.18f,0.55f,0.92f,0.98f}:Color{0.13f,0.20f,0.29f,0.97f});
        draw.StrokeRect(targets[i],selected?Color{0.83f,0.94f,1.0f,1.0f}:Color{0.38f,0.64f,0.86f,1.0f},selected?2.5f:1.5f);
        draw.Text({targets[i].X+(i==0?7.0f:20.0f),targets[i].Y+13.0f},labels[i],Color{0.92f,0.96f,1.0f,1.0f},12.0f);
    }
}
void StyleColorsDark(){g_Style=Style{};g_Style.Colors.Window={0.075f,0.080f,0.095f,1};g_Style.Colors.Header={0.11f,0.13f,0.17f,1};g_Style.Colors.Control={0.13f,0.14f,0.16f,1};g_Style.Colors.Hover={0.23f,0.29f,0.38f,1};g_Style.Colors.Accent={0.22f,0.48f,0.78f,1};g_Style.Colors.Border={0.19f,0.20f,0.23f,1};g_Style.Colors.Text={0.9f,0.92f,0.96f,1};g_Style.Colors.Muted={0.58f,0.62f,0.69f,1};if(g_Context)g_Context->GetTheme()=g_Style.Colors;}
Style& GetStyle()noexcept{return g_Style;}
IO& GetIO()noexcept{return g_IO;}
Viewport* GetMainViewport()noexcept{return &g_Viewport;}
Font* GetFont()noexcept{return &g_Font;}
Float2 Font::CalcTextSizeA(float size,float maxWidth,float,const char* text)const noexcept{if(!text)return {};float width=0,line=0,height=size*1.35f;for(const char* p=text;*p;++p){if(*p=='\n'){width=std::max(width,line);line=0;height+=size*1.35f;}else line+=size*.58f;}width=std::max(width,line);return {std::min(width,maxWidth>0?maxWidth:width),height};}

void SetNextWindowPos(Float2 p,Condition condition,Float2 pivot){g_NextPos=p;g_NextPivot=pivot;g_NextPosCondition=condition;g_HasNextPos=true;}
void SetNextWindowSize(Float2 s,Condition condition){g_NextSize=s;g_NextSizeCondition=condition;g_HasNextSize=true;}
void SetNextWindowViewport(std::uint32_t){}
bool Begin(const char* title,bool* open,WindowFlags flags){
    if(!g_Context||!title)return false;
    if(open&&!*open)return false;
    auto& state=g_WindowStates[title];
    auto dockWindow=g_DockWindows.find(title);
    if(dockWindow!=g_DockWindows.end()&&dockWindow->second.Node>=0){
        const int node=dockWindow->second.Node;
        if(node>=static_cast<int>(g_DockNodes.size()))return false;
        auto& group=g_DockNodes[static_cast<std::size_t>(node)];
        EnsureActive(node);
        if(!group.IsLeaf()||group.Active!=title)return false;
        Rect bounds=DockContentBounds(node);
        const bool overlayBlocked=g_HasOverlayInputBlock&&g_OverlayInputOwner!=title&&Contains(g_OverlayInputBlock,g_IO.MousePos);
        const bool visible=g_Context->BeginPanel(title,bounds,open,false,!overlayBlocked);
        state.Bounds=bounds;state.Initialized=true;state.Floating=false;
        return visible;
    }
    const bool firstUse=!state.Initialized;
    Rect defaults=DefaultBounds(title);
    const bool explicitPosition=g_HasNextPos&&(g_NextPosCondition==Condition::Always||firstUse);
    const bool explicitSize=g_HasNextSize&&(g_NextSizeCondition==Condition::Always||firstUse);
    if(explicitSize){defaults.W=g_NextSize.x;defaults.H=g_NextSize.y;}
    if(explicitPosition){defaults.X=g_NextPos.x-defaults.W*g_NextPivot.x;defaults.Y=g_NextPos.y-defaults.H*g_NextPivot.y;}
    g_HasNextPos=g_HasNextSize=false;g_NextPivot={};
    if(!state.Initialized){state.Bounds=defaults;state.Initialized=true;}
    Rect bounds=(state.Floating&&!Has(flags,WindowNoDocking))?state.Bounds:
        (Has(flags,WindowNoDocking)&&state.HasSavedBounds?state.Bounds:defaults);
    if(explicitPosition||explicitSize)bounds=defaults;
    if((explicitPosition&&g_NextPosCondition==Condition::FirstUseEver)||
       (explicitSize&&g_NextSizeCondition==Condition::FirstUseEver))state.HasSavedBounds=true;
    UpdateWindowInteraction(title,bounds,flags,state);
    bool inputEnabled=!(g_HasOverlayInputBlock&&g_OverlayInputOwner!=title&&Contains(g_OverlayInputBlock,g_IO.MousePos));
    if(g_Dockspace&&Contains(bounds,g_IO.MousePos)){
        for(const auto& [otherName,other]:g_WindowStates){
            if(otherName!=title&&other.Initialized&&other.ZOrder>state.ZOrder&&
               Contains(other.Bounds,g_IO.MousePos)){inputEnabled=false;break;}
        }
    }
    const bool visible=g_Context->BeginPanel(title,bounds,open,!Has(flags,WindowNoTitleBar),inputEnabled,
        !Has(flags,WindowNoScrollWithMouse),!Has(flags,WindowNoScrollbar));
    state.Bounds=bounds;
    return visible;
}
void End(){if(g_Context)g_Context->EndWindow();}
bool BeginChild(const char* title,Float2 size,bool border,WindowFlags){if(!g_Context)return false;const Float2 avail=GetContentRegionAvail();g_Context->BeginChild(title?title:"",size.y>0?size.y:avail.y,border);return true;}
void EndChild(){if(g_Context)g_Context->EndChild();}
void DockSpaceOverViewport(Viewport*){
    if(!g_Context)return;
    g_Dockspace=true;
    EnsureDefaultDockLayout();
    const auto& input=g_Context->GetInput();
    const float width=g_Context->GetWidth(),height=g_Context->GetHeight();
    const Rect workspace{0.0f,84.0f,width,std::max(100.0f,height-110.0f)};
    LayoutDockNode(g_DockRoot,workspace);
    constexpr float splitter=6.0f,tolerance=8.0f;
    if(g_ActiveSplitterNode>=0&&g_ActiveSplitterNode<static_cast<int>(g_DockNodes.size())){
        auto& node=g_DockNodes[static_cast<std::size_t>(g_ActiveSplitterNode)];
        if(input.PointerDown){const float extent=(node.SplitX?node.Bounds.W:node.Bounds.H)-splitter;
            if(extent>1.0f)node.Ratio=std::clamp(((node.SplitX?input.Pointer.X-node.Bounds.X:input.Pointer.Y-node.Bounds.Y)/extent),0.12f,0.88f);}
        if(input.PointerReleased||!input.PointerDown)g_ActiveSplitterNode=-1;
        LayoutDockNode(g_DockRoot,workspace);
    }else if(input.PointerPressed){
        for(int i=0;i<static_cast<int>(g_DockNodes.size());++i){const auto& node=g_DockNodes[static_cast<std::size_t>(i)];if(node.IsLeaf())continue;
            const float extent=(node.SplitX?node.Bounds.W:node.Bounds.H)-splitter;
            const float line=(node.SplitX?node.Bounds.X:node.Bounds.Y)+extent*node.Ratio;
            const bool along=node.SplitX?(input.Pointer.Y>=node.Bounds.Y&&input.Pointer.Y<=node.Bounds.Y+node.Bounds.H):(input.Pointer.X>=node.Bounds.X&&input.Pointer.X<=node.Bounds.X+node.Bounds.W);
            if(along&&std::abs((node.SplitX?input.Pointer.X:input.Pointer.Y)-line)<=tolerance){g_ActiveSplitterNode=i;break;}
        }
    }
    auto& draw=g_Context->GetDrawList();
    const Float2 pointer{input.Pointer.X,input.Pointer.Y};
    const Color splitterNormal{0.18f,0.20f,0.23f,1.0f},splitterHot{0.28f,0.48f,0.72f,1.0f};
    for(int i=0;i<static_cast<int>(g_DockNodes.size());++i){auto& node=g_DockNodes[static_cast<std::size_t>(i)];if(node.IsLeaf())continue;
        const float extent=(node.SplitX?node.Bounds.W:node.Bounds.H)-splitter;
        const float line=(node.SplitX?node.Bounds.X:node.Bounds.Y)+extent*node.Ratio;
        const Rect handle=node.SplitX?Rect{line,node.Bounds.Y,splitter,node.Bounds.H}:Rect{node.Bounds.X,line,node.Bounds.W,splitter};
        draw.FillRect(handle,(Contains(handle,pointer)||g_ActiveSplitterNode==i)?splitterHot:splitterNormal);
    }
    for(int region=0;region<static_cast<int>(g_DockNodes.size());++region){
        auto& group=g_DockNodes[static_cast<std::size_t>(region)];if(!group.IsLeaf())continue;
        EnsureActive(region);
        const Rect header=DockHeaderBounds(region);
        draw.FillRect(header,Color{0.075f,0.085f,0.105f,1.0f});
        float x=header.X+3.0f;
        for(const auto& name:group.Windows){
            const auto window=g_DockWindows.find(name);
            if(window==g_DockWindows.end()||!window->second.Open||!*window->second.Open)continue;
            const float tabWidth=std::clamp(static_cast<float>(name.size())*7.0f+48.0f,72.0f,190.0f);
            if(x+tabWidth>header.X+header.W-2.0f)continue;
            const Rect tab{x,header.Y+2.0f,tabWidth-2.0f,header.H-3.0f};
            const bool selected=name==group.Active,hovered=Contains(tab,pointer);
            draw.FillRect(tab,selected?Color{0.16f,0.19f,0.24f,1.0f}:(hovered?Color{0.13f,0.16f,0.20f,1.0f}:Color{0.10f,0.12f,0.15f,1.0f}));
            draw.Text({tab.X+10.0f,tab.Y+7.0f},name,selected?Color{0.92f,0.95f,1.0f,1.0f}:Color{0.64f,0.69f,0.76f,1.0f},13.0f);
            const Rect close{tab.X+tab.W-24.0f,tab.Y+3.0f,20.0f,20.0f};
            draw.Text({close.X+6.0f,close.Y+4.0f},"x",Color{0.68f,0.72f,0.78f,1.0f},12.0f);
            if(input.PointerPressed&&Contains(close,pointer)){
                *window->second.Open=false;
        EnsureActive(region);
            }
            else if(input.PointerPressed&&Contains(tab,pointer)){
                group.Active=name;
                g_DockTabCandidate=name;g_DockTabStart=pointer;
            }
            x+=tabWidth;
        }
    }
    if(g_ActiveSplitterNode>=0&&g_ActiveSplitterNode<static_cast<int>(g_DockNodes.size())&&
       (input.PointerReleased||!input.PointerDown))g_ActiveSplitterNode=-1;
    if(!g_DockTabCandidate.empty()&&input.PointerDown&&
       (std::abs(pointer.x-g_DockTabStart.x)+std::abs(pointer.y-g_DockTabStart.y)>7.0f))
        g_DraggedDockWindow=g_DockTabCandidate;
    if(input.PointerReleased||!input.PointerDown){
        if(!g_DraggedDockWindow.empty()&&g_ActiveWindow.empty())FinishDockDrag(pointer);
        g_DockTabCandidate.clear();
    }
}
void RegisterDockWindow(const char* title,bool* open){
    if(!title||!*title)return;
    auto& window=g_DockWindows[title];window.Open=open;
    if(window.Node==-2){window.Node=-1;g_WindowStates[title].Floating=true;}
}
void ActivateWindow(const char* title){
    if(!title)return;
    const auto window=g_DockWindows.find(title);
    if(window!=g_DockWindows.end()&&window->second.Node>=0&&window->second.Node<static_cast<int>(g_DockNodes.size()))
        g_DockNodes[static_cast<std::size_t>(window->second.Node)].Active=title;
    auto& state=g_WindowStates[title];state.ZOrder=g_NextWindowOrder++;
}
void ClearOverlayInputBlock(){g_HasOverlayInputBlock=false;g_OverlayInputBlock={};g_OverlayInputOwner.clear();}
void SetOverlayInputBlock(Rect bounds,const char* ownerTitle){g_OverlayInputBlock=bounds;g_OverlayInputOwner=ownerTitle?ownerTitle:"";g_HasOverlayInputBlock=true;}
void ResetLayout(){
    g_WindowStates.clear();g_ActiveWindow.clear();g_ActiveSplitterNode=-1;g_DockTabCandidate.clear();g_DraggedDockWindow.clear();
    g_LeftDockRatio=.205f;g_RightDockRatio=.785f;g_LeftStackRatio=.56f;g_CenterStackRatio=.70f;g_NextWindowOrder=1;
    g_DockNodes.clear();g_DockRoot=-1;g_DockLayoutInitialized=false;g_Dockspace=false;ClearOverlayInputBlock();
    for(auto& [name,window]:g_DockWindows){window.Node=-2;RegisterDockWindow(name.c_str(),window.Open);}
}
std::string SerializeLayout(){
    EnsureDefaultDockLayout();
    std::ostringstream out;
    out<<"SSBDOCK 1\n"<<"ROOT "<<g_DockRoot<<'\n'<<"NODES "<<g_DockNodes.size()<<'\n';
    for(const auto& node:g_DockNodes){
        out<<"NODE "<<node.Parent<<' '<<node.ChildA<<' '<<node.ChildB<<' '
            <<(node.SplitX?1:0)<<' '<<std::clamp(node.Ratio,0.12f,0.88f)<<' '
            <<std::quoted(node.Active)<<' '<<node.Windows.size();
        for(const auto& name:node.Windows)out<<' '<<std::quoted(name);
        out<<'\n';
    }
    out<<"WINDOWS "<<g_DockWindows.size()<<'\n';
    for(const auto& [name,dock]:g_DockWindows){
        const auto it=g_WindowStates.find(name);
        const WindowState state=it==g_WindowStates.end()?WindowState{}:it->second;
        out<<"WINDOW "<<std::quoted(name)<<' '<<dock.Node<<' '
            <<(dock.Open&&*dock.Open?1:0)<<' '<<(state.Initialized?1:0)<<' '
            <<(state.HasSavedBounds?1:0)<<' '<<(state.Floating?1:0)<<' '
            <<state.ZOrder<<' '<<state.Bounds.X<<' '<<state.Bounds.Y<<' '
            <<state.Bounds.W<<' '<<state.Bounds.H<<'\n';
    }
    return out.str();
}
bool DeserializeLayout(std::string_view data){
    std::istringstream in{std::string(data)};
    std::string tag;int version=0,root=-1;std::size_t nodeCount=0,windowCount=0;
    if(!(in>>tag>>version)||tag!="SSBDOCK"||version!=1)return false;
    if(!(in>>tag>>root)||tag!="ROOT")return false;
    if(!(in>>tag>>nodeCount)||tag!="NODES"||nodeCount==0||nodeCount>2048)return false;
    std::vector<DockNode> nodes;nodes.reserve(nodeCount);
    for(std::size_t i=0;i<nodeCount;++i){
        DockNode node;int splitX=0;std::size_t count=0;
        if(!(in>>tag)||tag!="NODE"||!(in>>node.Parent>>node.ChildA>>node.ChildB>>splitX>>node.Ratio>>std::quoted(node.Active)>>count))return false;
        if(count>512||!std::isfinite(node.Ratio))return false;
        node.SplitX=splitX!=0;node.Ratio=std::clamp(node.Ratio,0.12f,0.88f);
        for(std::size_t j=0;j<count;++j){std::string name;if(!(in>>std::quoted(name))||name.empty())return false;node.Windows.push_back(std::move(name));}
        nodes.push_back(std::move(node));
    }
    if(root<0||root>=static_cast<int>(nodes.size()))return false;
    if(!(in>>tag>>windowCount)||tag!="WINDOWS"||windowCount>512)return false;
    struct SavedWindow {int Node=-1;bool Open=false,Initialized=false,HasBounds=false,Floating=false;std::uint64_t Z=0;Rect Bounds{};};
    std::unordered_map<std::string,SavedWindow> windows;
    for(std::size_t i=0;i<windowCount;++i){
        std::string name;SavedWindow state;int open=0,initialized=0,hasBounds=0,floating=0;
        if(!(in>>tag)||tag!="WINDOW"||!(in>>std::quoted(name)>>state.Node>>open>>initialized>>hasBounds>>floating>>state.Z>>state.Bounds.X>>state.Bounds.Y>>state.Bounds.W>>state.Bounds.H))return false;
        if(name.empty()||!std::isfinite(state.Bounds.X)||!std::isfinite(state.Bounds.Y)||
           !std::isfinite(state.Bounds.W)||!std::isfinite(state.Bounds.H)||state.Bounds.W<0||state.Bounds.H<0)return false;
        state.Open=open!=0;state.Initialized=initialized!=0;state.HasBounds=hasBounds!=0;state.Floating=floating!=0;
        if(!windows.emplace(std::move(name),state).second)return false;
    }
    std::unordered_map<std::string,int> dockMembership;
    for(std::size_t i=0;i<nodes.size();++i){
        const auto& node=nodes[i];
        if((node.ChildA<0)!=(node.ChildB<0))return false;
        if(node.Parent>=static_cast<int>(nodes.size())||node.Parent<-1)return false;
        if(node.IsLeaf()){
            std::unordered_map<std::string,bool> seen;
            for(const auto& name:node.Windows){
                if(!seen.emplace(name,true).second||!dockMembership.emplace(name,static_cast<int>(i)).second)return false;
            }
            if(!node.Active.empty()&&!seen.contains(node.Active))return false;
        }else if(node.ChildA>=static_cast<int>(nodes.size())||node.ChildB>=static_cast<int>(nodes.size())||node.ChildA<0||node.ChildB<0)return false;
    }
    if(nodes[static_cast<std::size_t>(root)].Parent!=-1)return false;
    std::vector<bool> visited(nodes.size(),false);
    const auto visit=[&](auto&& self,int id)->bool{
        if(id<0||id>=static_cast<int>(nodes.size())||visited[static_cast<std::size_t>(id)])return false;
        visited[static_cast<std::size_t>(id)]=true;const auto& node=nodes[static_cast<std::size_t>(id)];
        if(node.IsLeaf())return true;
        if(nodes[static_cast<std::size_t>(node.ChildA)].Parent!=id||nodes[static_cast<std::size_t>(node.ChildB)].Parent!=id)return false;
        return self(self,node.ChildA)&&self(self,node.ChildB);
    };
    if(!visit(visit,root)||std::find(visited.begin(),visited.end(),false)!=visited.end())return false;
    for(const auto& [name,nodeID]:dockMembership){
        const auto dock=g_DockWindows.find(name);if(dock==g_DockWindows.end()||!nodes[static_cast<std::size_t>(nodeID)].IsLeaf())return false;
    }
    for(const auto& [name,state]:windows){
        if(state.Node < -1 || state.Node >= static_cast<int>(nodes.size()))return false;
        const auto membership=dockMembership.find(name);
        if(state.Node>=0){
            if(membership==dockMembership.end()||membership->second!=state.Node)return false;
        }else if(membership!=dockMembership.end())return false;
    }
    g_DockNodes=std::move(nodes);g_DockRoot=root;g_DockLayoutInitialized=true;g_ActiveWindow.clear();g_ActiveSplitterNode=-1;
    g_NextWindowOrder=1;
    for(auto& [name,dock]:g_DockWindows){
        dock.Node=-1;const auto saved=windows.find(name);
        auto& state=g_WindowStates[name];state.Dragging=false;state.Resizing=false;
        if(saved==windows.end()){state.Floating=true;state.Initialized=false;continue;}
        const auto& value=saved->second;dock.Node=value.Node;
        if(dock.Open)*dock.Open=value.Open;
        state.Initialized=value.Initialized;state.HasSavedBounds=value.HasBounds;state.Floating=value.Floating;
        state.ZOrder=value.Z;state.Bounds=value.Bounds;g_NextWindowOrder=std::max(g_NextWindowOrder,value.Z+1);
    }
    for(int i=0;i<static_cast<int>(g_DockNodes.size());++i){
        auto& node=g_DockNodes[static_cast<std::size_t>(i)];
        if(node.IsLeaf()){
            if(!node.Active.empty()&&std::find(node.Windows.begin(),node.Windows.end(),node.Active)==node.Windows.end())node.Active.clear();
            EnsureActive(i);
            for(const auto& name:node.Windows)g_DockWindows[name].Node=i;
        }
    }
    g_Dockspace=false;return true;
}
std::uint64_t GetWindowOrder(std::string_view title)noexcept{const auto it=g_WindowStates.find(std::string(title));return it==g_WindowStates.end()?0:it->second.ZOrder;}

void Text(const char* format,...){if(!g_Context)return;std::va_list args;va_start(args,format);auto text=Format(format,args);va_end(args);g_Context->Text(std::move(text));}
void TextUnformatted(const char* text){if(g_Context)g_Context->Text(text?text:"");}
void TextWrapped(const char* format,...){if(!g_Context)return;std::va_list args;va_start(args,format);auto text=Format(format,args);va_end(args);g_Context->Text(std::move(text));}
void TextDisabled(const char* format,...){if(!g_Context)return;std::va_list args;va_start(args,format);auto text=Format(format,args);va_end(args);g_Context->Text(std::move(text),true);}
void TextColored(Float4 color,const char* format,...){if(!g_Context)return;std::va_list args;va_start(args,format);auto text=Format(format,args);va_end(args);g_Context->TextColored(ToColor(color),std::move(text),g_Style.FontSize*g_FontScale);}
void BulletText(const char* format,...){if(!g_Context)return;std::va_list args;va_start(args,format);auto text=Format(format,args);va_end(args);g_Context->BulletText(std::move(text));}
void Separator(){if(g_Context)g_Context->Separator();}
void Spacing(){if(g_Context)g_Context->Spacing(g_Style.ItemSpacing.y);}
void Dummy(Float2 size){if(g_Context)g_Context->Dummy({size.x,size.y});}
bool Button(const char* label,Float2 size){if(!g_Context)return false;if(size.x>0)g_Context->SetNextItemWidth(size.x);else if(size.x<0)g_Context->SetNextItemWidth(GetContentRegionAvail().x);return g_Context->Button(label?label:"",size.y>0?size.y:32.0f);}
bool SmallButton(const char* label){return g_Context&&g_Context->SmallButton(label?label:"");}
bool Selectable(const char* label,bool selected){if(!g_Context)return false;const bool chosen=g_Context->Selectable(label?label:"",selected);if(chosen){g_ComboOpen.clear();g_PopupOpen.clear();}return chosen;}
bool Checkbox(const char* label,bool* value){return g_Context&&value&&g_Context->Checkbox(label?label:"",*value);}
bool InputText(const char* label,char* buffer,std::size_t capacity){return g_Context&&g_Context->InputText(label?label:"",buffer,capacity);}
bool DragFloat(const char* label,float* value,float speed,float minimum,float maximum,const char*){return g_Context&&value&&g_Context->DragFloat(label?label:"",*value,speed,minimum,maximum);}
bool DragInt(const char* label,int* value,float speed,int minimum,int maximum,const char*){return g_Context&&value&&g_Context->DragInt(label?label:"",*value,speed,minimum,maximum);}
bool DragFloat3(const char* label,float values[3],float speed,float minimum,float maximum,const char*){return g_Context&&g_Context->DragFloat3(label?label:"",values,speed,minimum,maximum);}
bool ColorEdit3(const char* label,float color[3]){return g_Context&&g_Context->ColorEdit(label?label:"",color,3);}
bool ColorEdit4(const char* label,float color[4]){return g_Context&&g_Context->ColorEdit(label?label:"",color,4);}
bool Combo(const char* label,int* selected,const char* const items[],int count){return g_Context&&selected&&g_Context->Combo(label?label:"",*selected,items,count);}
bool BeginCombo(const char* label,const char* preview){if(!g_Context)return false;const std::string id=CurrentID(label);const bool clicked=Button((std::string(label?label:"")+": "+(preview?preview:"Select")+"     v").c_str());if(clicked)g_ComboOpen=g_ComboOpen==id?std::string{}:id;return g_ComboOpen==id;}
void EndCombo(){}
void Image(TextureId texture,Float2 size,Float2 uv0,Float2 uv1){if(g_Context)g_Context->Image(texture,{size.x,size.y},{uv0.x,uv0.y},{uv1.x,uv1.y});}

bool BeginMainMenuBar(){if(!g_Context)return false;SetNextWindowPos({0,0});SetNextWindowSize({g_Context->GetWidth(),36});return Begin("##SSBMainMenuBar",nullptr,WindowNoTitleBar|WindowNoResize|WindowNoMove|WindowNoSavedSettings|WindowNoScrollbar|WindowNoScrollWithMouse);}
void EndMainMenuBar(){End();}
bool BeginMenu(const char* label){if(!g_Context)return false;const bool disabled=g_DisabledDepth>0;const std::string id=CurrentID(label);const bool clicked=Button(label?label:"",{92,27});SameLine(0,2);if(disabled)return false;if(clicked)g_MenuOpen=g_MenuOpen==id?std::string{}:id;if(g_MenuOpen!=id)return false;g_Context->BeginChild(std::string("##menu-")+id,220,true);return true;}
void EndMenu(){if(g_Context)g_Context->EndChild();}
bool MenuItem(const char* label,const char* shortcut,bool selected,bool enabled){if(!g_Context)return false;std::string text=selected?"✓  ":"   ";text+=label?label:"";if(shortcut){text+="    ";text+=shortcut;}const bool locallyDisabled=!enabled&&g_DisabledDepth==0;if(locallyDisabled)g_Context->SetWidgetsEnabled(false);const bool clicked=g_Context->Button(text,28);if(locallyDisabled)g_Context->SetWidgetsEnabled(true);if(clicked)g_MenuOpen.clear();return enabled&&g_DisabledDepth==0&&clicked;}
void OpenPopup(const char* id){g_PopupOpen=id?id:"";}
bool BeginPopup(const char* id){if(!g_Context||g_PopupOpen!=(id?id:""))return false;g_Context->BeginChild(std::string("##popup-")+g_PopupOpen,260,true);return true;}
void EndPopup(){if(g_Context)g_Context->EndChild();}
bool BeginTabBar(const char* id){
    if(!g_Context)return false;
    g_TabBar=id?id:"";g_TabBarLayout={};g_TabBarLayout.Origin=GetCursorScreenPos();
    g_TabBarLayout.NextX=g_TabBarLayout.Origin.x;g_TabBarLayout.ContentY=g_TabBarLayout.Origin.y+39.0f;
    return true;
}
void EndTabBar(){
    if(g_Context){const Float2 end=g_TabBarLayout.HasActiveContent?g_TabBarLayout.ContentEnd:Float2{g_TabBarLayout.Origin.x,g_TabBarLayout.ContentY};SetCursorScreenPos(end);}
    g_TabBar.clear();g_TabBarLayout={};
}
bool BeginTabItem(const char* label,bool* open){
    if(!g_Context)return false;
    const std::string id=g_TabBar+":"+(label?label:"");
    auto& active=g_ActiveTabs[g_TabBar];
    if(open&&!*open){if(active==id)active.clear();return false;}
    SetCursorScreenPos({g_TabBarLayout.NextX,g_TabBarLayout.Origin.y});
    const bool clicked=Button(label?label:"",{130.0f,29.0f});
    const Float2 minimum=GetItemRectMin(),maximum=GetItemRectMax();
    g_TabBarLayout.NextX=maximum.x+3.0f;
    if(active.empty())active=id;
    if(clicked)active=id;
    if(active==id){
        if(DrawList* draw=GetWindowDrawList())draw->FillRect({minimum.x,maximum.y-2.0f,maximum.x-minimum.x,2.0f},Color{0.24f,0.58f,0.92f,1.0f});
        SetCursorScreenPos({g_TabBarLayout.Origin.x,g_TabBarLayout.ContentY});
        return true;
    }
    return false;
}
void EndTabItem(){if(g_Context){g_TabBarLayout.ContentEnd=GetCursorScreenPos();g_TabBarLayout.HasActiveContent=true;}}

void BeginDisabled(bool disabled){g_DisabledStack.push_back(disabled);if(disabled)++g_DisabledDepth;if(g_Context)g_Context->SetWidgetsEnabled(g_DisabledDepth==0);}
void EndDisabled(){if(g_DisabledStack.empty())return;if(g_DisabledStack.back()&&g_DisabledDepth>0)--g_DisabledDepth;g_DisabledStack.pop_back();if(g_Context)g_Context->SetWidgetsEnabled(g_DisabledDepth==0);}
void PushID(int id){g_IdStack.push_back(std::to_string(id));}
void PushID(const char* id){g_IdStack.emplace_back(id?id:"");}
void PopID(){if(!g_IdStack.empty())g_IdStack.pop_back();}
bool BeginDragDropSource(){if(!g_Context)return false;g_DragSource=g_Context->GetInput().PointerDown&&g_Context->IsLastItemHovered();return g_DragSource;}
void SetDragDropPayload(const char* type,const void* data,std::size_t size){if(!g_DragSource||!data||!size)return;g_PayloadType=type?type:"";g_PayloadData.resize(size);std::memcpy(g_PayloadData.data(),data,size);g_Payload={g_PayloadData.data(),size};}
void EndDragDropSource(){g_DragSource=false;}
bool BeginDragDropTarget(){g_DragTarget=g_Context&&g_Context->IsLastItemHovered()&&!g_PayloadData.empty();return g_DragTarget;}
const Payload* AcceptDragDropPayload(const char* type){return g_DragTarget&&g_PayloadType==(type?type:"")?&g_Payload:nullptr;}
void EndDragDropTarget(){g_DragTarget=false;}

void SameLine(float offsetFromStart,float spacing){if(g_Context)g_Context->SameLine(offsetFromStart,spacing);}
void SetNextItemWidth(float width){if(g_Context)g_Context->SetNextItemWidth(width);}
void SetCursorPosX(float x){if(g_Context)g_Context->SetCursorPosX(x);}
float GetCursorPosX(){return g_Context?g_Context->GetCursorPosX():0;}
void SetCursorScreenPos(Float2 p){if(g_Context)g_Context->SetCursorScreenPos({p.x,p.y});}
Float2 GetCursorScreenPos(){if(!g_Context)return {};const Vec2 p=g_Context->GetCursorScreenPos();return {p.X,p.Y};}
void Indent(float amount){if(g_Context)g_Context->Indent(amount);}
void Unindent(float amount){if(g_Context)g_Context->Unindent(amount);}
void SetWindowFontScale(float scale){g_FontScale=std::clamp(scale,0.5f,3.0f);}
void SetItemDefaultFocus(){}
bool IsItemHovered(){return g_Context&&g_Context->IsLastItemHovered();}
bool IsWindowFocused(){return g_Context&&g_Context->IsWindowFocused();}
bool IsWindowHovered(){return g_Context&&g_Context->IsWindowHovered();}
bool IsMouseClicked(MouseButton button){if(!g_Context)return false;const auto& i=g_Context->GetInput();return button==MouseButton::Right?i.RightPointerPressed:i.PointerPressed;}
bool IsMouseDown(MouseButton button){if(!g_Context)return false;const auto& i=g_Context->GetInput();return button==MouseButton::Right?i.RightPointerDown:i.PointerDown;}
bool IsMouseDragging(MouseButton button,float){return IsMouseDown(button)&&(std::abs(g_IO.MouseDelta.x)>0.0f||std::abs(g_IO.MouseDelta.y)>0.0f);}
bool IsKeyDown(Key key){if(!g_Context)return false;const auto code=static_cast<std::size_t>(key);const auto& i=g_Context->GetInput();return code<i.KeysDown.size()&&i.KeysDown[code];}
bool IsKeyPressed(Key key){if(!g_Context)return false;const auto code=static_cast<std::size_t>(key);const auto& i=g_Context->GetInput();return code<i.KeysPressed.size()&&i.KeysPressed[code];}
Float2 GetContentRegionAvail(){if(!g_Context)return {};const Vec2 value=g_Context->GetContentRegionAvail();return {value.X,value.Y};}
Float2 GetItemRectMin(){if(!g_Context)return {};const Vec2 value=g_Context->GetItemRectMin();return {value.X,value.Y};}
Float2 GetItemRectMax(){if(!g_Context)return {};const Vec2 value=g_Context->GetItemRectMax();return {value.X,value.Y};}
float GetWindowWidth(){return g_Context?g_Context->GetWindowWidth():0;}
float GetScrollY(){return g_Context?g_Context->GetScrollY():0;}
float GetScrollMaxY(){return g_Context?g_Context->GetScrollMaxY():0;}
void SetScrollHereY(float ratio){if(g_Context)g_Context->SetScrollHereY(ratio);}
DrawList* GetWindowDrawList(){return g_Context?&g_Context->GetDrawList():nullptr;}
Float2 CalcTextSize(const char* text){return g_Font.CalcTextSizeA(g_Style.FontSize*g_FontScale,0,0,text);}

}
