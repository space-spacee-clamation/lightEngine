#pragma once
#include "LightEngine/Core/Log.h"

#if defined(_MSC_VER)
    #define LE_DEBUGBREAK() __debugbreak()
#elif defined(__clang__) || defined(__GNUC__)
    #define LE_DEBUGBREAK() __builtin_trap()
#else
    #include <cstdlib>
    #define LE_DEBUGBREAK() std::abort()
#endif

#ifndef NDEBUG
    #define LE_ENABLE_ASSERTS
#endif

#ifdef LE_ENABLE_ASSERTS
    // Debug 模式下：留下真正的断言逻辑
    #define LE_ASSERT(condition, ...) \
        do {                               \
            if(condition) break; \
            LE_CORE_CRITICAL("Assertion Failed: '{}' at {}:{}",condition,__FILE__,__LINE__); \
            LE_CORE_CRITICAL(__VA_ARGS__); \
            LE_DEBUGBREAK(); \
        } while (false)
#else
    // Release 模式下：上面整块直接被剪掉，只留下一个什么都不做的空表达式
    #define LE_CORE_ASSERT(condition, ...) ((void)0)
#endif