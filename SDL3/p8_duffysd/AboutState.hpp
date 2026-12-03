#ifndef P8_DUFFYSD_ABOUTSTATE_HPP
#define P8_DUFFYSD_ABOUTSTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/initializer.hpp>

class AboutState : public qnd::stateMachine::State {
public:
    explicit AboutState(qnd::stateMachine::Framework& framework);
    bool handleEvent(SDL_Event& event) override;
    void draw(SDL_Renderer* renderer) override;
};
#endif //P8_DUFFYSD_ABOUTSTATE_HPP
