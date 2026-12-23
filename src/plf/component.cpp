/**
 * @file component.cpp
 * @brief Implementation of Component.
 */
#include "component.h"

namespace plf {

void Component::registerParent(StateMachine* parent)
{

    this->parent = parent;

}

/// Shared by every component that has no board assigned yet.
static NullBoard nullBoard;

HardwareComponent::HardwareComponent() : board(&nullBoard) {}

void HardwareComponent::setMicrocontroller(Microcontroller& newBoard)
{
    board = &newBoard;
}

} // namespace plf
