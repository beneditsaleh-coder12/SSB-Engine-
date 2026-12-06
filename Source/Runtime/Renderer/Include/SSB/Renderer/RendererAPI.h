#pragma once

#ifdef SSB_RENDERER_BUILD

#define SSB_RENDERER_API __declspec(dllexport)

#else

#define SSB_RENDERER_API __declspec(dllimport)

#endif 