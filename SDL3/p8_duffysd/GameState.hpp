#ifndef P8_DUFFYSD_GAMESTATE_HPP
#define P8_DUFFYSD_GAMESTATE_HPP
#include <qnd/stateMachine/State.hpp>
#include <qnd/initializer.hpp>
#include <qnd/list.hpp>
#include <qnd/spriteSheet.hpp>
#include <qnd/sound.hpp>


class GameState: public qnd::stateMachine::State {

    SDL_Texture * iceTexture = nullptr;
    SDL_Texture * holeTexture = nullptr;
    SDL_Texture * towerTexture = nullptr;
    SDL_Texture * playerTexture = nullptr;
    SDL_Texture * gleamTexture = nullptr;
    qnd::List<SDL_FPoint> holeLocations;
    SDL_FPoint towerLocation{};
    SDL_FPoint playerLocation{};
    SDL_FPoint playerVelocity{};
    SDL_FPoint gleamLocation{};
    SDL_FPoint gleamLocation2{};
    bool upPressed = false;
    bool downPressed = false;
    bool leftPressed = false;
    bool rightPressed = false;
    qnd::SpriteSheet * gleamSprite = nullptr;
    qnd::Sound music;
    public:
    GameState(qnd::stateMachine::Framework & framework, qnd::Initializer & init);
    bool handleEvent(SDL_Event& event) override;

    static SDL_FPoint getRandomAreaPoint();

    void enter() override;
    void draw(SDL_Renderer* renderer) override;
    void update(double dt) override;
    void leave() override;
    ~GameState() override;
};
#endif //P8_DUFFYSD_GAMESTATE_HPP
