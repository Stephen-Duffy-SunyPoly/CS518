#include "LooseState.hpp"
#include "globalThings.hpp"
#include <qnd/math.hpp>
#include <assets.h>

LooseState::LooseState(qnd::stateMachine::Framework &framework,qnd::Initializer & init):
dieSound(qnd::Sound(init, die_wav_data, die_wav_size, false, true)), State(framework) {}

SDL_FRect okButton ={.x = 440,.y = 270,.w = 200,.h = 50};

bool LooseState::handleEvent(SDL_Event &event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        framework->transitionTo(framework->getState("menu"));
        return true;
    }
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        SDL_FPoint mousePos;
        SDL_GetMouseState(&mousePos.x, &mousePos.y);
        if (okButton ^ mousePos) {
            framework->transitionTo(framework->getState("menu"));
            return true;
        }
    }
    return false;
}

void LooseState::draw(SDL_Renderer *renderer) {
    State * game = getPrevious();
    game->draw(renderer);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 120,120,120,120);
    SDL_RenderFillRect(renderer, nullptr);
    generalFont->drawStringCentered(renderer,"You Fail",540,50);

    SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    SDL_RenderFillRect(renderer, &okButton);
    generalFont->drawStringCentered(renderer, "Ok", static_cast<int>(okButton.x + okButton.w / 2), static_cast<int>(okButton.y + okButton.h / 2));
}

void LooseState::enter() {
    dieSound.replay();
}
