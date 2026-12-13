#include "LightEngine/Platform/Window.h"
#include "LightEngine/Core/Log.h"
#include "LightEngine/Core/Assert.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
namespace LightEngine{
    namespace{
        int s_windowCount=0;
        //规范回调
        void GLFWErrorCallback(int error, const char* description){
            LE_ASSERT(false,description);
        }
    }
    Window::Window(const LightEngine::WindowInfo& info) : m_info(info)
    {
        if (s_windowCount == 0) 
        {         
            glfwSetErrorCallback(GLFWErrorCallback);
            int ok = glfwInit(); 
            LE_ASSERT(ok==GLFW_TRUE,"glfw初始化异常");
        }
        //glfw init
        LE_ASSERT(info.Height>0&&info.Width>0,"创建窗口参数异常");


        //glfw config
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,6);
        glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
        #ifndef NDEBUG
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT,GLFW_TRUE);
        #endif
        m_Handle= glfwCreateWindow(m_info.Width,m_info.Height,m_info.Title.c_str(), nullptr, nullptr);
        LE_ASSERT(m_Handle != nullptr, "创建窗口异常");
        s_windowCount++;

        glfwMakeContextCurrent(m_Handle);
        int gladOk = gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));
        LE_ASSERT(gladOk != 0,"glfw函数地址检索异常");
        glfwSwapInterval(1);
        glViewport(0, 0, m_info.Width, m_info.Height);
    }
    Window::~Window()
    {
        if(m_Handle!=nullptr){
            glfwDestroyWindow(m_Handle);
            m_Handle= nullptr;
        }
        LE_ASSERT(s_windowCount > 0,"出现了窗口计数小于等于0但是还有窗口被析构的情况");
        s_windowCount--;
        if (s_windowCount == 0)
        {
            glfwTerminate();
        }
    }
}