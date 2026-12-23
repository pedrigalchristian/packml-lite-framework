/**
 * @file component.h
 * @brief A low-level device (LED, button, ...) owned by a Subsystem.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef PLF_COMPONENT_H
#define PLF_COMPONENT_H

#include "cyclicfb.h"
#include "state_machine.h"
#include "microcontroller.h"

namespace plf {

/**
 * @brief A cyclic block that reports to a parent state machine.
 */
class Component: public CyclicFB 
{
private:
    StateMachine* parent = nullptr; ///< Owning state machine, if registered.
public:
    // TODO: Add abort functions and parent collector 
    /** @brief Record the state machine that owns this component. */
    void registerParent(StateMachine* parent);

    /** @brief Use this board from now on. Ignored by components without pins. */
    virtual void setMicrocontroller(Microcontroller&) {}
};

/**
 * @brief A component that reads or writes pins through a Microcontroller.
 *
 * Starts on a NullBoard, which ignores writes, until a Subsystem assigns a
 * real board.
 */
class HardwareComponent: public Component 
{
protected:
    Microcontroller* board; ///< Never null.
    HardwareComponent();
public:
    /** @brief Use this board from now on. Call before Initialize(). */
    void setMicrocontroller(Microcontroller& newBoard) override;
};

} // namespace plf

#endif
