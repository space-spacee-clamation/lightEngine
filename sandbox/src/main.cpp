#include "LightEngine/Version.h"
#include "LightEngine/Core/Log.h"
#include "LightEngine/Core/Assert.h"
int main() {
    LightEngine::Log::Init();
    LE_CORE_DEBUG("Debug");
    LE_ASSERT(1+1==2,"Must True");
    // LE_ASSERT(false, "Testing assert with value {}", 42);
    LightEngine::Log::Shutdown();
}
