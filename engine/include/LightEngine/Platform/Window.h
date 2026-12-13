#pragma once
#include <string>

struct GLFWwindow;

namespace LightEngine
{
    struct WindowInfo
    {
        std::string Title="LightEngineDefaltWindow";
        int Width=1920;
        int Height=1080;
    };

    class Window
    {
        public:
        //Init 
        explicit Window(const WindowInfo& info);
        ~Window();
        bool IsActive();
        int GetWidth();
        int GetHeight();
        // 独占 OS 窗口与 GL 上下文：禁止拷贝，也禁止移动
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

        void PollEvents();
        //public func
        void SwapBuffers();
        //Debug USE
        void Clear(float r,float g, float b, float a);

        private:
        WindowInfo m_info;
        GLFWwindow* m_Handle;
    }; 
}