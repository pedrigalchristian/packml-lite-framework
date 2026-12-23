/**
 * @file subsystem.h
 * @brief A state machine that owns and scans a set of components.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef PLF_SUBSYSTEM_H
#define PLF_SUBSYSTEM_H

#include "state_machine.h"
#include "component.h"

namespace plf {

/// Fixed capacity of a Subsystem's component list.
constexpr int MAX_NUMBER_OF_COMPONENTS = 10;

/**
 * @brief Groups up to MAX_NUMBER_OF_COMPONENTS components under one state
 *        machine and runs them every cycle.
 */
class Subsystem: public HardwareStateMachine
{
private:
    // TODO: Convert this to a vector instead
    Component* components[MAX_NUMBER_OF_COMPONENTS];
    int numberOfComponents = 0;

public:
    
    /** @brief A subsystem with no board yet; assign one before Initialize(). */
    Subsystem() {}
    explicit Subsystem(Microcontroller& board);

    /**
     * @brief Add a component, make this subsystem its parent, and give it
     *        this subsystem's board.
     * @return false if the list is already full
     */
    bool registerComponent(Component&);

    /** @brief Use this board, and pass it on to every registered component. */
    void setMicrocontroller(Microcontroller& newBoard) override;

    /** @brief Run each component's cycle, then this state machine's. */
    void CyclicLogic() override;
    /** @brief Initialize each component, then this state machine. */
    void Initialize() override;
};

} // namespace plf

#endif
