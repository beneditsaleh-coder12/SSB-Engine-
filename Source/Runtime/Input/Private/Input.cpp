#include"../Include/SSB/Input/Input.h"

#include<SDL3/SDL.h>

Input::Input() : m_currentKeys{} , m_previousKeys{}
{

}


bool Input::Initialize()
{
	m_touch.Reset();
	m_currentKeys.fill(false);
	m_previousKeys.fill(false);
	m_currentMouseButtons.fill(false);
	m_previousMouseButtons.fill(false);
	m_mousePosition = {};
	m_previousMousePosition = {};
	m_mouseWheelDelta = 0.0f;

	return true;
}

void Input::ProcessEvent(const SDL_Event& event)
{
	m_touch.ProcessEvent(event);
	if (event.type == SDL_EVENT_MOUSE_MOTION)
	{
		m_mousePosition = { event.motion.x, event.motion.y };
	}
	else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN || event.type == SDL_EVENT_MOUSE_BUTTON_UP)
	{
		const auto indexForButton = [](Uint8 button) -> std::size_t {
			switch (button) {
			case SDL_BUTTON_LEFT: return static_cast<std::size_t>(MouseButton::Left);
			case SDL_BUTTON_MIDDLE: return static_cast<std::size_t>(MouseButton::Middle);
			case SDL_BUTTON_RIGHT: return static_cast<std::size_t>(MouseButton::Right);
			case SDL_BUTTON_X1: return static_cast<std::size_t>(MouseButton::X1);
			case SDL_BUTTON_X2: return static_cast<std::size_t>(MouseButton::X2);
			default: return MOUSE_BUTTON_COUNT;
			}
		};
		const std::size_t index = indexForButton(event.button.button);
		if (index < MOUSE_BUTTON_COUNT) m_currentMouseButtons[index] = event.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
		m_mousePosition = { event.button.x, event.button.y };
	}
	else if (event.type == SDL_EVENT_MOUSE_WHEEL)
	{
		m_mouseWheelDelta += event.wheel.y;
	}
	else if (event.type == SDL_EVENT_KEY_DOWN)
	{
		const Key key = ConvertScancode(static_cast<int>(event.key.scancode));

		const std::size_t index = static_cast<std::size_t>(key);

		if (index < KEY_COUNT)
		{
			m_currentKeys[index] = true;
		}
	}

	else if (event.type == SDL_EVENT_KEY_UP)
	{
		const Key key = ConvertScancode(static_cast<int>(event.key.scancode));

		const std::size_t index = static_cast<std::size_t>(key);

		if (index < KEY_COUNT)
		{
			m_currentKeys[index] = false;
		}
	}
	
}
void Input::Update()
{
	m_touch.BeginFrame();
	m_previousKeys = m_currentKeys;
	m_previousMouseButtons = m_currentMouseButtons;
	m_previousMousePosition = m_mousePosition;
	m_mouseWheelDelta = 0.0f;
}

bool Input::IsMouseButtonPressed(MouseButton button) const
{
	const auto i = static_cast<std::size_t>(button);
	return i < MOUSE_BUTTON_COUNT && m_currentMouseButtons[i] && !m_previousMouseButtons[i];
}
bool Input::IsMouseButtonHeld(MouseButton button) const
{
	const auto i = static_cast<std::size_t>(button);
	return i < MOUSE_BUTTON_COUNT && m_currentMouseButtons[i];
}
bool Input::IsMouseButtonReleased(MouseButton button) const
{
	const auto i = static_cast<std::size_t>(button);
	return i < MOUSE_BUTTON_COUNT && !m_currentMouseButtons[i] && m_previousMouseButtons[i];
}
MousePosition Input::GetMousePosition() const noexcept { return m_mousePosition; }
MousePosition Input::GetMouseDelta() const noexcept
{
	return { m_mousePosition.X - m_previousMousePosition.X, m_mousePosition.Y - m_previousMousePosition.Y };
}
float Input::GetMouseWheelDelta() const noexcept { return m_mouseWheelDelta; }

bool Input::IsKeyPressed(Key key) const
{
	
    const std::size_t index = static_cast<std::size_t>(key);

	if (index >= KEY_COUNT)
		{
			return false;
		}
	return m_currentKeys[index] && !m_previousKeys[index];
	
}
bool Input::IsKeyHeld(Key key) const
{
	const std::size_t index = static_cast<std::size_t>(key);

	if (index >= KEY_COUNT)
	{
		return false;
	}
	return m_currentKeys[index] ;
}
bool Input::IsKeyReleased(Key key) const
{
	const std::size_t index = static_cast<std::size_t>(key);

	if (index >= KEY_COUNT)
	{
		return false;
	}
	return !m_currentKeys[index] && m_previousKeys[index];
}
Key Input::ConvertScancode(int scancode)
{
	switch (static_cast<SDL_Scancode>(scancode))
	{
	case SDL_SCANCODE_A:
		return Key::A;
	case SDL_SCANCODE_B:
		return Key::B;
	case SDL_SCANCODE_C:
		return Key::C;
	case SDL_SCANCODE_D:
		return Key::D;
	case SDL_SCANCODE_E:
		return Key::E;
	case SDL_SCANCODE_F:
		return Key::F;
	case SDL_SCANCODE_G:
		return Key::G;
	case SDL_SCANCODE_H:
		return Key::H;
	case SDL_SCANCODE_I:
		return Key::I;
	case SDL_SCANCODE_J:
		return Key::J;
	case SDL_SCANCODE_K:
		return Key::K;
	case SDL_SCANCODE_L:
		return Key::L;
	case SDL_SCANCODE_M:
		return Key::M;
	case SDL_SCANCODE_N:
		return Key::N;
	case SDL_SCANCODE_O:
		return Key::O;
	case SDL_SCANCODE_P:
		return Key::P;
	case SDL_SCANCODE_Q:
		return Key::Q;
	case SDL_SCANCODE_R:
		return Key::R;
	case SDL_SCANCODE_S:
		return Key::S;
	case SDL_SCANCODE_T:
		return Key::T;
	case SDL_SCANCODE_U:
		return Key::U;
	case SDL_SCANCODE_V:
		return Key::V;
	case SDL_SCANCODE_W:
		return Key::W;
	case SDL_SCANCODE_X:
		return Key::X;
	case SDL_SCANCODE_Y:
		return Key::Y;
	case SDL_SCANCODE_Z:
		return Key::Z;



	case SDL_SCANCODE_SPACE:
		return Key::Space;
	case SDL_SCANCODE_ESCAPE:
		return Key::Escape;
	case SDL_SCANCODE_RETURN:
		return Key::Entrer;
	case SDL_SCANCODE_TAB:
		return Key::Tab;
	case SDL_SCANCODE_BACKSPACE:
		return Key::Backspace;

	case SDL_SCANCODE_LEFT:
		return Key::Left;
	case SDL_SCANCODE_RIGHT:
		return Key::Rigth;
	case SDL_SCANCODE_UP:
		return Key::Up;
	case SDL_SCANCODE_DOWN:
		return Key::Down;

	case SDL_SCANCODE_F1:
		return Key::F1;
	case SDL_SCANCODE_F2:
		return Key::F2;
	case SDL_SCANCODE_F3:
		return Key::F3;
	case SDL_SCANCODE_F4:
		return Key::F4;
	case SDL_SCANCODE_F5:
		return Key::F5;

	default:
		return Key::Unknown;
	}
}
