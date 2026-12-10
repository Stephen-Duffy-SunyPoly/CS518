#ifndef P8_DUFFYSD_GAMESTATE_HPP
#define P8_DUFFYSD_GAMESTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/initializer.hpp>

class GameState: public qnd::stateMachine::State {

    SDL_Texture * iceTexture = nullptr;
    SDL_Texture * holeTexture = nullptr;
    SDL_Texture * towerTexture = nullptr;
    SDL_Texture * playerTexture = nullptr;
    SDL_FPoint holeLocation{};
    SDL_FPoint towerLocation{};
    SDL_FPoint playerLocation{};
    SDL_FPoint playerVelocity{};
    bool upPressed = false;
    bool downPressed = false;
    bool leftPressed = false;
    bool rightPressed = false;
    public:
    GameState(qnd::stateMachine::Framework & framework, qnd::Initializer & init);
    bool handleEvent(SDL_Event& event) override;
    void enter() override;
    void draw(SDL_Renderer* renderer) override;
    void update(double dt) override;
    ~GameState() override;
};
#endif //P8_DUFFYSD_GAMESTATE_HPP
