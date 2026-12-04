#include "timer/time.h"
#include "engine/engine.h"

void Time::Reset()
{
    currentTime = std::chrono::high_resolution_clock::now();
    lastTime = std::chrono::high_resolution_clock::now();
    deltaTime = 0.0f;
    accumulator = fixedDeltaTime;
}

void Time::Update()
{
    currentTime = std::chrono::high_resolution_clock::now();
    auto duration = currentTime - lastTime;
    deltaTime = std::chrono::duration<float>(duration).count();
    lastTime = currentTime;
    if (Engine::IsRunning() && !Engine::IsPaused())
        accumulator += deltaTime;
}

bool Time::Accumulate()
{
    const bool accumulated = accumulator >= fixedDeltaTime;
    if (accumulated)
	    accumulator -= fixedDeltaTime;
    return accumulated;
}
