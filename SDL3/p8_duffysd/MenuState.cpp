#include "MenuState.hpp"
#include "globalThings.hpp"
#include <qnd/math.hpp>
#include <assets.h>

#include "qnd/stateMachine/Framework.hpp"
#include "SDL3/SDL_log.h"

SDL_FRect skateButton ={.x = 440,.y = 270,.w = 200,.h = 50};
SDL_FRect aboutButton ={.x = 440,.y = 370,.w = 200,.h = 50};
SDL_FRect quitButton ={.x = 440,.y = 470,.w = 200,.h = 50};
SDL_Texture * backgroundTexture;

MenuState::MenuState(qnd::stateMachine::Framework& framework, qnd::Initializer &init):
    menuMusic(qnd::Sound(init,Title_wav_data,Title_wav_size, true, true)), qnd::stateMachine::State(framework) {
    init.addTexture(menu_png_data,menu_png_size,&backgroundTexture,false);
}
bool MenuState::handleEvent(SDL_Event& event) {
    SDL_FPoint mousePos;
    switch (event.type) {
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        SDL_GetMouseState(&mousePos.x, &mousePos.y);
        if (skateButton^mousePos) {
            framework->transitionTo(framework->getState("story start"));
            roundNumber = 0;
        } else if (aboutButton^mousePos) {
            framework->transitionTo(framework->getState("about"));
        } else if (quitButton^mousePos) {
            SDL_Event qe;
            qe.type = SDL_EVENT_QUIT;
            SDL_PushEvent(&qe);
        }
        break;
    default:
        break;
    }
    return  false;
}
void MenuState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, backgroundTexture, nullptr, nullptr);
    // coolFont->drawStringCentered(renderer, "The Legend", 540, 60, 3.0f);
    // coolFont->drawStringCentered(renderer, "of the Skater", 540, 140, 3.0f);
    // SDL_SetRenderDrawColor(renderer, 27, 210, 118, 255);
    SDL_RenderFillRect(renderer, &skateButton);
    generalFont->drawStringCentered(renderer, "Skate", static_cast<int>(skateButton.x + skateButton.w / 2), static_cast<int>(skateButton.y + skateButton.h / 2));

    SDL_RenderFillRect(renderer, &aboutButton);
    generalFont->drawStringCentered(renderer, "About", static_cast<int>(aboutButton.x + aboutButton.w / 2), static_cast<int>(aboutButton.y + aboutButton.h / 2));

    SDL_RenderFillRect(renderer, &quitButton);
    generalFont->drawStringCentered(renderer, "Quit", static_cast<int>(quitButton.x + quitButton.w / 2), static_cast<int>(quitButton.y + quitButton.h / 2));
}

void MenuState::enter() {
    menuMusic.replay();
}

void MenuState::leave() {
    menuMusic.pause();
}
