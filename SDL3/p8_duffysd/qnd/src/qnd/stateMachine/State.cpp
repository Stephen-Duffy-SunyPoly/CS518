#include "qnd/stateMachine/State.hpp"
#include "qnd/stateMachine/Framework.hpp"

qnd::stateMachine::State::State(Framework& framework): framework(&framework) {}
qnd::stateMachine::State* qnd::stateMachine::State::getPrevious() const {
    return framework->getPreviousState(this);
}
