#pragma once

#ifdef SSB_WINDOW_BUILD

#define SSB_WINDOW_API __declspec(dllexport)

#else

#define SSB_WINDOW_API __declspec(dllimport)

#endif 