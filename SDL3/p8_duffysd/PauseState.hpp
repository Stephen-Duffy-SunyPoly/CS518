#ifndef P8_DUFFYSD_PAUSESTATE_HPP
#define P8_DUFFYSD_PAUSESTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/stateMachine/Framework.hpp>

class PauseState : public qnd::stateMachine::State {
    public:
    PauseState(qnd::stateMachine::Framework& framework);

    bool handleEvent(SDL_Event &event) override;

    void draw(SDL_Renderer *renderer) override;
};

#endif //P8_DUFFYSD_PAUSESTATE_HPP
