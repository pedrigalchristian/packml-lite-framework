/**
 * @file state_machine.h
 * @brief PackML-style state machine used as the base for subsystems.
 *
 * States run STOP -> RESETTING -> READY -> STARTING -> EXECUTE. Each state
 * has a virtual hook that subclasses override; the default hooks advance
 * straight through to EXECUTE.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef PLF_STATE_MACHINE_H
#define PLF_STATE_MACHINE_H

#ifdef __AVR__
#include <StandardCplusplus.h> // std::string and std::map on AVR
#endif
#include <string>
#include "cyclicfb.h"
#include "microcontroller.h"

namespace plf {

/** @brief Operating modes (placeholders). */
enum class modeType {
    Mode1,
    Mode2,
    Mode3,
    Mode4
};

/** @brief Lifecycle states, in the order they are entered. */
enum class stateType {
    STOP,
    RESETTING,
    READY,
    STARTING,
    EXECUTE
};

/** @brief A mode with an optional display name. */
class Mode 
{
private:
    modeType type;

public:

    Mode(modeType type);

    Mode(modeType type, std::string name);

    std::string name;
};

/** @brief A state with an optional display name. */
class State 
{
public:

    stateType type;

    State(stateType type);

    State(stateType type, std::string name);

    std::string name;
};

/**
 * @brief Cyclic state machine with one overridable hook per state.
 *
 * Call changeState() to request a transition; the transition happens on a
 * later CyclicLogic() call once the current state allows it.
 */
class StateMachine : public CyclicFB
{
private:

    // Modes
    modeType currentMode = modeType::Mode1;
    modeType requestedMode = modeType::Mode1;

    // States
    // TODO: Use State class instead of stateType enum for
    // more generalization
    stateType currentState = stateType::STOP;
    stateType requestedState = stateType::STOP;

    // Other
    /** @brief Run the current state's hook and move on if allowed. */
    void updateState();

    StateMachine* parentStateMachine = nullptr;
    
protected:

    /// Set by RESETTING/STARTING hooks when their work is finished.
    bool _TaskComplete = false;

    /** @brief STOP hook; default requests RESETTING. */
    virtual void Stopped();
    /** @brief RESETTING hook; default finishes immediately. */
    virtual void Resetting();
    /** @brief READY hook; default requests STARTING. */
    virtual void Ready();
    /** @brief STARTING hook; default finishes immediately. */
    virtual void Starting();
    /** @brief EXECUTE hook; the machine's main work. */
    virtual void Execute();

public:

    virtual ~StateMachine() = default;

    void registerParent(StateMachine* stateMachine);

    // Initialize
    bool initComplete = false;

    // Change State
    /** @brief Request a transition to `state`. */
    void changeState(stateType state);

    /** @brief The state that the next CyclicLogic() call will run. */
    stateType getCurrentState() const { return currentState; }

    // Override
    void CyclicLogic() override;
    void Initialize() override;

};

/**
 * @brief A state machine that has a Microcontroller to use or pass on.
 *
 * Starts on a NullBoard, which ignores writes, unless it is given a board.
 */
class HardwareStateMachine : public StateMachine
{
protected:
    Microcontroller* board; ///< Never null.

public:
    HardwareStateMachine();
    explicit HardwareStateMachine(Microcontroller& board);

    /** @brief Use this board from now on. Call before Initialize(). */
    virtual void setMicrocontroller(Microcontroller& board);
};

} // namespace plf

#endif
