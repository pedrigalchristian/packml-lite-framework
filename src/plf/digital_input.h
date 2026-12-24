#pragma once
#ifndef PLF_DIGITAL_INPUT_H
#define PLF_DIGITAL_INPUT_H

#include "component.h"

namespace plf 
{
class DigitalInput : public plf::HardwareComponent
{
public:

explicit DigitalInput(uint8_t pin);

void CyclicLogic() override;

void Initialize() override;

bool getValue();

private:

uint8_t pin = 0;
bool val = 0;

};
};

#endif