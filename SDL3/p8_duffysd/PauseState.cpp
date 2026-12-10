#include "PauseState.hpp"
#include "globalThings.hpp"
#include <qnd/math.hpp>

PauseState::PauseState(qnd::stateMachine::Framework &framework) :State(framework){}

SDL_FRect yesButton ={.x = 440,.y = 270,.w = 200,.h = 50};
SDL_FRect noButton ={.x = 440,.y = 370,.w = 200,.h = 50};

bool PauseState::handleEvent(SDL_Event &event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_ESCAPE:
            case SDLK_N:
                framework->popTransition();
                break;
            case SDLK_Y:
                framework->transitionTo(framework->getState("menu"));
                break;
            default: break;
        }
        return true;
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        SDL_FPoint mousePos;
        SDL_GetMouseState(&mousePos.x, &mousePos.y);
        if (yesButton ^ mousePos) {
            framework->transitionTo(framework->getState("menu"));
            return true;
        }
        if (noButton ^ mousePos) {
            framework->popTransition();
            return true;
        }
    }
    return false;
}

void PauseState::draw(SDL_Renderer *renderer) {
    //get parent state
    State * game = getPrevious();
    game->draw(renderer);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 120,120,120,120);
    SDL_RenderFillRect(renderer, nullptr);
    generalFont->drawStringCentered(renderer,"Quit?",540,50);

    SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    SDL_RenderFillRect(renderer, &yesButton);
    generalFont->drawStringCentered(renderer, "Yes", static_cast<int>(yesButton.x + yesButton.w / 2), static_cast<int>(yesButton.y + yesButton.h / 2));

    SDL_RenderFillRect(renderer, &noButton);
    generalFont->drawStringCentered(renderer, "No", static_cast<int>(noButton.x + noButton.w / 2), static_cast<int>(noButton.y + noButton.h / 2));
}
