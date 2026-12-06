#pragma once

#ifdef SSB_JOBS_BUILD
#define SSB_JOBS_API __declspec(dllexport)
#else
#define SSB_JOBS_API __declspec(dllimport)
#endif
