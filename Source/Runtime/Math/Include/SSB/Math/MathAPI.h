#pragma once

#ifdef SSB_MATH_BUILD
#define SSB_MATH_API __declspec(dllexport)
#else
#define SSB_MATH_API __declspec(dllimport)
#endif
