#include"../Include/SSB/Events/EventManager.h"

namespace SSB::Events
{
	EventManager::EventManager() = default;

	void EventManager::PollEvents()
	{
		SDL_Event event;

		while (SDL_PollEvent(&event))
			ProcessEvent(event);
	}

	void EventManager::ProcessEvent(const SDL_Event& event)
	{
		if (event.type == SDL_EVENT_QUIT)
			m_quitRequested = true;
	}

	void EventManager::Reset() noexcept
	{
		m_quitRequested = false;
	}

	bool EventManager::IsQuitRequested() const
	{
		return m_quitRequested;
	}
}
