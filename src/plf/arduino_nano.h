#pragma once
#ifndef PLF_ARDUINO_NANO_H
#define PLF_ARDUINO_NANO_H

#ifdef ARDUINO

#include <Arduino.h>
#include "microcontroller.h"

namespace plf {

class ArduinoNano : public Microcontroller
{
private:
    static constexpr uint8_t PIN_COUNT = 32;

public:
    void configurePin(uint8_t pin, PinDirection direction) override;
    bool readDigital(uint8_t pin) override;
    void writeDigital(uint8_t pin, bool high) override;
    uint16_t readAnalog(uint8_t pin) override;
    void writePwm(uint8_t pin, uint8_t duty) override;
    uint32_t readMillis() override;

};

} // namespace plf

#endif // ARDUINO
#endif
