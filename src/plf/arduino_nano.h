#pragma once
#ifndef ARDUINO_NANO_H
#define ARDUINO_NANO_H

#include <Arduino.h>
#include "microcontroller.h"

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

};
#endif