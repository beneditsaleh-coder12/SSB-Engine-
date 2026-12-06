#pragma once

#include"InputAPI.h"
#include "TouchSystem.h"

#include<array>
#include<cstddef>

enum class MouseButton : std::size_t { Left = 0, Middle, Right, X1, X2, Count };
struct MousePosition { float X = 0.0f; float Y = 0.0f; };

union SDL_Event;

enum class Key : std::size_t
{
	Unknown = 0,

	F1,F2,F3,F4,F5,

	A,B,C,D,E,F,G,H,I,J,K,L,M,N,O,P,Q,R,S,T,U,V,W,X,Y,Z,

	Space,Escape,Entrer,Tab,Backspace,

	Left,Rigth,Up,Down,

	Count
};

class SSB_INPUT_API Input
{
public:
	Input();
	~Input() = default;

	Input(const Input&) = delete;
	Input& operator=(const Input&) = delete;

	bool Initialize();

	void ProcessEvent(const SDL_Event& event);
	void Update();

	bool IsKeyPressed(Key key) const;
	bool IsKeyHeld(Key key) const;
	bool IsKeyReleased(Key key) const;
	bool IsMouseButtonPressed(MouseButton button) const;
	bool IsMouseButtonHeld(MouseButton button) const;
	bool IsMouseButtonReleased(MouseButton button) const;
	[[nodiscard]] MousePosition GetMousePosition() const noexcept;
	[[nodiscard]] MousePosition GetMouseDelta() const noexcept;
	[[nodiscard]] float GetMouseWheelDelta() const noexcept;
	[[nodiscard]] SSB::Input::TouchSystem& GetTouchSystem() noexcept { return m_touch; }
	[[nodiscard]] const SSB::Input::TouchSystem& GetTouchSystem() const noexcept { return m_touch; }

private:
	static constexpr std::size_t KEY_COUNT = static_cast<std::size_t>(Key::Count);
	static constexpr std::size_t MOUSE_BUTTON_COUNT = static_cast<std::size_t>(MouseButton::Count);

	std::array<bool, KEY_COUNT> m_currentKeys;
	std::array<bool, KEY_COUNT> m_previousKeys;
	std::array<bool, MOUSE_BUTTON_COUNT> m_currentMouseButtons{};
	std::array<bool, MOUSE_BUTTON_COUNT> m_previousMouseButtons{};
	MousePosition m_mousePosition{};
	MousePosition m_previousMousePosition{};
	float m_mouseWheelDelta = 0.0f;
	SSB::Input::TouchSystem m_touch{};

	static Key ConvertScancode(int scancode);
};
