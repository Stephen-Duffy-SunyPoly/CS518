#include "GameState.hpp"
#include <assets.h>
GameState::GameState(qnd::stateMachine::Framework& framework, qnd::Initializer& init) : qnd::stateMachine::State(framework) {
    init.addTexture(ice_wall_jpeg_data,ice_wall_jpeg_size, &iceTexture);
    init.addTexture(hole_png_data,hole_png_size, &holeTexture);
}
bool GameState::handleEvent(SDL_Event& event) {
    return false;
}

void GameState::enter() {
    holeLocation = {(float)SDL_rand(1080),(float)SDL_rand(600)};
}

void GameState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 120,120,255,255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, iceTexture, nullptr, nullptr);
    SDL_FRect holeRect = {
        holeLocation.x-50, holeLocation.y-50,100,100
    };
    SDL_RenderTexture(renderer, holeTexture, nullptr, &holeRect);
}

void GameState::update(double dt) {

}

GameState::~GameState() {

}
