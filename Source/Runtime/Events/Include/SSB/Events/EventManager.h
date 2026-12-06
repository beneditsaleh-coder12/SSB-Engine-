#pragma once 

#include"EventsAPI.h"

#include<SDL3/SDL.h>

namespace SSB::Events
{
	class SSB_EVENTS_API EventManager
	{
	public:
		EventManager();
		~EventManager() = default;

		EventManager(const EventManager&) = delete;
		EventManager& operator=(const EventManager&) = delete;

		void PollEvents();
		void ProcessEvent(const SDL_Event& event);
		void Reset() noexcept;

		bool IsQuitRequested() const;

	private:
		bool m_quitRequested{ false };
	};
}
