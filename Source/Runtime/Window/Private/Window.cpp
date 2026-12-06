#include "SSB/Window/Window.h"
#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <string>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace {
constexpr wchar_t WindowClassName[] = L"SSBEngineNativeWindow";
LRESULT CALLBACK SSBWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    return DefWindowProcW(hwnd,message,wParam,lParam);
}
std::wstring ToWide(const char* text) {
    if(!text||!*text)return {};
    const int length=MultiByteToWideChar(CP_UTF8,0,text,-1,nullptr,0);
    if(length<=1)return {};
    std::wstring result(static_cast<std::size_t>(length),L'\0');
    MultiByteToWideChar(CP_UTF8,0,text,-1,result.data(),length);
    result.pop_back();
    return result;
}
bool RegisterSSBWindowClass() {
    static bool registered=false;
    if(registered)return true;
    WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.style=CS_HREDRAW|CS_VREDRAW|CS_OWNDC;
    wc.lpfnWndProc=SSBWindowProc;wc.hInstance=GetModuleHandleW(nullptr);
    wc.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));wc.hbrBackground=nullptr;wc.lpszClassName=WindowClassName;
    if(!RegisterClassExW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return false;
    registered=true;return true;
}
HWND CreateNativeWindow(const char* title,int width,int height,bool resizable,bool maximized) {
    if(!RegisterSSBWindowClass())return nullptr;
    const std::wstring wideTitle=ToWide(title);
    DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    if(resizable)style|=WS_THICKFRAME|WS_MAXIMIZEBOX;
    RECT rect{0,0,width,height};
    if(!AdjustWindowRectEx(&rect,style,FALSE,0))return nullptr;
    HWND hwnd=CreateWindowExW(0,WindowClassName,wideTitle.c_str(),style,
        CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,
        nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(!hwnd)return nullptr;
    HDC dc=GetDC(hwnd);
    PIXELFORMATDESCRIPTOR pfd{};pfd.nSize=sizeof(pfd);pfd.nVersion=1;
    pfd.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;
    pfd.iPixelType=PFD_TYPE_RGBA;pfd.cColorBits=32;pfd.cAlphaBits=8;pfd.cDepthBits=24;
    pfd.cStencilBits=8;pfd.iLayerType=PFD_MAIN_PLANE;
    const int format=ChoosePixelFormat(dc,&pfd);
    const bool pixelFormatReady=format!=0&&SetPixelFormat(dc,format,&pfd);
    ReleaseDC(hwnd,dc);
    if(!pixelFormatReady){DestroyWindow(hwnd);return nullptr;}
    ShowWindow(hwnd,maximized?SW_MAXIMIZE:SW_SHOW);
    UpdateWindow(hwnd);
    return hwnd;
}
}
#endif

Window::Window():m_window(nullptr),m_glContext(nullptr),m_width(0),m_height(0),m_platformWindow(nullptr){}
Window::~Window(){Destroy();}

bool Window::Create(const char* title,int width,int height,bool resizable,bool maximized,
    int glMajor,int glMinor,bool vsync) {
    if(!title||!*title||width<=0||height<=0||m_window)return false;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,glMajor);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,glMinor);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE,8);

    SDL_WindowFlags flags=SDL_WINDOW_OPENGL;
    if(resizable)flags|=SDL_WINDOW_RESIZABLE;
    if(maximized)flags|=SDL_WINDOW_MAXIMIZED;

#if defined(_WIN32)
    HWND native=CreateNativeWindow(title,width,height,resizable,maximized);
    if(!native)return false;
    SDL_PropertiesID properties=SDL_CreateProperties();
    if(!properties){DestroyWindow(native);return false;}
    SDL_SetPointerProperty(properties,SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER,native);
    SDL_SetStringProperty(properties,SDL_PROP_WINDOW_CREATE_TITLE_STRING,title);
    SDL_SetNumberProperty(properties,SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER,width);
    SDL_SetNumberProperty(properties,SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER,height);
    SDL_SetNumberProperty(properties,SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER,flags);
    m_window=SDL_CreateWindowWithProperties(properties);
    SDL_DestroyProperties(properties);
    if(!m_window){DestroyWindow(native);return false;}
    m_platformWindow=native;
#else
    m_window=SDL_CreateWindow(title,width,height,flags);
    if(!m_window)return false;
#endif

    m_glContext=SDL_GL_CreateContext(m_window);
    if(!m_glContext||!SDL_GL_MakeCurrent(m_window,m_glContext)||
        !gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress))) {
        Destroy();
        return false;
    }
    SDL_GL_SetSwapInterval(vsync?1:0);
    SDL_GetWindowSize(m_window,&m_width,&m_height);
    return true;
}

void Window::Destroy() {
    if(m_glContext){SDL_GL_DestroyContext(m_glContext);m_glContext=nullptr;}
    if(m_window){SDL_DestroyWindow(m_window);m_window=nullptr;}
#if defined(_WIN32)
    if(m_platformWindow){DestroyWindow(static_cast<HWND>(m_platformWindow));m_platformWindow=nullptr;}
#else
    m_platformWindow=nullptr;
#endif
    m_width=m_height=0;
}

bool Window::IsOpen()const{return m_window!=nullptr;}
int Window::GetWidth()const{int w=m_width,h=m_height;if(m_window)SDL_GetWindowSize(m_window,&w,&h);return w;}
int Window::GetHeight()const{int w=m_width,h=m_height;if(m_window)SDL_GetWindowSize(m_window,&w,&h);return h;}
void Window::SwapBuffers()const{if(m_window)SDL_GL_SwapWindow(m_window);}
void Window::SetTitle(const char* title){if(!title||!m_window)return;SDL_SetWindowTitle(m_window,title);
#if defined(_WIN32)
    if(m_platformWindow){const auto wide=ToWide(title);SetWindowTextW(static_cast<HWND>(m_platformWindow),wide.c_str());}
#endif
}
void Window::GetDrawableSize(int* width,int* height)const{if(m_window)SDL_GetWindowSizeInPixels(m_window,width,height);else{if(width)*width=0;if(height)*height=0;}}
SDL_Window* Window::GetNativeWindow()const noexcept{return m_window;}
SDL_GLContext Window::GetGLContext()const noexcept{return m_glContext;}
