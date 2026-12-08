#include "StartStoryState.hpp"
StoryStartState::StoryStartState(qnd::stateMachine::Framework& framework) : qnd::stateMachine::State(framework) {}
bool StoryStartState::handleEvent(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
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
}

void StoryStartState::enter() {
    currentText = 0;
    currentTextDisplayedAmount = 0;
}
