#include "LightEngine/Version.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <spdlog/spdlog.h>

namespace LightEngine {

void VerifyEnvironmentSmokeTest() {
    spdlog::info("LightEngine environment check OK! C++ standard = {}", __cplusplus);
    spdlog::info("GLFW version: {}", glfwGetVersionString());

    const glm::vec3 v{1.0f, 2.0f, 3.0f};
    spdlog::info("GLM check: ({}, {}, {})", v.x, v.y, v.z);

    // 验证 GLAD 符号成功链接（不创建窗口，仅检查函数指针存在）
    const bool gladLinked = (gladLoadGLLoader != nullptr);
    spdlog::info("GLAD (OpenGL 4.6 Core) linked: {}", gladLinked);
}

} // namespace LightEngine
