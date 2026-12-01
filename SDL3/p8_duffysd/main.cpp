#include <iostream>
#include <SDL3/SDL.h>
#include <qnd/initializer.hpp>
#include <qnd/stateMachine/Framework.hpp>
#include "MenuState.hpp"
#include "globalThings.hpp"
#include "assets.h"


constexpr SDL_InitFlags initFLags = SDL_INIT_VIDEO | SDL_INIT_AUDIO;

qnd::Font * generalFont;

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {

    qnd::Initializer init(initFLags);

    qnd::stateMachine::Framework framework(1080,600,"p8_duffysd",init);

    SDL_Texture * fontTexture;
    init.addTexture(font_22x32_png_data, font_22x32_png_size,&fontTexture,true);
    qnd::Font mainFont(fontTexture);
    generalFont = &mainFont;

    //create and register states
    framework.registerState("menu",new MenuState(framework,init));

    //transition to the first state
    framework.transitionTo(framework.getState("menu"));//splash screen
    //run the program
    framework.run();


    return EXIT_SUCCESS;
}