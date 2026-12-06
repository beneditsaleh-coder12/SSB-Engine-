#pragma once

#if defined(_WIN32)
#  if defined(SSB_SCRIPTING_BUILD)
#    define SSB_SCRIPTING_API __declspec(dllexport)
#  else
#    define SSB_SCRIPTING_API __declspec(dllimport)
#  endif
#else
#  define SSB_SCRIPTING_API __attribute__((visibility("default")))
#endif
