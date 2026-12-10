#include "GameState.hpp"
#include <assets.h>
#include <qnd/math.hpp>

#include "qnd/stateMachine/Framework.hpp"

constexpr SDL_FRect playArea = {42, 41, 1006, 513};
float counter = 0;

GameState::GameState(qnd::stateMachine::Framework& framework, qnd::Initializer& init) : qnd::stateMachine::State(framework) {
    init.addTexture(ice_wall_jpeg_data,ice_wall_jpeg_size, &iceTexture);
    init.addTexture(hole_png_data,hole_png_size, &holeTexture);
    init.addTexture(tower_jpg_data,tower_jpg_size, &towerTexture,true);
    init.addTexture(player_jpeg_data,player_jpeg_size, &playerTexture, true);
    init.addTexture(gleam_png_data,gleam_png_size, &gleamTexture);
    gleamSprite = new qnd::SpriteSheet(gleamTexture,30,1);
}

bool GameState::handleEvent(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_W:
                upPressed = true;
                break;
            case SDLK_S:
                downPressed = true;
                break;
            case SDLK_A:
                leftPressed = true;
                break;
            case SDLK_D:
                rightPressed = true;
                break;
            case SDLK_ESCAPE:
                framework->pushTransition(framework->getState("pause"));
            default: break;
        }
        return true;
    } else if (event.type == SDL_EVENT_KEY_UP) {
        switch (event.key.key) {
        case SDLK_W:
            upPressed = false;
            break;
        case SDLK_S:
            downPressed = false;
            break;
        case SDLK_A:
            leftPressed = false;
            break;
        case SDLK_D:
            rightPressed = false;
            break;

        default: break;
        }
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

    playerVelocity = {};
    upPressed = false;
    downPressed = false;
    leftPressed = false;
    rightPressed = false;

    gleamLocation = {.x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w)))+playArea.x,.y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h)))+playArea.y};
    gleamLocation2 = {.x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w)))+playArea.x,.y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h)))+playArea.y};
}

void GameState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 120,120,255,255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, iceTexture, nullptr, nullptr);

    //gleam here
    gleamSprite->draw(renderer, static_cast<int>(counter)%30,gleamLocation,1);
    gleamSprite->draw(renderer, static_cast<int>(counter)%30,gleamLocation2,1);

    SDL_FRect holeRect = {
        holeLocation.x-75, holeLocation.y-75,150,150
    };
    SDL_RenderTexture(renderer, holeTexture, nullptr, &holeRect);
    float towerStrech = 20.0f * SDL_sinf(SDL_PI_F * counter *2 / 180.0f);
    float halfTowerStrech = towerStrech/2.0f;
    SDL_FRect towerRect = {
        towerLocation.x-75.0f-halfTowerStrech,towerLocation.y-150.0f+halfTowerStrech,150+towerStrech,200-halfTowerStrech
    };
    SDL_RenderTexture(renderer, towerTexture, nullptr, &towerRect);

    //player
    SDL_FRect playerRect = {
        playerLocation.x-25, playerLocation.y-25,50,50
    };
    SDL_RenderTexture(renderer, playerTexture, nullptr, &playerRect);


    counter++;
    if (static_cast<int>(counter)%30 == 0) {
        gleamLocation = {.x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w)))+playArea.x,.y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h)))+playArea.y};
        gleamLocation2 = {.x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w)))+playArea.x,.y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h)))+playArea.y};
    }
}

void GameState::update(double dt) {

    playerLocation += playerVelocity;
    float nx = SDL_clamp(playerLocation.x,playArea.x,playArea.w+playArea.x);
    float ny = SDL_clamp(playerLocation.y,playArea.y,playArea.h+playArea.y);
    if (nx != playerLocation.x) {
        playerLocation.x = nx;
        playerVelocity.x = 0;
    }
    if (ny != playerLocation.y) {
        playerLocation.y = ny;
        playerVelocity.y = 0;
    }
    //apply drag to the velocity
    float decel = 0.02;
    playerVelocity -= playerVelocity * decel;

    float userAcceleration = 0.25;

    if (upPressed) {
        playerVelocity.y -= userAcceleration;
    }
    if (downPressed) {
        playerVelocity.y += userAcceleration;
    }
    if (leftPressed) {
        playerVelocity.x -= userAcceleration;
    }
    if (rightPressed) {
        playerVelocity.x += userAcceleration;
    }
    // SDL_Log("dt: %f x:%f, y:%f", dt, playerVelocity.x, playerVelocity.y);
    playerVelocity.x = SDL_clamp(playerVelocity.x, -9, 9);
    playerVelocity.y = SDL_clamp(playerVelocity.y, -9, 9);
}

GameState::~GameState() {
    delete gleamSprite;
}
