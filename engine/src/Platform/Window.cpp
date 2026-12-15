#include "LightEngine/Platform/Window.h"
#include "LightEngine/Core/Log.h"
#include "LightEngine/Core/Assert.h"
#include <cstdlib>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
namespace LightEngine{
    namespace{
        int s_windowCount=0;
        //规范回调
        void GLFWErrorCallback(int error, const char* description)
        {
            LE_CORE_ERR("GLFW Error ({}): {}", error, description ? description : "Unknown");
        }

        const char* SafeGLString(GLenum name)
        {
            const GLubyte* str = glGetString(name);
            return str ? reinterpret_cast<const char*>(str) : "Unknown";
        }

        #ifndef NDEBUG
        void APIENTRY GLDebugCallback(
            GLenum /*source*/,
            GLenum /*type*/,
            GLuint id,
            GLenum severity,
            GLsizei /*length*/,
            const GLchar* message,
            const void* /*userParam*/)
        {
            if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
            {
                return;
            }

            const char* msg = message ? message : "Unknown";
            switch (severity)
            {
                case GL_DEBUG_SEVERITY_HIGH:
                    LE_CORE_ERR("OpenGL Debug [HIGH] ({}): {}", id, msg);
                    break;
                case GL_DEBUG_SEVERITY_MEDIUM:
                    LE_CORE_WARN("OpenGL Debug [MEDIUM] ({}): {}", id, msg);
                    break;
                case GL_DEBUG_SEVERITY_LOW:
                    LE_CORE_INFO("OpenGL Debug [LOW] ({}): {}", id, msg);
                    break;
                default:
                    LE_CORE_TRACE("OpenGL Debug ({}): {}", id, msg);
                    break;
            }
        }
        #endif
    }
    Window::Window(const LightEngine::WindowInfo& info) : m_info(info)
    {
        if (s_windowCount == 0) 
        {         
            glfwSetErrorCallback(GLFWErrorCallback);
            if (glfwInit() != GLFW_TRUE)
            {
                LE_CORE_CRITICAL("GLFW initialization failed");
                std::abort();
            }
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
        if (m_Handle == nullptr)
        {
            LE_CORE_CRITICAL("GLFW window creation failed ({}x{})", m_info.Width, m_info.Height);
            if (s_windowCount == 0)
            {
                glfwTerminate();
            }
            std::abort();
        }
        s_windowCount++;

        glfwMakeContextCurrent(m_Handle);
        if (gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)) == 0)
        {
            LE_CORE_CRITICAL("Failed to initialize GLAD OpenGL 4.6 loader");
            glfwDestroyWindow(m_Handle);
            m_Handle = nullptr;
            s_windowCount--;
            if (s_windowCount == 0)
            {
                glfwTerminate();
            }
            std::abort();
        }

        LE_CORE_INFO("OpenGL Context Initialized:");
        LE_CORE_INFO("  Vendor  : {}", SafeGLString(GL_VENDOR));
        LE_CORE_INFO("  Renderer: {}", SafeGLString(GL_RENDERER));
        LE_CORE_INFO("  Version : {}", SafeGLString(GL_VERSION));

        #ifndef NDEBUG
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(GLDebugCallback, nullptr);
        #endif

        glfwSetWindowUserPointer(m_Handle,this);
        glfwSetFramebufferSizeCallback(m_Handle,Window::OnBufferSizeChange);

        glfwSwapInterval(1);
        glfwGetFramebufferSize(m_Handle, &m_info.Width, &m_info.Height);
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
    bool Window::IsActive() const{
        LE_ASSERT(m_Handle != nullptr, "Handle 未正常初始化");
        return glfwWindowShouldClose(m_Handle)==GLFW_FALSE;
    }
    int Window::GetWidth() const{
        return m_info.Width;
    }
    int Window::GetHeight() const{
        return m_info.Height;
    }
    void Window::PollEvents(){
        glfwPollEvents();
    }
    void Window::SwapBuffers(){
        LE_ASSERT(m_Handle != nullptr, "Handle 未正常初始化");
        glfwSwapBuffers(m_Handle);
    }
    void Window::Clear(float r,float g, float b, float a){
        glClearColor(r,g,b,a);
        glClear(GL_COLOR_BUFFER_BIT);
    }
    void Window::OnBufferSizeChange(GLFWwindow* window, int width, int height)
    {
        void* ptr = glfwGetWindowUserPointer(window);
        Window* self = static_cast<Window*>(ptr);
        LE_ASSERT(self != nullptr, "GLFW WindowUserPointer 未绑定 Window 实例");

        self->m_info.Width = width;
        self->m_info.Height = height;
        if (width > 0 && height > 0)
        {
            glViewport(0, 0, width, height);
        }
    }

}