/**
 * @file machine.h
 * @brief The top-level state machine, which owns and scans the subsystems.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef PLF_MACHINE_H
#define PLF_MACHINE_H

#include "state_machine.h"
#include "subsystem.h"

namespace plf {

/// Fixed capacity of a Machine's subsystem list.
constexpr int MAX_NUMBER_OF_SUBSYSTEMS = 5;

/**
 * @brief Groups up to MAX_NUMBER_OF_SUBSYSTEMS subsystems under one state
 *        machine and runs them every cycle.
 *
 * Register everything before calling Initialize().
 */
class Machine: public HardwareStateMachine
{
private:
    Subsystem* subsystems[MAX_NUMBER_OF_SUBSYSTEMS];
    Component* components[MAX_NUMBER_OF_COMPONENTS];
    int numberOfSubsystems = 0;
    int numberOfComponents = 0;

public:

    explicit Machine(Microcontroller& board);

    /**
     * @brief Add a subsystem and give it this machine's board.
     * @return false if the list is already full
     */
    bool registerSubsystem(Subsystem& subsystem);

    bool registerComponent(Component& component);

    /** @brief Use this board, and pass it on to every registered subsystem. */
    void setMicrocontroller(Microcontroller& newBoard) override;

    /** @brief Run each subsystem's cycle, then this state machine's. */
    void CyclicLogic() override;
    /** @brief Initialize each subsystem, then this state machine. */
    void Initialize() override;
};

} // namespace plf

#endif
