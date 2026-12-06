#pragma once

#ifdef SSB_MEMORY_BUILD
#define SSB_MEMORY_API __declspec(dllexport)
#else
#define SSB_MEMORY_API __declspec(dllimport)
#endif
