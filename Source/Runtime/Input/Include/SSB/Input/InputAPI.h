#pragma once

#ifdef SSB_INPUT_BUILD

#define SSB_INPUT_API __declspec(dllexport)

#else

#define SSB_INPUT_API __declspec(dllimport)

#endif 