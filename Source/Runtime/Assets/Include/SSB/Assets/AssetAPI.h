#pragma once

#ifdef SSB_ASSETS_BUILD
#define SSB_ASSETS_API __declspec(dllexport)
#else
#define SSB_ASSETS_API __declspec(dllimport)
#endif
