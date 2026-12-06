#pragma once

#ifdef SSB_LOGGER_BUILD

#define SSB_LOGGER_API __declspec(dllexport)

#else

#define SSB_LOGGER_API __declspec(dllimport)

#endif 