#include "digital_input.h"

namespace plf 
{

DigitalInput::DigitalInput(uint8_t pin) : pin(pin), val(0) {};

void DigitalInput::Initialize()
{
    board->configurePin(pin, plf::PinDirection::Input);
};

void DigitalInput::CyclicLogic()
{
    val = board->readDigital(pin);
}

bool DigitalInput::getValue()
{
    return val;
}

}

