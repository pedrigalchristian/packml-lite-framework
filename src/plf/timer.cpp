/**
 * @file timer.cpp
 * @brief Implementation of Timer.
 */
#include "timer.h"

namespace plf {

Timer::Timer(uint32_t preset) : preset(preset) {}

void Timer::start(uint32_t now)
{
    startedAt = now;
    running = true;
}

void Timer::stop()
{
    running = false;
}

bool Timer::update(bool input, uint32_t now)
{
    if (!input)
        stop();
    else if (!running)
        start(now);

    return done(now);
}

void Timer::setPreset(uint32_t preset)
{
    this->preset = preset;
}

uint32_t Timer::getPreset() const
{
    return preset;
}

bool Timer::isRunning() const
{
    return running;
}

uint32_t Timer::elapsed(uint32_t now) const
{
    if (!running)
        return 0;

    // Unsigned subtraction gives the right answer even after the clock wraps:
    // 0x00000010 - 0xFFFFFFF0 is 0x20, not a negative number.
    return now - startedAt;
}

bool Timer::done(uint32_t now) const
{
    return running && elapsed(now) >= preset;
}

} // namespace plf
