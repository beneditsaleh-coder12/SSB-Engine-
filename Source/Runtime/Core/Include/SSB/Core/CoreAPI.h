#pragma once

#ifdef SSB_CORE_BUILD

#define SSB_CORE_API __declspec(dllexport)

#else

#define SSB_CORE_API __declspec(dllimport)

#endif 
