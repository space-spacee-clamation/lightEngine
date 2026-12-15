#pragma once
namespace LightEngine
{
    class Application;
    using LE_TIME_FLOAT = float;
    
    class Time 
    {
        Time()= delete;
        ~Time()=delete;
        public:
        // 硬件的delta time 没有钳制
        static LE_TIME_FLOAT GetRawDeltaTime();

        static LE_TIME_FLOAT GetTime();
        private:
        friend class Application;
        static void Init();
        static void Reset();
        static void Tick();

    };
}