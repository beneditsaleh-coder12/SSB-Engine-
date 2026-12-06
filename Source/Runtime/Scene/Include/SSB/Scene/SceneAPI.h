#pragma once

#ifdef SSB_SCENE_BUILD
#define SSB_SCENE_API __declspec(dllexport)
#else
#define SSB_SCENE_API __declspec(dllimport)
#endif
