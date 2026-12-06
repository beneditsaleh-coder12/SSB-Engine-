#pragma once

#ifdef SSB_RESOURCES_BUILD
#define SSB_RESOURCES_API __declspec(dllexport)
#else
#define SSB_RESOURCES_API __declspec(dllimport)
#endif
