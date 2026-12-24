#include "encoder.h"

namespace plf
{

Encoder::Encoder(uint8_t pinA, uint8_t pinB)
    : pinA(pinA),
      pinB(pinB)
    {}

void Encoder::Initialize()
{
    board->configurePin(pinA, plf::PinDirection::InputPullup);
    board->configurePin(pinB, plf::PinDirection::InputPullup);
    count = presetCount;
    lastValueA = board->readDigital(pinA);
    lastValueB = board->readDigital(pinB);
}

bool Encoder::EncoderChanged() const
{
    return isChanged;
}

void Encoder::CyclicLogic()
{
    // Read current pins
    valueA = board->readDigital(pinA);
    valueB = board->readDigital(pinB);

    // Check if state has changed
    isChanged = (valueA != lastValueA) or (valueB != lastValueB);

    // Update count based on truth table logic
    truthTable();

    // Update last value
    lastValueA = valueA;
    lastValueB = valueB;
}

void Encoder::truthTable()
{
    // Each reading as one number from 0 to 3: A is the high bit, B the low bit.
    // Turning forward (A leading) steps through 00 -> 10 -> 11 -> 01 -> 00,
    // which is 0 -> 2 -> 3 -> 1 -> 0.
    const uint8_t previous = (lastValueA << 1) | lastValueB;
    const uint8_t current  = (valueA << 1) | valueB;

    // Change in count for each move, at index previous * 4 + current.
    // Rows are the previous state, columns the current one:
    //   +1  forward step
    //   -1  backward step
    //    0  no change, or both pins changed in one scan (a skipped step:
    //       the direction is unknown, so it isn't counted)
    static const int8_t table[16] = {
    //  to:  00   01   10   11
              0,  -1,  +1,   0,   // from 00
             +1,   0,   0,  -1,   // from 01
             -1,   0,   0,  +1,   // from 10
              0,  +1,  -1,   0    // from 11
    };

    count += table[(previous << 2) | current];
}

int32_t Encoder::getCount() const
{
   return count / NUMBER_OF_CYCLES; // Correct to make single increment per sequence
}


void Encoder::resetCount()
{
    count = presetCount;
}

void Encoder::setPresetCount(int32_t presetCount)
{
    this->presetCount = presetCount;
}

}