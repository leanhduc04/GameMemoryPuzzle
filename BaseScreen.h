#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <iostream>

using namespace std;

class BaseScreen {
protected:
    SDL_Texture* background;

public:
    BaseScreen();
    virtual ~BaseScreen();

    // Tai anh nen tu file
    void loadBackground(SDL_Renderer* renderer);

    // Ve anh nen ra man hinh
    void renderBackground(SDL_Renderer* renderer);

    virtual int run(SDL_Renderer* renderer, TTF_Font* font) = 0;
};

