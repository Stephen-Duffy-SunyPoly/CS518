#ifndef P8_DUFFYSD_LOOSESTATE_HPP
#define P8_DUFFYSD_LOOSESTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/stateMachine/Framework.hpp>
#include <qnd/sound.hpp>


class LooseState : public qnd::stateMachine::State {

    qnd::Sound dieSound;
    public:
    LooseState(qnd::stateMachine::Framework & framework, qnd::Initializer & init);

    bool handleEvent(SDL_Event &event) override;

    void draw(SDL_Renderer *renderer) override;

    void enter() override;
};
#endif //P8_DUFFYSD_LOOSESTATE_HPP
