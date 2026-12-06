#include"../Include/SSB/Logger/Logger.h"

#include<iostream>

namespace SSB::Logger
{
	void Log(LogLevel level, std::string_view message)
	{
		switch (level)
		{
		case LogLevel::info:
			std::cout << "[INFO]";
			break;

		case LogLevel::warning:
			std::cout << "[WARNING]";
			break;

		case LogLevel::error:
			std::cout << "[ERROR]";
			break;
		}

		if (level == LogLevel::error)
		{
			std::cerr << message << std::endl;
		}
		else
		{
			std::cout << message << std::endl;
		}
	}

	void Info(std::string_view message)
	{
		Log(LogLevel::info, message);
	}
	void Warning(std::string_view message)
	{
		Log(LogLevel::warning, message);
	}
	void Error(std::string_view message)
	{
		Log(LogLevel::error, message);
	}
}