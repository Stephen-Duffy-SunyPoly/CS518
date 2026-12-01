#include "MenuState.hpp"

#include "SDL3/SDL_log.h"
MenuState::MenuState(qnd::stateMachine::Framework& framework, qnd::Initializer &init): qnd::stateMachine::State(framework) {}
bool MenuState::handleEvent(SDL_Event& event) {
    return  false;
}
void MenuState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
}
