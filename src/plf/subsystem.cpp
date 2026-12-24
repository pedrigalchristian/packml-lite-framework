/**
 * @file subsystem.cpp
 * @brief Implementation of Subsystem.
 */
#include "subsystem.h"

namespace plf {

Subsystem::Subsystem(Microcontroller& board) : HardwareStateMachine(board) {}

bool Subsystem::registerComponent(Component& component)
{
    // Silently return if max number of components is exceeded
    if (numberOfComponents >= MAX_NUMBER_OF_COMPONENTS)
        return false;

    // Add to list and increment number of components
    components[numberOfComponents] = &component;
    component.registerParent(this);
    component.setMicrocontroller(*board);

    numberOfComponents++;

    return true;
}

void Subsystem::setMicrocontroller(Microcontroller& newBoard)
{
    HardwareStateMachine::setMicrocontroller(newBoard);

    // Pass the board on to components that are already registered
    for (int i = 0; i < numberOfComponents; i++)
    {
        components[i]->setMicrocontroller(newBoard);
    }
}

void Subsystem::CyclicLogic(){

    // Latch the clock (if this is the top) before anything reads it
    beginScan();

    // Call components' CyclicLogic()
    for (int i = 0; i < numberOfComponents; i++)
    {
        components[i]->CyclicLogic();
    }

    // Call parent CyclicLogic
    StateMachine::CyclicLogic();
}

void Subsystem::Initialize()
{
    for (int i = 0; i < numberOfComponents; i++)
    {
        components[i]->Initialize();
    }

    StateMachine::Initialize();
}

} // namespace plf
