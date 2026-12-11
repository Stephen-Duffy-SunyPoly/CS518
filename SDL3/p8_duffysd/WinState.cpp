#include "WinState.hpp"
#include <assets.h>
#include <qnd/math.hpp>

#include "globalThings.hpp"

const char * textsWin[] = {
    "Where is she???????????????????????????????",
    "It appears the princess is in a different tower.",
    "NOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"
};

SDL_FRect continueButton ={.x = 240,.y = 230,.w = 200,.h = 50};
SDL_FRect endButton ={.x = 640,.y = 230,.w = 200,.h = 50};

WinState::WinState(qnd::stateMachine::Framework &framework, qnd::Initializer &init):
    music(init, expo_wav_data, expo_wav_size, true, true),
    typing(qnd::Sound(init,text_sound_4_wav_data, text_sound_4_wav_size, true, true)),State(framework) {
    init.addTexture(bricks_jpeg_data, bricks_jpeg_size, &background);
    init.addTexture(dwarf_jpg_data, dwarf_jpg_size, &dwarf,true);
    init.addTexture(toad_jpg_data, toad_jpg_size, &toad,true);
}

bool WinState::handleEvent(SDL_Event &event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        int currentTextLength = static_cast<int>(SDL_strlen(textsWin[currentText]));
        if (currentTextDisplayedAmount < currentTextLength && currentText!=0) {
            currentTextDisplayedAmount = currentTextLength;
        } else if (currentTextDisplayedAmount == currentTextLength) {
            //move to the next text or on to the game
            currentTextDisplayedAmount = 0;
            typing.replay();
            if (currentText < TOTAL_TEXTS-1) {
                currentText++;
            } else {
                //move to next state
                //framework->transitionTo(framework->getState("game"));
                continueDisplay = true;
            }
        }
        return true;
    }
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        SDL_FPoint mousePos;
        SDL_GetMouseState(&mousePos.x, &mousePos.y);
        if (continueButton ^ mousePos) {
            framework->transitionTo(framework->getState("game"));
            return true;
        }
        if (endButton ^ mousePos) {
            framework->transitionTo(framework->getState("menu"));
            return true;
        }
    }
    return false;
}

void WinState::enter() {
    currentText = 0;
    currentTextDisplayedAmount = 0;
    continueDisplay = false;
    music.replay();
    typing.replay();
}

void WinState::leave() {
    music.pause();
    typing.pause();
}

void WinState::draw(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 120, 120, 255, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer,background, nullptr, nullptr);

    SDL_FRect textureSize = {};
    switch (currentText) {
        case 0:
        case 2:
            textureSize.x = 200;
            textureSize.y = 10;
            textureSize.w = 447;
            textureSize.h = 447;
            SDL_RenderTexture(renderer, dwarf, nullptr, &textureSize);
            break;
        case 1:
            textureSize.x = 600;
            textureSize.y = 50;
            textureSize.w = 200;
            textureSize.h = 280;
            SDL_RenderTexture(renderer, toad, nullptr, &textureSize);
            break;

        default: break;
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_FRect textBox = {200,400, 1080-400,200};
    SDL_RenderFillRect(renderer, &textBox);

    int accumulatedX = 220;
    int setY = 420;
    for (int i=0;i<currentTextDisplayedAmount;i++) {
        smallFont->draw(renderer,textsWin[currentText][i], accumulatedX, setY, 1.0f);
        accumulatedX += smallFont->getWidth();
        if (static_cast<float>(accumulatedX) >= textBox.w-40+textBox.x) {
            accumulatedX = 220;
            setY += smallFont->getHeight()+2;
        }
    }

    if (currentTextDisplayedAmount < SDL_strlen(textsWin[currentText])) {
        currentTextDisplayedAmount++;
    } else {
        typing.pause();
    }

    if (continueDisplay) {
        generalFont->drawStringCentered(renderer, "Continue?", 540, 50);
        SDL_SetRenderDrawColor(renderer, 200, 120, 120, 255);
        SDL_RenderFillRect(renderer, &continueButton);
        generalFont->drawStringCentered(renderer, "Yes", static_cast<int>(continueButton.x + continueButton.w / 2), static_cast<int>(continueButton.y + continueButton.h / 2));

        SDL_RenderFillRect(renderer, &endButton);
        generalFont->drawStringCentered(renderer, "No", static_cast<int>(endButton.x + endButton.w / 2), static_cast<int>(endButton.y + endButton.h / 2));
    }

}
