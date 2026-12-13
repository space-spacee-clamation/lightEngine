#pragma once

#include <memory>
#include <spdlog/spdlog.h>

namespace LightEngine{
    class Log
    {
        Log() = delete;
        public:
        static void Init();
        static void Shutdown(); 

        static spdlog::logger& GetSystemLogger();
        static spdlog::logger& GetGameLogger();

        private:
        static std::shared_ptr<spdlog::logger> s_SystemLogger;
        static std::shared_ptr<spdlog::logger> s_GameLogger;
    };
}

#define LE_CORE_INFO(...) ::LightEngine::Log::GetSystemLogger().info(__VA_ARGS__)
#define LE_CORE_TRACE(...) ::LightEngine::Log::GetSystemLogger().trace(__VA_ARGS__)
#define LE_CORE_DEBUG(...) ::LightEngine::Log::GetSystemLogger().debug(__VA_ARGS__)
#define LE_CORE_WARN(...) ::LightEngine::Log::GetSystemLogger().warn(__VA_ARGS__)
#define LE_CORE_ERR(...) ::LightEngine::Log::GetSystemLogger().error(__VA_ARGS__)
#define LE_CORE_CRITICAL(...) ::LightEngine::Log::GetSystemLogger().critical(__VA_ARGS__)

#define LE_INFO(...) ::LightEngine::Log::GetGameLogger().info(__VA_ARGS__)
#define LE_TRACE(...) ::LightEngine::Log::GetGameLogger().trace(__VA_ARGS__)
#define LE_DEBUG(...) ::LightEngine::Log::GetGameLogger().debug(__VA_ARGS__)
#define LE_WARN(...) ::LightEngine::Log::GetGameLogger().warn(__VA_ARGS__)
#define LE_ERR(...) ::LightEngine::Log::GetGameLogger().error(__VA_ARGS__)
#define LE_CRITICAL(...) ::LightEngine::Log::GetGameLogger().critical(__VA_ARGS__)
