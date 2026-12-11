#ifndef P8_DUFFYSD_MENUSTATE_HPP
#define P8_DUFFYSD_MENUSTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/initializer.hpp>
#include <qnd/sound.hpp>


class MenuState : public qnd::stateMachine::State {
    qnd::Sound menuMusic;
public:
    explicit MenuState(qnd::stateMachine::Framework& framework, qnd::Initializer &init);
    bool handleEvent(SDL_Event& event) override;
    void draw(SDL_Renderer* renderer) override;
    void enter() override;
    void leave() override;
};
#endif //P8_DUFFYSD_MENUSTATE_HPP
