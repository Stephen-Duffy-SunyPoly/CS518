#include "GameState.hpp"
#include <assets.h>
#include <qnd/math.hpp>

#include "globalThings.hpp"
#include "qnd/stateMachine/Framework.hpp"

constexpr SDL_FRect playArea = {42, 41, 1006, 513};
float counter = 0;

GameState::GameState(qnd::stateMachine::Framework& framework, qnd::Initializer& init) :
music(qnd::Sound(init, ice_wav_data, ice_png_size, true, true)), qnd::stateMachine::State(framework) {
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

SDL_FPoint GameState::getRandomAreaPoint() {
    return {
        .x = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.w))) + playArea.x,
        .y = static_cast<float>(SDL_rand(static_cast<Sint32>(playArea.h))) + playArea.y
    };
}

void GameState::enter() {
    roundNumber++;
    int numberOfHoles = roundNumber/2 +1;
    holeLocations = qnd::List<SDL_FPoint>();//reset the list
    for (int i=0;i<numberOfHoles;i++) {
        SDL_FPoint p ={};
        holeLocations.add(p);
    }
    holeLocations[0] = getRandomAreaPoint();
    do {
        towerLocation = getRandomAreaPoint();
        playerLocation = holeLocations[0] - towerLocation;
    } while (length(playerLocation) < 53.0f+35.0f);
    playerLocation = normalize(playerLocation);
    for (int i=0;i<1300;i++) {
        //if this location would be outside the play area
        if (!(playArea ^ (holeLocations[0] + playerLocation*static_cast<float>(i)))) {
            playerLocation = holeLocations[0] + playerLocation*static_cast<float>(i-1);
            break;
        }
    }
    //make sure the player is not in the hole
    while (length(playerLocation - holeLocations[0]) < 75.0f+35.0f) {
        //random player position
        playerLocation = getRandomAreaPoint();
    }

    for (int i=1;i<static_cast<int>(holeLocations.size());i++) {
        do {
            //create a new hold location
            holeLocations[i] = getRandomAreaPoint();
            //make sure it is valid
        } while (length(playerLocation - holeLocations[i]) < 75.0f+35.0f || length(towerLocation - holeLocations[i]) < 53.0f+35.0f);
    }

    playerVelocity = {};
    upPressed = false;
    downPressed = false;
    leftPressed = false;
    rightPressed = false;

    gleamLocation = getRandomAreaPoint();
    gleamLocation2 = getRandomAreaPoint();
    music.replay();
}

void GameState::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 120,120,255,255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, iceTexture, nullptr, nullptr);

    //gleam here
    gleamSprite->draw(renderer, static_cast<int>(counter)%30,gleamLocation,1);
    gleamSprite->draw(renderer, static_cast<int>(counter)%30,gleamLocation2,1);

    for (int i=0;i<static_cast<int>(holeLocations.size());i++) {
        SDL_FRect holeRect = {
            holeLocations[i].x-75, holeLocations[i].y-75,150,150
        };
        SDL_RenderTexture(renderer, holeTexture, nullptr, &holeRect);
    }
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
        gleamLocation = getRandomAreaPoint();
        gleamLocation2 = getRandomAreaPoint();
    }
}

void GameState::update([[maybe_unused]] double dt) {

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
    float decel = 0.02f;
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

    //check if the player hit the hole:
    for (int i=0;i<static_cast<int>(holeLocations.size());i++) {
        if (squareCircleCollide(playerLocation-SDL_FPoint{25.0f,25.0f},50.0f,holeLocations[i],45.0f)) {
            //LOOSE
            framework->pushTransition(framework->getState("loose"));
            return;
        }
    }
    SDL_FRect playerRect = {
        playerLocation.x-25, playerLocation.y-25,50,50
    };
    SDL_FRect towerRect = {
        towerLocation.x-75.0f,towerLocation.y,150,50
    };
    if (towerRect ^ playerRect) {//win if reached the tower
        framework->transitionTo(framework->getState("win"));
    }
}

void GameState::leave() {
    music.pause();
}

GameState::~GameState() {
    delete gleamSprite;
}
