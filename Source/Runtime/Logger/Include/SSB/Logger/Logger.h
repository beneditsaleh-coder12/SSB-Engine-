#pragma once

#include"LoggerAPI.h"
#include<string_view>

namespace SSB::Logger
{
	enum class LogLevel
	{
		info,
		warning,
		error,
	};

	SSB_LOGGER_API void Log(std::string_view message);
	SSB_LOGGER_API void Info(std::string_view message);
	SSB_LOGGER_API void Warning(std::string_view message);
	SSB_LOGGER_API void Error(std::string_view message);
}