#include "Log.h"

void Log::init()
{
    spdlog::stdout_color_mt("Engine");
}

std::shared_ptr<spdlog::logger> Log::logger()
{
    return spdlog::get("Engine");
}
