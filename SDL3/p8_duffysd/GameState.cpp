#include "GameState.hpp"
#include <assets.h>
#include <qnd/math.hpp>
constexpr SDL_FRect playArea = {42, 41, 1006, 513};

GameState::GameState(qnd::stateMachine::Framework& framework, qnd::Initializer& init) : qnd::stateMachine::State(framework) {
    init.addTexture(ice_wall_jpeg_data,ice_wall_jpeg_size, &iceTexture);
    init.addTexture(hole_png_data,hole_png_size, &holeTexture);
    init.addTexture(tower_jpg_data,tower_jpg_size, &towerTexture,true);
}

bool GameState::handleEvent(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        enter();
        return true;
    }
    return false;
}

void GameState::enter() {
    holeLocation = {.x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w)))+playArea.x,.y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h)))+playArea.y};
    do {
        towerLocation = {.x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w)))+playArea.x,.y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h)))+playArea.y};
        playerLocation = holeLocation - towerLocation;
    } while (length(playerLocation) < 75.0f+35.0f);
    playerLocation = normalize(playerLocation);
    for (int i=0;i<1300;i++) {
        //if this location would be outside the play area
        if (!(playArea ^ (holeLocation + playerLocation*static_cast<float>(i)))) {
            playerLocation = holeLocation + playerLocation*static_cast<float>(i-1);
            break;
        }
    }
    //make sure the player is not in the hole
    while (length(playerLocation - holeLocation) < 75.0f+35.0f) {
        //random player position
        playerLocation = {.x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w)))+playArea.x,.y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h)))+playArea.y};
    }
}

void GameState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 120,120,255,255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, iceTexture, nullptr, nullptr);

    //gleem here
    SDL_FRect holeRect = {
        holeLocation.x-75, holeLocation.y-75,150,150
    };
    SDL_RenderTexture(renderer, holeTexture, nullptr, &holeRect);
    SDL_FRect towerRect = {
        towerLocation.x-75.0f,towerLocation.y-150.0f,150,200
    };
    SDL_RenderTexture(renderer, towerTexture, nullptr, &towerRect);

    //player
    SDL_FRect playerRect = {
        playerLocation.x-25, playerLocation.y-25,50,50
    };
    SDL_RenderFillRect(renderer, &playerRect);
}

void GameState::update(double dt) {

}

GameState::~GameState() {

}
