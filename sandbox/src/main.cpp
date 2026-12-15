#include "LightEngine/Version.h"
#include "LightEngine/Core/Log.h"
#include "LightEngine/Core/Assert.h"
#include "LightEngine/Platform/Window.h"

int main()
{
    LightEngine::Log::Init();
    LE_CORE_INFO("LightEngine Sandbox starting...");

    {
        LightEngine::WindowInfo info{};
        info.Title = "LightEngine Sandbox";
        info.Width = 1280;
        info.Height = 720;

        LightEngine::Window window(info);
        while (window.IsActive())
        {
            window.Clear(0.12f, 0.16f, 0.22f, 1.0f);
            window.SwapBuffers();
            window.PollEvents();
        }
    }

    LE_CORE_INFO("LightEngine Sandbox shutting down...");
    LightEngine::Log::Shutdown();
    return 0;
}
