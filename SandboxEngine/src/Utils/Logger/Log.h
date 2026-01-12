#pragma once
#include <iostream>

#include <spdlog/logger.h>
#include <spdlog/spdlog.h>
#include "spdlog/sinks/stdout_color_sinks.h"

#define LOG_INFO(...) Log::logger()->info(__VA_ARGS__)
#define LOG_WARN(...) Log::logger()->warn(__VA_ARGS__)
#define LOG_ERROR(...) Log::logger()->error(__VA_ARGS__)
#define LOG_CRITICAL(...) Log::logger()->critical(__VA_ARGS__)
#define LOG_TRACE(...) Log::logger()->trace(__VA_ARGS__)

class Log
{
public:
	static void init();

	static std::shared_ptr<spdlog::logger> logger();
};