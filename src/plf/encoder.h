#pragma once
#ifndef PLF_ENCODER_H
#define PLF_ENCODER_H

#include "component.h"

#define NUMBER_OF_CYCLES 4

namespace plf
{

class Encoder : public plf::HardwareComponent
{
public:

explicit Encoder(uint8_t pinA, uint8_t pinB);

void CyclicLogic() override;

void Initialize() override;

bool EncoderChanged() const;

int32_t getCount() const;

void resetCount();

void setPresetCount(int32_t presetCount);

private:

uint8_t pinA = 0;
uint8_t pinB = 0;
bool valueA = true;
bool valueB = true;
bool lastValueA = false;
bool lastValueB = false;
bool isChanged = false;
int32_t count = 0;
int32_t presetCount = 0;

void truthTable();

};
}
#endif