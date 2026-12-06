#pragma once

#ifdef SSB_AI_BUILD
#define SSB_AI_API __declspec(dllexport)
#else
#define SSB_AI_API __declspec(dllimport)
#endif
