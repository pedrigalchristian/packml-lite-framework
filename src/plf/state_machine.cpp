/**
 * @file state_machine.cpp
 * @brief Implementation of Mode, State, and StateMachine.
 */
#include "state_machine.h"

namespace plf {

State::State(stateType type) : type(type) {}

State::State(stateType type, std::string name) : type(type), name(name) {};

Mode::Mode(modeType type) : type(type) {}

Mode::Mode(modeType type, std::string name) : type(type), name(name) {};

void StateMachine::registerParent(StateMachine* stateMachine)
{
    parentStateMachine = stateMachine;
}

void StateMachine::updateState()
{
/*
Algorithm: Based on the current state and the requested state
1. If current state can progress to next state
2. LATER: If any components are all good!
*/
switch(StateMachine::currentState) {

    case stateType::STOP:

        // Run Stop Implementation
        Stopped();

        // LATER: Add check if no components are failed
        if (requestedState == stateType::RESETTING) {
            _TaskComplete = false;
            currentState = stateType::RESETTING;
        }
        break;

    case stateType::RESETTING:

        // Run Resetting Implementation
        Resetting(); 

        if (_TaskComplete){
            currentState = stateType::READY;
        }
        break;

    case stateType::READY:

        // Run Idle Implementation
        Ready();

        // TODO: Add check if no components are failed
        if (requestedState == stateType::STARTING) {
            _TaskComplete = false;
            currentState = stateType::STARTING;
        }
        break;

    case stateType::STARTING:

        // Run Starting Implementation
        Starting(); 

        if (_TaskComplete){
            currentState = stateType::EXECUTE;
        }
        break;

    case stateType::EXECUTE:

        // Run Execute Implementation
        Execute(); 
        break;
}

if (requestedState == stateType::STOP) {
    _TaskComplete = false;
    currentState = stateType::STOP;
}

}

void StateMachine::changeState(stateType state){
    StateMachine::requestedState = state;
}

void StateMachine::Stopped(){
    changeState(stateType::RESETTING);
}

void StateMachine::Resetting(){
    StateMachine::_TaskComplete = true;
}
void StateMachine::Ready(){
    changeState(stateType::STARTING);
}

void StateMachine::Starting(){
    StateMachine::_TaskComplete = true;
}

void StateMachine::CyclicLogic()
{
    updateState();
}


void StateMachine::Execute() {}

void StateMachine::Initialize() {}

/// Shared by every state machine that has no board assigned yet.
static NullBoard nullBoard;

HardwareStateMachine::HardwareStateMachine() : board(&nullBoard) {}

HardwareStateMachine::HardwareStateMachine(Microcontroller& board) : board(&board) {}

void HardwareStateMachine::setMicrocontroller(Microcontroller& board) 
{
    this->board = &board;
}

} // namespace plf
