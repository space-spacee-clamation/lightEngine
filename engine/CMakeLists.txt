add_library(LightEngine STATIC
    src/Version.cpp
    src/Core/Log.cpp
    src/Core/Time.cpp
    src/Platform/Window.cpp
)

add_library(LightEngine::Engine ALIAS LightEngine)

target_include_directories(LightEngine
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# 架构防火墙：
# - glfw 和 glad 仅 PRIVATE 链接到引擎内部，上层 Sandbox / Editor 无法直接 #include GLFW 或 OpenGL
# - glm 和 spdlog 先 PUBLIC 暴露，方便开发期使用
target_link_libraries(LightEngine
    PUBLIC
        glm::glm
        spdlog::spdlog
    PRIVATE
        glfw
        glad
        LightEngineBuildOptions
)

if(WIN32)
    target_link_libraries(LightEngine PRIVATE opengl32)
endif()
