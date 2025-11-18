#include "MenuScreen.h"
#include "GameScreen.h"
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <iostream>

using namespace std;

// Ham khoi tao
bool init(SDL_Window*& window, SDL_Renderer*& renderer, TTF_Font*& font) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << endl;
        return false;
    }

    if (!(IMG_Init(IMG_INIT_JPG) & IMG_INIT_JPG)) {
        cerr << "SDL_image could not initialize! IMG_Error: " << IMG_GetError() << endl;
        return false;
    }

    if (TTF_Init() == -1) {
        cerr << "SDL_ttf could not initialize! TTF_Error: " << TTF_GetError() << endl;
        return false;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        cerr << "SDL_mixer could not initialize! Mix_Error: " << Mix_GetError() << endl;
        return false;
    }

    window = SDL_CreateWindow("Memory Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1000, 800, SDL_WINDOW_SHOWN);
    if (!window) {
        cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << endl;
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << endl;
        return false;
    }

    font = TTF_OpenFont("assets/fonts/arial.ttf", 28);
    if (!font) {
        cerr << "Cannot open font file!" << endl;
        return false;
    }

    return true;
}

// Ham giai phong tai nguyen
void cleanup(SDL_Window* window, SDL_Renderer* renderer, TTF_Font* font) {
    if (font) TTF_CloseFont(font);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);

    Mix_CloseAudio();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}

// Ham main
int main(int argc, char* argv[]) {
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    TTF_Font* font = NULL;

    if (!init(window, renderer, font)) {
        cerr << "Failed to initialize system!" << endl;
        cleanup(window, renderer, font);
        return 1;
    }

    BaseScreen* screen = new MenuScreen();
    int mode = screen->run(renderer, font);
    delete screen;

    while (mode != 0) {
        screen = new GameScreen(renderer, font, mode);
        int res = screen->run(renderer, font);
        delete screen;

        if (res == 1) {
            screen = new MenuScreen();
            mode = screen->run(renderer, font);
            delete screen;
        } else break;
    }

    cleanup(window, renderer, font);
    return 0;
}

