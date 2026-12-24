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

class Microcontroller 
{
public:
    // @brief Constructor with no parameters is not needed since no data members exist
    // Microcontroller();

    virtual void configurePin(uint8_t pin, PinDirection direction) = 0;
    virtual bool readDigital(uint8_t pin) = 0;
    virtual void writeDigital(uint8_t pin, bool high) = 0;
    virtual uint16_t readAnalog(uint8_t pin) = 0;
    virtual void writePwm(uint8_t pin, uint8_t duty) = 0;
    
protected:
    virtual ~Microcontroller() = default;
};

/** @brief A board that ignores writes and reads as zero. */
class NullBoard : public Microcontroller
{
public:
    void configurePin(uint8_t, PinDirection) override {}
    bool readDigital(uint8_t) override { return false; }
    void writeDigital(uint8_t, bool) override {}
    uint16_t readAnalog(uint8_t) override { return 0; }
    void writePwm(uint8_t, uint8_t) override {}
};

} // namespace plf

#endif
