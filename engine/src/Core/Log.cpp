#include "LightEngine/Core/Log.h"
#include <spdlog/sinks/stdout_color_sinks.h>
#include <cassert>
namespace LightEngine
{
    std::shared_ptr<spdlog::logger> Log::s_SystemLogger= nullptr;
    std::shared_ptr<spdlog::logger> Log::s_GameLogger= nullptr;

namespace {
    constexpr const char* kCoreDefaultPattern = "[%T::%e] [%n] [%^%l%$]: %v";
    // 只有当前 .cpp 看得到，绝不会和其他 .cpp 发生链接名字冲突
    constexpr const char* kGameDefaultPattern = "[%T::%e] [%n] [%^%l%$]: %v";
}

    void Log::Init(){
        if(s_SystemLogger != nullptr){return;}
        s_SystemLogger = spdlog::stdout_color_mt("System");
        s_SystemLogger->set_pattern(kCoreDefaultPattern);
        s_GameLogger = spdlog::stdout_color_mt("Game");
        s_GameLogger->set_pattern(kGameDefaultPattern);
        s_SystemLogger->set_level(spdlog::level::trace);
        s_GameLogger->set_level(spdlog::level::trace);
    }
    void Log::Shutdown()
    {
        s_SystemLogger = nullptr;
        s_GameLogger = nullptr;
        spdlog::shutdown();
    }
    spdlog::logger& Log::GetGameLogger(){
        assert(s_GameLogger != nullptr && "Log::Init() must be called before logging!");
        return *s_GameLogger;
    }

    spdlog::logger& Log::GetSystemLogger(){
        assert(s_SystemLogger != nullptr && "Log::Init() must be called before logging!");
        return *s_SystemLogger;
    }
}