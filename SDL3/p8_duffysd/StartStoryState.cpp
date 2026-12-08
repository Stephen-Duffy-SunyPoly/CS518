#include "StartStoryState.hpp"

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

StoryStartState::StoryStartState(qnd::stateMachine::Framework& framework) : qnd::stateMachine::State(framework) {}
bool StoryStartState::handleEvent(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        int currentTextLength = static_cast<int>(SDL_strlen(texts[currentText]));
        if (currentTextDisplayedAmount < currentTextLength) {
            currentTextDisplayedAmount = currentTextLength;
        } else if (currentTextDisplayedAmount == currentTextLength) {
            //move to the next text or on to the game
            currentTextDisplayedAmount = 0;
            if (currentText < TOTAL_TEXTS-1) {
                currentText++;
            } else {
                //move to next state
                framework->transitionTo(framework->getState("menu"));
            }
        }
        return true;
    }
    return false;
}

void StoryStartState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 120, 120, 255, 255);
    SDL_RenderClear(renderer);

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
    }

}

void StoryStartState::enter() {
    currentText = 0;
    currentTextDisplayedAmount = 0;
}
