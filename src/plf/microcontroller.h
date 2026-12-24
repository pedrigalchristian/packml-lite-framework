#pragma once
#ifndef PLF_MICROCONTROLLER_H
#define PLF_MICROCONTROLLER_H

#include <stdint.h>

namespace plf {

enum class PinDirection 
{
    Input,
    Output,
    InputPullup
};

/**
 * @brief The hardware a board provides: pins and a millisecond clock.
 *
 * The clock is read once per scan, like a PLC's input image: the top of the
 * tree calls latchTime() at the start of each scan, and everything scanned
 * after it gets the same value from now().
 */
class Microcontroller
{
public:
    virtual void configurePin(uint8_t pin, PinDirection direction) = 0;
    virtual bool readDigital(uint8_t pin) = 0;
    virtual void writeDigital(uint8_t pin, bool high) = 0;
    virtual uint16_t readAnalog(uint8_t pin) = 0;
    virtual void writePwm(uint8_t pin, uint8_t duty) = 0;

    /** @brief The live clock: milliseconds since the board started. Wraps after about 49 days. */
    virtual uint32_t readMillis() = 0;

    /** @brief Store the live clock for now() to return. Call once at the start of each scan. */
    void latchTime() { scanMillis = readMillis(); }

    /** @brief The time stored by the last latchTime(), shared by everything in one scan. */
    uint32_t now() const { return scanMillis; }

protected:
    virtual ~Microcontroller() = default;

private:
    uint32_t scanMillis = 0; ///< Set by latchTime().
};

/**
 * @brief A board that ignores writes and reads as zero.
 *
 * Its clock stays at 0, so timers on it never finish.
 */
class NullBoard : public Microcontroller
{
public:
    void configurePin(uint8_t, PinDirection) override {}
    bool readDigital(uint8_t) override { return false; }
    void writeDigital(uint8_t, bool) override {}
    uint16_t readAnalog(uint8_t) override { return 0; }
    void writePwm(uint8_t, uint8_t) override {}
    uint32_t readMillis() override { return 0; }
};

} // namespace plf

#endif
