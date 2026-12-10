#ifndef P8_DUFFYSD_LOOSESTATE_HPP
#define P8_DUFFYSD_LOOSESTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/stateMachine/Framework.hpp>

class LooseState : public qnd::stateMachine::State {

    public:
    LooseState(qnd::stateMachine::Framework & framework);

    bool handleEvent(SDL_Event &event) override;

    void draw(SDL_Renderer *renderer) override;
};
#endif //P8_DUFFYSD_LOOSESTATE_HPP
