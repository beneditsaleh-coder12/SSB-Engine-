#pragma once

#ifdef SSB_PLATFORM_BUILD

#define SSB_PLATFORM_API __declspec(dllexport)

#else

#define SSB_PLATFORM_API __declspec(dllimport)

#endif 