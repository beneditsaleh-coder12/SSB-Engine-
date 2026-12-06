#pragma once

#ifdef SSB_CAMERA_BUILD
#define SSB_CAMERA_API __declspec(dllexport)
#else
#define SSB_CAMERA_API __declspec(dllimport)
#endif
