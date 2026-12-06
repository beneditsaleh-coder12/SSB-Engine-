#pragma once
#ifdef SSB_LIGHTING_BUILD
#define SSB_LIGHTING_API __declspec(dllexport)
#else
#define SSB_LIGHTING_API __declspec(dllimport)
#endif
