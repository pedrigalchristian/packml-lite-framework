/**
 * @file machine.cpp
 * @brief Implementation of Machine.
 */
#include "machine.h"

namespace plf {

Machine::Machine(Microcontroller& board) : HardwareStateMachine(board) {}

bool Machine::registerSubsystem(Subsystem& subsystem)
{
    if (numberOfSubsystems >= MAX_NUMBER_OF_SUBSYSTEMS)
        return false;

    subsystems[numberOfSubsystems] = &subsystem;
    subsystem.setMicrocontroller(*board);
    subsystem.registerParent(this);

    numberOfSubsystems++;

    return true;
}
bool Machine::registerComponent(Component& component)
{
    if (numberOfComponents >= MAX_NUMBER_OF_COMPONENTS)
        return false;

    components[numberOfComponents] = &component;
    component.setMicrocontroller(*board);
    component.registerParent(this);

    numberOfComponents++;

    return true;
}

void Machine::setMicrocontroller(Microcontroller& newBoard)
{
    HardwareStateMachine::setMicrocontroller(newBoard);

    // Pass the board on to subsystems that are already registered
    for (int i = 0; i < numberOfSubsystems; i++)
    {
        subsystems[i]->setMicrocontroller(newBoard);
    }

    // Pass the board on to components that are already registered
    for (int i = 0; i < numberOfComponents; i++)
    {
        components[i]->setMicrocontroller(newBoard);
    }
}

void Machine::CyclicLogic()
{
    // Latch the clock before anything reads it
    beginScan();

    for (int i = 0; i < numberOfSubsystems; i++)
    {
        subsystems[i]->CyclicLogic();
    }

    for (int i = 0; i < numberOfComponents; i++)
    {
        components[i]->CyclicLogic();
    }

    StateMachine::CyclicLogic();
}

void Machine::Initialize()
{
    for (int i = 0; i < numberOfSubsystems; i++)
    {
        subsystems[i]->Initialize();
    }

    for (int i = 0; i < numberOfComponents; i++)
    {
        components[i]->Initialize();
    }

    StateMachine::Initialize();
}

} // namespace plf
