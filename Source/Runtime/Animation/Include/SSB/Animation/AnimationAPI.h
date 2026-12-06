#pragma once

#ifdef SSB_ANIMATION_BUILD
#define SSB_ANIMATION_API __declspec(dllexport)
#else
#define SSB_ANIMATION_API __declspec(dllimport)
#endif
