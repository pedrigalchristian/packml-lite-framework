#include "arduino_nano.h"

void ArduinoNano::configurePin(uint8_t pin, PinDirection direction)
{
    switch(direction){
        case PinDirection::Input:
            Arduino_h::pinMode(pin, INPUT);
            break;
        case PinDirection::Output:
            Arduino_h::pinMode(pin, OUTPUT);
            break;
    }
}

bool ArduinoNano::readDigital(uint8_t pin)
{
    return Arduino_h::digitalRead(pin);
}

void ArduinoNano::writeDigital(uint8_t pin, bool val)
{
    Arduino_h::digitalWrite(pin, val);
}

uint16_t ArduinoNano::readAnalog(uint8_t pin)
{
    return uint16_t(Arduino_h::analogRead(pin));
}

void ArduinoNano::writePwm(uint8_t pin, uint8_t duty)
{
    Arduino_h::analogWrite(pin, duty);
}