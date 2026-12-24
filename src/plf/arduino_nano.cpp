#include "arduino_nano.h"

#ifdef ARDUINO

namespace plf {

void ArduinoNano::configurePin(uint8_t pin, PinDirection direction)
{
    switch(direction){
        case PinDirection::Input:
            ::pinMode(pin, INPUT);
            break;
        case PinDirection::Output:
            ::pinMode(pin, OUTPUT);
            break;
        case PinDirection::InputPullup:
            ::pinMode(pin, INPUT_PULLUP);
    }
}

bool ArduinoNano::readDigital(uint8_t pin)
{
    return ::digitalRead(pin);
}

void ArduinoNano::writeDigital(uint8_t pin, bool val)
{
    ::digitalWrite(pin, val);
}

uint16_t ArduinoNano::readAnalog(uint8_t pin)
{
    return uint16_t(::analogRead(pin));
}

void ArduinoNano::writePwm(uint8_t pin, uint8_t duty)
{
    ::analogWrite(pin, duty);
}

uint32_t ArduinoNano::readMillis()
{
    return ::millis();
}

} // namespace plf

#endif // ARDUINO
