#ifndef P8_DUFFYSD_WINSTATE_HPP
#define P8_DUFFYSD_WINSTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/initializer.hpp>
#include <qnd/stateMachine/Framework.hpp>

class WinState : public qnd::stateMachine::State {

    int currentText = 0;
    int currentTextDisplayedAmount = 0;
    const int TOTAL_TEXTS = 3;
    bool continueDisplay = false;

    SDL_Texture * background = nullptr;
    SDL_Texture * dwarf = nullptr;
    SDL_Texture * toad = nullptr;
    public:
    WinState(qnd::stateMachine::Framework& framework, qnd::Initializer &init);

    bool handleEvent(SDL_Event &event) override;

    void enter() override;

    void draw(SDL_Renderer *renderer) override;
};
#endif //P8_DUFFYSD_WINSTATE_HPP
