#pragma once

#ifdef SSB_ENGINE_BUILD

#define SSB_ENGINE_API __declspec(dllexport)

#else

#define SSB_ENGINE_API __declspec(dllimport)

#endif 