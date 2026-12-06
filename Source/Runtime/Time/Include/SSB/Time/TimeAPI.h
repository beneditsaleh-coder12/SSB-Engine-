#pragma once

#ifdef SSB_TIME_BUILD
#define SSB_TIME_API __declspec(dllexport)
#else
#define SSB_TIME_API __declspec(dllimport)
#endif
