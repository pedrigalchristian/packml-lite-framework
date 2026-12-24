/**
 * @file state_machine.cpp
 * @brief Implementation of Mode, State, and StateMachine.
 */
#include "state_machine.h"

namespace plf {

State::State(stateType type) : type(type) {}

State::State(stateType type, const char* name) : type(type), name(name) {};

Mode::Mode(modeType type) : type(type) {}

Mode::Mode(modeType type, const char* name) : type(type), name(name) {};

void StateMachine::registerParent(StateMachine* stateMachine)
{
    parentStateMachine = stateMachine;
}

void StateMachine::updateState()
{
/*
Algorithm: Based on the current state and the requested state
1. A stop request wins over everything, so check it first
2. If current state can progress to next state
3. LATER: If any components are all good!
*/

// Check for a stop before running a hook, so a hook such as Ready() can't
// overwrite a stop request from outside with its own request.
if (requestedState == stateType::STOP && currentState != stateType::STOP) {
    _TaskComplete = false;
    enterState(stateType::STOP);
    return;
}

switch(StateMachine::currentState) {

    case stateType::STOP:

        // Run Stop Implementation
        Stopped();

        // LATER: Add check if no components are failed
        if (requestedState == stateType::RESETTING) {
            _TaskComplete = false;
            enterState(stateType::RESETTING);
        }
        break;

    case stateType::RESETTING:

        // Run Resetting Implementation
        Resetting();

        if (_TaskComplete){
            enterState(stateType::READY);
        }
        break;

    case stateType::READY:

        // Run Idle Implementation
        Ready();

        // TODO: Add check if no components are failed
        if (requestedState == stateType::STARTING) {
            _TaskComplete = false;
            enterState(stateType::STARTING);
        }
        break;

    case stateType::STARTING:

        // Run Starting Implementation
        Starting();

        if (_TaskComplete){
            enterState(stateType::EXECUTE);
        }
        break;

    case stateType::EXECUTE:

        // Run Execute Implementation
        Execute();
        break;
}

}

void StateMachine::enterState(stateType state)
{
    if (state == currentState)
        return;

    currentState = state;
    stateEntered();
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

void HardwareStateMachine::beginScan()
{
    // Only the top of the tree reads the clock, so the whole tree shares one time
    if (!hasParent())
        board->latchTime();

    // The first state is never "entered", so start its timer on the first scan
    if (!stateTimer.isRunning())
        stateTimer.start(board->now());
}

uint32_t HardwareStateMachine::timeInState() const
{
    return stateTimer.elapsed(board->now());
}

void HardwareStateMachine::CyclicLogic()
{
    beginScan();
    StateMachine::CyclicLogic();
}

void HardwareStateMachine::stateEntered()
{
    stateTimer.start(board->now());
}

} // namespace plf
