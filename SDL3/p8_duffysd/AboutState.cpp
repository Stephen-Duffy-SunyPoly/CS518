#include "AboutState.hpp"
#include "qnd/stateMachine/Framework.hpp"
#include "globalThings.hpp"

AboutState::AboutState(qnd::stateMachine::Framework& framework) : State(framework){}
bool AboutState::handleEvent(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_ESCAPE) {
            framework->transitionTo(framework->getState("menu"));
            return true;
        }
    }
    return false;
}

void AboutState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer,120,180,255,255);
    SDL_RenderClear(renderer);
    generalFont->drawStringCentered(renderer, "ABOUT",1080/2,50);
    smallFont->drawStringCentered(renderer, "Game by: Stephen Duffy",1080/2,100);
}
