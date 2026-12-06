#pragma once

#ifdef SSB_PHYSICS_BUILD
#define SSB_PHYSICS_API __declspec(dllexport)
#else
#define SSB_PHYSICS_API __declspec(dllimport)
#endif
