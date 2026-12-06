#pragma once

#ifdef SSB_EVENTS_BUILD

#define SSB_EVENTS_API __declspec(dllexport)

#else

#define SSB_EVENTS_API __declspec(dllimport)

#endif 
