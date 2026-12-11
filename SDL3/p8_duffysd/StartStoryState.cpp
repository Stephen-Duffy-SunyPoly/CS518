#include "StartStoryState.hpp"
#include <assets.h>

#include "globalThings.hpp"
#include "qnd/stateMachine/Framework.hpp"

const char * texts[] = {
    "What a wonderfully peaceful winter day where nothing is going wrong",
    "RAWRRRRRRRR!!! I am the evil dragon that is now     stealing you princes!",
    "AHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH",
    "NO! LET HER GO!",
    "I am taking her to my sinister tower, come get her  back if your dare",
    "...",
    "I know what I must do...",
    "I must SKATE!"
};

StoryStartState::StoryStartState(qnd::stateMachine::Framework& framework, qnd::Initializer& init) :
music(qnd::Sound(init, expo_wav_data, expo_wav_size, true, true)),
typing(qnd::Sound(init,text_sound_4_wav_data, text_sound_4_wav_size, true, true)), qnd::stateMachine::State(framework) {
    init.addTexture(dragon_png_data, dragon_png_size, &dragonTexture);
    init.addTexture(dwarf_anim_png_data, dwarf_anim_png_size, &dwarf_anim, true);
    init.addTexture(princes_jpg_data, princes_jpg_size, &princessTexture, true);
    init.addTexture(skate_png_data, skate_png_size, &skateTexture,true);
    init.addTexture(Wonderful_winter_jpeg_data, Wonderful_winter_jpeg_size, &background);

    dwarf = new qnd::SpriteSheet(dwarf_anim, 3, 1);
}
bool StoryStartState::handleEvent(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        int currentTextLength = static_cast<int>(SDL_strlen(texts[currentText]));
        if (currentTextDisplayedAmount < currentTextLength) {
            currentTextDisplayedAmount = currentTextLength;
        } else if (currentTextDisplayedAmount == currentTextLength) {
            //move to the next text or on to the game
            currentTextDisplayedAmount = 0;
            typing.replay();
            if (currentText < TOTAL_TEXTS-1) {
                currentText++;
            } else {
                //move to next state
                framework->transitionTo(framework->getState("game"));
            }
        }
        return true;
    }
    return false;
}

void StoryStartState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 120, 120, 255, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer,background, nullptr, nullptr);

    SDL_FRect textureSize = {};
    switch (currentText) {
        case 1:
            textureSize.x = 100;
            textureSize.y = 0;
            textureSize.w = 880;
            textureSize.h = 400;
            SDL_RenderTexture(renderer, dragonTexture, nullptr, &textureSize);
            break;
        case 2:
            textureSize.x = 100;
            textureSize.y = 0;
            textureSize.w = 880;
            textureSize.h = 400;
            SDL_RenderTexture(renderer, dragonTexture, nullptr, &textureSize);
            textureSize.x = 350;
            textureSize.y = 250;
            textureSize.w = 130;
            textureSize.h = 150;
            SDL_RenderTexture(renderer, princessTexture, nullptr, &textureSize);
            break;
        case 3:
            dwarf->draw(renderer,0,300,10,1.0f);
            break;
        case 4:
            textureSize.x = 300;
            textureSize.y = 0;
            textureSize.w = 880.0f*0.7;
            textureSize.h = 400.0f*0.7;
            SDL_RenderTexture(renderer, dragonTexture, nullptr, &textureSize);
            textureSize.x = 350.0f+200.0f*0.7;
            textureSize.y = 250.0f*0.7;
            textureSize.w = 130.0f*0.7;
            textureSize.h = 150.0f*0.7;
            SDL_RenderTexture(renderer, princessTexture, nullptr, &textureSize);
            break;
        case 5:
            dwarf->draw(renderer,1,300,10,1.0f);
            break;
        case 6:
            dwarf->draw(renderer,2,300,10,1.0f);
            break;
        case 7:
            dwarf->draw(renderer,0,300,50,1.0f);
            textureSize.x = 350.0f+200.0f*0.7;
            textureSize.y = 0;
            textureSize.w = 130.0f*0.7;
            textureSize.h = 150.0f*0.7;
            SDL_RenderTexture(renderer, skateTexture, nullptr, &textureSize);
            break;
        default: break;
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_FRect textBox = {200,400, 1080-400,200};
    SDL_RenderFillRect(renderer, &textBox);

    int accumulatedX = 220;
    int setY = 420;
    for (int i=0;i<currentTextDisplayedAmount;i++) {
        smallFont->draw(renderer,texts[currentText][i], accumulatedX, setY, 1.0f);
        accumulatedX += smallFont->getWidth();
        if (static_cast<float>(accumulatedX) >= textBox.w-40+textBox.x) {
            accumulatedX = 220;
            setY += smallFont->getHeight()+2;
        }
    }

    if (currentTextDisplayedAmount < SDL_strlen(texts[currentText])) {
        currentTextDisplayedAmount++;
    } else {
        typing.pause();
    }

}

void StoryStartState::enter() {
    currentText = 0;
    currentTextDisplayedAmount = 0;
    music.replay();
    typing.replay();
}

void StoryStartState::leave() {
    music.pause();
    typing.pause();
}

StoryStartState::~StoryStartState() {
    delete dwarf;
}
