#include <chrono>

#include "LightEngine/Core/Time.h"
#include "LightEngine/Core/Log.h"
#include "LightEngine/Core/Assert.h"

namespace LightEngine
{
    namespace
    {
        using Clock = std::chrono::steady_clock;
        using TimePoint = Clock::time_point;

         TimePoint s_prePoint {};
         TimePoint s_currentPoint {};
         TimePoint s_startClock {};
         bool s_Initialized = false; 
    }

    LE_TIME_FLOAT Time::GetTime()
    {
        LE_ASSERT(s_Initialized , "时钟初始化异常");
        LE_TIME_FLOAT time = std::chrono::duration<LE_TIME_FLOAT>(s_currentPoint - s_startClock).count();
        return time;
    }

    LE_TIME_FLOAT Time::GetRawDeltaTime()
    {
          LE_ASSERT(s_Initialized , "时钟初始化异常");

        LE_TIME_FLOAT time = std::chrono::duration<LE_TIME_FLOAT>(s_currentPoint - s_prePoint).count();
        return time;
    }
    void Time::Tick()
    {
        LE_ASSERT(s_Initialized , "时钟初始化异常");
        s_prePoint =  s_currentPoint;
        s_currentPoint= Clock::now();
    }

    void Time::Init()
    {
        s_startClock = Clock::now();
        s_prePoint =  s_startClock;
        s_currentPoint= s_startClock;
        s_Initialized =true;
    }
    void Time::Reset()
    {
        s_startClock = Clock::now();
        s_prePoint =  s_startClock;
        s_currentPoint= s_startClock;
    }
}