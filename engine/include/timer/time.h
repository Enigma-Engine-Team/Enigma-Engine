#pragma once
#include <chrono>
#include "../utilities/macro.h"

class ENIGMA_API Time {
public:
    Time() = delete;
    ~Time() = delete;
    static void Reset();
    static void Update();
    static bool Accumulate();
    static float GetTime() { return std::chrono::duration<float>(std::chrono::high_resolution_clock::now() - startTime).count(); }
    //Get the time accumulated with the Accumulate function
    static float GetDeltaTime() { return deltaTime; }
    static float GetFixedDeltaTime() { return fixedDeltaTime; }
    static float GetAccumulator() { return accumulator; }
    static float GetAlpha() { return accumulator / fixedDeltaTime; }

private:
    inline static std::chrono::steady_clock::time_point currentTime;
    inline static std::chrono::steady_clock::time_point lastTime;
    inline static float deltaTime;
    inline static float fixedDeltaTime = 1.f / 60.f;
    inline static float accumulator = 1.f / 60.f;
    inline static const auto startTime = std::chrono::high_resolution_clock::now();
};
