#pragma once

#ifdef SSB_AUDIO_BUILD
#define SSB_AUDIO_API __declspec(dllexport)
#else
#define SSB_AUDIO_API __declspec(dllimport)
#endif
