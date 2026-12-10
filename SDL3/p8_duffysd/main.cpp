#include <iostream>
#include <SDL3/SDL.h>
#include <qnd/initializer.hpp>
#include <qnd/stateMachine/Framework.hpp>
#include "MenuState.hpp"
#include "globalThings.hpp"
#include <assets.h>

#include "AboutState.hpp"
#include "GameState.hpp"
#include "LooseState.hpp"
#include "PauseState.hpp"
#include "StartStoryState.hpp"


constexpr SDL_InitFlags initFLags = SDL_INIT_VIDEO | SDL_INIT_AUDIO;

qnd::Font * generalFont;
qnd::Font * coolFont;
qnd::Font * smallFont;

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {

    qnd::Initializer init(initFLags);

    qnd::stateMachine::Framework framework(1080,600,"p8_duffysd",init);

    SDL_Texture * fontTexture;
    init.addTexture(font_22x32_png_data, font_22x32_png_size,&fontTexture,true);
    qnd::Font mainFont(fontTexture);
    generalFont = &mainFont;
    SDL_Texture * coolFontTexture;
    init.addTexture(pixelta_regular_png_data, pixelta_regular_png_size,&coolFontTexture,true);
    qnd::Font coolFontL(coolFontTexture);
    coolFont = &coolFontL;
    SDL_Texture * smallFontTexture;
    init.addTexture(font_11x16_png_data,font_11x16_png_size,&smallFontTexture,true);
    qnd::Font smallFontL(smallFontTexture);
    smallFont = &smallFontL;

    //create and register states
    framework.registerState("menu",new MenuState(framework,init));
    framework.registerState("about",new AboutState(framework));
    framework.registerState("story start",new StoryStartState(framework,init));
    framework.registerState("game",new GameState(framework,init));
    framework.registerState("pause",new PauseState(framework));
    framework.registerState("loose", new LooseState(framework));

    //transition to the first state
    framework.transitionTo(framework.getState("menu"));//splash screen
    //run the program
    framework.run();


    return EXIT_SUCCESS;
}