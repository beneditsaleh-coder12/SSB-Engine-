#pragma once 

#include "WindowAPI.h"
#include<SDL3/SDL_video.h>

struct SDL_Window;

class SSB_WINDOW_API Window
{
public:
	Window();
	~Window();

	Window(const Window&) = delete;
	Window& operator =(const Window&) = delete;

	bool Create(const char* title, int width, int height, bool resizable = true,
		bool maximized = false, int glMajor = 3, int glMinor = 3, bool vsync = true);

	void Destroy();

	bool IsOpen() const;

	int GetWidth() const;
	int GetHeight() const;
	void SwapBuffers() const;
	void SetTitle(const char* title);
	void GetDrawableSize(int* width, int* height) const;
	[[nodiscard]] SDL_Window* GetNativeWindow() const noexcept;
	[[nodiscard]] SDL_GLContext GetGLContext() const noexcept;

private:
	SDL_Window* m_window;
	SDL_GLContext m_glContext;
	int m_width;
	int m_height;
	void* m_platformWindow;

};
