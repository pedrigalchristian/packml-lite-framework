/**
 * @file timer.h
 * @brief A millisecond timer, modeled on the IEC 61131-3 TON (on-delay) block.
 *
 * Pure logic: it never reads a clock itself. Its owner passes in the time,
 * usually board->now(), so it can be tested by passing any time.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef PLF_TIMER_H
#define PLF_TIMER_H

#include <stdint.h>

namespace plf {

/**
 * @brief Measures how long it has been running, and whether that has reached
 *        its preset.
 *
 * Times are in milliseconds. It uses unsigned subtraction, so it keeps working
 * when the clock wraps around after about 49 days, for intervals shorter than that.
 *
 * Use it either way:
 * - start(now) and done(now), to time something from a chosen moment
 * - update(input, now) once per scan, like a TON: it times while the input is
 *   true and resets when it is false
 */
class Timer
{
public:
    /** @brief A stopped timer with this preset, in milliseconds. */
    explicit Timer(uint32_t preset = 0);

    /** @brief Start timing from `now`. Restarts the timer if it is already running. */
    void start(uint32_t now);

    /** @brief Stop and reset. elapsed() is 0 and done() is false until the next start. */
    void stop();

    /**
     * @brief TON behavior: start when `input` becomes true, reset when it is false.
     * @return true once `input` has been true for at least the preset
     */
    bool update(bool input, uint32_t now);

    /** @brief How long to time, in milliseconds. */
    void setPreset(uint32_t preset);
    uint32_t getPreset() const;

    /** @brief Whether the timer has been started and not stopped. */
    bool isRunning() const;

    /** @brief Milliseconds since start(), or 0 if it isn't running. */
    uint32_t elapsed(uint32_t now) const;

    /** @brief Whether it is running and elapsed() has reached the preset. */
    bool done(uint32_t now) const;

private:
    uint32_t startedAt = 0;
    uint32_t preset;
    bool running = false;
};

} // namespace plf

#endif
