#ifndef P8_DUFFYSD_STARTSTORYSTATE_HPP
#define P8_DUFFYSD_STARTSTORYSTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/initializer.hpp>
#include <qnd/sound.hpp>
#include <qnd/spriteSheet.hpp>


class StoryStartState : public qnd::stateMachine::State {
    int currentText = 0;
    int currentTextDisplayedAmount = 0;
    const int TOTAL_TEXTS = 8;

    SDL_Texture * background = nullptr;
    SDL_Texture * dwarf_anim = nullptr;
    SDL_Texture * princessTexture = nullptr;
    SDL_Texture * dragonTexture = nullptr;
    SDL_Texture * skateTexture = nullptr;

    qnd::SpriteSheet * dwarf = nullptr;
    qnd::Sound music;
    qnd::Sound typing;
public:
    explicit StoryStartState(qnd::stateMachine::Framework& framework, qnd::Initializer& init);
    bool handleEvent(SDL_Event& event) override;
    void draw(SDL_Renderer* renderer) override;
    void enter() override;
    void leave() override;
    ~StoryStartState() override;
};
#endif //P8_DUFFYSD_STARTSTORYSTATE_HPP
